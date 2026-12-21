package server

// PARITY-3 dispatch tests (fix/parity3): raw ids 0xc4/0xd7/0xd8 route like
// ORIG onBaseAppPacketLocked (0xc4 -> onDisconnect 0x96a3a0; 0xd7/0xd8 ->
// friendTeleportAct 0x9f16a0 mode 0/1). pk-e61da359 parity-3 worklist.

import (
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

// TestParity3C4DropsSessionAndEntry: raw 0xc4 is the client disconnect
// notice (ORIG onDisconnect 0x96a3a0: aoiLeave -> teamForget ->
// dropSessionLocked). The dispatch must tear down the world entry and the
// session — previously it fell to logUnknownIe and the ghost stayed parked.
func TestParity3C4DropsSessionAndEntry(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	s.mu.Lock()
	s.sessions[sess.Tag] = sess
	s.mu.Unlock()

	s.dispatchIE(sess, &protocol.IE{ID: 0xc4, Body: []byte{1, 2, 3}, Len: 3})

	s.mu.Lock()
	_, sessAlive := s.sessions[sess.Tag]
	s.mu.Unlock()
	if sessAlive {
		t.Fatalf("0xc4 did not drop the session (ORIG dropSessionLocked tail)")
	}
	if s.worldGet(e.Key) != nil {
		t.Fatalf("0xc4 left the world entry parked (ORIG aoiLeave/freeEntry)")
	}
	if !e.LeftOnce {
		t.Fatalf("0xc4 did not run aoiLeave (LeftOnce unset)")
	}
}

// TestParity3C4KillSwitch: TW2_C4_DISCONNECT=0 reverts 0xc4 to the old
// default-log path (session/entry untouched).
func TestParity3C4KillSwitch(t *testing.T) {
	t.Setenv("TW2_C4_DISCONNECT", "0")
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0xc4, Body: nil, Len: 0})

	if s.worldGet(e.Key) == nil {
		t.Fatalf("TW2_C4_DISCONNECT=0 still tore down the entry")
	}
}

// TestParity3D7D8RouteFriendTeleport: 0xd7/0xd8 reach friendTeleportAct
// (ORIG 0x9f16a0 mode 0/1); the stub's entry effect is the observable
// (Signal bump) — previously both ids fell to logUnknownIe.
func TestParity3D7D8RouteFriendTeleport(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0xd7, Body: []byte("friend"), Len: 6})
	if e.Signal == 0 {
		t.Fatalf("0xd7 did not reach friendTeleportAct")
	}
	s.dispatchIE(sess, &protocol.IE{ID: 0xd8, Body: []byte("friend"), Len: 6})
	if e.Signal != 2 {
		t.Fatalf("0xd8 did not reach friendTeleportAct (Signal=%d)", e.Signal)
	}
	if s.unknownIeCount[0xd7] != 0 || s.unknownIeCount[0xd8] != 0 {
		t.Fatalf("0xd7/0xd8 still counted as unknown IE: %d/%d",
			s.unknownIeCount[0xd7], s.unknownIeCount[0xd8])
	}
}
