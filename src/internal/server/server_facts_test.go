package server

import (
	"encoding/json"
	"os"
	"path/filepath"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/obs"
	"tx2/internal/obs/rules"
	"tx2/internal/session"
	"tx2/internal/store"
)

// readFacts parses the emitted JSONL back into obs.Fact — proves the wire
// schema round-trips into the rules engine's input type.
func readFacts(t *testing.T, p string) []obs.Fact {
	t.Helper()
	b, err := os.ReadFile(p)
	if err != nil {
		t.Fatalf("read %s: %v", p, err)
	}
	var out []obs.Fact
	for i, line := range splitJSONL(string(b)) {
		var f obs.Fact
		if err := json.Unmarshal([]byte(line), &f) ; err != nil {
			t.Fatalf("line %d not a Fact: %v (%s)", i+1, err, line)
		}
		out = append(out, f)
	}
	return out
}

func splitJSONL(s string) []string {
	var out []string
	start := 0
	for i := 0; i < len(s); i++ {
		if s[i] == '\n' {
			if i > start {
				out = append(out, s[start:i])
			}
			start = i + 1
		}
	}
	if start < len(s) {
		out = append(out, s[start:])
	}
	return out
}

func registerTestShop(t *testing.T, eid uint32, sh *stallShop) {
	t.Helper()
	stallShopsMu.Lock()
	stallShops[eid] = sh
	stallShopsMu.Unlock()
	t.Cleanup(func() {
		stallShopsMu.Lock()
		delete(stallShops, eid)
		stallShopsMu.Unlock()
	})
}

