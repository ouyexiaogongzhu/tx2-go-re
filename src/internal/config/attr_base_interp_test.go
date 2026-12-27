package config

import "testing"

// RED→GREEN anchors for the lv11–49 interpolation fix (audit C-1 of
// auditattrcurve.md, ticket on fix/attr-curve-orig @31e814e).
//
// ORIG = 10 + x/40 with x = (lv-10)*(b-10), per decompiled
// config--AttrBaseForLevel.c @0x51eb20 (signed magic read:
// v27 = (int64)0xCCCCCCCCCCCCCCCD*x >> 64;
// result = (int64)(v27+x)>>5 - (x>>63) + 10). Exact 128-bit integer
// emulation of that expression over the full reachable domain
// x∈[0,1911] diverges from 10+x/40 in 0 cases.
//
// Two anchors listed in auditattrcurve.md C-1 — (49,1)[0]=48 and
// (30,5)[0]=19 — contradict the decompiled original (57 and 20), the
// audit's own B1 (signed form == x/40, 0 error over x∈[0,1911]), and the
// audit's own derived windows below (2389 requires attr[1]=34, 1821
// requires attr[3]=39, both from the same formula). Treated as audit
// arithmetic slips; see docs/fix-log-20261227-attr-base-interp.md.
func TestAttrBaseInterpOrig(t *testing.T) {
	cases := []struct {
		lv, school int
		want       [6]int
	}{
		// Audit-agreed anchors (C-1: 29/34, 10, 11).
		{49, 5, [6]int{29, 34, 42, 39, 34, 34}},
		{11, 5, [6]int{10, 10, 10, 10, 10, 10}},
		{11, 1, [6]int{11, 10, 10, 10, 10, 10}},
		// Audit C-1 lists 48 / 19 here; ORIG formula gives 57 / 20 (see
		// header comment).
		{49, 1, [6]int{57, 46, 10, 10, 39, 10}},
		{30, 5, [6]int{20, 22, 26, 25, 22, 22}},
	}
	for _, c := range cases {
		got := AttrBaseForLevelSchool(c.lv, c.school)
		if got != c.want {
			t.Errorf("AttrBaseForLevelSchool(%d,%d) = %v want %v", c.lv, c.school, got, c.want)
		}
	}
	// Monotonicity: lv49 interpolated value must not exceed the lv50 base.
	for school := 1; school <= 8; school++ {
		base, ok := schoolAttrBase[school]
		if !ok {
			continue
		}
		at49 := AttrBaseForLevelSchool(49, school)
		for i := 0; i < 6; i++ {
			if base[i] > 10 && at49[i] > base[i] {
				t.Errorf("school %d attr[%d]: lv49=%d exceeds lv50 base=%d (non-monotonic)", school, i, at49[i], base[i])
			}
		}
	}
}

// End-to-end derived windows from audit C-1: MaxHPForSchool(5,49)=2389 and
// MaxSPForSchool(5,49)=1821 pin attr[1]=34 / attr[3]=39 at lv49 school 5.
func TestAttrInterpDerivedWindows(t *testing.T) {
	if got := MaxHPForSchool(5, 49); got != 2389 {
		t.Errorf("MaxHPForSchool(5,49) = %d want 2389", got)
	}
	if got := MaxSPForSchool(5, 49); got != 1821 {
		t.Errorf("MaxSPForSchool(5,49) = %d want 1821", got)
	}
}
