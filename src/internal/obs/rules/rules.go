// Package rules: obs-l2 independent verdict engine over fact events.
// Pure functions over []obs.Fact — no I/O, no server imports, no global
// state. Missing evidence → UNKNOWN (never PASS/FAIL); zero samples →
// NOT_RUN. Deliberately NOT a generic rule engine: eight hand-written
// checks (R-PUR-01..08) per pilot-a-rules.md §2 (PLAN OBS-L2 forbids a
// generic engine).
package rules

import (
	"fmt"
	"sort"

	"tx2/internal/obs"
)

// Verdict for one rule over one fact stream.
type Verdict int

const (
	Pass Verdict = iota
	Fail
	Unknown
	NotRun
)

func (v Verdict) String() string {
	switch v {
	case Pass:
		return "PASS"
	case Fail:
		return "FAIL"
	case Unknown:
		return "UNKNOWN"
	default:
		return "NOT_RUN"
	}
}

// Rule ids — stable keys of the Check/CheckAll maps.
const (
	R01 = "R-PUR-01" // 拒絕不變
	R02 = "R-PUR-02" // 部分保存藏在成功回包後
	R03 = "R-PUR-03" // 零列假成功
	R04 = "R-PUR-04" // 無 Store 冒充成功
	R05 = "R-PUR-05" // 金額溢出／算術不符
	R06 = "R-PUR-06" // 同 attempt 重複扣款
	R07 = "R-PUR-07" // 下單與發物不同步
	R08 = "R-PUR-08" // 交易不對稱落庫
)

// Result carries the verdict plus locating evidence (event_seq of the
// offending facts) and a short reason.
type Result struct {
	Verdict Verdict
	Seqs    []uint64
	Detail  string
}

// Check runs all eight rules; keys are the R-PUR ids.
func Check(facts []obs.Fact) map[string]Verdict {
	out := map[string]Verdict{}
	for id, r := range CheckAll(facts) {
		out[id] = r.Verdict
	}
	return out
}

// CheckAll returns the full Result per rule so callers/tests can locate a
// FAIL at its event_seq.
func CheckAll(facts []obs.Fact) map[string]Result {
	fs := make([]obs.Fact, len(facts))
	copy(fs, facts)
	sort.Slice(fs, func(i, j int) bool { return fs[i].EventSeq < fs[j].EventSeq })
	return map[string]Result{
		R01: r01DenyInvariant(fs),
		R02: r02PartialSave(fs),
		R03: r03ZeroRows(fs),
		R04: r04NilStore(fs),
		R05: r05Overflow(fs),
		R06: r06DoubleDebit(fs),
		R07: r07DebitGrantSync(fs),
		R08: r08TradeAsym(fs),
	}
}

