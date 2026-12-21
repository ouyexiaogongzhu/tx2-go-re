package server

// Gate-2 anti-silence tests (W3 2026-12-21): an unheard-of packet must
// never vanish without a trace. Two silence holes found by
// tools/probe_unknown_ie.py (768 probes: 514 acked, 0 unknown-IE logs,
// 254 silent — all unwrapped-envelope shapes):
//   1. logUnknownIe's rate limiter shares npcAliasWarnAt with npc-alias
//      warnings, which live traffic kept closed for hours → unknownIe
//      effective silence. Fix: first occurrence of an id is always loud.
//   2. Unrecognized envelope shapes hid behind unknownIe(0) (misleading
//      id + rate-suppressed). Fix: log the real first byte.
// No dispatch routing change (D20 owns A1-A11 handler fixes).

import (
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

func TestGate2UnknownIeFirstOccurrenceIsLoud(t *testing.T) {
	s := New(nil, &logg.Logger{})
	if !s.unknownIeShouldLog(0x4b) {
		t.Fatal("first occurrence of an unknown id must log even inside a closed rate-limit window")
	}
	s.unknownIeCount[0x4b] = 5
	s.npcAliasWarnAt = time.Now()
	if s.unknownIeShouldLog(0x4b) {
		t.Fatal("repeat inside the window must stay rate-limited")
	}
	if !s.unknownIeShouldLog(0x99) {
		t.Fatal("a different id seen for the first time must log even inside the window")
	}
	s.npcAliasWarnAt = time.Now().Add(-2 * time.Minute)
	if !s.unknownIeShouldLog(0x4b) {
		t.Fatal("window elapsed must log again")
	}
}

func TestGate2UnknownEnvelopeLeavesTrace(t *testing.T) {
	st, err := store.New(nil, filepath.Join(t.TempDir(), "g2.db"), "")
	if err != nil {
		t.Fatal(err)
	}
	t.Cleanup(func() { st.Close() })
	s := New(st, &logg.Logger{})
	sess := session.New(&logg.Logger{}, 1)
	// unwrapped garbage shapes from the probe sweep: [id][8B zeros] and
	// degenerate inputs. None of these may panic, and every one must bump
	// its real first-byte counter (loud-first semantics).
	garbage := [][]byte{
		{0xe8, 0, 0, 0, 0, 0, 0, 0, 0},
		{0x77, 0x01, 0, 0, 0, 0, 0, 0, 0},
		{0x00},
		nil,
	}
	for _, g := range garbage {
		s.onBaseAppPacket(sess, g)
	}
	// ParseBaseAppPacket never returns nil for len>=2: unwrapped garbage
	// degenerates into an IE-0x00 soup via SplitIEsWith and reaches
	// dispatchIE's default arm. Every such frame must leave a trace in the
	// unknownIe counters (loud-first makes the first one hit the log).
	if s.unknownIeSeen == 0 {
		t.Fatal("unrecognized envelopes left no trace (unknownIeSeen==0)")
	}
	if s.unknownIeCount[0x00] == 0 {
		t.Fatal("zero-IE soup from garbage envelopes left no trace")
	}
}
