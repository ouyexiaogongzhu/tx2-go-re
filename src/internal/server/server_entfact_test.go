package server

import (
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"testing"

	"tx2/internal/obs"
	"tx2/internal/session"
)

// F5: the entFact funnel must not let monster-AI / sessionless events
// (nil sess -> tag "-", blank name) reach the facts sink — live pilot-B
// measured 102,149 lines/~17MB in ~20s from mob AOI pairs. Real player
// events keep landing.
func TestEntFactSessionlessSuppressed(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts-ent.jsonl")
	t.Setenv("TW2_FACTS_B_FILE", p)
	prev := factsEntW
	factsEntW = obs.NewFactsWriter() // rebuild the process-wide writer against the test sink
	t.Cleanup(func() { factsEntW = prev })

	entFact("aoi_enter", nil, "", map[string]any{"obs": uint32(9001), "tgt": uint32(9002)})
	entFact("aoi_leave", nil, "", nil)
	entFact("evt_drop", nil, "", map[string]any{"dropped": 2048})
	entFact("entry_requested", &session.Session{Tag: "p1"}, "PlayerA", nil)

	b, err := os.ReadFile(p)
	if err != nil {
		t.Fatalf("player event missing from sink: %v", err)
	}
	lines := strings.Split(strings.TrimSpace(string(b)), "\n")
	if len(lines) != 1 {
		t.Fatalf("want exactly 1 player line, got %d: %s", len(lines), b)
	}
	var first map[string]any
	if err := json.Unmarshal([]byte(lines[0]), &first); err != nil {
		t.Fatal(err)
	}
	if first["event"] != "entry_requested" || first["session_id"] != "p1" {
		t.Fatalf("player line wrong: %v", first)
	}
}