// r01: every deny decision must leave cash and inventory untouched and must
// carry a reason; no debit/grant may follow under the denied action. A deny
// without a state snapshot is UNKNOWN (F3: zeros could be fabricated, 未知≠0),
// and a request whose decision/response never arrived is missing evidence →
// UNKNOWN (F4: dispatch→decision crash window) — distinct from zero-sample
// NOT_RUN.
func r01DenyInvariant(fs []obs.Fact) Result {
	anyDecision := false
	for _, f := range fs {
		if f.Event == obs.FactPurchaseDecision {
			anyDecision = true
			break
		}
	}
	for _, f := range fs {
		if f.Event != obs.FactPurchaseDecision || f.Decision != "deny" {
			continue
		}
		if f.Reason == "" {
			return Result{Unknown, []uint64{f.EventSeq}, "deny without reason"}
		}
		// F3: an unread snapshot proves nothing — zeros are not "untouched".
		if !f.SnapKnown {
			return Result{Unknown, []uint64{f.EventSeq},
				"deny without cash/inv snapshot"}
		}
		if f.CashAfter != f.CashBefore || f.InvLenAfter != f.InvLenBefore {
			return Result{Fail, []uint64{f.EventSeq},
				fmt.Sprintf("deny mutated state: cash %d→%d inv %d→%d",
					f.CashBefore, f.CashAfter, f.InvLenBefore, f.InvLenAfter)}
		}
		for _, g := range fs {
			if g.ActionID != "" && g.ActionID == f.ActionID &&
				(g.Event == obs.FactCurrencyDebited || g.Event == obs.FactInventoryGranted) {
				return Result{Fail, []uint64{f.EventSeq, g.EventSeq},
					"deny followed by debit/grant on the same action"}
			}
		}
	}
	// F4: a request with neither decision nor response on the same action is
	// evidence the dispatch→decision window vanished — unknown, not zero.
	for _, f := range fs {
		if f.Event != obs.FactPurchaseRequested || f.ActionID == "" {
			continue
		}
		hasDecision, hasResponse := false, false
		for _, g := range fs {
			if g.ActionID != f.ActionID {
				continue
			}
			if g.Event == obs.FactPurchaseDecision {
				hasDecision = true
			}
			if g.Event == obs.FactResponseSent {
				hasResponse = true
			}
		}
		if !hasDecision && !hasResponse {
			return Result{Unknown, []uint64{f.EventSeq},
				"purchase requested without decision/response"}
		}
		// OBS-2: response sent but the decision event never arrived is a
		// vanished-decision gap — UNKNOWN, not a fall-through to NOT_RUN.
		if !hasDecision {
			return Result{Unknown, []uint64{f.EventSeq},
				"decision missing despite response sent"}
		}
	}
	if !anyDecision {
		return Result{NotRun, nil, "no purchase decisions"}
	}
	return Result{Pass, nil, ""}
}

// r02: a persist round with any failed table behind a sent success response
// is a hidden partial save.
func r02PartialSave(fs []obs.Fact) Result {
	rounds, results := 0, 0
	for _, r := range fs { // count results independently of their header
		if r.Event == obs.FactPersistResult {
			results++
		}
	}
	for _, a := range fs {
		if a.Event != obs.FactPersistAttempted || a.SaveID == "" || a.Reason != "" {
			continue // skip-marked rounds are 合理跳過, not judged
		}
		rounds++
		var badSeq uint64
		bad := false
		for _, r := range fs {
			if r.Event == obs.FactPersistResult && r.SaveID == a.SaveID {
				results++
				if !r.OK {
					bad, badSeq = true, r.EventSeq
				}
			}
		}
		if !bad {
			continue
		}
		for _, resp := range fs {
			if resp.Event == obs.FactResponseSent && containsID(a.CoveredActions, resp.ActionID) {
				return Result{Fail, []uint64{resp.EventSeq, badSeq},
					"persist failures behind a sent success response (partial save)"}
			}
		}
		return Result{Unknown, []uint64{badSeq},
			"persist failures but no response evidence to correlate"}
	}
	if rounds == 0 {
		if results > 0 {
			return Result{Unknown, nil, "persist results without their attempted header"}
		}
		return Result{NotRun, nil, "no persist rounds"}
	}
	return Result{Pass, nil, ""}
}

// r03: ok=true with a known 0-row UPDATE is a fake success. Unknown rows are
// never inferred as zero.
func r03ZeroRows(fs []obs.Fact) Result {
	anyResult, anyKnown := false, false
	for _, r := range fs {
		if r.Event != obs.FactPersistResult || !r.OK {
			continue // failed writes are R-PUR-02's domain
		}
		anyResult = true
		if r.Rows == nil {
			continue
		}
		anyKnown = true
		if *r.Rows == 0 {
			return Result{Fail, []uint64{r.EventSeq},
				"UPDATE reported ok with 0 affected rows (fake success)"}
		}
	}
	if !anyResult {
		return Result{NotRun, nil, "no persist results"}
	}
	if !anyKnown {
		return Result{Unknown, nil, "rows unknown for every result"}
	}
	return Result{Pass, nil, ""}
}

