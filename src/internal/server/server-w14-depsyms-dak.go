package server

import (
	"bytes"
	"time"

	"tx2/internal/config"
)

// W14 dep-syms（feat/dep-syms）：R3b/W12 池稿引用嘅缺口符號 ＋ 8 條 dakBidBook
// 真缺漏（coverage-miss.tsv）。型定義語義照 pool 稿（re/drafts-pool-20261221/
// config--DakBidSettled.go、/tmp/qwen-round3/server--__*dakBidBook*.go）＋ ORIG
// decompiled 對照（extract/decompiled/server--__*dakBidBook.*.c）；呼叫面照
// master 現有 config API 改寫（config_impl.go:664/770/776/801/817）。

// ---- 型（ORIG 對照：incomeLocked.c elem 32B；corpusAmounts.c g_c42360；
//         corpusLocked.c g_c798c0；dakBidRows.c elem 40B stride）----

// dakBidEntry：corpus/bid ledger 條目（pool config--DakBidSettled.go dakBidSlot 形
// ＋ corpusAmounts 嘅 amount 欄）。
type dakBidEntry struct {
	settledAt      int64  // pool config--DakBidSettled.go：ORIG slot 結算戳
	settleDeadline int64  // 同上
	amount         uint64 // corpusAmounts/corpus 金額（decompile elem+0x00）
	qty            int64  // submitStationFee：prev.qty 讀取面
}

// dakBidRecord：corpusID 名下已結算競拍紀錄（corpusLocked.c；map[int64]map[int64] 值）。
type dakBidRecord struct {
	corpusID  int64
	bidID     int64
	settledAt int64
}

// dakIncomeRow：incomeLocked.c decompile elem 32B（offset 0x00/0x08/0x10/0x18）。
type dakIncomeRow struct {
	anchorDays int64
	remainDays int64
	ownerID    int64
	ts         int64
}

// dakIncomeKey：incomeLocked.c g_c57500 map key 16B（remainDays+anchorDays）。
type dakIncomeKey struct {
	remainDays int64
	anchorDays int64
}

// bidKey：submitStationFee 競拍 key（v33/v34/v37 三 word：string+int64+int64）。
type bidKey struct {
	stationID string
	runAt     int64
	qty       int64
}

// dakBidRow：dakBidRows.c elem 40B（idx*40 stride、5 word）；欄位對映低置信，先帶 idx/phase。
type dakBidRow struct {
	idx   int64
	phase int64
	a, b  int64
	at    int64
}

// ---- 種子槽（seedSlotForTest 稿引用）----

// g_dakSeedSlots：ORIG 0x9d07a0 面嘅全域 seed map；key = book id。
var g_dakSeedSlots = map[uint64]func(){}

// seedDakSlot：ORIG 無獨立符號（seedSlotForTest.func1 內聯呼叫面），語義未還原；
// 先以 no-op 頂住呼叫面，還原後補實。
func seedDakSlot(slotID, a, c, d uint64) {
	_, _, _, _ = slotID, a, c, d
}

// ---- persist / winner glue（稿呼叫面需要，15 條清單外）----

// dakPersistHook：ORIG dakBidBook 直連 store；Go 側 store 喺 Server 上，
// 由 Server.dakLoadOnce 注入。nil = 未接 store（persist 略過）。
var dakPersistHook func(bidKey) error

// persistBidLocked：ORIG (*dakBidBook).persistBidLocked 面（addFee/submitStationFee 呼叫）。
func (b *dakBidBook) persistBidLocked(key bidKey) error {
	if dakPersistHook == nil {
		return nil
	}
	return dakPersistHook(key)
}

// winnerLockedName：ORIG corpusLocked 對 winnerLocked 嘅 1-arg (bidID) 呼叫形；
// master 現形 winnerLocked(num,slot,outset) dakBidSlot。bidID→winner 對映未還原，
// 以 winners ledger 頂住（dakBidBook.winners）。
func (b *dakBidBook) winnerLockedName(bidID int64) string {
	return b.winners[bidID]
}

