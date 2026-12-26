package server

import (
	"encoding/hex"
	"testing"

	"tx2/internal/store"
)

// Defect 2026-12-26 (acct v, chars id=11/12): the charlist card aspect is
// equipment-derived (aspectFromEquipCharlist, male model) while the
// world-entry d6 rode 15 zero bytes - the client switched to the default
// model after entry. The d6 source must equal the card: stored non-zero 15B
// appearance wins, else the equipment aspect; never bare zeros when equipped.
func TestEntryAspect15BMatchesCharlistCard(t *testing.T) {
	charlistGoldens(t)
	equips := []store.EquipSlot{
		{ID: 2197}, {ID: 2198}, {ID: 2196}, {ID: 1089},
	}
	want := aspectFromEquipCharlist(equips)
	got := entryAspect15B("", equips)
	if got != want {
		t.Fatalf("d6 aspect != charlist card:\n got  %x\n want %x", got, want)
	}
	if got == ([15]byte{}) {
		t.Fatalf("d6 aspect all zeros for char-11 equip set (card shows a model)")
	}
	stored := [15]byte{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}
	if got := entryAspect15B(hex.EncodeToString(stored[:]), equips); got != stored {
		t.Fatalf("non-zero stored appearance must win: got %x", got)
	}
	if got := entryAspect15B(hex.EncodeToString(make([]byte, 15)), equips); got != want {
		t.Fatalf("all-zero stored appearance must fall back to equip aspect: got %x want %x", got, want)
	}
}
