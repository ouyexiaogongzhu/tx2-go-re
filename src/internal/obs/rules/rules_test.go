package rules

import (
	"testing"

	"tx2/internal/obs"
)

// builders: every fact gets a full correlation header; seq is the order.
func mk(seq uint64, event, action string) obs.Fact {
	return obs.Fact{
		RunID: "run-1", Event: event, SessionID: "s1", SessionEpoch: 1,
		CharacterRef: "c1", ActionID: action, AttemptID: "att-1",
		EventSeq: seq,
	}
}

func ip(v int64) *int64 { return &v }

// acceptChain: 正控 purchase 1×4001@120 with cash 5000→4880, plus the persist
// round its response claims (rows known >0).
func acceptChain() []obs.Fact {
	return []obs.Fact{
		mk(1, obs.FactPurchaseRequested, "act-1"),
		mk(2, obs.FactPurchaseDecision, "act-1"),
		mk(3, obs.FactCurrencyDebited, "act-1"),
		mk(4, obs.FactInventoryGranted, "act-1"),
		mk(5, obs.FactResponseSent, "act-1"),
		mk(6, obs.FactPersistAttempted, ""),
		mk(7, obs.FactPersistResult, ""),
		mk(8, obs.FactPersistResult, ""),
	}
}

func fillAccept(fs []obs.Fact) []obs.Fact {
	fs[1].Decision, fs[1].ItemID, fs[1].Unit, fs[1].Count, fs[1].Total = "accept", 4001, 120, 1, 120
	fs[1].CashBefore, fs[1].InvLenBefore = 5000, 0
	fs[2].CashBefore, fs[2].CashAfter, fs[2].DeltaCash, fs[2].Total = 5000, 4880, -120, 120
	fs[2].ItemID, fs[2].Count, fs[2].AttemptID = 4001, 1, "att-1"
	fs[3].ItemID, fs[3].Count, fs[3].InvLenBefore, fs[3].InvLenAfter = 4001, 1, 0, 1
	fs[4].ResultCode, fs[4].FrameOps = "ok", []string{"0xAE", "0x58"}
	fs[5].SaveID, fs[5].SnapshotRevision, fs[5].CoveredActions = "save-1", 1, []string{"act-1"}
	fs[6].SaveID, fs[6].Target, fs[6].OK, fs[6].Rows = "save-1", "cash", true, ip(1)
	fs[7].SaveID, fs[7].Target, fs[7].OK, fs[7].Rows = "save-1", "inventory", true, ip(1)
	return fs
}

// cleanTrade appends a symmetric zero-value trade with both persist rounds ok.
func cleanTrade(fs []obs.Fact) []obs.Fact {
	t1 := mk(20, obs.FactTradeSwap, "act-t")
	t1.CharacterRef, t1.CounterpartRef, t1.Side, t1.TradeID = "ca", "cb", "a", "tr-1"
	t2 := mk(21, obs.FactTradeSwap, "act-t")
	t2.CharacterRef, t2.CounterpartRef, t2.Side, t2.TradeID = "cb", "ca", "b", "tr-1"
	ra := mk(22, obs.FactPersistAttempted, "")
	ra.CharacterRef, ra.SaveID, ra.CoveredActions = "ca", "save-2", []string{"act-t"}
	raOK := mk(23, obs.FactPersistResult, "")
	raOK.CharacterRef, raOK.SaveID, raOK.Target, raOK.OK, raOK.Rows = "ca", "save-2", "cash", true, ip(1)
	rb := mk(24, obs.FactPersistAttempted, "")
	rb.CharacterRef, rb.SaveID, rb.CoveredActions = "cb", "save-3", []string{"act-t"}
	rbOK := mk(25, obs.FactPersistResult, "")
	rbOK.CharacterRef, rbOK.SaveID, rbOK.Target, rbOK.OK, rbOK.Rows = "cb", "save-3", "cash", true, ip(1)
	return append(fs, t1, t2, ra, raOK, rb, rbOK)
}

func allPass() map[string]Verdict {
	return map[string]Verdict{R01: Pass, R02: Pass, R03: Pass, R04: Pass, R05: Pass, R06: Pass, R07: Pass, R08: Pass}
}