// ---- 8 條 dakBidBook 真缺漏 ----

// addFee 對應 ORIG (*dakBidBook).addFee @0x9c5c60：fee<=0 直接返；鎖內喺 bids
// ledger 累加 amount（ORIG mapaccess2 命中先做），再 persistBidLocked。
func (b *dakBidBook) addFee(key bidKey, fee int64) {
	if fee <= 0 {
		return
	}
	b.mu.Lock()
	defer b.mu.Unlock()
	e, ok := b.bids[key]
	if !ok {
		return // ORIG mapaccess2 miss 分支：唔加唔 persist
	}
	e.amount += uint64(fee)
	b.bids[key] = e
	_ = b.persistBidLocked(key) // ORIG persistBidLocked 無錯誤分支
}

// dakBidRows 對應 ORIG (*dakBidBook).dakBidRows @0x9c8760：DakDayStart 起日、
// 鎖內 pruneLocked，之後掃 3 個 phase window（ORIG makeslice cap 3、elem stride
// 0x20）逐個 DakBidPhase 分類；phase==1（OFFER）跳過 slots 讀取。row 欄位對映
// 低置信（decompile 5 word），先帶 idx/phase。
func (b *dakBidBook) dakBidRows(now time.Time) []dakBidRow {
	rows := make([]dakBidRow, 0, 3) // ORIG makeslice(&g_c983a0, 0, 3)
	day := config.DakDayStart(now, 0).Unix()
	// master pruneLocked（server_dak.go:256）自帶 b.mu.Lock，唔可以持鎖入去（會死鎖）
	b.pruneLocked(day)
	b.mu.Lock()
	defer b.mu.Unlock()
	for i := 1; i <= 3; i++ { // ORIG 3 個 window（stride 0x20）
		w := config.DakPhaseWindowOf(i)
		phase := config.DakBidPhase(w.Start, w.End, now)
		if phase != 1 { // ORIG: phase!=1 先 mapaccess1(b.slots, …)；slot 值→row 欄位對映未還原
			_ = b.slots
		}
		rows = append(rows, dakBidRow{idx: int64(i), phase: int64(phase)})
	}
	return rows
}

// corpusLocked（pool 稿 server--__*dakBidBookorpusLocked.go，master config API 改寫）：
// 回 corpusID 名下已結算、贏家唔係 wantWinner 嘅競拍紀錄。ORIG map 迭代順序不保證。
func (b *dakBidBook) corpusLocked(corpusID int64, wantWinner string) []dakBidRecord {
	inner := b.corpuses[corpusID]
	if len(inner) == 0 {
		return nil
	}
	out := make([]dakBidRecord, 0, len(inner))
	for _, r := range inner {
		if r.corpusID != corpusID || r.settledAt <= 0 {
			continue
		}
		if !config.DakBidSettled(time.Unix(r.settledAt, 0)) { // shortcut: ORIG 多參形(v35,0,ts+off,clk)，master 形 (t)
			continue
		}
		if w := b.winnerLockedName(r.bidID); w != wantWinner { // ORIG winnerLocked(bidID) 1-arg 呼叫形
			out = append(out, r)
		}
	}
	return out
}

// corpusAmounts（pool 稿；intra-batch corpusLocked() 0-arg 呼叫照 ORIG 改寫：
// corpusAmounts.c 直接掃 b.corpus slice，唔經 corpusLocked）。
func (b *dakBidBook) corpusAmounts() []uint64 {
	b.mu.Lock()
	defer b.mu.Unlock()

	amounts := make([]uint64, 0, len(b.corpus))
	for i := range b.corpus {
		amounts = append(amounts, b.corpus[i].amount)
	}
	return amounts
}

