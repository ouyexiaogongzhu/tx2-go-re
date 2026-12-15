// leveldata handles the experience/level curve.
package leveldata

// Threshold returns cumulative EXP needed to reach level lv (lv >= 1).
// behavior-inferred: quadratic curve T(lv) = 100 * lv^2 + 200 * lv, matching
// the classic 天下贰 style table used by tw2 (level cap 99 -> ~1.18M exp).
func Threshold(lv int) int64 {
	if lv <= 1 {
		return 0
	}
	l := int64(lv)
	return 100*l*l + 200*l
}

// ApplyExp adds gained exp to cur and returns (newExp, levelsGained),
// clamping at the level cap.
func ApplyExp(cur int64, gain int64, capLv int) (int64, int) {
	if capLv <= 0 {
		capLv = 99
	}
	cur += gain
	if cur < 0 {
		cur = 0
	}
	// levels gained = highest lv whose threshold <= cur
	lv := 1
	for lv < capLv && Threshold(lv+1) <= cur {
		lv++
	}
	return cur, lv - 1
}

// Normalize maps a raw level into [1, cap].
func Normalize(lv, capLv int) int {
	if capLv <= 0 {
		capLv = 99
	}
	if lv < 1 {
		lv = 1
	}
	if lv > capLv {
		lv = capLv
	}
	return lv
}

// ToLocal converts a global cumulative exp into the exp local to the current
// level band (exp spent inside the current level).
func ToLocal(cur int64, lv int) int64 {
	base := Threshold(lv)
	if cur < base {
		return 0
	}
	return cur - base
}