// L2 acceptance: the 0x84 buy path emits the full fact chain with consistent
// correlation ids and honest deltas — 5000 - 120 = 4880 (golden cash flow).
func TestL2StallSellFactsAccept(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	db := filepath.Join(t.TempDir(), "l2acc.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	s.EnableFacts("game")
	sess := &session.Session{Tag: "l2acc", CharDBID: 7, Log: &logg.Logger{}}
	e := &aoiEntry{Name: "L2Acc", Sess: sess, EID: 2, WireEID: 2, Cash: 5000}
	sh := &stallShop{EID: 9101, Name: "t", Goods: []int{4001}, Buy: map[int]int{4001: 120}}
	registerTestShop(t, 9101, sh)
	// 8B form: page pos count-u32 destPage destPos
	s.stallSellToPlayer(sess, e, sh, []byte{0, 0, 1, 0, 0, 0, 0, 0}, 2)
	if e.Cash != 4880 {
		t.Fatalf("golden cash flow broken: cash=%d want 4880", e.Cash)
	}
	fs := readFacts(t, p)
	want := []string{
		obs.FactPurchaseRequested, obs.FactPurchaseDecision, obs.FactCurrencyDebited,
		obs.FactInventoryGranted, obs.FactResponseSent,
	}
	if len(fs) != len(want) {
		t.Fatalf("want %d events, got %d: %+v", len(want), len(fs), fs)
	}
	for i, ev := range want {
		if fs[i].Event != ev {
			t.Fatalf("event %d: want %s got %s", i, ev, fs[i].Event)
		}
		if fs[i].ActionID == "" || fs[i].SessionID != "l2acc" || fs[i].CharacterRef == "" {
			t.Fatalf("%s: missing correlation header: %+v", ev, fs[i])
		}
	}
	if fs[1].Decision != "accept" || fs[1].Total != 120 || fs[1].Unit != 120 || fs[1].Count != 1 {
		t.Fatalf("decision payload wrong: %+v", fs[1])
	}
	if fs[2].CashBefore != 5000 || fs[2].CashAfter != 4880 || fs[2].DeltaCash != -120 {
		t.Fatalf("debit payload wrong: %+v", fs[2])
	}
	if fs[3].ItemID != 4001 || fs[3].Count != 1 || fs[3].InvLenBefore != 0 || fs[3].InvLenAfter != 1 {
		t.Fatalf("grant payload wrong: %+v", fs[3])
	}
	if fs[4].ResultCode != "ok" || len(fs[4].FrameOps) != 3 {
		t.Fatalf("response payload wrong: %+v", fs[4])
	}
	for i := 1; i < len(fs); i++ {
		if fs[i].EventSeq <= fs[i-1].EventSeq {
			t.Fatalf("event_seq not monotonic at %d", i)
		}
	}
	// pending action recorded for the next persist round
	if len(e.factActs) == 0 || e.factActs[0] != fs[0].ActionID {
		t.Fatalf("covered action not noted: %v", e.factActs)
	}
}

// Deny path: decision(deny+reason) only — no debit/grant/response, cash and
// inventory untouched.
func TestL2StallSellFactsDeny(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	s := New(nil, &logg.Logger{})
	s.EnableFacts("game")
	sess := &session.Session{Tag: "l2deny", CharDBID: 8, Log: &logg.Logger{}}
	e := &aoiEntry{Name: "L2Deny", Sess: sess, EID: 3, WireEID: 3, Cash: 100}
	sh := &stallShop{EID: 9102, Name: "t", Goods: []int{4001}, Buy: map[int]int{4001: 120}}
	registerTestShop(t, 9102, sh)
	s.stallSellToPlayer(sess, e, sh, []byte{0, 0, 1, 0, 0, 0, 0, 0}, 3)
	if e.Cash != 100 || len(e.Inventory) != 0 {
		t.Fatalf("deny must not mutate: cash=%d inv=%d", e.Cash, len(e.Inventory))
	}
	fs := readFacts(t, p)
	if len(fs) != 2 || fs[0].Event != obs.FactPurchaseRequested || fs[1].Event != obs.FactPurchaseDecision {
		t.Fatalf("deny chain wrong: %+v", fs)
	}
	if fs[1].Decision != "deny" || fs[1].Reason != "insufficient_cash" {
		t.Fatalf("deny payload wrong: %+v", fs[1])
	}
	if fs[1].CashBefore != 100 || fs[1].CashAfter != 100 {
		t.Fatalf("deny snapshot wrong: %+v", fs[1])
	}
}

// F3 審計反例: no_item deny must carry the REAL cash/inventory snapshot —
// 真現金 5000 不得序列化成 0，R-PUR-01 不得靠偽造零判 PASS。
func TestL2StallSellFactsNoItemDeny(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	s := New(nil, &logg.Logger{})
	s.EnableFacts("game")
	sess := &session.Session{Tag: "l2noitem", CharDBID: 9, Log: &logg.Logger{}}
	e := &aoiEntry{Name: "L2NoItem", Sess: sess, EID: 4, WireEID: 4, Cash: 5000,
		Inventory: []store.InvSlot{{Page: 0, Pos: 0, ID: 4001, Count: 5}}}
	sh := &stallShop{EID: 9103, Name: "t", Goods: []int{4001}, Buy: map[int]int{4001: 120}}
	registerTestShop(t, 9103, sh)
	// page 0, pos 5 → 沒有這格 → no_item deny
	s.stallSellToPlayer(sess, e, sh, []byte{0, 5, 1, 0, 0, 0, 0, 0}, 4)
	if e.Cash != 5000 || len(e.Inventory) != 1 {
		t.Fatalf("deny must not mutate: cash=%d inv=%d", e.Cash, len(e.Inventory))
	}
	fs := readFacts(t, p)
	if len(fs) != 2 || fs[1].Decision != "deny" || fs[1].Reason != "no_item" {
		t.Fatalf("no_item chain wrong: %+v", fs)
	}
	if fs[1].CashBefore != 5000 || fs[1].CashAfter != 5000 {
		t.Fatalf("F3: no_item deny 偽造零快照: cash %d→%d, want 5000→5000: %+v",
			fs[1].CashBefore, fs[1].CashAfter, fs[1])
	}
	if fs[1].InvLenBefore != 1 || fs[1].InvLenAfter != 1 {
		t.Fatalf("F3: no_item deny inv 快照失真: %d→%d, want 1→1", fs[1].InvLenBefore, fs[1].InvLenAfter)
	}
	if !fs[1].SnapKnown {
		t.Fatalf("F3: no_item deny 必須標記快照在場 (snap_known=true)")
	}
	// 依真實快照 R-PUR-01 判 PASS（不得靠偽造零）
	if v := rules.Check(fs)[rules.R01]; v != rules.Pass {
		t.Fatalf("F3: R-PUR-01 依真實快照應 PASS, got %v", v)
	}
}

// Persist chain: attempted header + one result per table, rows null (the
// store API does not report RowsAffected — unknown ≠ 0), covered actions
// drained by the save.
func TestL2PersistFacts(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	db := filepath.Join(t.TempDir(), "l2per.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	s.EnableFacts("game")
	e, _ := d1SeedEntry(t, st, s, "L2Persist", 1)
	e.factNoteAction("act-x")
	errs := s.persistRoleData(e, "test")
	if errs != 0 {
		t.Fatalf("clean save errs=%d", errs)
	}
	fs := readFacts(t, p)
	if len(fs) == 0 || fs[0].Event != obs.FactPersistAttempted {
		t.Fatalf("first event must be persist_attempted: %+v", fs)
	}
	if len(fs[0].CoveredActions) != 1 || fs[0].CoveredActions[0] != "act-x" {
		t.Fatalf("attempted must carry drained covered actions: %+v", fs[0])
	}
	if len(e.factActs) != 0 {
		t.Fatalf("covered actions must drain after a save: %v", e.factActs)
	}
	// baseline seed emits 12 table writes (pp save off, shortcut empty)
	if len(fs) < 13 {
		t.Fatalf("want ≥13 facts (header + tables), got %d", len(fs))
	}
	for _, f := range fs[1:] {
		if f.Event != obs.FactPersistResult {
			t.Fatalf("unexpected event %s", f.Event)
		}
		if f.Rows != nil {
			t.Fatalf("rows must stay null (unknown ≠ 0): %+v", f)
		}
		if f.SaveID != fs[0].SaveID {
			t.Fatalf("result %s not linked to round %s", f.Target, fs[0].SaveID)
		}
		if !f.OK {
			t.Fatalf("clean save must not fail %s: %s", f.Target, f.Err)
		}
	}
}

// Nil store: store_unavailable with the covered snapshot, never a persist
// round pretending success.
func TestL2NilStoreFacts(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	s := New(nil, &logg.Logger{})
	s.EnableFacts("game")
	e := &aoiEntry{Name: "L2Nil", Sess: &session.Session{Tag: "n1", CharDBID: 42}}
	e.factNoteAction("act-n")
	// D1 (fix-w1): nil store must fail loudly — the old fake-success return 0
	// let roleSaveTick commit the roleSaved fingerprint for a save that never
	// happened.
	if errs := s.persistRoleData(e, "test"); errs == 0 {
		t.Fatalf("nil store must report failure, got errs=0 (fake success)")
	}
	fs := readFacts(t, p)
	if len(fs) != 1 || fs[0].Event != obs.FactStoreUnavailable {
		t.Fatalf("want exactly store_unavailable, got %+v", fs)
	}
	if len(fs[0].CoveredActions) != 1 || fs[0].CoveredActions[0] != "act-n" {
		t.Fatalf("unavailable must snapshot covered actions: %+v", fs[0])
	}
	if len(e.factActs) != 1 {
		t.Fatalf("snapshot must not drain (no save happened): %v", e.factActs)
	}
}

// Trade: one trade_swap per side, refs and cash deltas honest, then each
// side's persist round follows (Store-backed so rounds are real).
// D1 (fix-w1): with no store, roleSaveTick must not commit the roleSaved
// fingerprint — a save that failed must look unsaved so the next tick retries.
func TestNilStoreSaveTickNoFingerprintCommit(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := &aoiEntry{
		Key: worldKey(2, 9), Sess: &session.Session{Tag: "n1", CharDBID: 42},
		EID: 2, WireEID: 2, Name: "NilTick", RoleLoaded: true, Cash: 5,
	}
	s.worldSet(e.Key, e)
	s.roleSaveTick()
	if e.roleSavedN != 0 || e.roleSavedFP != 0 {
		t.Fatalf("nil-store tick must not commit roleSaved fp/n, got n=%d fp=%d", e.roleSavedN, e.roleSavedFP)
	}
}

// D3 (fix-w1): a persist round where writes fail must be marked partially
// saved — the store API has no transaction, so the honest minimum is an
// explicit partial marker plus a non-zero error count (never a fake clean
// save). Injection seam: closing the store fails every write of the round.
func TestPartialSaveMarkedNotFakeSuccess(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	db := filepath.Join(t.TempDir(), "l2part.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	s.EnableFacts("game")
	e, _ := d1SeedEntry(t, st, s, "L2Partial", 1)
	st.Close() // failure injection: the store API has no per-table fault seam
	if errs := s.persistRoleData(e, "test"); errs == 0 {
		t.Fatalf("failed save round must report errors, got 0")
	}
	fs := readFacts(t, p)
	var partial *obs.Fact
	for i := range fs {
		if fs[i].Event == obs.FactPersistPartial {
			partial = &fs[i]
		}
	}
	if partial == nil {
		t.Fatalf("failed round must emit partially_saved, got %+v", fs)
	}
	if partial.OK {
		t.Fatalf("partially_saved must be ok=false: %+v", partial)
	}
	if partial.Total == 0 || partial.Count >= partial.Total {
		t.Fatalf("partial counters dishonest: saved=%d total=%d", partial.Count, partial.Total)
	}
}

func TestL2TradeSwapFacts(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	db := filepath.Join(t.TempDir(), "l2tr.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	s.EnableFacts("game")
	ea, _ := d1SeedEntry(t, st, s, "L2TradeA", 1)
	eb, _ := d1SeedEntry(t, st, s, "L2TradeB", 2)
	eb.EID, eb.WireEID = 3, 3 // d1SeedEntry hardcodes EID 2 — give B its own
	s.worldSet(eb.Key, eb)
	ea.Cash, eb.Cash = 100, 300
	ts := &tradeSession{AEID: int32(ea.EID), BEID: int32(eb.EID), BCash: 40, ACash: 0}
	s.tradeExecuteSwap(ts)
	if ea.Cash != 140 || eb.Cash != 260 {
		t.Fatalf("swap math broken: a=%d b=%d", ea.Cash, eb.Cash)
	}
	fs := readFacts(t, p)
	var swaps, rounds []obs.Fact
	for _, f := range fs {
		switch f.Event {
		case obs.FactTradeSwap:
			swaps = append(swaps, f)
		case obs.FactPersistAttempted:
			rounds = append(rounds, f)
		}
	}
	if len(swaps) != 2 || len(rounds) < 2 {
		t.Fatalf("want 2 swaps + ≥2 rounds, got %+v", fs)
	}
	if swaps[0].Side != "a" || swaps[0].DeltaCash != 40 || swaps[0].CounterpartRef == "" {
		t.Fatalf("side a payload wrong: %+v", swaps[0])
	}
	if swaps[1].Side != "b" || swaps[1].DeltaCash != -40 {
		t.Fatalf("side b payload wrong: %+v", swaps[1])
	}
	if swaps[0].TradeID != swaps[1].TradeID {
		t.Fatalf("sides must share the trade id: %+v vs %+v", swaps[0], swaps[1])
	}
}


// D4 (fix-w1): tradeExecuteSwap must not swallow the persist results — when a
// side's save fails after items/cash already moved, that must surface as one
// trade_persist_failed per failing side (R-PUR-08 pair input).
func TestTradeSwapPersistFailureReported(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	db := filepath.Join(t.TempDir(), "l2trf.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	s.EnableFacts("game")
	ea, _ := d1SeedEntry(t, st, s, "L2TradeFA", 1)
	eb, _ := d1SeedEntry(t, st, s, "L2TradeFB", 2)
	eb.EID, eb.WireEID = 3, 3
	s.worldSet(eb.Key, eb)
	ea.Cash, eb.Cash = 100, 300
	st.Close() // both persist rounds fail after the swap mutated state
	ts := &tradeSession{AEID: int32(ea.EID), BEID: int32(eb.EID), BCash: 40, ACash: 0}
	s.tradeExecuteSwap(ts)
	fs := readFacts(t, p)
	sides := map[string]bool{}
	for _, f := range fs {
		if f.Event == obs.FactTradePersistFailed {
			sides[f.Side] = true
		}
	}
	if !sides["a"] || !sides["b"] {
		t.Fatalf("trade persist failure must be reported for both sides, got %+v", fs)
	}
}

// D5 (fix-w1): the same 0x84 request re-sent in a burst must not double-charge
// — the deterministic attempt id (session|item|page|pos|count) marks the
// retry, so a second identical debit inside the dedup window is refused.
func TestStallSellDuplicateResendNoDoubleDebit(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	db := filepath.Join(t.TempDir(), "l2dup.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	s.EnableFacts("game")
	sess := &session.Session{Tag: "l2dup", CharDBID: 7, Log: &logg.Logger{}}
	e := &aoiEntry{Name: "L2Dup", Sess: sess, EID: 2, WireEID: 2, Cash: 5000}
	sh := &stallShop{EID: 9102, Name: "t", Goods: []int{4001}, Buy: map[int]int{4001: 120}}
	registerTestShop(t, 9102, sh)
	s.stallSellToPlayer(sess, e, sh, []byte{0, 0, 1, 0, 0, 0, 0, 0}, 2)
	s.stallSellToPlayer(sess, e, sh, []byte{0, 0, 1, 0, 0, 0, 0, 0}, 2) // resend
	if e.Cash != 4880 {
		t.Fatalf("duplicate resend must not double-debit: cash=%d want 4880", e.Cash)
	}
	if len(e.Inventory) != 1 {
		t.Fatalf("duplicate resend must not double-grant: inv=%d", len(e.Inventory))
	}
	fs := readFacts(t, p)
	debits := 0
	for _, f := range fs {
		if f.Event == obs.FactCurrencyDebited {
			debits++
		}
	}
	if debits != 1 {
		t.Fatalf("want exactly 1 debit, got %d", debits)
	}
}

// D6 (fix-w1): the legacy direct-grant shopBuy path must charge like the main
// stall path — price from the shop's Buy table, insufficient cash denied, a
// grant only ever paired with a debit under the same action.
func TestShopBuyChargesLikeMainPath(t *testing.T) {
	p := filepath.Join(t.TempDir(), "facts.jsonl")
	t.Setenv("TW2_FACTS_FILE", p)
	s := New(nil, &logg.Logger{}) // shopBuy never persists; no store needed
	s.EnableFacts("game")
	sess := &session.Session{Tag: "l2shop", CharDBID: 7, Log: &logg.Logger{}}
	e := &aoiEntry{Name: "L2Shop", Sess: sess, EID: 2, WireEID: 2, Cash: 5000}
	sh := &stallShop{EID: 9103, PlaceID: 410, Name: "t", Goods: []int{4001}, Buy: map[int]int{4001: 120}}
	registerTestShop(t, 9103, sh)
	stallShopsMu.Lock()
	stallByPlace[410] = 9103
	stallShopsMu.Unlock()
	t.Cleanup(func() {
		stallShopsMu.Lock()
		delete(stallByPlace, 410)
		stallShopsMu.Unlock()
	})
	// afford: 5000 - 120 = 4880 (golden price flow)
	s.shopBuy(sess, e, 410, 4001)
	if e.Cash != 4880 {
		t.Fatalf("legacy shopBuy must debit: cash=%d want 4880", e.Cash)
	}
	if len(e.Inventory) != 1 {
		t.Fatalf("item must be granted: inv=%d", len(e.Inventory))
	}
	// cannot afford: state unchanged
	e2 := &aoiEntry{Name: "L2Shop2", Sess: sess, EID: 5, WireEID: 5, Cash: 100}
	s.shopBuy(sess, e2, 410, 4001)
	if e2.Cash != 100 || len(e2.Inventory) != 0 {
		t.Fatalf("insufficient cash must deny unchanged: cash=%d inv=%d", e2.Cash, len(e2.Inventory))
	}
	fs := readFacts(t, p)
	debits, denies, accepts := 0, 0, 0
	for _, f := range fs {
		switch {
		case f.Event == obs.FactCurrencyDebited:
			debits++
		case f.Event == obs.FactPurchaseDecision && f.Decision == "deny":
			denies++
		case f.Event == obs.FactPurchaseDecision && f.Decision == "accept":
			accepts++
		}
	}
	if debits != 1 || accepts != 1 || denies < 1 {
		t.Fatalf("want 1 accept+debit and >=1 deny, got accept=%d debit=%d deny=%d", accepts, debits, denies)
	}
}

// obs-l2 cluster wiring: EnableFacts on the services the cluster actually
// launches (gate / map-<space>) must land business facts in TW2_FACTS_FILE,
// and a second EnableFacts call must not truncate/rotate the sink.
func TestL2EnableFactsClusterServicesWriteFacts(t *testing.T) {
	cases := []struct {
		svc string
		eid uint32
		tag string
	}{{"gate", 9103, "l2gate"}, {"map-1", 9104, "l2map"}}
	for _, tc := range cases {
		t.Run(tc.svc, func(t *testing.T) {
			p := filepath.Join(t.TempDir(), "facts.jsonl")
			t.Setenv("TW2_FACTS_FILE", p)
			s := New(nil, &logg.Logger{})
			s.EnableFacts(tc.svc)
			s.EnableFacts(tc.svc) // idempotent: same sink, no reopen
			sess := &session.Session{Tag: tc.tag, CharDBID: 11, Log: &logg.Logger{}}
			e := &aoiEntry{Name: "L2" + tc.svc, Sess: sess, EID: int(tc.eid), WireEID: int(tc.eid), Cash: 5000}
			sh := &stallShop{EID: tc.eid, Name: "t", Goods: []int{4001}, Buy: map[int]int{4001: 120}}
			registerTestShop(t, tc.eid, sh)
			s.stallSellToPlayer(sess, e, sh, []byte{0, 0, 1, 0, 0, 0, 0, 0}, tc.eid)
			fs := readFacts(t, p)
			if len(fs) == 0 {
				t.Fatalf("%s: no business fact written to TW2_FACTS_FILE", tc.svc)
			}
			if fs[0].Event != obs.FactPurchaseRequested || fs[0].SessionID != tc.tag {
				t.Fatalf("%s: first fact wrong: %+v", tc.svc, fs[0])
			}
			// second emit after the duplicate EnableFacts call still appends
			s.factEmit(s.factCtx(sess, e, "act-x", "", obs.FactResponseSent))
			fs2 := readFacts(t, p)
			if len(fs2) != len(fs)+1 {
				t.Fatalf("%s: duplicate EnableFacts broke the sink: %d -> %d lines", tc.svc, len(fs), len(fs2))
			}
		})
	}
}
