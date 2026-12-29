package server

import "testing"

// lane ㉓: slot = qid>>5, bit = qid&31 — verified against the real f2
// frames (families.csv): 1301→slot40 bit21, +1302→slot40 0x600000, array
// length 41.
func TestQuestFlagSlotsFormula(t *testing.T) {
	if got := questFlagSlots(nil); got != nil {
		t.Fatalf("empty done must give nil, got %v", got)
	}
	got := questFlagSlots([]int{1301})
	if len(got) != 41 || got[40] != 1<<21 {
		t.Fatalf("1301: len=%d slot40=%x, want 41/0x200000", len(got), got[40])
	}
	got = questFlagSlots([]int{1301, 1302})
	if len(got) != 41 || got[40] != 0x600000 {
		t.Fatalf("1301+1302: slot40=%x, want 0x600000", got[40])
	}
	for i := 0; i < 40; i++ {
		if got[i] != 0 {
			t.Fatalf("slot %d = %#x, want 0", i, got[i])
		}
	}
}
