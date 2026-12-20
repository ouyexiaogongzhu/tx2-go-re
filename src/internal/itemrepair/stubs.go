// itemrepair computes durability repair outcomes (cost in gems, endure label).
// CalcRpr / EndurePercent / MaxOf are ORIG-faithful ports from the
// tw2106serverc-v1.1 corpus (extract/decompiled/itemrepair--*.c;
// zword 0x82a760 MaxOf / 0x82ae40 CalcRpr / 0x82a800 EndurePercent); item
// proto offsets resolve through itemdata/schema.go (+0x70 mdur, +0x30 rpr).
package itemrepair

import "tx2/internal/itemdata"

// CalcRpr scales cur against the proto max-endure and repair scale.
// ORIG itemrepair.CalcRpr (zword 0x82ae40): me=proto+0x70, scale=proto+0x30;
// me<=0 → scale; else int(float64(cur)/float64(me)*float64(scale)). No clamp.
func CalcRpr(id, cur int) int {
	it, _ := itemdata.Get(id)
	me := it.MaxEndure()
	if me <= 0 {
		return it.RprScale()
	}
	return int(float64(cur) / float64(me) * float64(it.RprScale()))
}

// EndurePercent returns the endure (耐用) percentage after the MaxOf clamp.
// ORIG itemrepair.EndurePercent (zword 0x82a800): me<=0 → 0;
// else MaxOf(id,cur)*100/me (integer division).
func EndurePercent(id, cur int) int {
	it, _ := itemdata.Get(id)
	me := it.MaxEndure()
	if me <= 0 {
		return 0
	}
	return MaxOf(id, cur) * 100 / me
}

// EndureLabel renders the endurance tier label.
// behavior-inferred: thresholds mirror the client UI (完好/有些損傷/損傷严重/報廃).
func EndureLabel(cur, max int) string {
	p := 0
	if max > 0 {
		p = cur * 100 / max
		if p > 100 {
			p = 100
		}
	}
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

// MaxOf clamps cur against the item proto max-endure.
// ORIG itemrepair.MaxOf (zword 0x82a760): me=proto+0x70; me<=0 → 0;
// cur<0 → 0; cur==0 || cur>=me → me; else cur.
func MaxOf(id, cur int) int {
	it, _ := itemdata.Get(id)
	me := it.MaxEndure()
	if me <= 0 {
		return 0
	}
	if cur < 0 {
		return 0
	}
	if cur == 0 || cur >= me {
		return me
	}
	return cur
}

// gemFactor scales gem cost by endurance loss: worse items cost more.
// behavior-inferred: factor = 1 + lossPct/50 (1.0..3.0).
func gemFactor(cur, max int) float64 {
	if max <= 0 {
		return 1.0
	}
	loss := 100 - durPercent(cur, max)
	return 1.0 + float64loss(loss)/50.0
}

func float64loss(n int) float64 { return float64(n) }

// durPercent is the pre-ORIG integer percent (cur*100/max clamped to 100);
// keeps EndureLabel/gemFactor behavior unchanged after the CalcRpr port.
func durPercent(cur, max int) int {
	if max <= 0 {
		return 0
	}
	p := cur * 100 / max
	if p > 100 {
		p = 100
	}
	return p
}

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
