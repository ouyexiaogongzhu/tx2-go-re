package entrules

import (
	"encoding/json"
	"math"
	"os"
	"path/filepath"
	"testing"
)

// stream builder: session/action defaults per pilot-b-rules.md §3, seq
// assigned 1..n (single Tracker shape).
type mk struct{ facts []Fact }

func newStream() *mk { return &mk{} }

func (m *mk) add(event string, kv ...any) *mk {
	f := Fact{"event": event, "session_id": "s1", "session_epoch": float64(1),
		"character_ref": "cf1", "action_id": "s1", "attempt_id": ""}
	for i := 0; i+1 < len(kv); i += 2 {
		f[kv[i].(string)] = kv[i+1]
	}
	m.facts = append(m.facts, f)
	return m
}

func (m *mk) done() []Fact {
	for i, f := range m.facts {
		f["event_seq"] = float64(i + 1)
	}
	return m.facts
}

func v(t *testing.T, got map[string]Verdict, rule string) Verdict {
	t.Helper()
	v, ok := got[rule]
	if !ok {
		t.Fatalf("missing verdict for %s", rule)
	}
	return v
}

func wantAllPass(t *testing.T, got map[string]Verdict) {
	t.Helper()
	for _, r := range Rules {
		if got[r] != PASS {
			t.Fatalf("%s = %s, want PASS", r, got[r])
		}
	}
}

// Group 1 — golden path: full accepted entry with complete bundle, clean
// snapshot, paired enter/leave, reasoned suppression → all 12 PASS.
func TestGoldenFlowAllPass(t *testing.T) {
	facts := newStream().add("entry_requested", "try_dedupe", true).
		add("entry_decision", "decision", "accept").
		add("entity_registered", "eid", 2, "space_id", 1, "pos", []float64{10, 0, 10}, "valid", true).
		add("entry_bundle_sent", "eid", 2, "frames", []any{"0005_reset", "0006", "0008", "0008_tod", "0007", "0080_flag6"}, "suppressed", false).
		add("pre_entry_done", "value", true).
		add("reconcile_done", "already_done", false, "eid", 2).
		add("aoi_visible_snapshot", "eid", 2, "space_id", 1, "radius", 150.0,
			"entities", []any{map[string]any{"eid": 3, "space": 1, "dist2": 100.0, "forced": false}}).
		add("aoi_enter", "obs", 3, "tgt", 2).
		add("aoi_enter", "obs", 2, "tgt", 3).
		add("pos_updated", "before", []float64{10, 0, 10}, "after", []float64{12, 0, 10}, "source", "avatar_update", "valid", true).
		add("dispatch_suppressed", "pair", []int{9, 2}, "reason", "pair_dedup").
		add("aoi_leave", "obs", 3, "tgt", 2).
		add("world_leave", "eid", 2, "watchers", 1).done()
	wantAllPass(t, Check(facts))
}

// Group 2 — deny path ("not your char"): entry stops at the gate, no
// registration is required; R-ENT-02 passes vacuously, every rule whose
// evidence never materializes is UNKNOWN (never FAIL to mask), the meta
// rules report accordingly.
func TestDenyFlow(t *testing.T) {
	facts := newStream().add("entry_requested").
		add("entry_decision", "decision", "deny", "reason", "not_your_char").done()
	g := Check(facts)
	if v(t, g, R02) != PASS {
		t.Fatalf("R-ENT-02 on deny = %s, want PASS", g[R02])
	}
	for _, r := range []string{R01, R03, R04, R05, R06, R07, R08, R11} {
		if g[r] != UNKNOWN {
			t.Fatalf("%s on deny = %s, want UNKNOWN", r, g[r])
		}
	}
	if g[R09] != UNKNOWN || g[R10] != PASS || g[R12] != PASS {
		t.Fatalf("meta wrong on deny: 09=%s 10=%s 12=%s", g[R09], g[R10], g[R12])
	}
}

