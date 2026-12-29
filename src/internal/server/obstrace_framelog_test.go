package server

// T10 (plan Task 10 Steps 5+6): stall_op emission pin + framelog obs keys.
// Step 6: game.stall_op (server_stall.go:264) exists but was never seen in a
// live run — this test pins the emission so the site can't silently die.
// Step 5: the framePrefix gains the obs-layer session epoch (LOG ONLY, zero
// wire change); with no epoch (ObsEpoch==0) the prefix is byte-identical to
// the pre-T10 format (fix-log-20261225 baseline-compare discipline).
//
// action_id/attempt_id have no server-side producer today (obs.Tracker only
// issues epochs; actions are capture-side, W2/W3) — recorded as a coverage
// gap in tools/obs/coverage_matrix.md, not faked here.

import (
	"strings"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/obstrace"
	"tx2/internal/session"
)

// TestStallOpSpan: onStallC2S emits game.stall_op with tx2.mid + tx2.op
// attrs even on the parse-fail path (span opens before the parse).
func TestStallOpSpan(t *testing.T) {
	mem := enableTestTracing(t)

	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 7)
	s.onStallC2S(sess, 0x80, nil)
	if err := obstrace.Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}

	spans := mem.byName("game.stall_op")
	if len(spans) != 1 {
		t.Fatalf("exported %d game.stall_op spans, want 1", len(spans))
	}
	attrs := map[string]string{}
	for _, kv := range spans[0].Attributes() {
		attrs[string(kv.Key)] = kv.Value.Emit()
	}
	if got := attrs["tx2.mid"]; got != "128" {
		t.Fatalf("tx2.mid = %q, want 128", got)
	}
	if attrs["tx2.op"] == "" {
		t.Fatal("tx2.op attr empty, want a stall op name")
	}
}

// TestFramelogEpochKey: prefix stays byte-identical without an epoch and
// gains exactly "epoch=<n> " right after sid= when the obs layer has one.
func TestFramelogEpochKey(t *testing.T) {
	pkt := []byte{0x00, 0x08, 0x00, 0x61, 1, 2, 3, 4, 5, 6, 7, 8}

	sess0 := &session.Session{}
	base := framePrefix(sess0, "tx", "synth", "", pkt, 0)
	if strings.Contains(base, "epoch=") {
		t.Fatalf("epoch leaked into prefix without an obs epoch: %q", base)
	}

	sess := &session.Session{ObsEpoch: 42}
	with := framePrefix(sess, "tx", "synth", "", pkt, 0)
	const pfx = "sid=- "
	if !strings.HasPrefix(base, pfx) {
		t.Fatalf("baseline prefix starts %q, want prefix %q", base[:8], pfx)
	}
	want := pfx + "epoch=42 " + strings.TrimPrefix(base, pfx)
	if with != want {
		t.Fatalf("prefix with epoch = %q, want %q", with, want)
	}
}
