package server

// C3-r2 (1) syncSignal slice test (CF key w3-c3r2-20261221): onSetSignal's
// syncSignal must no longer be log-only — ORIG 0xaff540 ends with
// repushTaggedState(e, 1): an update_entity frame to the owner plus
// same-space AOI viewers within radius. rawSend without a bound socket
// drops-but-counts (sess.AvatarUpdates++ before the socket lookup), which
// is the observable used here.

import (
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
)

func TestC3R2SyncSignalRepushesTaggedState(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := &aoiEntry{Key: "p1", Sess: session.New(&logg.Logger{}, 1), EID: 1, WireEID: 101, SpaceID: 1}
	s.worldSet("p1", e)
	viewer := &aoiEntry{Key: "p2", Sess: session.New(&logg.Logger{}, 2), EID: 2, WireEID: 102, SpaceID: 1, Pos: [3]float64{1, 0, 0}}
	s.worldSet("p2", viewer)

	if e.Sess.AvatarUpdates != 0 || viewer.Sess.AvatarUpdates != 0 {
		t.Fatal("preconditions: no sends yet")
	}
	s.syncSignal(e)
	if e.Sess.AvatarUpdates != 1 {
		t.Fatalf("owner repush missing: AvatarUpdates=%d", e.Sess.AvatarUpdates)
	}
	if viewer.Sess.AvatarUpdates != 1 {
		t.Fatalf("AOI viewer repush missing: AvatarUpdates=%d", viewer.Sess.AvatarUpdates)
	}
	// nil entry must not panic
	s.syncSignal(nil)
}

func TestC3R2RepushTaggedStateFlagZeroSkipsOwner(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := &aoiEntry{Key: "p3", Sess: session.New(&logg.Logger{}, 3), EID: 3, WireEID: 103, SpaceID: 2}
	s.worldSet("p3", e)
	s.repushTaggedState(e, 0)
	if e.Sess.AvatarUpdates != 0 {
		t.Fatalf("flag=0 must skip the owner copy: AvatarUpdates=%d", e.Sess.AvatarUpdates)
	}
}
