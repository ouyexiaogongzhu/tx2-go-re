package server

import (
	"testing"
	"time"

	"tx2/internal/session"
)

// R351: monsterAggroScan must skip the O(world) scan when the space of the
// monster holds no live-session entries, and the census must track
// worldSet/worldDelete exactly (Sess-less entries never counted).
func TestMonsterAggroScanSpaceCensus(t *testing.T) {
	s := &Server{world: map[string]*aoiEntry{}}
	m := &monsterRec{EID: 900, Space: 7, ActTrg: 1}
	m.Pos = [3]float64{10, 0, 10}
	now := time.Now()

	if got := s.monsterAggroScan(m, now); got != 0 {
		t.Fatalf("empty world: aggroScan = %d, want 0", got)
	}

	s.worldSet("7/1", &aoiEntry{EID: 1, SpaceID: 7, Sess: &session.Session{}, Pos: m.Pos})
	if s.spacePlayers[7] != 1 {
		t.Fatalf("census[7] = %d, want 1", s.spacePlayers[7])
	}
	if got := s.monsterAggroScan(m, now); got != 1 {
		t.Fatalf("player in space: aggroScan = %d, want 1", got)
	}

	other := &Server{world: map[string]*aoiEntry{}}
	other.worldSet("8/2", &aoiEntry{EID: 2, SpaceID: 8, Sess: &session.Session{}, Pos: m.Pos})
	if got := other.monsterAggroScan(m, now); got != 0 {
		t.Fatalf("player in space 8: aggroScan = %d, want 0", got)
	}

	s.worldDelete("7/1")
	if s.spacePlayers[7] != 0 {
		t.Fatalf("census[7] after delete = %d, want 0", s.spacePlayers[7])
	}
	s.worldSet("7/3", &aoiEntry{EID: 3, SpaceID: 7, Pos: m.Pos})
	if s.spacePlayers[7] != 0 {
		t.Fatalf("census[7] with Sess-less entry = %d, want 0", s.spacePlayers[7])
	}
}
