package server

// emote_reset_guard_test.go — lane 56 emote-reset-guard (2026-12-30):
// pushEmote must do ZERO pushes for the (0,0) reset/heartbeat packet,
// mirroring ORIG pushEmote 0xa7c480 under deploy defaults (TW2_EMOTE_RESET_SELF
// /TW2_EMOTE_RESET unset: self-echo skipped at 0xd5487f, broadcast skipped at
// 0xd5690b; R469 client UAF suspicion). Named emotes keep the existing
// F0 self-push. Heartbeat body bytes are a real capture frame (movecap
// frames.tsv bd 0x83 heartbeat, 298/8399 frames; golden-b801-up.tsv 790).
//
// Observable: rawSend without a bound socket drops-but-counts
// (sess.AvatarUpdates++, audit_c3r2_signal_test.go pattern).

import (
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// corpus heartbeat doEmote body (bd 0x83 sub-slot args = body[5:]):
// [count=0x0a][pickle tuple (0,0)] — bytes straight from frames.tsv.
var heartbeatBody = []byte{0x0a, 0x80, 0x02, 0x4b, 0x00, 0x4b, 0x00, 0x86, 0x71, 0x01, 0x2e}

// named emote (id=101, target=0), same pickle shape.
var namedBody = []byte{0x0a, 0x80, 0x02, 0x4b, 101, 0x4b, 0x00, 0x86, 0x71, 0x01, 0x2e}

func newEmoteEntry(t *testing.T, s *Server, key string) *aoiEntry {
	t.Helper()
	e := &aoiEntry{Key: key, Sess: session.New(&logg.Logger{}, 1), EID: 1, WireEID: 101, SpaceID: 1}
	s.worldSet(key, e)
	return e
}

func TestOnDoEmoteHeartbeatZeroPush(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := newEmoteEntry(t, s, "p1")
	sess := e.Sess

	s.onDoEmote(sess, heartbeatBody)
	if sess.AvatarUpdates != 0 {
		t.Fatalf("(0,0) heartbeat must push nothing: AvatarUpdates=%d", sess.AvatarUpdates)
	}
}

func TestOnDoEmoteNamedEmoteStillPushes(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := newEmoteEntry(t, s, "p2")
	sess := e.Sess

	s.onDoEmote(sess, namedBody)
	if sess.AvatarUpdates != 1 {
		t.Fatalf("named emote must keep the F0 self-push: AvatarUpdates=%d", sess.AvatarUpdates)
	}
}

func TestPushEmoteResetPairZeroPush(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := newEmoteEntry(t, s, "p3")

	s.pushEmote(e, 0, 0)
	if e.Sess.AvatarUpdates != 0 {
		t.Fatalf("pushEmote(0,0) must be a no-op: AvatarUpdates=%d", e.Sess.AvatarUpdates)
	}
}

func TestPushEmoteNamedKeepsF0Form(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := newEmoteEntry(t, s, "p4")

	s.pushEmote(e, 101, 0)
	if e.Sess.AvatarUpdates != 1 {
		t.Fatalf("named emote F0 push missing: AvatarUpdates=%d", e.Sess.AvatarUpdates)
	}
}
