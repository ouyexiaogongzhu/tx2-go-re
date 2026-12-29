package server

// protocol.json ↔ code sync (2026-12-25, branch chore/protocol-json).
//
// protocol.json (repo root) is the single machine-readable protocol
// registry ("真相在源碼"); this test pins it to the code so the two
// cannot drift:
//
//   - b801.op_names      must equal framelog.go clientOpNames verbatim
//   - 9c01-op.op_names   must equal framelog.go frameNames verbatim
//   - 9c01-ack.ack_rule  must match isAck9c01 probe outcomes
//     (15B + [9c01] + trailer 01 => ack; any other shape => not ack)
//   - non-ack 9c01 classification must render json names via frameOp
//   - bc01/b801 seq_offset strings are the drift reminder; the behavioral
//     pins live in bc01_seq_ack_golden_test.go
//   - registry shape: meta.schema_version present; every envelope carries
//     status (verified|inferred) and a non-empty evidence array
//
// The registry is located by walking up from the package dir (go test
// runs with CWD = src/internal/server; ../../protocol.json = repo root).

import (
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"reflect"
	"testing"
)

type wireMapAckRule struct {
	Length  int    `json:"length"`
	Prefix  string `json:"prefix"`
	Trailer int    `json:"trailer"`
}

type wireMapMeta struct {
	SchemaVersion int    `json:"schema_version"`
	Note          string `json:"note"`
	Generated     string `json:"generated"`
	Updated       string `json:"updated"`
}

type wireMapEntry struct {
	Prefix    string `json:"prefix"`
	Dir       string `json:"dir"`
	Layout    string `json:"layout"`
	SeqOffset string `json:"seq_offset"`
	// bc01 only: in-world echo envelopes embed the shared seq just before
	// the inner tail block (sid=35049/57190); the default stays SeqOffset.
	// Free-form rule expr, pinned verbatim by the sync test.
	SeqRuleExpr string            `json:"seq_rule_expr,omitempty"`
	AckShape    string            `json:"ack_shape"`
	AckRule     *wireMapAckRule   `json:"ack_rule"`
	OpNames     map[string]string `json:"op_names"`
	GoldenSeen  string            `json:"golden_seen"`
	Todo        string            `json:"todo"`
	Status      string            `json:"status"`
	Evidence    []string          `json:"evidence"`
}

type wireMapFile struct {
	Meta      wireMapMeta    `json:"meta"`
	Envelopes []wireMapEntry `json:"envelopes"`
}

func wireMapPath(t *testing.T) string {
	t.Helper()
	dir, err := os.Getwd()
	if err != nil {
		t.Fatalf("getwd: %v", err)
	}
	for i := 0; i < 8; i++ {
		p := filepath.Join(dir, "protocol.json")
		if _, err := os.Stat(p); err == nil {
			return p
		}
		parent := filepath.Dir(dir)
		if parent == dir {
			break
		}
		dir = parent
	}
	t.Fatal("protocol.json not found above the package dir (want ../../protocol.json = repo root)")
	return ""
}

func loadWireMap(t *testing.T) wireMapFile {
	t.Helper()
	raw, err := os.ReadFile(wireMapPath(t))
	if err != nil {
		t.Fatalf("read protocol.json: %v", err)
	}
	var wm wireMapFile
	if err := json.Unmarshal(raw, &wm); err != nil {
		t.Fatalf("parse protocol.json: %v", err)
	}
	if len(wm.Envelopes) == 0 {
		t.Fatal("protocol.json: no envelopes")
	}
	return wm
}

func namedHexNames(m map[byte]string) map[string]string {
	out := make(map[string]string, len(m))
	for k, v := range m {
		out[fmt.Sprintf("0x%02x", k)] = v
	}
	return out
}

