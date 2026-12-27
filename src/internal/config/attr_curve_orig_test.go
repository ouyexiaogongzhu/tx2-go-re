package config

import (
	"math"
	"testing"
)

// Golden locks for the ORIG attr-curve fix (evidence report
// reports/obs-v3.2/orig-attr-curve-evidence.md §1.6; pk-c58081b5-b710-
// 465e-96f8-46000abe8ac4). Three replay windows × hp/sp + maxLoad str·20.
func TestMaxHPSPOrigGoldenWindows(t *testing.T) {
	cases := []struct {
		name          string
		school, level int
		hp, sp        int
	}{
		{"s9 lv1", 9, 1, 92, 240},
		{"s9 lv10", 9, 10, 181, 516},
		{"s5 lv70", 5, 70, 3517, 2606},
	}
	for _, c := range cases {
		if got := MaxHPForSchool(c.school, c.level); got != c.hp {
			t.Errorf("%s: MaxHPForSchool(%d,%d) = %d, want %d",
				c.name, c.school, c.level, got, c.hp)
		}
		if got := MaxSPForSchool(c.school, c.level); got != c.sp {
			t.Errorf("%s: MaxSPForSchool(%d,%d) = %d, want %d",
				c.name, c.school, c.level, got, c.sp)
		}
	}
}

// ORIG MaxLoadFinal = DerivedOfAttr −0x58 slot = str·20 (evidence §3).
func TestMaxLoadFinalStrTimes20(t *testing.T) {
	cases := []struct {
		str, level, want int
	}{
		{6, 1, 120},
		{10, 10, 200},
		{30, 70, 600},
	}
	for _, c := range cases {
		if got := MaxLoadFinal(c.str, c.level); got != c.want {
			t.Errorf("MaxLoadFinal(%d,%d) = %d, want %d",
				c.str, c.level, got, c.want)
		}
	}
}

// ORIG MaxHPForAttrib @0x520ac0: attr doubles as the level argument
// (evidence §5 row 5): ((5·(attr/10)+100)·(9·max(attr,1)+83))/100.
func TestMaxHPForAttribOrigForm(t *testing.T) {
	if got := MaxHPForAttrib(6); got != 137 { // 100·(9·6+83)/100
		t.Errorf("MaxHPForAttrib(6) = %d, want 137", got)
	}
	if got := MaxHPForAttrib(10); got != 181 { // 105·173/100 = 181.65 → 181
		t.Errorf("MaxHPForAttrib(10) = %d, want 181", got)
	}
}

// ORIG MaxHPFor simple form vs school float path (evidence §1.4): lv ≤ 10
// or school miss → integer simple form; school path truncates.
func TestMaxHPForOrigForms(t *testing.T) {
	// simple: (5·(attr/10)+100)·(9·lv+83)/100
	if got := MaxHPFor(10, 9, 10); got != 181 {
		t.Errorf("MaxHPFor(10,9,10) = %d, want 181", got)
	}
	// school 5 lv70 attr 35: trunc(1.15·(35·3.7+2929.336)) = 3517
	if got := MaxHPFor(70, 5, 35); got != 3517 {
		t.Errorf("MaxHPFor(70,5,35) = %d, want 3517", got)
	}
}

// ORIG HPSchoolLevelBase @0x527500 (§1.3): interp = 173 − f8·10 at lv ≤ 10,
// linear to f0 at lv60; school miss → 9·max(lv,1)+83.
func TestHPSchoolLevelBaseOrigForm(t *testing.T) {
	cases := []struct {
		school, level int
		want          float64
	}{
		{5, 10, 136.0},    // 173 − 3.7·10
		{5, 60, 2463.78},  // f0 exactly at lv60
		{5, 70, 2929.336}, // interp + (f0−interp)·60/50
		{9, 1, 92.0},      // miss → 9·1+83
		{9, 10, 173.0},    // miss → 9·10+83
	}
	for _, c := range cases {
		if got := HPSchoolLevelBase(c.school, c.level); math.Abs(got-c.want) > 1e-9 {
			t.Errorf("HPSchoolLevelBase(%d,%d) = %v, want %v",
				c.school, c.level, got, c.want)
		}
	}
}