// group 1 — 正控流: full purchase + clean trade → all eight PASS.
func TestL2RulesPositiveFlow(t *testing.T) {
	got := Check(cleanTrade(fillAccept(acceptChain())))
	for id, want := range allPass() {
		if got[id] != want {
			t.Fatalf("%s: want %v got %v (%+v)", id, want, got[id], CheckAll(cleanTrade(fillAccept(acceptChain())))[id])
		}
	}
}

// group 2 — 拒控流: deny only → 01 PASS, everything else NOT_RUN (N/A).
func TestL2RulesDeniedFlow(t *testing.T) {
	fs := []obs.Fact{
		mk(1, obs.FactPurchaseRequested, "act-1"),
		mk(2, obs.FactPurchaseDecision, "act-1"),
	}
	fs[1].Decision, fs[1].Reason = "deny", "insufficient_cash"
	fs[1].CashBefore, fs[1].CashAfter, fs[1].InvLenBefore, fs[1].InvLenAfter = 100, 100, 3, 3
	fs[1].SnapKnown = true
	got := Check(fs)
	if got[R01] != Pass {
		t.Fatalf("R01: want PASS got %v", got[R01])
	}
	for _, id := range []string{R02, R03, R04, R05, R06, R07, R08} {
		if got[id] != NotRun {
			t.Fatalf("%s: want NOT_RUN got %v", id, got[id])
		}
	}
}

// F3 審計反例: a deny whose state snapshot was never read is UNKNOWN — a
// fabricated all-zero snapshot must never read as "untouched" (未知≠0).
func TestR01DenyWithoutSnapshotUnknown(t *testing.T) {
	fs := []obs.Fact{mk(1, obs.FactPurchaseDecision, "act-1")}
	fs[0].Decision, fs[0].Reason = "deny", "no_item"
	// cash/inv all zero BECAUSE no snapshot was taken, not because they are 0
	if v := Check(fs)[R01]; v != Unknown {
		t.Fatalf("R01: deny without snapshot must be UNKNOWN, got %v", v)
	}
}

// F4 審計反例: a purchase request with no decision/response (dispatch→decision
// crash window) is missing evidence → UNKNOWN, distinct from zero-sample NOT_RUN.
func TestR01RequestWithoutDecisionUnknown(t *testing.T) {
	fs := []obs.Fact{mk(1, obs.FactPurchaseRequested, "act-1")}
	if v := Check(fs)[R01]; v != Unknown {
		t.Fatalf("R01: vanished request must be UNKNOWN, got %v", v)
	}
	if v := Check(nil)[R01]; v != NotRun {
		t.Fatalf("R01: empty stream must stay NOT_RUN, got %v", v)
	}
}

// OBS-2 審計反例: request+response 俱在而 decision 事件缺失 → 決策證據
// 消失屬更強標記 UNKNOWN，不可落入 NOT_RUN（2026-12-28 Vincent 批准升級）。
func TestR01ResponseWithoutDecisionUnknown(t *testing.T) {
	fs := []obs.Fact{mk(1, obs.FactPurchaseRequested, "act-1"), mk(2, obs.FactResponseSent, "act-1")}
	fs[1].ResultCode = "ok"
	if v := Check(fs)[R01]; v != Unknown {
		t.Fatalf("R01: response without decision must be UNKNOWN, got %v", v)
	}
}