func TestFrameWireMapSyncWithCode(t *testing.T) {
	wm := loadWireMap(t)
	byName := make(map[string]wireMapEntry, len(wm.Envelopes))
	for _, e := range wm.Envelopes {
		byName[e.Prefix] = e
	}

	// op_names must be verbatim copies of the in-code maps.
	if got, want := byName["b801"].OpNames, namedHexNames(clientOpNames); !reflect.DeepEqual(got, want) {
		t.Fatalf("b801.op_names drifted from clientOpNames:\n json=%v\n code=%v", got, want)
	}
	if got, want := byName["9c01-op"].OpNames, namedHexNames(frameNames); !reflect.DeepEqual(got, want) {
		t.Fatalf("9c01-op.op_names drifted from frameNames:\n json=%v\n code=%v", got, want)
	}

	// ack_rule must match isAck9c01 behavior.
	ar := byName["9c01-ack"].AckRule
	if ar == nil {
		t.Fatal("9c01-ack.ack_rule missing in protocol.json")
	}
	if ar.Length != 15 || ar.Prefix != "9c01" || ar.Trailer != 1 {
		t.Fatalf("ack_rule %+v must say {15, 9c01, trailer 1} (isAck9c01 shape)", ar)
	}
	good := make([]byte, 15)
	good[0], good[1], good[14] = 0x9c, 0x01, 0x01
	badTail := append([]byte{}, good...)
	badTail[14] = 0x02
	tooLong := make([]byte, 16)
	tooLong[0], tooLong[1], tooLong[14] = 0x9c, 0x01, 0x01
	if !isAck9c01(good) {
		t.Fatal("isAck9c01(15B trailer=01) = false, json ack_rule says this is the ack shape")
	}
	if isAck9c01(badTail) {
		t.Fatal("isAck9c01(15B trailer=02) = true, json ack_rule pins trailer=01 only")
	}
	if isAck9c01(tooLong) {
		t.Fatal("isAck9c01(16B) = true, json ack_rule pins len==15 only")
	}

	// non-ack 9c01 inner-op classification must render the json names.
	op := make([]byte, 16)
	op[0], op[1], op[6] = 0x9c, 0x01, 0x0a
	name := byName["9c01-op"].OpNames["0x0a"]
	if want := fmt.Sprintf("0x9c01/0x0a(%s)", name); frameOp(op) != want {
		t.Fatalf("frameOp(9c01/0x0a) = %q, want %q (json name %q)", frameOp(op), want, name)
	}
	op[6] = 0x0c
	name = byName["9c01-op"].OpNames["0x0c"]
	if want := fmt.Sprintf("0x9c01/0x0c(%s)", name); frameOp(op) != want {
		t.Fatalf("frameOp(9c01/0x0c) = %q, want %q (json name %q)", frameOp(op), want, name)
	}

	// seq-offset drift reminders (behavior pinned in bc01_seq_ack_golden_test).
	if byName["bc01"].SeqOffset != "inner[0:4]" {
		t.Fatalf("bc01.seq_offset = %q, want inner[0:4] (onB8Channel BC01-SEQ FIX)", byName["bc01"].SeqOffset)
	}
	wantRule := "N = inner[len-1] (1..3): if len(inner) >= 4N+5 and inner[len-4N-1:len-1] all 00 -> LE(inner[len-4N-5:len-4N-1]) (tail block = 4N zeros + byte N; N=1 -> inner[len-9:len-5], N=2 -> inner[len-13:len-9], N=3 e.g. 52B/inner46 -> inner[29:33]); else LE(inner[0:4])"
	if byName["bc01"].SeqRuleExpr != wantRule {
		t.Fatalf("bc01.seq_rule_expr = %q, want %q (onB8Channel IN-WORLD SEQ N RULE 2026-12-26)", byName["bc01"].SeqRuleExpr, wantRule)
	}
	if byName["b801"].SeqOffset != "inner[len-4:]" {
		t.Fatalf("b801.seq_offset = %q, want inner[len-4:] (onB8Channel tail seq)", byName["b801"].SeqOffset)
	}
}

// TestProtocolJSONRegistryFields pins the registry envelope itself:
// versioned meta, and per-entry status/evidence so the registry stays a
// citable evidence index rather than a bare shape list.
func TestProtocolJSONRegistryFields(t *testing.T) {
	wm := loadWireMap(t)

	if wm.Meta.SchemaVersion == 0 {
		t.Fatal("protocol.json meta.schema_version missing/zero — the registry must be versioned")
	}
	if wm.Meta.Note == "" {
		t.Fatal("protocol.json meta.note empty — registry must state that the source is the truth")
	}

	allowed := map[string]bool{"verified": true, "inferred": true}
	for _, e := range wm.Envelopes {
		if !allowed[e.Status] {
			t.Fatalf("protocol.json envelope %q status = %q, want verified|inferred", e.Prefix, e.Status)
		}
		if len(e.Evidence) == 0 {
			t.Fatalf("protocol.json envelope %q has an empty evidence array — every row needs evidence (file:line / sid / golden t / pk-id)", e.Prefix)
		}
	}

	// Pin the current epistemic state: the bc01 head-seq rule rests on the
	// live sid=45535 capture alone (golden-1222 has zero bc01 both ways).
	// Promoting it to verified requires a golden+live match and must be a
	// conscious edit to protocol.json, not a silent drift.
	if e := byName(t, wm)["bc01"]; e.Status != "inferred" {
		t.Fatalf("protocol.json bc01.status = %q; head-seq rule is single-source (live sid=45535, golden bc01 = 0) — keep inferred until a golden sample backs it", e.Status)
	}
}

func byName(t *testing.T, wm wireMapFile) map[string]wireMapEntry {
	t.Helper()
	m := make(map[string]wireMapEntry, len(wm.Envelopes))
	for _, e := range wm.Envelopes {
		m[e.Prefix] = e
	}
	return m
}
