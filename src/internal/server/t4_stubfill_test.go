package server

// Lane #74 t4-stub-fill — unit tests for the five implemented stubs:
// dakSeenCommit / dakSeenClearLocked / dakStoryRevert / dakArrivePoint /
// logUnimplementedConsumable (terrainInit kept no-op by verdict; stoneSeenCommit
// already implemented at base; nopDakLog kept deliberate nop).

import (
	"strings"
	"testing"
	"time"

	"tx2/internal/dakdata"
	"tx2/internal/itemdata"
	"tx2/internal/session"
)

func newT4Server() *Server {
	s := newC1r6Server()
	s.dakSeen = map[string]map[int32]int32{}
	return s
}

func TestT4DakSeenCommit(t *testing.T) {
	s := newT4Server()
	inner := map[int32]int32{7: 1, 8: 1}
	s.dakSeen["st1"] = inner

	if s.dakSeenCommit("st1", nil, nil) {
		t.Fatal("empty delta must return false")
	}
	if s.dakSeenCommit("", map[int32]int32{1: 1}, nil) {
		t.Fatal("empty key must return false")
	}
	if s.dakSeenCommit("nope", map[int32]int32{1: 1}, nil) {
		t.Fatal("unknown key must return false")
	}
	if !s.dakSeenCommit("st1", map[int32]int32{9: 2}, map[int32]struct{}{7: {}}) {
		t.Fatal("known key must return true")
	}
	// ORIG order: remove-set first, then add-map.
	if len(inner) != 2 || inner[7] != 0 || inner[8] != 1 || inner[9] != 2 {
		t.Fatalf("inner after commit = %v, want {8:1 9:2}", inner)
	}
}

func TestT4DakSeenClearLocked(t *testing.T) {
	s := newT4Server()
	s.npcAliasRefs[5] = 1
	s.dakSeen["st1"] = map[int32]int32{5: 1}

	s.dakSeenClearLocked("nope") // unknown key — must not panic
	if _, ok := s.dakSeen["st1"]; !ok {
		t.Fatal("unknown key must not touch entries")
	}
	s.dakSeenClearLocked("st1")
	if _, ok := s.dakSeen["st1"]; ok {
		t.Fatal("entry must be deleted")
	}
	if s.npcAliasRefs[5] != 0 {
		t.Fatalf("alias 5 must be dropped, refs=%d", s.npcAliasRefs[5])
	}
}

func TestT4DakArrivePoint(t *testing.T) {
	oldExact, oldDist := dakArriveExact, dakArriveDist
	defer func() { dakArriveExact, dakArriveDist = oldExact, oldDist }()

	site := &dakdata.Site{Pos: [3]float64{1, 2, 3}, Dir: [3]float64{3, 0, 4}} // hypot=5
	dakArriveExact, dakArriveDist = false, 10

	got := dakArrivePoint(site) // k=2 → {1+6, 2, 3+8}
	if got != [3]float64{7, 2, 11} {
		t.Fatalf("offset point = %v, want [7 2 11]", got)
	}
	dakArriveDist = 0
	if got := dakArrivePoint(site); got != site.Pos {
		t.Fatalf("dist<=0 must return pos, got %v", got)
	}
	dakArriveExact, dakArriveDist = true, 10
	if got := dakArrivePoint(site); got != site.Pos {
		t.Fatalf("exact flag must return pos, got %v", got)
	}
	dakArriveExact, dakArriveDist = false, 10
	if got := dakArrivePoint(&dakdata.Site{Pos: site.Pos}); got != site.Pos {
		t.Fatalf("zero dir must return pos, got %v", got)
	}
	if got := dakArrivePoint(nil); got != ([3]float64{}) {
		t.Fatalf("nil site must return zeros, got %v", got)
	}
}

func TestT4DakStoryRevert(t *testing.T) {
	buf := captureC1r6Logs(t)
	s := newT4Server()
	sess := &session.Session{}
	e := &aoiEntry{Name: "押鏢俠", DakStoryGen: 42, DakStoryShown: true, DakStorySite: 0}
	site := &dakdata.Site{Name: "日落站", Tattle: 77}

	if s.dakStoryRevert(nil, sess, site, 42) || s.dakStoryRevert(e, nil, site, 42) || s.dakStoryRevert(e, sess, nil, 42) {
		t.Fatal("nil args must return false")
	}
	if s.dakStoryRevert(e, sess, site, 43) {
		t.Fatal("generation mismatch must return false")
	}
	e.DakStoryShown = false
	if s.dakStoryRevert(e, sess, site, 42) {
		t.Fatal("window not shown must return false")
	}
	e.DakStoryShown = true
	e.DakStoryUntil = time.Now()

	// dakSendDialog has no rows → false; revert must clear state and log both lines.
	if s.dakStoryRevert(e, sess, site, 42) {
		t.Fatal("no dialog rows → revert must return false")
	}
	if e.DakStoryShown {
		t.Fatal("shown flag must be cleared")
	}
	if !e.DakStoryUntil.IsZero() {
		t.Fatal("until stamp must be zeroed")
	}
	out := buf.String()
	if !strings.Contains(out, "★★★R258g") || !strings.Contains(out, "押鏢俠") || !strings.Contains(out, "tattle=77") {
		t.Fatalf("ORIG success line missing:\n%s", out)
	}
	if !strings.Contains(out, "没发出去") {
		t.Fatalf("ORIG failure line missing:\n%s", out)
	}
}

func TestT4LogUnimplementedConsumable(t *testing.T) {
	buf := captureC1r6Logs(t)
	s := newT4Server()
	e := &aoiEntry{Name: "俠客"}

	s.logUnimplementedConsumable(e, nil, 1, 2, 900)
	if !strings.Contains(buf.String(), "type=0 stype=0") {
		t.Fatalf("nil row must keep default format:\n%s", buf.String())
	}
	buf.Reset()
	s.logUnimplementedConsumable(e, &itemdata.Item{Dst: 5}, 1, 2, 900)
	if !strings.Contains(buf.String(), "解状态药") || !strings.Contains(buf.String(), "dst=5") {
		t.Fatalf("cure variant missing:\n%s", buf.String())
	}
	buf.Reset()
	s.logUnimplementedConsumable(e, &itemdata.Item{Hp: 30, Sp: 10, FoodTime: 20}, 1, 2, 900)
	if !strings.Contains(buf.String(), "食物") || !strings.Contains(buf.String(), "hp=30") || !strings.Contains(buf.String(), "× 20 秒") {
		t.Fatalf("food variant missing:\n%s", buf.String())
	}
	buf.Reset()
	s.logUnimplementedConsumable(e, &itemdata.Item{Type: 6, Stype: 9}, 1, 2, 900)
	if !strings.Contains(buf.String(), "type=6 stype=9") {
		t.Fatalf("default variant missing:\n%s", buf.String())
	}
}