// group 3 — 注入故障流: each injected fault must FAIL its rule and locate
// the offending event_seq.
func TestL2RulesInjectedFaults(t *testing.T) {
	t.Run("debit_without_grant_R07", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs = fs[:4] // drop the grant (debit stays)
		fs[3] = mk(4, obs.FactResponseSent, "act-1")
		fs[3].ResultCode = "ok"
		r := CheckAll(fs)[R07]
		if r.Verdict != Fail || r.Seqs[0] != 3 {
			t.Fatalf("want FAIL@3 got %+v", r)
		}
	})
	t.Run("zero_row_R03", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs[6].Rows = ip(0) // cash UPDATE ok but 0 rows
		r := CheckAll(fs)[R03]
		if r.Verdict != Fail || r.Seqs[0] != 7 {
			t.Fatalf("want FAIL@7 got %+v", r)
		}
	})
	t.Run("nil_store_with_success_response_R04", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs = fs[:5] // no persist rounds: store never wrote
		u := mk(9, obs.FactStoreUnavailable, "")
		u.CoveredActions = []string{"act-1"}
		fs = append(fs, u)
		r := CheckAll(fs)[R04]
		if r.Verdict != Fail || r.Seqs[0] != 5 || r.Seqs[1] != 9 {
			t.Fatalf("want FAIL@[5,9] got %+v", r)
		}
	})
	t.Run("overflow_R05", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs[2].CashBefore, fs[2].CashAfter, fs[2].DeltaCash = 200, 2000, 1800
		r := CheckAll(fs)[R05]
		if r.Verdict != Fail || r.Seqs[0] != 2 || r.Seqs[1] != 3 {
			t.Fatalf("want FAIL@[2,3] got %+v", r)
		}
	})
	t.Run("wrapped_total_R05", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs[1].Total, fs[1].Unit, fs[1].Count = -1294967296, 2000000000, 3
		r := CheckAll(fs)[R05]
		if r.Verdict != Fail || r.Seqs[0] != 2 {
			t.Fatalf("want FAIL@2 got %+v", r)
		}
	})
	t.Run("double_debit_R06", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		d2 := mk(9, obs.FactCurrencyDebited, "act-1")
		d2.ItemID, d2.Count, d2.AttemptID = 4001, 1, "att-1" // same tuple+attempt
		d2.CashBefore, d2.CashAfter, d2.DeltaCash = 4880, 4760, -120
		d2.Total = 120
		fs = append(fs, d2)
		r := CheckAll(fs)[R06]
		if r.Verdict != Fail || r.Seqs[0] != 3 || r.Seqs[1] != 9 {
			t.Fatalf("want FAIL@[3,9] got %+v", r)
		}
	})
	t.Run("repurchase_distinct_attempt_R06_pass", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		d2 := mk(9, obs.FactCurrencyDebited, "act-2")
		d2.ItemID, d2.Count, d2.AttemptID = 4001, 1, "att-2" // new attempt id
		d2.CashBefore, d2.CashAfter, d2.DeltaCash, d2.Total = 4880, 4760, -120, 120
		fs = append(fs, d2)
		if v := Check(fs)[R06]; v != Pass {
			t.Fatalf("distinct attempt is a legal repurchase, want PASS got %v", v)
		}
	})
	t.Run("trade_one_side_fails_R08", func(t *testing.T) {
		fs := cleanTrade(nil)
		fs[5].OK = false // cb's persist result fails
		r := CheckAll(fs)[R08]
		if r.Verdict != Fail {
			t.Fatalf("want FAIL got %+v", r)
		}
	})
}

// group 4 — 缺事件流: rules missing their required evidence go UNKNOWN and
// never FAIL to paper over the gap.
func TestL2RulesMissingEventsUnknown(t *testing.T) {
	t.Run("results_without_attempted_R02", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs = append(fs[:5:5], fs[6], fs[7]) // drop the attempted header
		if v := Check(fs)[R02]; v != Unknown {
			t.Fatalf("want UNKNOWN got %v", v)
		}
	})
	t.Run("failed_results_no_response_R02", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs[4] = mk(5, obs.FactInventoryGranted, "act-1") // replace response with grant
		fs[3].InvLenBefore, fs[3].InvLenAfter = 0, 1
		fs[7].OK = false
		if v := Check(fs)[R02]; v != Unknown {
			t.Fatalf("want UNKNOWN got %v", v)
		}
	})
	t.Run("rows_all_unknown_R03", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs[6].Rows, fs[7].Rows = nil, nil
		if v := Check(fs)[R03]; v != Unknown {
			t.Fatalf("want UNKNOWN got %v", v)
		}
	})
	t.Run("debit_without_accept_R05", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs[1] = mk(2, obs.FactInventoryGranted, "act-1") // decision evidence gone
		if v := Check(fs)[R05]; v != Unknown {
			t.Fatalf("want UNKNOWN got %v", v)
		}
	})
	t.Run("swap_without_rounds_R08", func(t *testing.T) {
		fs := cleanTrade(nil)
		fs = fs[:2] // swaps only
		if v := Check(fs)[R08]; v != Unknown {
			t.Fatalf("want UNKNOWN got %v", v)
		}
	})
	t.Run("deny_without_reason_R01", func(t *testing.T) {
		fs := []obs.Fact{mk(1, obs.FactPurchaseDecision, "act-1")}
		fs[0].Decision = "deny"
		if v := Check(fs)[R01]; v != Unknown {
			t.Fatalf("want UNKNOWN got %v", v)
		}
	})
}

