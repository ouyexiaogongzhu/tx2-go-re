// Package entrules — pilot-B (world entry + AOI) rule checker over
// structured fact lines. Pure functions only: no server imports, no I/O,
// no slog text parsing (OBS-L2 boundary in PLAN.md). Input is the decoded
// JSON-line stream written by obs.FactsWriter; output is one Verdict per
// R-ENT-01..12 from reports/obs-v3.2/pilot-b-rules.md §2.
package entrules

import (
	"fmt"
	"math"
)

// Verdict per OBS-L3 semantics: zero samples → NOT_RUN, missing required
// events → UNKNOWN, and a proven FAIL is never masked by UNKNOWN.
type Verdict int8

const (
	PASS Verdict = iota
	FAIL
	UNKNOWN
	NOT_RUN
)

func (v Verdict) String() string {
	switch v {
	case PASS:
		return "PASS"
	case FAIL:
		return "FAIL"
	case UNKNOWN:
		return "UNKNOWN"
	default:
		return "NOT_RUN"
	}
}

// Fact is one decoded JSON fact line (obs.FactsWriter output).
type Fact = map[string]any

// Rule ids R-ENT-01..12.
const (
	R01 = "R-ENT-01" // own pos matches server state (no unvalidated divergence)
	R02 = "R-ENT-02" // accepted entry yields own entity + complete bundle
	R03 = "R-ENT-03" // visible set within radius / same space
	R04 = "R-ENT-04" // enter/leave pairs ordered, no orphans
	R05 = "R-ENT-05" // re-entry without world_leave must not re-register
	R06 = "R-ENT-06" // visibility params finite and > 0
	R07 = "R-ENT-07" // non-finite pos never accepted into the grid
	R08 = "R-ENT-08" // entry state machine not re-entered
	R09 = "R-ENT-09" // meta: missing required events → UNKNOWN
	R10 = "R-ENT-10" // meta: zero-sample window → NOT_RUN
	R11 = "R-ENT-11" // dispatch suppressions carry pair + reason
	R12 = "R-ENT-12" // event stream complete (seq monotonic, no drops)
)

// Rules lists every id Check returns.
var Rules = []string{R01, R02, R03, R04, R05, R06, R07, R08, R09, R10, R11, R12}

// fact events this rule set consumes (pilot-b-rules.md §3 + §2 evidence
// requirements for R-ENT-08/R-ENT-12: state transitions and evt drops).
var entryEvents = map[string]bool{
	"entry_requested": true, "entry_decision": true, "entity_registered": true,
	"entry_bundle_sent": true, "pos_updated": true, "aoi_visible_snapshot": true,
	"aoi_enter": true, "aoi_leave": true, "dispatch_suppressed": true,
	"entry_poll_no_replay": true, "world_leave": true,
	"pre_entry_done": true, "reconcile_done": true, "evt_drop": true,
}

// Check judges one observation window. All NOT_RUN when the window holds
// no entry-family event (R-ENT-10); per-rule UNKNOWN when a rule's
// required evidence is absent (R-ENT-09).
func Check(facts []Fact) map[string]Verdict {
	out := map[string]Verdict{}
	for _, r := range Rules {
		out[r] = NOT_RUN
	}
	hasEntry := false
	for _, f := range facts {
		if entryEvents[ev(f)] {
			hasEntry = true
			break
		}
	}
	if !hasEntry {
		return out // R-ENT-10
	}

	out[R01] = checkPos(facts)
	out[R02] = checkOwnEntity(facts)
	out[R03] = checkVisible(facts)
	out[R04] = checkPairing(facts)
	out[R05] = checkReentry(facts)
	out[R06] = checkParams(facts)
	out[R07] = checkPosValid(facts)
	out[R08] = checkStateReentry(facts)
	out[R11] = checkSuppression(facts)
	out[R12] = checkStream(facts)

	out[R09] = PASS
	for _, r := range Rules {
		if r == R09 || r == R10 {
			continue
		}
		if out[r] == UNKNOWN {
			out[R09] = UNKNOWN
			break
		}
	}
	out[R10] = PASS
	return out
}

// ---- small fact accessors (JSON numbers decode as float64) ----

func ev(f Fact) string { s, _ := f["event"].(string); return s }

func sOf(f Fact, k string) string { s, _ := f[k].(string); return s }