// r04: while the store is unavailable nothing may claim success — no ok
// persist result under that save, no success response for a covered action.
func r04NilStore(fs []obs.Fact) Result {
	unavail := 0
	for _, u := range fs {
		if u.Event != obs.FactStoreUnavailable {
			continue
		}
		unavail++
		for _, r := range fs {
			if u.SaveID != "" && r.Event == obs.FactPersistResult && r.SaveID == u.SaveID && r.OK {
				seqs := []uint64{u.EventSeq, r.EventSeq}
				sort.Slice(seqs, func(i, j int) bool { return seqs[i] < seqs[j] })
				return Result{Fail, seqs,
					"persist_result ok under a save with no store"}
			}
		}
		for _, resp := range fs {
			if resp.Event == obs.FactResponseSent && containsID(u.CoveredActions, resp.ActionID) {
				seqs := []uint64{u.EventSeq, resp.EventSeq}
				sort.Slice(seqs, func(i, j int) bool { return seqs[i] < seqs[j] })
				return Result{Fail, seqs,
					"success response sent while store unavailable"}
			}
		}
	}
	if unavail == 0 {
		if hasEvent(fs, obs.FactPersistAttempted) || hasEvent(fs, obs.FactPersistResult) {
			return Result{Pass, nil, ""}
		}
		return Result{NotRun, nil, "no store-state evidence"}
	}
	return Result{Pass, nil, "store unavailable recorded honestly; no success claims found"}
}

// r05: accepted purchases must debit exactly -total; negative amounts or
// cash mean wrapped/wrong arithmetic.
func r05Overflow(fs []obs.Fact) Result {
	accepts, pairs, debits := 0, 0, 0
	for _, d := range fs {
		if d.Event == obs.FactCurrencyDebited {
			debits++
		}
		if d.Event != obs.FactPurchaseDecision || d.Decision != "accept" {
			continue
		}
		accepts++
		if d.Total < 0 || d.Unit < 0 || d.Count < 0 {
			return Result{Fail, []uint64{d.EventSeq},
				"negative amount accepted (wrapped arithmetic)"}
		}
		for _, b := range fs {
			if b.Event != obs.FactCurrencyDebited || b.ActionID == "" || b.ActionID != d.ActionID {
				continue
			}
			pairs++
			if delta := b.CashAfter - b.CashBefore; delta != -d.Total {
				return Result{Fail, []uint64{d.EventSeq, b.EventSeq},
					fmt.Sprintf("debit delta %d != -total %d (wrap or wrong amount)", delta, d.Total)}
			}
			if b.CashAfter < 0 {
				return Result{Fail, []uint64{b.EventSeq}, "cash went negative"}
			}
		}
	}
	if accepts == 0 {
		if debits > 0 {
			return Result{Unknown, nil, "debits without their accept decision"}
		}
		return Result{NotRun, nil, "no accepted purchases"}
	}
	if pairs == 0 {
		return Result{Unknown, nil, "no debit paired with any accept"}
	}
	return Result{Pass, nil, ""}
}

// r06: a second debit under the same (session, item, page, pos, count,
// attempt) is a double charge — attempt ids exist precisely to distinguish
// retries from intentional repurchases.
func r06DoubleDebit(fs []obs.Fact) Result {
	type key struct {
		sess       string
		item, page int64
		pos, count int64
		att        string
	}
	seen := map[key]uint64{}
	n := 0
	for _, d := range fs {
		if d.Event != obs.FactCurrencyDebited {
			continue
		}
		n++
		k := key{d.SessionID, d.ItemID, d.Page, d.Pos, d.Count, d.AttemptID}
		if first, dup := seen[k]; dup {
			return Result{Fail, []uint64{first, d.EventSeq},
				"second debit for the same attempt (no attempt_id distinction)"}
		}
		seen[k] = d.EventSeq
	}
	if n == 0 {
		return Result{NotRun, nil, "no debits"}
	}
	return Result{Pass, nil, ""}
}

