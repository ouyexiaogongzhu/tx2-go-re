package server

import (
	"testing"

	"tx2/internal/store"
)

// c7 atk_range golden anchors (evidence §4 / golden 錨點: 1104 弓=30,
// 1066 劍=3; naked ⇒ 0). charlistGoldens forces itemdata to reload from
// the repo root data/item_attr.json.
func TestAtkRangeOfEquipOrigAnchors(t *testing.T) {
	charlistGoldens(t)
	if got := atkRangeOfEquip(nil); got != 0 {
		t.Fatalf("naked atkRangeOfEquip = %v, want 0", got)
	}
	if got := atkRangeOfEquip([]store.EquipSlot{{Part: 5, ID: 1104}}); got != 30 {
		t.Fatalf("bow 1104 @weapon slot: atkRangeOfEquip = %v, want 30", got)
	}
	if got := atkRangeOfEquip([]store.EquipSlot{{Part: 0, ID: 1066}}); got != 3 {
		t.Fatalf("sword 1066 @non-weapon slot: atkRangeOfEquip = %v, want 3", got)
	}
	// weapon slot item with range 0 → second pass still finds the
	// non-weapon slot item (ORIG weaponAtkRangeOf double scan, §4).
	if got := atkRangeOfEquip([]store.EquipSlot{
		{Part: 5, ID: 2205}, {Part: 0, ID: 1104},
	}); got != 30 {
		t.Fatalf("weapon-slot miss + off-slot bow: atkRangeOfEquip = %v, want 30", got)
	}
}