// incomeCells（pool 稿，ORIG 形：7參轉傳 incomeLocked、取首返回；incomeCells.c）。
func (b *dakBidBook) incomeCells(key string, owner []byte, ownerID int64, ownerFlag bool, a, c, d int64) uint64 {
	b.mu.Lock()
	defer b.mu.Unlock()
	cells, _, _ := b.incomeLocked(key, owner, ownerID, ownerFlag, a, c, d)
	return cells
}

// incomeLocked（pool 稿，ORIG 形 7參3返：incomeCells.c 收 7 參轉傳、讀 3 返回 regs；
// master config API 改寫）。呼叫端必須已持有 b.mu（Locked 後綴慣例）。
func (b *dakBidBook) incomeLocked(key string, owner []byte, ownerID int64, ownerFlag bool, a, c, d int64) (cells uint64, total int64, rows []dakIncomeRow) {
	rows = make([]dakIncomeRow, 0, 8)
	seen := make(map[dakIncomeKey]struct{})
	now := config.DakNow()
	anchors := b.roundAnchorDays
	if len(anchors) == 0 {
		anchors = []int64{0, 1, 2} // ORIG g_13e36f0 3 個 anchor
	}
	_, _, _ = a, c, d // shortcut: ORIG fastride/除數參數未還原（0xe7791f700/0xdd7b17f80）
	for _, anchorDays := range anchors {
		for slot := 0; slot <= 8; slot++ { // ORIG 9 個 slot
			anchor := config.DakRoundAnchorDaysAgo(now, int(anchorDays))
			if !config.DakInWindow(anchor, config.DakPhaseWindowOf(5)) { // ORIG kind=5 = INCOME phase
				continue
			}
			if _, ok := b.claimed[key]; !ok { // ORIG mapaccess1 g_c5b940
				continue
			}
			if !bytes.Equal(owner, b.owner) || ownerID <= 0 || ownerFlag {
				continue
			}
			remain := int64(config.DakIncomeRemainDays(anchor)) // shortcut: ORIG 7-arg 形，master 形 (now)
			if remain < 1 || remain > 7 {
				continue
			}
			k := dakIncomeKey{remainDays: remain, anchorDays: anchorDays}
			if _, dup := seen[k]; dup {
				continue
			}
			seen[k] = struct{}{}
			cells++
			total += remain
			rows = append(rows, dakIncomeRow{
				anchorDays: anchorDays,
				remainDays: remain,
				ownerID:    ownerID,
				ts:         anchor.Unix(), // ORIG ts = x - 0xe7791f700（epoch offset）
			})
		}
	}
	return cells, total, rows
}

// seedSlotForTest（pool 稿 verbatim）：喺 book lock 保護下將 slot 註冊入全域 seed map。
// 對照 ORIG 0x9d07a0：lockSlow 分支 = sync.Mutex 快速/慢速路徑；defer 旗號 = mu.Unlock()。
func (b *dakBidBook) seedSlotForTest(slotID uint64, a, c, d uint64) {
	b.mu.Lock()
	defer b.mu.Unlock()
	g_dakSeedSlots[b.id] = func() { seedDakSlot(slotID, a, c, d) }
}

// submitStationFee（pool 稿，master config API 改寫）。
func (b *dakBidBook) submitStationFee(stationID string, qty int64) bool {
	if qty <= 0 {
		return false
	}
	// shortcut: ORIG DakRunAt 回 (runAt, ok)（decompile 4 return regs）；master 形
	// DakRunAt(t, hhmm) time.Time，未解析時回 t——ok 面暫失，還原後補。
	runAt := config.DakRunAt(config.DakNow(), stationID)
	b.mu.Lock()
	defer b.mu.Unlock()

	key := bidKey{stationID: stationID, runAt: runAt.Unix()} // map key 佈局照 v33/v34/v37 三個 word
	prev, hasPrev := b.bids[key]
	if !hasPrev || prev.qty == 0 {
		return false
	}
	key.qty += qty
	b.bids[key] = prev
	if err := b.persistBidLocked(key); err != nil { // store facade：ORIG 無分支；hook 未接時必 nil
		return false
	}
	return true
}
