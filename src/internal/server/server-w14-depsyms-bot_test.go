package server

import (
	"testing"
	"time"
)

func TestBotFallbackHomePicksOldestOfTeam(t *testing.T) {
	old := g_bots
	defer func() { g_bots = old }()
	g_bots = []*Bot{
		{x: 1, y: 2, homeTeam: 9, createdAt: time.Unix(200, 0)},
		{x: 5, y: 6, homeTeam: 9, createdAt: time.Unix(100, 0)},
		{x: 7, y: 8, homeTeam: 3, createdAt: time.Unix(50, 0)},
	}
	s := &Server{}
	x, y := s.botFallbackHome(1, 9)
	if x != 5 || y != 6 {
		t.Fatalf("got (%v,%v), want (5,6)", x, y)
	}
	if x, y := s.botFallbackHome(1, 4); x != 0 || y != 0 {
		t.Fatalf("no match must be (0,0), got (%v,%v)", x, y)
	}
}

func TestBotStepYSnapsToTerrain(t *testing.T) {
	old := g_bots
	defer func() { g_bots = old }()
	g_bots = nil
	s := &Server{}
	b := &Bot{x: 0, y: 1} // terrainWDFYAt 無 wdf 時回 0 = no-hit → 唔郁
	s.botStepY(b)
	if b.y != 1 {
		t.Fatalf("no-hit must keep y, got %v", b.y)
	}
	s.botStepY(nil) // nil bot 唔可以爆
}