// group 5 — obs-v2 五歷史案例事件化: verdicts must match the observed tuples
// (zeroRow 現況 = 假成功 → FAIL, not PASS).
func TestL2RulesObsV2HistoricalCases(t *testing.T) {
	t.Run("normal", func(t *testing.T) {
		got := Check(fillAccept(acceptChain()))
		for id, want := range allPass() {
			if id == R08 {
				want = NotRun // no trade in this case
			}
			if got[id] != want {
				t.Fatalf("%s: want %v got %v", id, want, got[id])
			}
		}
	})
	t.Run("denied", func(t *testing.T) {
		fs := []obs.Fact{
			mk(1, obs.FactPurchaseRequested, "act-1"),
			mk(2, obs.FactPurchaseDecision, "act-1"),
		}
		fs[1].Decision, fs[1].Reason = "deny", "insufficient_cash"
		fs[1].CashBefore, fs[1].CashAfter, fs[1].InvLenBefore, fs[1].InvLenAfter = 100, 100, 3, 3
		fs[1].SnapKnown = true
		got := Check(fs)
		if got[R01] != Pass || got[R02] != NotRun || got[R03] != NotRun || got[R04] != NotRun ||
			got[R05] != NotRun || got[R06] != NotRun || got[R07] != NotRun || got[R08] != NotRun {
			t.Fatalf("denied verdicts wrong: %v", got)
		}
	})
	t.Run("partial", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs[7].OK = false // inventory write failed, response already sent
		got := Check(fs)
		if got[R02] != Fail {
			t.Fatalf("R02: want FAIL got %v", got[R02])
		}
	})
	t.Run("zeroRow", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs[6].Rows, fs[7].Rows = ip(0), ip(0) // 0 rows read as success (現況)
		got := Check(fs)
		if got[R03] != Fail {
			t.Fatalf("R03: zeroRow 現況=假成功 must FAIL, got %v", got[R03])
		}
	})
	t.Run("nilStore", func(t *testing.T) {
		fs := fillAccept(acceptChain())
		fs = fs[:5] // purchase completed, no persist ever ran
		u := mk(9, obs.FactStoreUnavailable, "")
		u.CoveredActions = []string{"act-1"}
		fs = append(fs, u)
		got := Check(fs)
		if got[R04] != Fail {
			t.Fatalf("R04: nilStore 冒充成功 must FAIL, got %v", got[R04])
		}
		if got[R02] != NotRun || got[R03] != NotRun {
			t.Fatalf("nilStore: no rounds must stay NOT_RUN, got %v", got)
		}
	})
}

// empty stream → everything NOT_RUN (zero samples).
func TestL2RulesEmptyStream(t *testing.T) {
	for id, r := range CheckAll(nil) {
		if r.Verdict != NotRun {
			t.Fatalf("%s: empty stream must be NOT_RUN, got %v", id, r.Verdict)
		}
	}
}

// OBS-1 audit counterexample (audit-l1-l4-reaudit section 4): a stream with a
// grant but no debit anywhere lacks the purchase half of the evidence -- R07
// must answer UNKNOWN, never a vacuous PASS.
func TestR07GrantWithoutDebitUnknown(t *testing.T) {
	fs := []obs.Fact{mk(1, obs.FactInventoryGranted, "act-1")}
	if got := Check(fs)[R07]; got != Unknown {
		t.Fatalf("grant without debit: want UNKNOWN got %v", got)
	}
}
