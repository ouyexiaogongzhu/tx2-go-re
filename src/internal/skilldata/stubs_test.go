package skilldata

import "testing"

// ORIG anchors (extract/pseudo-text/skilldata/LevelOf.c:45-64): level is a
// direct 0-based index bounded by [0, len); out-of-range and negative levels
// return !ok — no clamping. R276SmokeForTest.c:48-202 enumerates
// LevelOf(0xd3, 0..3) as consecutive rows, confirming 0-based convention.
func seedA106(t *testing.T, id, n int) {
	t.Helper()
	s := &Skill{ID: id, Name: "a106", Levels: make([]SkillLevel, n)}
	for i := range s.Levels {
		s.Levels[i].SP = 100 + i
	}
	skills[id] = s
}

func TestA106LevelOfOrigIndexing(t *testing.T) {
	const id = 900001
	seedA106(t, id, 3)

	if _, ok := LevelOf(id, 0); !ok {
		t.Fatalf("LevelOf(id,0) ok=false; ORIG treats level as 0-based index")
	}
	if row, ok := LevelOf(id, 2); !ok || row.SP != 102 {
		t.Fatalf("LevelOf(id,2) = (%+v,%v); want row index 2 (SP=102)", row, ok)
	}
	// ORIG LevelOf.c:52 — len <= level returns not-ok, no clamp to last row.
	if _, ok := LevelOf(id, 3); ok {
		t.Fatalf("LevelOf(id,len) ok=true; ORIG LevelOf.c:52 returns !ok (no clamping)")
	}
	if _, ok := LevelOf(id, -1); ok {
		t.Fatalf("LevelOf(id,-1) ok=true; ORIG LevelOf.c:45 returns !ok for negative level")
	}
	if _, ok := LevelOf(999999, 0); ok {
		t.Fatalf("LevelOf(missing id) ok=true; ORIG returns !ok on table miss")
	}
}
