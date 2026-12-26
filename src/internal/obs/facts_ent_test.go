package obs

import (
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"testing"
)

// facts_ent: every emitted line carries the full EventCtx key set, the
// character_ref is the salted digest (never the raw name), and the seq
// advances monotonically — the keys obs_l1_test.go pins on the server side.
func TestFactsWriterEmitKeys(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	fw := NewFactsWriter()
	fw.path = p
	fw.Emit("entry_requested", "s1", "張三", nil)
	fw.Emit("pos_updated", "s1", "張三", map[string]any{"valid": true})

	b, err := os.ReadFile(p)
	if err != nil {
		t.Fatal(err)
	}
	lines := strings.Split(strings.TrimSpace(string(b)), "\n")
	if len(lines) != 2 {
		t.Fatalf("want 2 lines, got %d", len(lines))
	}
	var first, second map[string]any
	if err := json.Unmarshal([]byte(lines[0]), &first); err != nil {
		t.Fatal(err)
	}
	if err := json.Unmarshal([]byte(lines[1]), &second); err != nil {
		t.Fatal(err)
	}
	for _, k := range []string{"event", "session_id", "session_epoch", "character_ref", "action_id", "attempt_id", "event_seq"} {
		if _, ok := first[k]; !ok {
			t.Fatalf("line0 missing required key %q: %v", k, first)
		}
	}
	if first["event"] != "entry_requested" || second["event"] != "pos_updated" {
		t.Fatalf("event field wrong: %v / %v", first["event"], second["event"])
	}
	if first["event_seq"].(float64) >= second["event_seq"].(float64) {
		t.Fatalf("event_seq not monotonic: %v -> %v", first["event_seq"], second["event_seq"])
	}
	if first["session_epoch"].(float64) != second["session_epoch"].(float64) {
		t.Fatalf("session_epoch changed within one session: %v / %v", first["session_epoch"], second["session_epoch"])
	}
	if strings.Contains(string(b), "張三") {
		t.Fatalf("raw character name leaked into facts: %s", b)
	}
	if first["character_ref"] == "" || first["character_ref"] == "張三" {
		t.Fatalf("character_ref must be the salted digest, got %v", first["character_ref"])
	}
}

// FactsPathFromEnv: default run/facts-ent.jsonl, env override, "off" kill switch.
func TestFactsPathFromEnv(t *testing.T) {
	t.Setenv("TW2_FACTS_B_FILE", "")
	if got := FactsPathFromEnv(); got != filepath.Join("run", "facts-ent.jsonl") {
		t.Fatalf("default path wrong: %q", got)
	}
	t.Setenv("TW2_FACTS_B_FILE", "/tmp/x.jsonl")
	if got := FactsPathFromEnv(); got != "/tmp/x.jsonl" {
		t.Fatalf("env override ignored: %q", got)
	}
	t.Setenv("TW2_FACTS_B_FILE", "off")
	if got := FactsPathFromEnv(); got != "" {
		t.Fatalf("off must disable, got %q", got)
	}
}
