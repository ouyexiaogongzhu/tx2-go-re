// itemrepair computes durability repair outcomes (cost in gems, endure label).
package itemrepair

// CalcRpr returns the repair percentage (0..100) for current/max durability.
func CalcRpr(cur, max int) int {
	if max <= 0 {
		return 0
	}
	p := cur * 100 / max
	if p > 100 {
		p = 100
	}
	return p
}

// EndurePercent returns the endure (耐用) percentage of an item.
func EndurePercent(cur, max int) int { return CalcRpr(cur, max) }

// EndureLabel renders the endurance tier label.
// behavior-inferred: thresholds mirror the client UI (完好/有些損傷/損傷严重/報廃).
func EndureLabel(cur, max int) string {
	p := CalcRpr(cur, max)
	switch {
	case p >= 80:
		return "完好"
	case p >= 50:
		return "有些損傷"
	case p >= 20:
		return "損傷严重"
	case p > 0:
		return "搖搖欲墜"
	default:
		return "報廃"
	}
}

// MaxOf returns the item max durability fallback when unknown.
func MaxOf(cur, max int) int {
	if max <= 0 {
		return cur
	}
	return max
}

// gemFactor scales gem cost by endurance loss: worse items cost more.
// behavior-inferred: factor = 1 + lossPct/50 (1.0..3.0).
func gemFactor(cur, max int) float64 {
	if max <= 0 {
		return 1.0
	}
	loss := 100 - CalcRpr(cur, max)
	return 1.0 + float64loss(loss)/50.0
}

func float64loss(n int) float64 { return float64(n) }

// RepairCostGems returns the gem cost to fully repair an item.
func RepairCostGems(cur, max int) int {
	if max <= 0 || cur >= max {
		return 0
	}
	base := (max - cur) / 10
	if base < 1 {
		base = 1
	}
	return int(float64(base) * gemFactor(cur, max))
}

// CanRepair reports whether the item is repairable (not broken-beyond-save).
func CanRepair(cur, max int) bool {
	if max <= 0 {
		return false
	}
	return cur >= 0 && cur < max
}

// CanResume reports whether a partially-repaired item can continue repair.
func CanResume(r Result) bool {
	return r.Broken == false && r.Cur < r.Max
}

// Fix computes the repair Result for cur/max with repair power rpr.
// behavior-inferred: restores rpr% of max durability, costs gems accordingly.
func Fix(cur, max, rpr int) Result {
	res := Result{Cur: cur, Max: max, Rpr: rpr}
	res.Broken = max > 0 && cur <= 0
	if res.Broken {
		return res
	}
	heal := max * rpr / 100
	res.Cur = cur + heal
	if res.Cur > max {
		res.Cur = max
	}
	res.Cost = RepairCostGems(cur, max)
	return res
}

// ApplySimple applies a simple repair: set durability to max for a gem cost.
func ApplySimple(cur, max int) Result {
	res := Result{Cur: cur, Max: max}
	res.Cost = RepairCostGems(cur, max)
	res.Cur = max
	return res
}
