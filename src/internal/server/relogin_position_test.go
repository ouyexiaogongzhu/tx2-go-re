package server

import (
	"testing"
	"time"

	"tx2/internal/session"
	"tx2/internal/store"
)

// TestReloginKeepsPosition proves the ORIG relogin persist chain: login with
// a stale session for the same account -> aoiLeave persists the last
// position (onAccountLogin.c:1055-1059, persistRoleData @aoiLeave.c:290) ->
// the store row carries the moved position, not the spawn point.
func TestReloginKeepsPosition(t *testing.T) {
	s, _, _ := c2c3AckHarness(t, "tester", []string{"回归侠"}, 0x8a3dba85, 1)
	c, err := s.Store.FindCharacterByNameGlobal("回归侠")
	if err != nil || c == nil {
		t.Fatalf("FindCharacterByNameGlobal: %v %v", c, err)
	}

	old := session.New(nil, 1)
	old.Tag = "old-tag"
	old.Account = "tester"
	old.CharDBID = c.ID
	s.sessions[old.Tag] = old

	e := d20WorldEntry(s, old)
	e.RoleLoaded = true
	e.Name = "回归侠"
	e.Pos = [3]float64{1582.5, 7.25, -302}
	e.SpaceID = 1
	e.idleSavedAt = time.Now()

	// The relogin path: onAccountLogin for a NEW session with the same
	// account must leave+drop the stale entry first.
	fresh := session.New(nil, 2)
	fresh.Tag = "fresh-tag"
	fresh.Account = "tester"
	s.sessions[fresh.Tag] = fresh
	s.leaveStaleAccountEntry(fresh)

	// 1. store has the moved position (persistRoleData via aoiLeave).
	got, err := s.Store.FindCharacter("tester", 0)
	if err != nil {
		t.Fatalf("FindCharacter: %v", err)
	}
	if got == nil || got.PosX != 1582.5 || got.PosY != 7.25 || got.PosZ != -302 {
		t.Fatalf("position not persisted: %+v", got)
	}
	if got.SpaceID != 1 {
		t.Fatalf("SpaceID not persisted: %d", got.SpaceID)
	}
	// 2. the stale session is gone.
	if s.getSession("old-tag") != nil {
		t.Fatalf("stale session not dropped")
	}
	// 3. the fresh session is untouched.
	if s.getSession("fresh-tag") == nil {
		t.Fatalf("fresh session wrongly dropped")
	}
}

// TestKeepaliveScanPersistsIdleEntry proves the keepalive sweep persists an
// entry whose session went silent past TW2_KEEPALIVE_IDLE_SEC
// (keepalive.c:315-378), and leaves fresh sessions alone.
func TestKeepaliveScanPersistsIdleEntry(t *testing.T) {
	s, _, _ := c2c3AckHarness(t, "idle", []string{"静默侠"}, 0x8a3dba85, 1)
	c, err := s.Store.FindCharacterByNameGlobal("静默侠")
	if err != nil || c == nil {
		t.Fatalf("FindCharacterByNameGlobal: %v %v", c, err)
	}

	stale := session.New(nil, 1)
	stale.Tag = "stale"
	stale.Account = "idle"
	stale.CharDBID = c.ID
	stale.LastSeen = time.Now().Add(-130 * time.Second) // past 120s default

	e := d20WorldEntry(s, stale)
	e.Key = "idle-entry"
	s.worldSet(e.Key, e)
	e.RoleLoaded = true
	e.Name = "静默侠"
	e.Pos = [3]float64{100, 0, 200}

	fresh := session.New(nil, 2)
	fresh.Tag = "fresh"
	fresh.Account = "awake"
	fresh.CharDBID = c.ID
	e2 := d20WorldEntry(s, fresh)
	e2.RoleLoaded = true

	s.keepaliveScan()

	got, err := s.Store.FindCharacter("idle", 0)
	if err != nil {
		t.Fatalf("FindCharacter: %v", err)
	}
	if got == nil || got.PosX != 100 || got.PosZ != 200 {
		t.Fatalf("idle entry position not persisted: %+v", got)
	}
	if e2.LeftOnce {
		t.Fatalf("fresh entry wrongly left")
	}
	// Second sweep inside the idle window must not re-leave/re-save.
	e.Pos = [3]float64{9, 9, 9}
	s.keepaliveScan()
	got2, _ := s.Store.FindCharacter("idle", 0)
	if got2 == nil || got2.PosX != 100 {
		t.Fatalf("idle window re-save fired: %+v", got2)
	}
}

// Compile-time guard: store.Character carries the position columns the
// relogin chain relies on.
var _ = store.Character{PosX: 0, SpaceID: 0}
