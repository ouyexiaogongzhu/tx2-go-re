package obs

import (
	"encoding/json"
	"os"
	"path/filepath"
	"testing"
)

// L2 contract: stable key set, lazy file creation, unknown rows = null (not
// 0), nil-safe Emit.
func TestL2FactsEmitJSONL(t *testing.T) {
	dir := t.TempDir()
	p := filepath.Join(dir, "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	tr := NewTracker()
	f := OpenFacts(tr, "game")
	if f.Path() != p {
		t.Fatalf("TW2_FACTS_FILE must win: want %q got %q", p, f.Path())
	}
	if _, err := os.Stat(p); !os.IsNotExist(err) {
		t.Fatalf("facts file must be created lazily on first emit, found %v", err)
	}
	rows := int64(1)
	fct := f.Ctx("sess-1", 3, "refabc", "act-9", "att-1", FactPersistResult)
	fct.Target, fct.OK, fct.Rows = "cash", true, &rows
	f.Emit(fct)
	if fct.EventSeq == 0 {
		t.Fatalf("Ctx must mint a tracker event_seq")
	}
	b, err := os.ReadFile(p)
	if err != nil {
		t.Fatalf("read facts: %v", err)
	}
	var m map[string]any
	if err := json.Unmarshal(b, &m); err != nil {
		t.Fatalf("line not JSON object: %v (%s)", err, b)
	}
	for _, k := range []string{
		"run_id", "event", "session_id", "session_epoch", "character_ref",
		"action_id", "attempt_id", "event_seq",
		"decision", "reason", "unit", "count", "total", "item_id", "page", "pos",
		"dest_page", "dest_pos", "cash_before", "cash_after", "delta_cash",
		"inv_len_before", "inv_len_after", "result_code", "frame_ops",
		"target", "ok", "err", "rows", "save_id", "snapshot_revision",
		"covered_action_ids", "side", "counterpart_ref", "trade_id",
		"snap_known",
	} {
		if _, ok := m[k]; !ok {
			t.Fatalf("missing stable key %q in line %s", k, b)
		}
	}
	if m["target"] != "cash" || m["ok"] != true || m["rows"] != float64(1) {
		t.Fatalf("payload keys wrong: %s", b)
	}
	// unknown rows must serialize as null — never 0
	f2 := f.Ctx("sess-1", 3, "refabc", "act-9", "att-1", FactPersistResult)
	f2.Target, f2.OK = "inventory", true // Rows stays nil
	f.Emit(f2)
	if f2.EventSeq <= fct.EventSeq {
		t.Fatalf("event_seq must be monotonic: %d then %d", fct.EventSeq, f2.EventSeq)
	}
	b, err = os.ReadFile(p)
	if err != nil {
		t.Fatalf("read facts: %v", err)
	}
	lines := splitLines(string(b))
	if len(lines) != 2 {
		t.Fatalf("want 2 lines, got %d", len(lines))
	}
	var m2 map[string]any
	if err := json.Unmarshal([]byte(lines[1]), &m2); err != nil {
		t.Fatalf("line 2 not JSON: %v", err)
	}
	if v, ok := m2["rows"]; !ok || v != nil {
		t.Fatalf("unknown rows must be JSON null, got %v (present=%v)", v, ok)
	}
	// nil receiver is a no-op, never a panic
	var nilFacts *Facts
	nilFacts.Emit(fct)
}

func TestL2FactsDefaultPath(t *testing.T) {
	t.Setenv("TW2_FACTS_FILE", "")
	f := OpenFacts(NewTracker(), "game")
	if want := filepath.Join("run", "facts-game.jsonl"); f.Path() != want {
		t.Fatalf("default path: want %q got %q", want, f.Path())
	}
}

func splitLines(s string) []string {
	var out []string
	start := 0
	for i := 0; i < len(s); i++ {
		if s[i] == '\n' {
			if i > start {
				out = append(out, s[start:i])
			}
			start = i + 1
		}
	}
	if start < len(s) {
		out = append(out, s[start:])
	}
	return out
}
