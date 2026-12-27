package config

import (
	"testing"

	"tx2/internal/itemdata"
)

// ORIG equip→derived slot mapping, verified value-for-value against the
// golden1222 frames (reports/obs-v3.2/orig-equip-derived-evidence.md §1.2/§2,
// pk-0fefd80c): item combat fields add raw into cb0..5 (pmin,pmax,pdef,
// mmin,mmax,mdef) and cc0..2 (hit,avoid,cri); cd is untouched by equipment
// (§2.2). lv70 anchor = frames.json idx 45722 (wooden bow 1104 equipped,
// cb=[26,28,35,32,32,40]). item values cross-checked against
// data/item_attr.json (1104 pmin9/pmax11; 1066 84/114/127/172; 2142 pdef19/
// mdef35; 2143 pdef68/mdef122; 2144 pdef9/mdef17/avoid40).
func TestDerivedEquipCombatGolden(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()

	// lv70 school5 base (e4 [30,35,43,40,35,35]; pk-8fcefc1a).
	base := AttrBaseForLevelSchool(70, 5)
	wantBase := [6]int{30, 35, 43, 40, 35, 35}
	for i := range base {
		if base[i] != wantBase[i] {
			t.Fatalf("lv70 school5 base = %v, want %v", base, wantBase)
		}
	}

	cases := []struct {
		name     string
		equipIDs []int
		cb       [6]int
		cc       [3]int
	}{
		// frames.json idx 45722: bare lv70 + wooden bow.
		{"lv70+bow1104", []int{1104}, [6]int{26, 28, 35, 32, 32, 40}, [3]int{50, 38, 6}},
		// t=1073.508 +伏魔履2144: cb2+9 (pdef), cb5+17 (mdef).
		{"lv70+2144", []int{2144}, [6]int{17, 17, 44, 32, 32, 57}, [3]int{50, 78, 6}},
		// t=1074.265 +真武道冠2142: cb2+19, cb5+35 (rhp112/rsp35 move no slot, §2.3).
		{"lv70+2144+2142", []int{2144, 2142}, [6]int{17, 17, 63, 32, 32, 92}, [3]int{50, 78, 6}},
		// t=1075.389 bow→天羅劍1066: cb0+84, cb1+114, cb3+127, cb4+172 (§3.3 pure sums).
		{"lv70+1066", []int{1066}, [6]int{101, 131, 35, 159, 204, 40}, [3]int{50, 38, 6}},
		// t=1076.081 +真武伏魔道袍2143: cb2+68, cb5+122 on top of the above.
		{"lv70+sword+armors", []int{1066, 2143, 2142, 2144}, [6]int{101, 131, 131, 159, 204, 214}, [3]int{50, 78, 6}},
		// Unknown item id → 0 contribution, no crash.
		{"lv70+unknown", []int{9999999}, [6]int{17, 17, 35, 32, 32, 40}, [3]int{50, 38, 6}},
		// No equipment → identical to the bare formula.
		{"lv70 bare", nil, [6]int{17, 17, 35, 32, 32, 40}, [3]int{50, 38, 6}},
	}
	for _, c := range cases {
		d := DerivedStatsForAttrWithEquipCombat(base, c.equipIDs)
		if d.PhyMagic != c.cb || d.HitAvoidCri != c.cc {
			t.Fatalf("%s: cb=%v want %v, cc=%v want %v", c.name, d.PhyMagic, c.cb, d.HitAvoidCri, c.cc)
		}
		// cd never sees equipment (§2.2).
		wantCD := DerivedStatsForAttr(base).AttDef
		if d.AttDef != wantCD {
			t.Fatalf("%s: cd=%v, want equipment-free %v", c.name, d.AttDef, wantCD)
		}
	}
}

// cc1 known gap: golden t=1073.508 shows cc1=85 = 38+Σavoid40+7; the +7 is
// unresolved (report §3.2 — Δ candidate gated on avoid>0, missing evidence).
// We add only the proven Σavoid term (78), NOT the +47 hardcode.
func TestDerivedEquipCombatCC1KnownGap(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()

	base := AttrBaseForLevelSchool(70, 5)
	d := DerivedStatsForAttrWithEquipCombat(base, []int{2144})
	if d.HitAvoidCri[1] != 78 {
		t.Fatalf("2144 cc1 = %d, want 78 (38 + avoid40; +7 gap uncompensated)", d.HitAvoidCri[1])
	}
}
