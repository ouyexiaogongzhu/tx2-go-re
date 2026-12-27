package server

// Headerless-0x80 rescue tail dispatch (2026-12-27, live 19:39:52.733,
// sid=40648, run/cluster-manual-obs-9da78db.log:66943-66952):
//
//	frame b8 01 82ad1aad 80 0004 00000000 c0 002a <42B hotkeys> c1 0002 0206 …
//
// The rescue dispatched only the [80 0004] record and dropped the whole
// 79B tail ("dropped tail len=79 op=0xc0"). ORIG onBaseAppPacketLocked
// (extract/pseudo-text/server/__*Server.onBaseAppPacketLocked.c:709-723,
// eid routing :1183-1244) dispatches EVERY IE SplitIEsWith splits, so the
// [c0 002a] save-shortcut record reaches onSaveShortcut. The frame below
// is the live 96B capture, verbatim.

import (
	"encoding/hex"
	"strings"
	"testing"
)

const shortcutTail96 = "b80182ad1aad80000400000000c0002a" +
	"29302c302c302c302c302c302c302c31" +
	"2c302c302c302c302c302c302c302c31" +
	"2c302c2754272c2d3430c10002020603" +
	"010000000000000059bf52446422a441" +
	"7121e5c36cfe00014a143564af140000"

// TestB8HeaderlessRescueC0TailReachesSaveShortcut — the live repro: no
// "dropped tail" log, the 0xc0 record reaches onSaveShortcut (Signal bump,
// no logUnknownIe fall-through).
func TestB8HeaderlessRescueC0TailReachesSaveShortcut(t *testing.T) {
	logs := captureServerLogs(t)
	s, sess, _ := c2c3AckHarness(t, "v", nil, 0xad1aad82, 5295)
	e := d20WorldEntry(s, sess)

	frame, err := hex.DecodeString(shortcutTail96)
	if err != nil {
		t.Fatalf("hex: %v", err)
	}
	if len(frame) != 96 {
		t.Fatalf("live frame must be 96B, got %d", len(frame))
	}
	sig := e.Signal
	s.onB8Channel(sess, frame)

	if e.Signal != sig+1 {
		t.Fatalf("0xc0 tail never reached onSaveShortcut (Signal %d->%d)", sig, e.Signal)
	}
	ls := logs.String()
	if strings.Contains(ls, "dropped tail") {
		t.Fatalf("rescue still drops the tail: %q", ls)
	}
	if !strings.Contains(ls, "onSaveShortcut") {
		t.Fatalf("no onSaveShortcut log: %q", ls)
	}
	if s.unknownIeCount[0xc0] != 0 {
		t.Fatalf("0xc0 fell through to logUnknownIe (count=%d)", s.unknownIeCount[0xc0])
	}
}