func fOf(f Fact, k string) (float64, bool) {
	switch v := f[k].(type) {
	case float64:
		return v, true
	case int: // raw built maps (tests) hold ints; JSON decode yields float64
		return float64(v), true
	default:
		return 0, false
	}
}

func bOf(f Fact, k string) bool { b, _ := f[k].(bool); return b }

func arrOf(f Fact, k string) []any { a, _ := f[k].([]any); return a }

func sub(f any) Fact { m, _ := f.(map[string]any); return m }

// idOf normalizes entity ids (JSON float64) to comparable strings.
func idOf(v any) string { return fmt.Sprint(v) }

// R-ENT-01: own position matches server state. A pos_updated the server
// accepted without validation (valid=false) is exactly the unvalidated
// divergence the rule forbids; echo mismatch is recorded by the emitter.
func checkPos(facts []Fact) Verdict {
	anyPos := false
	for _, f := range facts {
		if ev(f) != "pos_updated" {
			continue
		}
		anyPos = true
		if !bOf(f, "valid") || bOf(f, "echo_mismatch") {
			return FAIL
		}
	}
	if !anyPos {
		return UNKNOWN
	}
	return PASS
}

// R-ENT-02: an accepted entry must yield entity_registered + a bundle
// carrying 0006/0008/0007/0080 (or the replay-doc head). Denials are
// vacuously fine; a request with no recorded decision is unverifiable.
func checkOwnEntity(facts []Fact) Verdict {
	regBy := map[string]bool{}
	bndBy := map[string][]any{}
	headBy := map[string]bool{}
	anyReq := false
	for _, f := range facts {
		a := sOf(f, "action_id")
		switch ev(f) {
		case "entry_requested":
			anyReq = true
		case "entity_registered":
			regBy[a] = true
		case "entry_bundle_sent":
			bndBy[a] = arrOf(f, "frames")
			if bOf(f, "head_from_replay") {
				headBy[a] = true
			}
		}
	}
	if !anyReq {
		return UNKNOWN // no observable request chain
	}
	decided := false
	for _, f := range facts {
		if ev(f) != "entry_decision" {
			continue
		}
		decided = true
		if sOf(f, "decision") != "accept" {
			continue
		}
		a := sOf(f, "action_id")
		if !regBy[a] {
			return FAIL
		}
		if headBy[a] {
			continue
		}
		frames, ok := bndBy[a]
		if !ok {
			return FAIL
		}
		need := map[string]bool{"0006": false, "0008": false, "0007": false, "0080": false}
		for _, fr := range frames {
			s, _ := fr.(string)
			for cls := range need {
				if stringsHasPrefix(s, cls) {
					need[cls] = true
				}
			}
		}
		for _, seen := range need {
			if !seen {
				return FAIL // bundle missing required frame class
			}
		}
	}
	if !decided {
		return UNKNOWN
	}
	return PASS
}

func stringsHasPrefix(s, p string) bool {
	return len(s) >= len(p) && s[:len(p)] == p
}

// R-ENT-03: the visible set stays inside radius and space unless forced.
func checkVisible(facts []Fact) Verdict {
	anySnap := false
	for _, f := range facts {
		if ev(f) != "aoi_visible_snapshot" {
			continue
		}
		anySnap = true
		radius, hasR := fOf(f, "radius")
		snapSpace, hasS := fOf(f, "space_id")
		for _, e := range arrOf(f, "entities") {
			m := sub(e)
			if m == nil {
				continue
			}
			if bOf(m, "forced") {
				continue
			}
			if hasR && !math.IsNaN(radius) {
				d2, ok := fOf(m, "dist2")
				if ok && d2 > radius*radius {
					return FAIL // out-of-radius entity witnessed
				}
			}
			if hasS {
				if sp, ok := fOf(m, "space"); ok && sp != snapSpace {
					return FAIL // cross-space entity witnessed
				}
			}
		}
	}
	if !anySnap {
		return UNKNOWN
	}
	return PASS
}

// R-ENT-04: enters and leaves form ordered pairs keyed (obs,tgt) — no
// orphan leave, no double enter without an intervening leave.
func checkPairing(facts []Fact) Verdict {
	open := map[string]bool{}
	any := false
	for _, f := range facts {
		name := ev(f)
		if name != "aoi_enter" && name != "aoi_leave" {
			continue
		}
		any = true
		k := idOf(f["obs"]) + "|" + idOf(f["tgt"])
		if name == "aoi_enter" {
			if open[k] {
				return FAIL // second enter without unsee
			}
			open[k] = true
		} else {
			if !open[k] {
				return FAIL // orphan leave
			}
			open[k] = false
		}
	}
	if !any {
		return UNKNOWN
	}
	return PASS
}

