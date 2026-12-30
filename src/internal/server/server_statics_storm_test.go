package server

import "testing"

// entity-visibility-aoi (2026-12-30): the live storm must skip weids the
// golden doc already carried. D layout (ch=1, seq/echo/01 tail stripped):
// 0a → [00][b1][eid u32 LE]; 0c/33 → [eid u32 LE].
func TestDocStormEids(t *testing.T) {
	frames := []entryReplayFrame{
		{At: 100, Ch: 1, D: "0a00b1170500006100"}, // eid 0x517
		{At: 101, Ch: 1, D: "0c190500000a"},       // eid 0x519 attr row
		{At: 102, Ch: 1, D: "33190300000000"},     // eid 0x319 mover
		{At: 103, Ch: 1, D: "ed"},                 // shapeshift — no eid
		{At: 104, Ch: 0, D: "00070001000000"},     // bare reliable frame — skipped
		{At: 105, Ch: 1, D: "zz"},                 // junk — skipped
	}
	got := docStormEids(frames)
	want := map[uint32]bool{0x517: true, 0x519: true, 0x319: true}
	if len(got) != len(want) {
		t.Fatalf("docStormEids: got %v want %v", got, want)
	}
	for id := range want {
		if !got[id] {
			t.Fatalf("docStormEids missing eid %#x", id)
		}
	}
}

// entity-visibility-aoi: the monster cap keeps the nearest stormMonsterCap
// fam-0x11 rows and never touches non-monster candidates.
func TestCapStormMonsters(t *testing.T) {
	var npcs []stormNPC
	for i := 0; i < stormMonsterCap+10; i++ {
		npcs = append(npcs, stormNPC{fam: 0x11, d2: float64(1000 - i)}) // later = nearer
	}
	npcs = append(npcs, stormNPC{fam: 0x21}, stormNPC{fam: 0x30})
	got := capStormMonsters(npcs)
	mon := 0
	for _, np := range got {
		if np.fam == 0x11 {
			mon++
			if np.d2 > 990 { // 10 farthest dropped: d2 991..1000
				t.Fatalf("kept far monster d2=%v", np.d2)
			}
		}
	}
	if mon != stormMonsterCap {
		t.Fatalf("monsters=%d want %d", mon, stormMonsterCap)
	}
	if len(got) != stormMonsterCap+2 {
		t.Fatalf("len=%d want %d", len(got), stormMonsterCap+2)
	}
	if capStormMonsters(nil) != nil {
		t.Fatal("capStormMonsters(nil) should stay nil")
	}
}
