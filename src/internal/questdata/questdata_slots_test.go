package questdata

import "testing"

// TestItemSlotSemantics locks the ORIG per-quest item-table slot mapping
// (corpus questdata--questItems.c: GainItems = questItems(id,0) slot 0,
// BonusItems = questItems(id,1) slot 1, NeedItems = questItems(id,2) slot 2).
func TestItemSlotSemantics(t *testing.T) {
	mu.Lock()
	gainItm[7] = []ItemPair{{ID: 101, Count: 1}}
	bonusItm[7] = []ItemPair{{ID: 202, Count: 2}}
	needItm[7] = []ItemPair{{ID: 303, Count: 3}}
	mu.Unlock()
	t.Cleanup(func() {
		mu.Lock()
		delete(gainItm, 7)
		delete(bonusItm, 7)
		delete(needItm, 7)
		mu.Unlock()
	})

	if got := GainItems(7); len(got) != 1 || got[0].ID != 101 {
		t.Fatalf("GainItems(7) = %+v, want slot0 gain (101)", got)
	}
	if got := BonusItems(7); len(got) != 1 || got[0].ID != 202 {
		t.Fatalf("BonusItems(7) = %+v, want slot1 bonus (202)", got)
	}
	if got := NeedItems(7); len(got) != 1 || got[0].ID != 303 {
		t.Fatalf("NeedItems(7) = %+v, want slot2 need (303)", got)
	}
}
