// randprop rolls random equipment property values (star/level driven).
package randprop

import "math/rand"

// Roll picks a value for prop name within [lo,hi] implied by the Prop table.
// behavior-inferred: Value field of the JSON prop acts as the roll ceiling;
// result is uniform in [Value/2, Value].
func Roll(p Prop, rng *rand.Rand) int {
	if p.Value <= 1 {
		return p.Value
	}
	lo := p.Value / 2
	if rng == nil {
		return lo + rand.Intn(p.Value-lo+1)
	}
	return lo + rng.Intn(p.Value-lo+1)
}

// CountForStar returns how many random props a star-N item gets.
// behavior-inferred: 1 + star (star 0 = 1 roll, star 3 = 4 rolls).
func CountForStar(star int) int {
	if star < 0 {
		star = 0
	}
	return 1 + star
}

// ValueForLevel scales a prop value by item level.
// behavior-inferred: linear scale base + level/5.
func ValueForLevel(base, level int) int {
	if level < 1 {
		level = 1
	}
	return base + base*level/5
}