// Group 3 — fault injections: each case triggers exactly the mapped rule.
func TestInjections(t *testing.T) {
	cases := []struct {
		name string
		rule string
		want Verdict
		post func(facts []Fact) // applied after seq assignment
		then func(m *mk)
	}{
		{"bundle_missing_0007", R02, FAIL, nil, func(m *mk) {
			m.add("entry_requested").add("entry_decision", "decision", "accept").
				add("entity_registered", "eid", 2, "valid", true).
				add("entry_bundle_sent", "frames", []any{"0005_reset", "0006", "0008"})
		}},
		{"accepted_entry_without_own_entity", R02, FAIL, nil, func(m *mk) {
			m.add("entry_requested").add("entry_decision", "decision", "accept")
		}},
		{"orphan_leave", R04, FAIL, nil, func(m *mk) {
			m.add("entry_requested").add("entry_decision", "decision", "accept").
				add("entity_registered", "eid", 2, "valid", true).
				add("entry_bundle_sent", "frames", []any{"0006", "0008", "0007", "0080_flag6"}).
				add("aoi_enter", "obs", 3, "tgt", 2).
				add("aoi_leave", "obs", 9, "tgt", 2) // 9 never entered
		}},
		{"double_register_no_leave", R05, FAIL, nil, func(m *mk) {
			m.add("entry_requested").add("entry_decision", "decision", "accept").
				add("entity_registered", "eid", 2, "valid", true).
				add("entry_bundle_sent", "frames", []any{"0006", "0008", "0007", "0080_flag6"}).
				add("entity_registered", "eid", 7, "valid", true)
		}},
		{"nan_pos_accepted", R07, FAIL, nil, func(m *mk) {
			m.add("entry_requested").add("entry_decision", "decision", "accept").
				add("entity_registered", "eid", 2, "pos", []float64{10, 0, 10}, "valid", true).
				add("entry_bundle_sent", "frames", []any{"0006", "0008", "0007", "0080_flag6"}).
				add("pos_updated", "after", []float64{0, 0, 0}, "source", "avatar_update", "valid", false)
		}},
		{"seq_jump", R12, FAIL, func(facts []Fact) { facts[1]["event_seq"] = float64(9) }, func(m *mk) {
			m.add("entry_requested").add("entry_decision", "decision", "deny", "reason", "no_char")
		}},
		{"evt_append_drop", R12, FAIL, nil, func(m *mk) {
			m.add("entry_requested").add("entry_decision", "decision", "deny", "reason", "no_char").
				add("evt_drop", "dropped", 2048)
		}},
		{"reconcile_after_done", R08, FAIL, nil, func(m *mk) {
			m.add("entry_requested").add("entry_decision", "decision", "accept").
				add("entity_registered", "eid", 2, "valid", true).
				add("entry_bundle_sent", "frames", []any{"0006", "0008", "0007", "0080_flag6"}).
				add("pre_entry_done", "value", true).
				add("reconcile_done", "already_done", false).
				add("reconcile_done", "already_done", true) // second call
		}},
		{"pre_entry_rollback", R08, FAIL, nil, func(m *mk) {
			m.add("pre_entry_done", "value", true).add("pre_entry_done", "value", false)
		}},
		{"visible_out_of_radius", R03, FAIL, nil, func(m *mk) {
			m.add("aoi_visible_snapshot", "eid", 2, "space_id", 1, "radius", 150.0,
				"entities", []any{map[string]any{"eid": 5, "space": 1, "dist2": 40000.0, "forced": false}})
		}},
		{"visible_cross_space", R03, FAIL, nil, func(m *mk) {
			m.add("aoi_visible_snapshot", "eid", 2, "space_id", 1, "radius", 150.0,
				"entities", []any{map[string]any{"eid": 5, "space": 2, "dist2": 100.0, "forced": false}})
		}},
		{"forced_out_of_radius_ok", R03, PASS, nil, func(m *mk) { // storm-forced entities are exempt
			m.add("aoi_visible_snapshot", "eid", 2, "space_id", 1, "radius", 150.0,
				"entities", []any{map[string]any{"eid": 5, "space": 1, "dist2": 40000.0, "forced": true}})
		}},
		{"radius_nan", R06, FAIL, nil, func(m *mk) {
			m.add("aoi_visible_snapshot", "eid", 2, "space_id", 1, "radius", nan(), "entities", []any{})
		}},
		{"suppression_without_reason", R11, FAIL, nil, func(m *mk) {
			m.add("aoi_enter", "obs", 3, "tgt", 2).
				add("dispatch_suppressed", "pair", []int{3, 2})
		}},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			m := newStream()
			tc.then(m)
			facts := m.done()
			if tc.post != nil {
				tc.post(facts)
			}
			g := Check(facts)
			if got := v(t, g, tc.rule); got != tc.want {
				t.Fatalf("%s: %s = %s, want %s", tc.name, tc.rule, got, tc.want)
			}
		})
	}
}