// r07: every debit must be followed (in seq order) by an inventory grant on
// the same action. A grant without a debit is not judged here (legacy
// shopBuy path — recorded defect, separate ticket).
func r07DebitGrantSync(fs []obs.Fact) Result {
	debits, grants := 0, 0
	for _, d := range fs {
		if d.Event != obs.FactCurrencyDebited {
			continue
		}
		debits++
		found := false
		for _, g := range fs {
			if g.Event != obs.FactInventoryGranted || g.ActionID == "" || g.ActionID != d.ActionID {
				continue
			}
			if g.EventSeq < d.EventSeq {
				return Result{Fail, []uint64{d.EventSeq, g.EventSeq},
					"grant precedes its debit"}
			}
			found = true
		}
		if !found {
			return Result{Fail, []uint64{d.EventSeq},
				"debit without inventory grant (money left the wallet, nothing granted)"}
		}
	}
	for _, g := range fs {
		if g.Event == obs.FactInventoryGranted {
			grants++
		}
	}
	if debits == 0 && grants == 0 {
		return Result{NotRun, nil, "no debit/grant evidence"}
	}
	if debits == 0 {
		// OBS-1 (audit-l1-l4-reaudit): a grant with no debit anywhere lacks
		// the purchase half of the evidence -- never a vacuous PASS.
		return Result{Unknown, nil, "grant without debit evidence"}
	}
	return Result{Pass, nil, ""}
}

// r08: both trade sides' persist rounds after a swap must agree — exactly
// one side failing (with no compensation event) is the asymmetry defect.
func r08TradeAsym(fs []obs.Fact) Result {
	swaps := 0
	for _, t := range fs {
		if t.Event == obs.FactTradeSwap {
			swaps++
		}
	}
	if swaps == 0 {
		return Result{NotRun, nil, "no trades"}
	}
	for _, t := range fs {
		if t.Event != obs.FactTradeSwap || t.CharacterRef == "" {
			continue
		}
		bad, found, cpBad, cpFound := false, false, false, false
		var seqs []uint64
		for _, a := range fs { // this side: first round after the swap
			if a.Event != obs.FactPersistAttempted || a.Reason != "" ||
				a.EventSeq <= t.EventSeq || a.CharacterRef != t.CharacterRef {
				continue
			}
			found = true
			for _, r := range fs {
				if r.Event == obs.FactPersistResult && r.SaveID == a.SaveID {
					if !r.OK {
						bad = true
					}
					seqs = append(seqs, r.EventSeq)
				}
			}
			break
		}
		for _, a := range fs { // counterpart: first round after the swap
			if a.Event != obs.FactPersistAttempted || a.Reason != "" ||
				a.EventSeq <= t.EventSeq || t.CounterpartRef == "" ||
				a.CharacterRef != t.CounterpartRef {
				continue
			}
			cpFound = true
			for _, r := range fs {
				if r.Event == obs.FactPersistResult && r.SaveID == a.SaveID && !r.OK {
					cpBad = true
				}
			}
			break
		}
		if !found || !cpFound {
			return Result{Unknown, []uint64{t.EventSeq},
				"trade side(s) without persist round evidence"}
		}
		if bad != cpBad {
			return Result{Fail, append([]uint64{t.EventSeq}, seqs...),
				"trade persisted asymmetrically: one side failed, other succeeded, no compensation"}
		}
	}
	return Result{Pass, nil, ""}
}

func containsID(ids []string, id string) bool {
	if id == "" {
		return false
	}
	for _, v := range ids {
		if v == id {
			return true
		}
	}
	return false
}

func hasEvent(fs []obs.Fact, event string) bool {
	for _, f := range fs {
		if f.Event == event {
			return true
		}
	}
	return false
}
