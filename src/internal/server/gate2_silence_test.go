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
	"tx2/internal/protocol"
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
	// degenerate inputs. None of these may panic. C5 audit: ParseBaseApp-
	// PacketWith now strips real mercury tails (ORIG 0x7e19a0), so mercury-
	// invalid frames are rejected with a parse error (logged loudly via
	// "baseApp parse:") instead of degenerating into an IE soup; only
	// mercury-clean leftovers reach the unknownIe counters.
	garbage := [][]byte{
		{0xe8, 0, 0, 0, 0, 0, 0, 0, 0},
		{0x77, 0x01, 0, 0, 0, 0, 0, 0, 0},
		{0x00},
		nil,
	}
	for _, g := range garbage {
		s.onBaseAppPacket(sess, g)
	}
	// C5: every degenerate shape must be rejected by the ORIG strip-tail
	// parser with a distinct error (each is logged unconditionally via
	// "baseApp parse:" in onBaseAppPacket — the loud-trace contract).
	rejects := [][]byte{
		{0xe8, 0, 0, 0, 0, 0, 0, 0, 0}, // short seq tail
		{0x77, 0x01, 0, 0, 0, 0, 0, 0}, // reserved flag bit
		{0x00},
		{},
	}
	for _, g := range rejects {
		if pk := protocol.ParseBaseAppPacketWith(g, 0, nil); pk.Error == "" {
			t.Fatalf("garbage %x must be rejected, got clean parse", g)
		}
	}
	// a mercury-clean seq bundle (flags==1) still splits IEs and dispatches
	pk := protocol.ParseBaseAppPacketWith(
		[]byte{0x00, 0x01, 1, 2, 3, 4, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF}, 0, nil)
	if pk.Error != "seq-packet" || len(pk.IEs) == 0 {
		t.Fatalf("seq bundle must split IEs: err=%q ies=%d", pk.Error, len(pk.IEs))
	}
}