// Group 4 — missing required events must yield UNKNOWN, and a proven
// FAIL elsewhere is never masked by it.
func TestMissingEventsUnknown(t *testing.T) {
	// request with no recorded decision: the entry chain is unverifiable
	facts := newStream().add("entry_requested").done()
	g := Check(facts)
	if g[R02] != UNKNOWN {
		t.Fatalf("R-ENT-02 = %s, want UNKNOWN (no decision recorded)", g[R02])
	}
	// same window plus a proven NaN-accept: R-ENT-07 stays FAIL while 02 UNKNOWN
	facts = append(facts, func() Fact {
		f := Fact{"event": "pos_updated", "valid": false, "session_id": "s1", "action_id": "s1"}
		f["event_seq"] = float64(3)
		return f
	}())
	g = Check(facts)
	if g[R02] != UNKNOWN {
		t.Fatalf("R-ENT-02 = %s, want UNKNOWN", g[R02])
	}
	if g[R07] != FAIL {
		t.Fatalf("R-ENT-07 = %s, want FAIL (FAIL must not be masked)", g[R07])
	}
}

// Group 5 — zero-sample windows: NOT_RUN everywhere, never PASS.
func TestZeroSampleNotRun(t *testing.T) {
	for name, facts := range map[string][]Fact{
		"empty":          {},
		"foreign_events": {Fact{"event": "purchase_debited", "event_seq": float64(1)}},
	} {
		t.Run(name, func(t *testing.T) {
			g := Check(facts)
			for _, r := range Rules {
				if g[r] != NOT_RUN {
					t.Fatalf("%s: %s = %s, want NOT_RUN", name, r, g[r])
				}
			}
		})
	}
}

// Group 6 — head-9 golden asset replay: the documented bundle order
// (0006 → 0008 spaceData → 0008 Tod → 0007 CCP → 0080 flag6) is what the
// golden1222-entry.json asset actually carries, and the checker passes a
// fact stream rebuilt from those real frames.
func TestHead9AssetReplay(t *testing.T) {
	root := filepath.Join("..", "..", "..", "..")
	b, err := os.ReadFile(filepath.Join(root, "data", "statics", "golden1222-entry.json"))
	if err != nil {
		t.Skipf("golden asset unavailable: %v", err)
	}
	var doc struct {
		Frames []struct {
			At float64 `json:"at"`
			Ch int     `json:"ch"`
			D  string  `json:"d"`
		} `json:"frames"`
	}
	if err := json.Unmarshal(b, &doc); err != nil {
		t.Fatal(err)
	}
	if len(doc.Frames) < 9 {
		t.Fatalf("asset head < 9 frames: %d", len(doc.Frames))
	}
	var labels []string
	for _, f := range doc.Frames[:9] {
		if f.Ch == 0 && len(f.D) >= 4 {
			labels = append(labels, f.D[:4])
		}
	}
	// documented head order (pilot-b-rules.md §1, server_login.go bundle comment)
	wantOrder := []string{"0006", "0008", "0008", "0007", "0080"}
	if len(labels) != len(wantOrder) {
		t.Fatalf("asset ch0 head = %v, want %d frames", labels, len(wantOrder))
	}
	for i, w := range wantOrder {
		if labels[i] != w {
			t.Fatalf("asset head order mismatch at %d: got %v, want %v", i, labels, wantOrder)
		}
	}
	facts := newStream().add("entry_requested").
		add("entry_decision", "decision", "accept").
		add("entity_registered", "eid", 2, "space_id", 1, "pos", []float64{1, 0, 1}, "valid", true).
		add("entry_bundle_sent", "frames", toAny(labels), "suppressed", false).
		add("pre_entry_done", "value", true).done()
	g := Check(facts)
	if g[R02] != PASS {
		t.Fatalf("R-ENT-02 on golden head9 replay = %s, want PASS", g[R02])
	}
	if g[R12] != PASS {
		t.Fatalf("R-ENT-12 on golden head9 replay = %s, want PASS", g[R12])
	}
}

func toAny(ss []string) []any {
	out := make([]any, len(ss))
	for i, s := range ss {
		out[i] = s
	}
	return out
}

func nan() float64 { return math.NaN() }
