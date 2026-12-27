package config

import "testing"

// ORIG derived cb/cc/cd and the e4 13-slot attribute vector. Anchors:
// lv1 = golden1222 entry frames #596-#598; lv10/lv70 = frames.json proxy
// downlink (t=424.891 / t=947.81). Golden lv70 is a school5 char (d7 idx
// 44673 body byte0=0x05 + ORIG SchoolOfPhysiqueHex 0x786da0); evidence
// pk-8fcefc1a, reports/obs-v3.2/orig-attr-derived-evidence.md.
func TestDerivedOrigGolden(t *testing.T) {
	e4 := func(v [6]int) [13]int {
		return [13]int{v[0], v[1], v[2], v[3], v[4], v[5], v[0], v[1], v[2], v[2], v[3], v[4], v[5]}
	}
	cases := []struct {
		lv    int
		alloc [6]int
		cb    [6]int
		cc    [3]int
		cd    [8]int
		e4    [13]int
	}{
		{1, [6]int{}, [6]int{3, 3, 6, 4, 4, 6}, [3]int{6, 6, 0},
			[8]int{6, 6, 0, 0, 0, 0, 0, 0}, e4([6]int{6, 6, 6, 6, 6, 6})},
		{10, [6]int{}, [6]int{5, 5, 10, 7, 7, 10}, [3]int{15, 11, 2},
			[8]int{10, 10, 0, 0, 0, 0, 0, 0}, e4([6]int{10, 10, 10, 10, 10, 10})},
		// lv70 cb = formula output (no equip); golden equipped frame value
		// is [26,28,…] (frames.json idx 45722, wooden bow pmin9/pmax11).
		{70, [6]int{}, [6]int{17, 17, 35, 32, 32, 40}, [3]int{50, 38, 6},
			[8]int{35, 43, 0, 0, 0, 0, 0, 0}, e4([6]int{30, 35, 43, 40, 35, 35})},
	}
	for _, c := range cases {
		// lv≤10 is school-independent; golden lv70 is a school5 char whose
		// base equals schoolAttrBase[5] (AttrBaseForLevel lv≥50 → b).
		school := 0
		if c.lv > 10 {
			school = 5
		}
		base := AttrBaseForLevelSchool(c.lv, school)
		slots := AttributeSlots13(base, c.alloc)
		if slots != c.e4 {
			t.Fatalf("lv%d e4 = %v, want %v", c.lv, slots, c.e4)
		}
		b := base
		for i := range b {
			b[i] += c.alloc[i]
		}
		d := DerivedStatsForAttr(b)
		if d.PhyMagic != c.cb || d.HitAvoidCri != c.cc || d.AttDef != c.cd {
			t.Fatalf("lv%d: cb=%v want %v, cc=%v want %v, cd=%v want %v",
				c.lv, d.PhyMagic, c.cb, d.HitAvoidCri, c.cc, d.AttDef, c.cd)
		}
	}
}

// Input attrs clamp at 100 before the ORIG formulas apply.
func TestDerivedOrigClamp100(t *testing.T) {
	var over [6]int
	for i := range over {
		over[i] = 120
	}
	d := DerivedStatsForAttr(over)
	want := [6]int{57, 57, 100, 75, 75, 100} // f0(100)=57, f2(100)=75
	if d.PhyMagic != want {
		t.Fatalf("clamp: cb=%v want %v", d.PhyMagic, want)
	}
	if got := d.HitAvoidCri; got != [3]int{150, 110, 20} { // f45(100)=150, f10(100)=110, 2*(100/10)
		t.Fatalf("clamp: cc=%v want [150 110 20]", got)
	}
}
