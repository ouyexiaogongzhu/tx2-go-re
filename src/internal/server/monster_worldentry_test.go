package server

// monsterWorldEntry used to copy+sort the whole world per call
// (worldValues) — with 3253 monsters x up to 4 calls/tick that pinned
// every monster-AI process at >50% CPU with zero clients online
// (goroutine dump 2026-12-28: sort.Slice under monsterAITick ->
// monsterSyncPos -> monsterWorldEntry -> worldValues).
// The fix keeps the old predicate (EID match, Sess==nil) but hits the
// spawn key worldKey(eid, space) first (O(1)) and only falls back to an
// unsorted scan. These tests pin the lookup semantics.

import (
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
)

func TestMonsterWorldEntryLookup(t *testing.T) {
	s := New(nil, &logg.Logger{})
	m := &monsterRec{EID: 42, Name: "boar", Space: 1}

	if s.monsterWorldEntry(nil) != nil {
		t.Fatal("nil monster must yield nil")
	}
	if s.monsterWorldEntry(m) != nil {
		t.Fatal("absent entry must yield nil")
	}

	// exact key hit (fast path)
	e := &aoiEntry{Key: worldKey(42, 1), EID: 42, WireEID: 42, SpaceID: 1}
	s.worldSet(worldKey(42, 1), e)
	if got := s.monsterWorldEntry(m); got != e {
		t.Fatalf("fast path must return the keyed entry")
	}

	// Sess!=nil entry at the keyed EID must still be rejected
	m2 := &monsterRec{EID: 43, Name: "boar", Space: 1}
	pe := &aoiEntry{Key: worldKey(43, 1), EID: 43, Sess: session.New(&logg.Logger{}, 9)}
	s.worldSet(worldKey(43, 1), pe)
	if s.monsterWorldEntry(m2) != nil {
		t.Fatal("entry with Sess!=nil must be rejected")
	}

	// entry keyed to another space: fallback scan must still find it
	m3 := &monsterRec{EID: 44, Name: "boar", Space: 1}
	e3 := &aoiEntry{Key: worldKey(44, 2), EID: 44, SpaceID: 2}
	s.worldSet(worldKey(44, 2), e3)
	if got := s.monsterWorldEntry(m3); got != e3 {
		t.Fatal("fallback must find entry keyed to another space")
	}

	// legacy monster Space=0 resolves through SpaceOf()=1
	m4 := &monsterRec{EID: 45, Name: "boar"}
	e4 := &aoiEntry{Key: worldKey(45, 1), EID: 45, SpaceID: 1}
	s.worldSet(worldKey(45, 1), e4)
	if got := s.monsterWorldEntry(m4); got != e4 {
		t.Fatal("legacy Space=0 monster must resolve via SpaceOf()")
	}
}
