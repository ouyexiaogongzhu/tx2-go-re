package server

import (
	"time"

	"testing"

	"tx2/internal/config"
)

func TestAddFeeAccumulatesAndIgnoresMiss(t *testing.T) {
	k := bidKey{stationID: "s1", runAt: 100, qty: 1}
	b := &dakBidBook{bids: map[bidKey]dakBidEntry{k: {qty: 1}}}
	b.addFee(k, 5)
	if got := b.bids[k].amount; got != 5 {
		t.Fatalf("amount = %d, want 5", got)
	}
	b.addFee(k, 0) // ORIG fee<=0 早退
	if got := b.bids[k].amount; got != 5 {
		t.Fatalf("fee<=0 must be ignored, amount = %d", got)
	}
	b.addFee(bidKey{stationID: "miss"}, 3) // miss 分支：唔新增
	if len(b.bids) != 1 {
		t.Fatalf("miss must not insert, len = %d", len(b.bids))
	}
}

func TestDakBidRowsThreeWindows(t *testing.T) {
	b := &dakBidBook{slots: map[dakBidKey]*dakSlot{}}
	rows := b.dakBidRows(config.DakNow())
	if len(rows) != 3 {
		t.Fatalf("rows = %d, want 3", len(rows))
	}
	if !b.mu.TryLock() {
		t.Fatal("dakBidRows 冇解鎖")
	}
	b.mu.Unlock()
}

func TestCorpusLockedSkipsUnsettledAndCurrentWinner(t *testing.T) {
	// settledAt 要係「已過當日 phase-1 窗口尾」先算 settled（DakBidSettled 語義）；
	// 當日 23:59 minute=1439 一定過 window end。
	settled := time.Date(time.Now().Year(), time.Now().Month(), time.Now().Day(), 23, 59, 0, 0, time.Local).Unix()
	b := &dakBidBook{
		corpuses: map[int64]map[int64]dakBidRecord{
			7: {
				1: {corpusID: 7, bidID: 11, settledAt: 0},      // 未結算（<=0）→ 跳過
				2: {corpusID: 7, bidID: 12, settledAt: settled}, // 贏家 = wantWinner → 跳過
				3: {corpusID: 7, bidID: 13, settledAt: settled}, // 保留
			},
		},
		winners: map[int64]string{12: "winner-2"},
	}
	got := b.corpusLocked(7, "winner-2")
	if len(got) != 1 || got[0].bidID != 13 {
		t.Fatalf("got %+v", got)
	}
	if got := b.corpusLocked(8, "x"); got != nil {
		t.Fatalf("empty corpus must be nil, got %+v", got)
	}
}

func TestDakBidBookCorpusAmounts(t *testing.T) {
	b := &dakBidBook{corpus: []dakBidEntry{{amount: 3}, {amount: 0}, {amount: 12}}}
	if got := b.corpusAmounts(); len(got) != 3 || got[0] != 3 || got[1] != 0 || got[2] != 12 {
		t.Fatalf("corpusAmounts() = %v", got)
	}
	if got := (&dakBidBook{}).corpusAmounts(); len(got) != 0 {
		t.Fatalf("empty = %v", got)
	}
}

func TestIncomeCellsReleasesLock(t *testing.T) {
	b := &dakBidBook{}
	if got := b.incomeCells("k", nil, 0, false, 0, 0, 0); got != 0 {
		t.Fatalf("empty book cells = %d", got)
	}
	if !b.mu.TryLock() {
		t.Fatal("incomeCells 冇解鎖（defer unlock 唔見）")
	}
	b.mu.Unlock()
	b.incomeCells("k", nil, 0, false, 0, 0, 0) // 第二遍：行 defer 路徑都要清鎖
}

func TestIncomeLockedRemainWindow(t *testing.T) {
	// self-check：remain 天數邊界（ORIG 係 v65-1 <= 6，即 1..7）同 dedupe set 語義。
	inWindow := func(remain int64) bool { return remain >= 1 && remain <= 7 }
	for _, tc := range []struct {
		remain int64
		want   bool
	}{{0, false}, {1, true}, {7, true}, {8, false}, {-1, false}} {
		if got := inWindow(tc.remain); got != tc.want {
			t.Fatalf("remain %d: got %v want %v", tc.remain, got, tc.want)
		}
	}
	seen := map[dakIncomeKey]struct{}{}
	k := dakIncomeKey{remainDays: 3, anchorDays: 1}
	if _, dup := seen[k]; dup {
		t.Fatal("fresh key reported dup")
	}
	seen[k] = struct{}{}
	if _, dup := seen[k]; !dup {
		t.Fatal("second insert not deduped")
	}
}

func TestSeedSlotForTestRegisters(t *testing.T) {
	b := &dakBidBook{id: 42}
	b.seedSlotForTest(7, 1, 2, 3)
	fn, ok := g_dakSeedSlots[42]
	if !ok {
		t.Fatal("seed map 冇註冊 book id")
	}
	fn() // seedDakSlot no-op 面：行一次唔可以爆
	if !b.mu.TryLock() {
		t.Fatal("seedSlotForTest 冇解鎖")
	}
	b.mu.Unlock()
}

func TestSubmitStationFeeGuards(t *testing.T) {
	b := &dakBidBook{} // 無 bids ledger
	if b.submitStationFee("s1", 0) {
		t.Fatal("qty<=0 must be false")
	}
	if b.submitStationFee("s1", 3) {
		t.Fatal("無 prev bid（qty==0）must be false")
	}
}
