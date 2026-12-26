package obs

import (
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"testing"
)

func writeF(t *testing.T, p, c string) {
	t.Helper()
	if err := os.MkdirAll(filepath.Dir(p), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(p, []byte(c), 0o644); err != nil {
		t.Fatal(err)
	}
}

func testInput(dir string) Input {
	return Input{
		Service:      "map-1",
		StoreBackend: "sqlite",
		ConfFiles:    []string{filepath.Join(dir, "conf", "cluster.ini")},
		DBFile:       filepath.Join(dir, "data", "tw2.db"),
		WireDir:      filepath.Join(dir, "data", "wire"),
	}
}

// obs-l1: every manifest line carries the full stable key set, is valid JSON
// and is deterministic for identical inputs.
func TestManifestCompleteAndDeterministic(t *testing.T) {
	dir := t.TempDir()
	writeF(t, filepath.Join(dir, "conf", "cluster.ini"), "[env]\nTW2_X=1\n")
	writeF(t, filepath.Join(dir, "data", "tw2.db"), "SQLite format 3 ....tail-bytes")
	writeF(t, filepath.Join(dir, "data", "wire", "golden_shapes.json"), `{"schema":1}`)
	writeF(t, filepath.Join(dir, "data", "wire", "build_space_data.json"), `{"op":"0x08"}`)

	j1 := Build(testInput(dir)).JSON()
	j2 := Build(testInput(dir)).JSON()
	if j1 != j2 {
		t.Fatalf("manifest not deterministic:\n%s\n%s", j1, j2)
	}
	var raw map[string]json.RawMessage
	if err := json.Unmarshal([]byte(j1), &raw); err != nil {
		t.Fatalf("manifest not valid JSON: %v", err)
	}
	want := []string{
		"run_id", "build_id", "git_commit", "dirty_state", "service_name",
		"instance_id", "config_digest", "protocol_digest", "data_revision",
		"store_backend", "schema", "wire_gate_enabled", "wire_gate_rules_version",
	}
	if len(raw) != len(want) {
		t.Fatalf("manifest key count = %d, want %d: %s", len(raw), len(want), j1)
	}
	for _, k := range want {
		if _, ok := raw[k]; !ok {
			t.Fatalf("manifest missing key %q: %s", k, j1)
		}
	}
	m := Build(testInput(dir))
	if m.ServiceName != "map-1" || m.StoreBackend != "sqlite" {
		t.Fatalf("service/store fields wrong: %+v", m)
	}
	if !m.WireGateEnabled || m.WireGateRulesVersion == "none" {
		t.Fatalf("wire gate probe failed: %+v", m)
	}
	if m.ProtocolDigest == "none" || m.ConfigDigest == "none" || m.DataRevision == "none" {
		t.Fatalf("digests missing: %+v", m)
	}
}

func TestManifestRunIDEnv(t *testing.T) {
	t.Setenv("TW2_RUN_ID", "run-abc-123")
	m := Build(Input{Service: "gate-1"})
	if m.RunID != "run-abc-123" {
		t.Fatalf("run_id = %q; want run-abc-123", m.RunID)
	}
}

func TestManifestMissingFilesStable(t *testing.T) {
	dir := t.TempDir()
	m1 := Build(testInput(dir))
	m2 := Build(testInput(dir))
	if m1.JSON() != m2.JSON() {
		t.Fatal("manifest with missing files not deterministic")
	}
	if m1.WireGateEnabled || m1.ProtocolDigest != "none" ||
		m1.DataRevision != "none" || m1.ConfigDigest != "none" {
		t.Fatalf("missing-file manifest wrong: %+v", m1)
	}
}

// obs-l1: sensitive values (accounts, character names, credentials) have no
// channel into the manifest — the builder only accepts ids and digests.
func TestManifestNoSensitiveFields(t *testing.T) {
	m := Build(Input{Service: "map-1", StoreBackend: "sqlite", SchemaContent: "CREATE TABLE players; SELECT * FROM accounts;"})
	j := strings.ToLower(m.JSON())
	for _, bad := range []string{"account", "password", "pwd", "token", "secret", "create table"} {
		if strings.Contains(j, bad) {
			t.Fatalf("manifest contains sensitive-looking content %q: %s", bad, m.JSON())
		}
	}
	if len(m.Schema) > 16 {
		t.Fatalf("schema leaked content instead of digest: %q", m.Schema)
	}
}

// obs-l1: the lightweight event context — stable anonymous character ref
// across sessions, monotonic epoch/seq, fixed JSON keys.
func TestTrackerStableRefAcrossSessions(t *testing.T) {
	tr := NewTracker()
	id1, ep1 := tr.BeginSession("10.0.0.1:5000")
	id2, ep2 := tr.BeginSession("10.0.0.2:5001")
	c1 := tr.Event(id1, ep1, "小龍女", "stall_buy", "1")
	c2 := tr.Event(id2, ep2, "小龍女", "stall_buy", "2")
	if c1.CharacterRef == "" || c1.CharacterRef != c2.CharacterRef {
		t.Fatalf("char ref not stable across sessions: %q vs %q", c1.CharacterRef, c2.CharacterRef)
	}
	if strings.ContainsRune(c1.CharacterRef, '小') {
		t.Fatalf("char ref leaks the raw name: %q", c1.CharacterRef)
	}
	if ep2 <= ep1 {
		t.Fatalf("session epoch did not advance: %d then %d", ep1, ep2)
	}
	if c2.EventSeq <= c1.EventSeq {
		t.Fatalf("event seq not monotonic: %d then %d", c1.EventSeq, c2.EventSeq)
	}
	var raw map[string]json.RawMessage
	b, _ := json.Marshal(c1)
	if err := json.Unmarshal(b, &raw); err != nil {
		t.Fatal(err)
	}
	for _, k := range []string{"session_id", "session_epoch", "character_ref", "action_id", "attempt_id", "event_seq"} {
		if _, ok := raw[k]; !ok {
			t.Fatalf("EventCtx missing key %q: %s", k, b)
		}
	}
	if len(raw) != 6 {
		t.Fatalf("EventCtx has unexpected extra keys: %s", b)
	}
}