// R-ENT-05: a second entity_registered for one (session, character) is
// only legal after a world_leave of the previously registered entity.
func checkReentry(facts []Fact) Verdict {
	type st struct {
		count int
		eid   string
	}
	states := map[string]*st{}
	anyReg := false
	for _, f := range facts {
		switch ev(f) {
		case "entity_registered":
			anyReg = true
			k := sOf(f, "session_id") + "|" + sOf(f, "character_ref")
			cur := states[k]
			if cur == nil {
				states[k] = &st{count: 1, eid: idOf(f["eid"])}
				continue
			}
			cur.count++
			if cur.count >= 2 {
				return FAIL // re-registration without world_leave
			}
			cur.eid = idOf(f["eid"])
		case "world_leave":
			e := idOf(f["eid"])
			for _, cur := range states {
				if cur.eid == e {
					cur.count = 0
				}
			}
		}
	}
	if !anyReg {
		return UNKNOWN
	}
	return PASS
}

// R-ENT-06: visibility parameters finite and > 0 (inRange must not be
// left fully open by a zero/negative/NaN radius).
func checkParams(facts []Fact) Verdict {
	anySnap := false
	for _, f := range facts {
		if ev(f) != "aoi_visible_snapshot" {
			continue
		}
		anySnap = true
		r, ok := fOf(f, "radius")
		if !ok || math.IsNaN(r) || math.IsInf(r, 0) || r <= 0 {
			return FAIL
		}
	}
	if !anySnap {
		return UNKNOWN
	}
	return PASS
}

// R-ENT-07: non-finite positions must never be accepted into the grid —
// valid=false on any pos fact means the server took one in.
func checkPosValid(facts []Fact) Verdict {
	any := false
	for _, f := range facts {
		name := ev(f)
		if name != "pos_updated" && name != "entity_registered" {
			continue
		}
		any = true
		if !bOf(f, "valid") {
			return FAIL
		}
	}
	if !any {
		return UNKNOWN
	}
	return PASS
}

// R-ENT-08: entry state transitions happen exactly once — no PreEntryDone
// rollback, no reconcile after D1ReconcileDone.
func checkStateReentry(facts []Fact) Verdict {
	any := false
	preTrue := 0
	for _, f := range facts {
		switch ev(f) {
		case "pre_entry_done":
			any = true
			if bOf(f, "value") {
				preTrue++
			} else {
				return FAIL // 1→0 rollback
			}
		case "reconcile_done":
			any = true
			if bOf(f, "already_done") {
				return FAIL // reconcile attempted after done
			}
		}
	}
	if preTrue > 1 {
		return FAIL
	}
	if !any {
		return UNKNOWN
	}
	return PASS
}

// R-ENT-11: every recorded suppression carries pair + reason. Absence of
// suppression facts alongside no dispatch-visible traffic is unverifiable.
func checkSuppression(facts []Fact) Verdict {
	anySup := false
	dispatchVisible := false
	for _, f := range facts {
		switch ev(f) {
		case "dispatch_suppressed":
			anySup = true
			if f["pair"] == nil || sOf(f, "reason") == "" {
				return FAIL
			}
		case "aoi_enter", "aoi_leave", "entity_registered":
			dispatchVisible = true
		}
	}
	if anySup {
		return PASS
	}
	if dispatchVisible {
		return PASS
	}
	return UNKNOWN
}

// R-ENT-12: the window's stream is complete — event_seq strictly
// advances by 1 (single Tracker per facts file) and no evtAppend drop
// was recorded. Either violation invalidates the whole window.
func checkStream(facts []Fact) Verdict {
	prev := float64(-1) // window-relative: a mid-stream window must not fake a jump
	for _, f := range facts {
		seq, ok := fOf(f, "event_seq")
		if !ok {
			continue
		}
		if prev >= 0 && seq != prev+1 {
			return FAIL // seq jump or duplicate
		}
		prev = seq
	}
	for _, f := range facts {
		if ev(f) == "evt_drop" {
			if d, ok := fOf(f, "dropped"); ok && d > 0 {
				return FAIL // evtAppend truncated evidence
			}
		}
	}
	return PASS
}
