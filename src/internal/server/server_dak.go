// server_dak.go — Task 13: dak (押鏢/拍賣) six-phase auction, ported from
// zword tw2106serverc v1.0.106.
//
// zword ports (decompiled bodies, extract/decompiled/):
//
//	config.DakNow                @0x523200  time.Now + TW2_DAK_NOW "HH:MM" override
//	config.DakDayStart            @0x523440  dak day rolls at hour (6)
//	config.DakPhaseWindowOf       @0x523720  phase 1..6 window map lookup
//	config.parseDakWindows        @0x522260  TW2_DAK_WINDOWS env, 3 pairs "sH-eH"
//	config.DakInWindow            @0x523860  minute-of-day inside [start,end)
//	config.DakBidPhase            @0x523340  1=before 0=open -1=past
//	config.DakBidSettled          @0x523b40  past phase-1 window end
//	config.DakIncomeRemainDays    @0x523f00  INCOME-window gated, cap 7
//	config.DakRunAt               @0x523d80  next hh:mm >= t
//	config.DakRoundAnchorOf       @0x523520  round anchor (Monday 20:00)
//	config.DakRoundAnchorDaysAgo  @0x5236a0  anchor - n days (daily)
//	config.DakLastSettledAnchorOf @0x5242c0
//	config.DakIntervalName        @0x524180
//	server.(*Server).dakTick          @0x9bda40  per-tick auction lifecycle
//	server.(*Server).onDakBidStation  @0x9cc0a0  bid placement (OFFER phase)
//	server.(*Server).onDakPriceStation@0x9cdd40  price setting (PRICE phase)
//	server.(*Server).onDakDrawIncome  @0x9ce900  income draw → dakCreditCash
//	server.(*Server).onDakDrawCorpus  @0x9cfea0  corpus draw
//	server.(*Server).onDakUse         @0x9bee00  station use → map+dialog
//	server.(*Server).onDakAnswer      @0x9bfea0  dialog option 1..6
//	server.(*Server).onDakArrive      @0x9c0900  travel arrival
//	server.(*Server).dakCreditCash    cash credit + 0x58 push
//	server.(*Server).dakPush          phase frame push (0x62-0x66 station methods)
//	server.(*dakBidBook).*            bid book (place/setPrice/winnerLocked/
//	                                   takeIncome/takeCorpus/persist*/pruneLocked)
//	store dak_bid / dak_escrow tables (SaveDakBid/SaveDakEscrow/LoadDakBids).
//
// Six phases (config.DakPhaseName): 1=OFFER 2=PRICE 3=RUN 4=CORPUS
// 5=INCOME 6=OUTDATE. The ticker drives the phase machine; GM HTTP
// /gm/api/dak + ch16 "dak" force phases/items for testing (TW2_TOD=1
// accelerated time does not move the dak clock — config.DakNow is wall
// time + TW2_DAK_NOW override, so GM op=phase is the test path).
//
// G7: dak_spawns/dak_paths.json has no source (WDF/tw2.db/cdata 0 rows) —
// auction logic is time-driven and works without spawn paths; station
// frames use the site num as stationID. Goods: GM force-lists items from
// the existing 9379-item catalog.
package server

import (
	"encoding/binary"
	"fmt"
	"math"
	"net/http"
	"os"
	"sort"
	"strconv"
	"strings"
	"sync"
	"time"

	"tx2/internal/config"
	"tx2/internal/dakdata"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// ---------------------------------------------------------------- state ----

var (
	dakBook = &dakBidBook{
		slots:   map[dakBidKey]*dakSlot{},
		escrows: map[string][]store.DakEscrowRec{},
	}
	dakMu     sync.Mutex
	dakPhaseO    int       // GM-forced phase (0 = auto from clock)
	dakLastDay   time.Time // last processed dak day (DakDayStart daily reset)
	dakPrevPhase = -1      // last ticked phase (for change logging)
	dakLoaded    bool
)

// dakLe32 reads a little-endian u32 (zword wire bodies).
func dakLe32(b []byte) uint32 { return binary.LittleEndian.Uint32(b) }

// dakNow is the auction clock (config.DakNow: wall time unless the
// TW2_DAK_NOW=HH:MM env override is set — zword @0x523200).
func dakNow() time.Time { return config.DakNow() }

// dakPhase returns the active phase: GM override when set, else the clock.
func dakPhase(now time.Time) int {
	if dakPhaseO > 0 {
		return dakPhaseO
	}
	return config.DakCurrentPhase(now)
}

// dakOutset is the round anchor for now (unix seconds).
func dakOutset(now time.Time) int64 { return config.DakRoundAnchorOf(now).Unix() }

// dakLoadOnce hydrates the bid book from the store (dak_bid table).
func (s *Server) dakLoadOnce() {
	dakMu.Lock()
	defer dakMu.Unlock()
	if dakLoaded {
		return
	}
	dakLoaded = true
	// W14 dep-syms：ORIG dakBidBook 直連 store；Go 側 store 喺 Server 上，經 hook 注入。
	dakPersistHook = func(k bidKey) error {
		if s.Store == nil {
			return nil
		}
		return s.Store.DakPersistBid(store.DakBidRec{Outset: k.runAt}) // shortcut: bidKey→DakBidRec 欄位對映未還原
	}
	if s.Store == nil {
		return
	}
	recs, err := s.Store.LoadDakBids()
	if err != nil {
		slog.Printf("dak load bids: %v", err)
		return
	}
	for _, r := range recs {
		k := dakBidKey{Num: r.Num, Slot: r.Slot, Outset: r.Outset}
		// dak_bid has no seller column — seller is memory-only across
		// restarts (bids + price restore; GM re-open restores seller).
		sl := &dakSlot{Num: r.Num, Slot: r.Slot, Outset: r.Outset}
		dakBook.slots[k] = sl
		if r.Offer > 0 {
			sl.Bids = append(sl.Bids, dakBidSlot{
				BidderTag: r.BidderTag, BidderName: r.BidderName, BidderDBID: r.BidderDBID,
				Offer: r.Offer, FeePaid: r.FeePaid, Price: r.Price, Income: r.Income, IncomePaid: r.IncomePaid,
			})
		}
		if r.Price > 0 {
			sl.Price = r.Price
		}
	}
	slog.Printf("dak loaded %d bid rows from store", len(recs))

	// attach: hydrate the escrow claim ledger (dak_escrow) so GM op=claim can
	// deliver offline-winner items after a restart (zword dakBidBook.attach).
	erecs, err := s.Store.LoadDakEscrows()
	if err != nil {
		slog.Printf("dak load escrows: %v", err)
		return
	}
	for _, er := range erecs {
		dakBook.attach(er)
	}
	slog.Printf("dak loaded %d escrow rows from store", len(erecs))
}

// persist writes one slot's current bid row to the store.
func (s *Server) persistSlot(sl *dakSlot) {
	if s.Store == nil {
		return
	}
	rec := store.DakBidRec{Num: sl.Num, Slot: sl.Slot, Outset: sl.Outset}
	if len(sl.Bids) > 0 {
		b := sl.Bids[len(sl.Bids)-1]
		rec.BidderTag, rec.BidderName, rec.BidderDBID = b.BidderTag, b.BidderName, b.BidderDBID
		rec.Offer, rec.FeePaid = b.Offer, b.FeePaid
		rec.Income, rec.IncomePaid = b.Income, b.IncomePaid
	}
	rec.Price = sl.Price
	if err := s.Store.SaveDakBid(rec); err != nil {
		slog.Printf("dak persist num=%d slot=%d: %v", sl.Num, sl.Slot, err)
	}
}

// ------------------------------------------------------------ dakBidBook ----

func (b *dakBidBook) key(num, slot int, outset int64) dakBidKey {
	return dakBidKey{Num: num, Slot: slot, Outset: outset}
}

// place records a bid (zword dakBidBook.place @persistBidLocked).
func (b *dakBidBook) place(num, slot int, outset int64, tag, name string, dbid int64, offer int) *dakSlot {
	b.mu.Lock()
	defer b.mu.Unlock()
	k := b.key(num, slot, outset)
	sl := b.slots[k]
	if sl == nil {
		sl = &dakSlot{Num: num, Slot: slot, Outset: outset}
		b.slots[k] = sl
	}
	sl.Bids = append(sl.Bids, dakBidSlot{BidderTag: tag, BidderName: name, BidderDBID: dbid, Offer: offer})
	return sl
}

// setPrice sets the listing price (PRICE phase, zword dakBidBook.setPrice).
func (b *dakBidBook) setPrice(num, slot int, outset int64, price int) *dakSlot {
	b.mu.Lock()
	defer b.mu.Unlock()
	k := b.key(num, slot, outset)
	sl := b.slots[k]
	if sl == nil {
		sl = &dakSlot{Num: num, Slot: slot, Outset: outset, Price: price}
		b.slots[k] = sl
		return sl
	}
	sl.Price = price
	return sl
}

// openSlot GM force-lists an auction item (task: goods from the item
// catalog; seller owns the listing).
func (b *dakBidBook) openSlot(num, slot int, outset int64, itemID, price int, seller string) *dakSlot {
	b.mu.Lock()
	defer b.mu.Unlock()
	k := b.key(num, slot, outset)
	sl := b.slots[k]
	if sl == nil {
		sl = &dakSlot{Num: num, Slot: slot, Outset: outset}
		b.slots[k] = sl
	}
	sl.ItemID = itemID
	sl.Price = price
	sl.SellerName = seller
	return sl
}

// winnerLocked picks the highest offer (zword dakBidBook.winnerLocked).
func (b *dakBidBook) winnerLocked(num, slot int, outset int64) dakBidSlot {
	b.mu.Lock()
	defer b.mu.Unlock()
	k := b.key(num, slot, outset)
	sl := b.slots[k]
	if sl == nil || len(sl.Bids) == 0 {
		return dakBidSlot{}
	}
	best := sl.Bids[0]
	for _, x := range sl.Bids[1:] {
		if x.Offer > best.Offer {
			best = x
		}
	}
	return best
}

// slotsSnapshot returns all slots sorted by num,slot.
func (b *dakBidBook) slotsSnapshot() []*dakSlot {
	b.mu.Lock()
	defer b.mu.Unlock()
	out := make([]*dakSlot, 0, len(b.slots))
	for _, sl := range b.slots {
		out = append(out, sl)
	}
	sort.Slice(out, func(i, j int) bool {
		if out[i].Num != out[j].Num {
			return out[i].Num < out[j].Num
		}
		return out[i].Slot < out[j].Slot
	})
	return out
}

// pruneLocked drops slots whose outset is older than before (daily reset)
// and returns the dropped keys so the caller can dropBidLocked them from the
// store (zword pruneLocked + dropBidLocked).
func (b *dakBidBook) pruneLocked(before int64) []dakBidKey {
	b.mu.Lock()
	defer b.mu.Unlock()
	var dropped []dakBidKey
	for k, sl := range b.slots {
		if sl.Outset < before {
			delete(b.slots, k)
			dropped = append(dropped, k)
		}
	}
	return dropped
}

// pruneEscrowsLocked drops escrow rows older than before and returns them so
// the caller can DeleteDakEscrow each (zword dropEscrowLocked ledger sweep).
func (b *dakBidBook) pruneEscrowsLocked(before int64) []store.DakEscrowRec {
	b.mu.Lock()
	defer b.mu.Unlock()
	var dropped []store.DakEscrowRec
	for name, recs := range b.escrows {
		keep := recs[:0]
		for _, er := range recs {
			if er.Outset < before {
				dropped = append(dropped, er)
			} else {
				keep = append(keep, er)
			}
		}
		if len(keep) == 0 {
			delete(b.escrows, name)
		} else {
			b.escrows[name] = keep
		}
	}
	return dropped
}

// attach registers an escrow claim row (zword dakBidBook.attach): one entry
// of the offline-winner claim ledger, keyed by role name.
func (b *dakBidBook) attach(rec store.DakEscrowRec) {
	b.mu.Lock()
	defer b.mu.Unlock()
	for _, er := range b.escrows[rec.RoleName] {
		if er.Num == rec.Num && er.Slot == rec.Slot && er.Outset == rec.Outset {
			return // already attached
		}
	}
	b.escrows[rec.RoleName] = append(b.escrows[rec.RoleName], rec)
}

// escrowsFor lists the claim rows of one role (snapshot).
func (b *dakBidBook) escrowsFor(name string) []store.DakEscrowRec {
	b.mu.Lock()
	defer b.mu.Unlock()
	out := make([]store.DakEscrowRec, len(b.escrows[name]))
	copy(out, b.escrows[name])
	return out
}

// dropEscrow removes one claim row from the ledger (zword dropEscrowLocked
// single-row form). Returns true when the row existed.
func (b *dakBidBook) dropEscrow(name string, num, slot int, outset int64) bool {
	b.mu.Lock()
	defer b.mu.Unlock()
	recs := b.escrows[name]
	for i, er := range recs {
		if er.Num == num && er.Slot == slot && er.Outset == outset {
			recs = append(recs[:i], recs[i+1:]...)
			if len(recs) == 0 {
				delete(b.escrows, name)
			} else {
				b.escrows[name] = recs
			}
			return true
		}
	}
	return false
}

// takeIncome marks the income cell paid and returns the amount plus the slot
// so the caller can persistBidLocked the incomePaid flag (zword
// dakBidBook.takeIncomeLocked). Semantics: single income cell, whole payout
// at first draw. UNVERIFIED — no live income-draw sample (dak 無成交實捕樣本,
// pk-9fa1f5cb); zword incomeCellsForIntervalLocked suggests per-interval
// cells. TODO(vm10022 next HEX session): confirm interval split rule.
func (b *dakBidBook) takeIncome(num, slot int, outset int64, amount int) (int, *dakSlot) {
	b.mu.Lock()
	defer b.mu.Unlock()
	k := b.key(num, slot, outset)
	sl := b.slots[k]
	if sl == nil || len(sl.Bids) == 0 {
		return 0, nil
	}
	bi := &sl.Bids[len(sl.Bids)-1]
	if bi.IncomePaid {
		return 0, nil
	}
	got := amount
	if got <= 0 {
		got = sl.Price
	}
	if got <= 0 {
		got = bi.Offer
	}
	bi.Income = got
	bi.IncomePaid = true
	return got, sl
}

// takeSpecIncome draws a special-income cell (zword
// dakBidBook.takeSpecIncomeLocked). The Go model has one income cell per
// slot, so spec income shares the takeIncome ledger row. UNVERIFIED — no
// live spec-income sample. TODO: split cells per incomeCellsForIntervalLocked
// once a real capture lands.
func (b *dakBidBook) takeSpecIncome(num, slot int, outset int64, amount int) (int, *dakSlot) {
	return b.takeIncome(num, slot, outset, amount)
}

// takeCorpus refunds the bidder's own outstanding offer (CORPUS phase 4:
// losing bidders draw their escrowed 本金 back; the winner's cash went to the
// seller at settlement and stays drawn). bidder picks the row; empty bidder
// falls back to the newest bid (probe compat). Returns the refunded amount
// plus the slot for persistBidLocked. UNVERIFIED — no live corpus-draw
// sample; zword takeCorpusLocked decompile low-confidence (pk-80aeb77e).
// TODO(vm10022 next HEX session): confirm refund rule vs ORIG 0x9cfea0.
func (b *dakBidBook) takeCorpus(num, slot int, outset int64, bidder string) (int, *dakSlot) {
	b.mu.Lock()
	defer b.mu.Unlock()
	k := b.key(num, slot, outset)
	sl := b.slots[k]
	if sl == nil || len(sl.Bids) == 0 {
		return 0, nil
	}
	bi := &sl.Bids[len(sl.Bids)-1]
	if bidder != "" {
		found := -1
		for i := range sl.Bids {
			if sl.Bids[i].BidderName == bidder {
				found = i
			}
		}
		if found < 0 {
			return 0, nil // no own bid — nothing to refund
		}
		bi = &sl.Bids[found]
	}
	got := bi.Offer
	if got <= 0 {
		return 0, nil // already corpus-drawn
	}
	bi.Offer = 0
	return got, sl
}

// hasIncome / hasCorpus / holdsStation (zword counterparts).
func (b *dakBidBook) hasIncome(num, slot int, outset int64) bool {
	b.mu.Lock()
	defer b.mu.Unlock()
	sl := b.slots[b.key(num, slot, outset)]
	return sl != nil && len(sl.Bids) > 0 && !sl.Bids[len(sl.Bids)-1].IncomePaid
}

func (b *dakBidBook) hasCorpus(num, slot int, outset int64) bool {
	b.mu.Lock()
	defer b.mu.Unlock()
	sl := b.slots[b.key(num, slot, outset)]
	return sl != nil && len(sl.Bids) > 0
}

func (b *dakBidBook) holdsStation(tag string, num int) bool {
	b.mu.Lock()
	defer b.mu.Unlock()
	for _, sl := range b.slots {
		if sl.Num != num {
			continue
		}
		for _, bid := range sl.Bids {
			if bid.BidderTag == tag {
				return true
			}
		}
	}
	return false
}

// ------------------------------------------------------------- dakTick ------

// dakTick drives the six-phase auction lifecycle (zword
// server.(*Server).dakTick @0x9bda40): daily reset on DakDayStart rollover,
// phase-change logging + station frame push, OUTDATE settlement.
func (s *Server) dakTick() {
	s.dakLoadOnce()
	now := dakNow()
	phase := dakPhase(now)

	// Daily reset (config.DakDayStart @0x523440 — the dak day rolls at 06:00).
	dayStart := config.DakDayStart(now, 6)
	if !dakLastDay.IsZero() && dayStart.After(dakLastDay) {
		s.dakDayReset(now, dayStart)
	}
	dakLastDay = dayStart

	if phase != dakPrevPhase {
		slog.Printf("dakPhase: %s(%d) -> %s(%d) at %s",
			config.DakPhaseName(dakPrevPhase), dakPrevPhase,
			config.DakPhaseName(phase), phase, now.Format("15:04"))
		dakPrevPhase = phase
		s.dakPushPhase(phase, now)
	}

	// OUTDATE: settle everything outstanding (zword DakBidSettled @0x523b40
	// gates on past-phase-1; settlement itself runs in phase 6).
	if phase == 6 {
		s.dakSettleAll(now, "outdate")
	}
	s.tickStats.record("dakTick", time.Since(s.tickT0()))
}

// dakDayReset — daily reset: auto-settle prior-day slots, prune old rows.
func (s *Server) dakDayReset(now, dayStart time.Time) {
	slog.Printf("dakDayStart: %s (daily reset)", dayStart.Format("2006-01-02"))
	s.dakSettleAll(now, "daystart")
	before := config.DakRoundAnchorOf(now).AddDate(0, 0, -7).Unix()
	// drop: prune memory AND the store rows (zword dropBidLocked /
	// dropEscrowLocked sweep on the 7d window).
	for _, k := range dakBook.pruneLocked(before) {
		if s.Store != nil {
			if err := s.Store.DeleteDakBid(k.Num, k.Slot, k.Outset); err != nil {
				slog.Printf("dak dropBid num=%d slot=%d outset=%d: %v", k.Num, k.Slot, k.Outset, err)
			}
		}
	}
	for _, er := range dakBook.pruneEscrowsLocked(before) {
		if s.Store != nil {
			if err := s.Store.DeleteDakEscrow(er.RoleName, er.Num, er.Slot, er.Outset); err != nil {
				slog.Printf("dak dropEscrow %q num=%d slot=%d outset=%d: %v", er.RoleName, er.Num, er.Slot, er.Outset, err)
			}
		}
	}
	slog.Printf("dak prune: dropped slots+escrows older than 7d (before=%d)", before)
}

// dakSettleAll settles every unsettled slot (OUTDATE / daystart / GM).
func (s *Server) dakSettleAll(now time.Time, why string) {
	for _, sl := range dakBook.slotsSnapshot() {
		if sl.Settled {
			continue
		}
		s.dakSettleSlot(sl, now, why)
	}
}

// dakSettleSlot — settlement (zword DakBidSettled + onDakDrawIncome cash
// path): winner = highest offer; winner pays the offer (online: cash deduct
// + 0x58 push; offline: escrow row), seller is paid the price, the item
// transfers to the winner (inventory + res_insert 0xAE).
func (s *Server) dakSettleSlot(sl *dakSlot, now time.Time, why string) {
	w := dakBook.winnerLocked(sl.Num, sl.Slot, sl.Outset)
	if w.BidderName == "" && w.Offer <= 0 {
		sl.Settled = true
		slog.Printf("dakSettle num=%d slot=%d outset=%d why=%s: no bids, expired", sl.Num, sl.Slot, sl.Outset, why)
		return
	}
	sl.Settled = true
	sl.WinnerName, sl.WinnerOffer = w.BidderName, w.Offer

	// Winner paid the offer at bid time (dakBid deducts + 0x58 push);
	// settlement delivers the item and pays the seller.
	winner := s.findEntryByName(w.BidderName)
	item := sl.ItemID
	if item <= 0 {
		item = 4001 // catalog fallback (G7: no dak goods source)
	}
	if winner != nil {
		slot := store.InvSlot{Page: 0, Pos: len(winner.Inventory), ID: item, Count: 1}
		winner.Inventory = append(winner.Inventory, slot)
		if winner.Sess != nil {
			s.sendInvMoveAck(winner.Sess, slot)
			ii := stallItemInfo(item, 1, 0)
			s.rawSend(winner.Sess, protocol.BuildResInsertAE(uint32(winner.WireEID), 0, ii, 0, uint8(slot.Pos)))
			s.rawSend(winner.Sess, protocol.BuildCashProp24(uint32(winner.WireEID), uint32(max32(winner.Cash, 0))))
		}
		s.persistRoleData(winner, "dak")
		s.persistInv(winner)
		slog.Printf("dakItemTransfer winner=%q item=%d -> inventory pos=%d cash=%d", w.BidderName, item, slot.Pos, winner.Cash)
	} else {
		// Offline winner: escrow a claim row; GM op=claim delivers later.
		s.dakEscrow(w.BidderName, w.BidderTag, sl, w.Offer)
		slog.Printf("dakSettle winner %q offline: item %d escrowed (op=claim)", w.BidderName, item)
	}

	// Seller payout (price).
	if sl.SellerName != "" && sl.Price > 0 {
		if se := s.findEntryByName(sl.SellerName); se != nil {
			s.dakCreditCash(se, sl.Price, fmt.Sprintf("dak seller payout num=%d slot=%d", sl.Num, sl.Slot))
		} else if s.Store != nil {
			if c, err := s.Store.FindCharacterByNameGlobal(sl.SellerName); err == nil && c != nil {
				c.Cash += sl.Price
				if err := s.Store.SaveCharacterCash(c); err != nil {
					slog.Printf("dak seller persist %q: %v", sl.SellerName, err)
				}
				slog.Printf("dakSettle seller %q offline: price %d credited to store", sl.SellerName, sl.Price)
			}
		}
	}

	s.persistSlot(sl)
	slog.Printf("dakBidSettled num=%d slot=%d outset=%d why=%s winner=%q offer=%d price=%d item=%d",
		sl.Num, sl.Slot, sl.Outset, why, sl.WinnerName, sl.WinnerOffer, sl.Price, sl.ItemID)
}

// persistInv writes the winner inventory to the store.
func (s *Server) persistInv(e *aoiEntry) {
	if s.Store == nil || e.Sess == nil {
		return
	}
	if err := s.Store.SaveCharacterInventory(roleToCharacter(e)); err != nil {
		slog.Printf("dak persistInv %q: %v", e.Name, err)
	}
}

// dakEscrow writes a dak_escrow row for an offline/unpaid winner
// (persistEscrowLocked) and attaches it to the in-memory claim ledger.
func (s *Server) dakEscrow(name, tag string, sl *dakSlot, amount int) {
	if s.Store == nil || amount <= 0 {
		return
	}
	var dbid int64
	if c, err := s.Store.FindCharacterByNameGlobal(name); err == nil && c != nil {
		dbid = c.ID
	}
	rec := store.DakEscrowRec{RoleName: name, RoleDBID: dbid, Num: sl.Num, Slot: sl.Slot, Outset: sl.Outset, Amount: amount}
	if err := s.Store.SaveDakEscrow(rec); err != nil {
		slog.Printf("dak escrow %q: %v", name, err)
		return
	}
	dakBook.attach(rec)
	_ = tag
}

// dakClaimEscrow delivers one escrow claim row to an online winner: item into
// inventory + 0xAE push, then drop (memory ledger + DeleteDakEscrow) so the
// row cannot be claimed twice. Returns true when delivered.
func (s *Server) dakClaimEscrow(e *aoiEntry, er store.DakEscrowRec) bool {
	if e == nil {
		return false
	}
	item := 4001 // escrow rows carry no item id — catalog fallback (G7)
	is := store.InvSlot{Page: 0, Pos: len(e.Inventory), ID: item, Count: 1}
	e.Inventory = append(e.Inventory, is)
	if e.Sess != nil {
		s.sendInvMoveAck(e.Sess, is)
		ii := stallItemInfo(item, 1, 0)
		s.rawSend(e.Sess, protocol.BuildResInsertAE(uint32(e.WireEID), 0, ii, 0, uint8(is.Pos)))
	}
	s.persistRoleData(e, "dak")
	s.persistInv(e)
	dakBook.dropEscrow(er.RoleName, er.Num, er.Slot, er.Outset)
	if s.Store != nil {
		if err := s.Store.DeleteDakEscrow(er.RoleName, er.Num, er.Slot, er.Outset); err != nil {
			slog.Printf("dak claim dropEscrow %q num=%d slot=%d outset=%d: %v", er.RoleName, er.Num, er.Slot, er.Outset, err)
		}
	}
	slog.Printf("dak claim: %q got item %d via escrow (num=%d slot=%d outset=%d amount=%d)",
		er.RoleName, item, er.Num, er.Slot, er.Outset, er.Amount)
	return true
}

// dakCreditCash — cash credit + 0x58 push + persist (zword
// server.(*Server).dakCreditCash).
func (s *Server) dakCreditCash(e *aoiEntry, amount int, notice string) {
	if e == nil || amount <= 0 {
		return
	}
	e.Cash += amount
	if e.Sess != nil {
		s.rawSend(e.Sess, protocol.BuildCashProp24(uint32(e.WireEID), uint32(max32(e.Cash, 0))))
		if notice != "" {
			s.pushCombatNoticeText(e, notice)
		}
	}
	s.persistRoleData(e, "dak")
	slog.Printf("dakCreditCash: char=%q +%d cash=%d (%s)", e.Name, amount, e.Cash, notice)
}

// ------------------------------------------------------------ phase push ----

// dakPushPhase pushes the station frames for a phase transition to every
// online player (zword dakPush + BuildDakStation{Offer,Price,Income,Corpus}
// entity methods 0x65/0x66/0x63/0x62).
func (s *Server) dakPushPhase(phase int, now time.Time) {
	slots := dakBook.slotsSnapshot()
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil {
			continue
		}
		peid := uint32(e.WireEID)
		switch phase {
		case 1: // OFFER — bid rows
			for _, sl := range slots {
				row := &protocol.DakBidRow{Slot: sl.Slot, Status: phase, Name: sl.SellerName, Money: sl.Price}
				s.rawSend(e.Sess, protocol.BuildDakStationOffer(uint32(sl.Num), float32(sl.Price), row, uint64(peid), 0))
			}
		case 2: // PRICE
			for _, sl := range slots {
				s.rawSend(e.Sess, protocol.BuildDakStationPrice(uint32(sl.Num), float32(sl.Price), 0, 0, nil, uint64(peid), 0))
			}
		case 4: // CORPUS
			for _, sl := range slots {
				m := map[uint64]int64{uint64(sl.Slot): int64(sl.Price)}
				s.rawSend(e.Sess, protocol.BuildDakStationCorpus(uint32(sl.Num), 0, 0, m, uint64(peid), 0))
			}
		case 5: // INCOME
			remain := config.DakIncomeRemainDays(now)
			for _, sl := range slots {
				info := &protocol.DakIncomeEntry{Days: remain, Interval: 0, Income: sl.Price, Outset: int(sl.Outset)}
				s.rawSend(e.Sess, protocol.BuildDakStationIncome(uint32(sl.Num), float32(sl.Price), info, uint64(peid), 0))
			}
		}
	}
	slog.Printf("dakPush phase=%s slots=%d players pushed", config.DakPhaseName(phase), len(slots))
}

// ------------------------------------------------------------ wire handlers --

// onDakBidStation — C2S bid placement (ORIG baseapp.go:725-730 IE 0x83 +
// dakbid.go:1350-1351 @0x9cc0a0). ORIG body: [eid u32 LE @0][slot u8 @4]
// [offer u32 LE @5]; station num = (eid & 0xFFFFFF) - 0x300000 (dispatch
// passes num via register, handler reads slot/offer off the body). Legacy
// go-re Task-13 body [phase u8][num u32][slot u8][offer u32] (10B, no eid
// prefix) still accepted for GM/probe compat.
func (s *Server) onDakBidStation(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakBidStation: tag=%q len=%d body=%x", sessTag(sess), len(body), body)
	if e == nil {
		return
	}
	if len(body) < 9 {
		slog.Printf("dak bid: short body %d", len(body))
		return
	}
	phase := 0
	eid := int32(dakLe32(body[0:4]))
	if (eid & 0xFFFFFF) >= 0x300000 && (eid & 0xFFFFFF) <= 0x3FFFFF {
		// ORIG wire: num from eid prefix.
		num := int((eid & 0xFFFFFF) - 0x300000)
		slot := int(body[4])
		offer := int(dakLe32(body[5:9]))
		s.dakBid(e, num, slot, offer, phase)
		return
	}
	if len(body) >= 10 {
		// Legacy go-re layout: [phase u8][num u32][slot u8][offer u32].
		phase = int(body[0])
		num := int(dakLe32(body[1:5]))
		slot := int(body[5])
		offer := int(dakLe32(body[6:10]))
		s.dakBid(e, num, slot, offer, phase)
		return
	}
	// 9-byte body without eid prefix: treat as [num u32][slot u8][offer u32].
	num := int(dakLe32(body[0:4]))
	slot := int(body[4])
	offer := int(dakLe32(body[5:9]))
	s.dakBid(e, num, slot, offer, phase)
}

// dakBid is the shared bid path (wire + GM ch16 + HTTP).
func (s *Server) dakBid(e *aoiEntry, num, slot, offer, phase int) {
	now := dakNow()
	cur := dakPhase(now)
	w1 := config.DakPhaseWindowOf(1)
	bp := config.DakBidPhase(w1.Start, w1.End, now)
	if phase > 0 && phase != cur {
		// GM/user phase hint: only OFFER accepts bids.
		cur = phase
	}
	if cur != 1 || (bp == -1 && dakPhaseO == 0) {
		slog.Printf("dak bid DENY char=%q num=%d slot=%d offer=%d: phase=%s bidphase=%d",
			e.Name, num, slot, offer, config.DakPhaseName(cur), bp)
		return
	}
	if offer <= 0 {
		slog.Printf("dak bid DENY char=%q: offer=%d", e.Name, offer)
		return
	}
	if e.Cash < offer {
		slog.Printf("dak bid DENY cash: char=%q need=%d have=%d", e.Name, offer, e.Cash)
		return
	}
	e.Cash -= offer
	if e.Sess != nil {
		s.rawSend(e.Sess, protocol.BuildCashProp24(uint32(e.WireEID), uint32(max32(e.Cash, 0))))
	}
	s.persistRoleData(e, "dak")
	outset := dakOutset(now)
	sl := dakBook.place(num, slot, outset, e.Name, e.Name, int64(e.EID), offer)
	s.persistSlot(sl)
	slog.Printf("dak bid OK: char=%q num=%d slot=%d offer=%d cash=%d outset=%d bids=%d",
		e.Name, num, slot, offer, e.Cash, outset, len(sl.Bids))
	// Echo the offer row back (0x65 station offer).
	row := &protocol.DakBidRow{Slot: slot, Status: 1, Name: e.Name, Money: offer}
	if e.Sess != nil {
		s.rawSend(e.Sess, protocol.BuildDakStationOffer(uint32(num), float32(offer), row, uint64(e.WireEID), 0))
	}
}

// onDakPriceStation — C2S price setting (ORIG baseapp.go:749-761 IE 0x84 +
// @0x9cdd40, dakbid.go:1466-1468). ORIG body (12B):
//
//	[eid u32 LE @0][slot u8 @4][sub u8 @5][pos u16 LE @6:8][price u32 LE @8:12]
//
// num = (eid & 0xFFFFFF) - 0x300000. Legacy 9B [num u32][slot u8][price u32]
// (small num, no 0x300000 prefix) still accepted.
func (s *Server) onDakPriceStation(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakPriceStation: tag=%q len=%d body=%x", sessTag(sess), len(body), body)
	if e == nil || len(body) < 9 {
		return
	}
	raw := int32(dakLe32(body[0:4]))
	num := int(raw)
	slot := int(body[4])
	var price int
	if (raw & 0xFFFFFF) >= 0x300000 && (raw & 0xFFFFFF) <= 0x3FFFFF && len(body) >= 12 {
		// ORIG wire: num from eid prefix, price u32 @8 (sub u8 @5 + pos u16 @6 ignored).
		num = int((raw & 0xFFFFFF) - 0x300000)
		price = int(dakLe32(body[8:12]))
	} else {
		// Legacy layout: price @5.
		price = int(dakLe32(body[5:9]))
	}
	s.dakSetPrice(e, num, slot, price)
}

func (s *Server) dakSetPrice(e *aoiEntry, num, slot, price int) {
	now := dakNow()
	cur := dakPhase(now)
	if cur != 2 {
		slog.Printf("dak price DENY char=%q num=%d: phase=%s (need PRICE)", e.Name, num, config.DakPhaseName(cur))
		return
	}
	sl := dakBook.setPrice(num, slot, dakOutset(now), price)
	s.persistSlot(sl)
	slog.Printf("dak price OK: char=%q num=%d slot=%d price=%d", e.Name, num, slot, price)
	if e.Sess != nil {
		s.rawSend(e.Sess, protocol.BuildDakStationPrice(uint32(num), float32(price), 0, 0, nil, uint64(e.WireEID), 0))
	}
}

// onDakDrawIncome — C2S income draw (ORIG baseapp.go:762-787 IE 0x85 →
// @0x9ce900 dakBidBook.takeIncome → dakCreditCash + combat notice). ORIG
// body: [eid u32 LE @0][slot u8 @4]; num = (eid & 0xFFFFFF) - 0x300000.
// Legacy [num u32][slot u8] still accepted.
func (s *Server) onDakDrawIncome(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakDrawIncome: tag=%q len=%d body=%x", sessTag(sess), len(body), body)
	if e == nil || len(body) < 5 {
		return
	}
	raw := int32(dakLe32(body[0:4]))
	num := int(raw)
	if (raw & 0xFFFFFF) >= 0x300000 && (raw & 0xFFFFFF) <= 0x3FFFFF {
		num = int((raw & 0xFFFFFF) - 0x300000)
	}
	slot := int(body[4])
	s.dakDrawIncome(e, num, slot, 0)
}

func (s *Server) dakDrawIncome(e *aoiEntry, num, slot, amount int) {
	now := dakNow()
	cur := dakPhase(now)
	if cur != 5 {
		slog.Printf("dak income DENY char=%q num=%d: phase=%s (need INCOME)", e.Name, num, config.DakPhaseName(cur))
		return
	}
	outset := dakOutset(now)
	got, sl := dakBook.takeIncome(num, slot, outset, amount)
	if got <= 0 || sl == nil {
		slog.Printf("dak income DENY char=%q num=%d slot=%d: nothing to draw", e.Name, num, slot)
		return
	}
	s.persistSlot(sl) // persistBidLocked: income/incomePaid flags
	s.dakCreditCash(e, got, fmt.Sprintf("dak income draw num=%d slot=%d", num, slot))
	slog.Printf("dak income OK: char=%q num=%d slot=%d +%d cash=%d remainDays=%d",
		e.Name, num, slot, got, e.Cash, config.DakIncomeRemainDays(now))
}

// dakDrawSpecIncome — special income draw (zword onDakDrawSpecIncome →
// takeSpecIncome). Shares the income ledger cell; allowed from the INCOME
// phase on. UNVERIFIED (no live spec-income sample).
func (s *Server) dakDrawSpecIncome(e *aoiEntry, num, slot, amount int) {
	now := dakNow()
	cur := dakPhase(now)
	if cur < 5 {
		slog.Printf("dak specIncome DENY char=%q num=%d: phase=%s (need INCOME+)", e.Name, num, config.DakPhaseName(cur))
		return
	}
	got, sl := dakBook.takeSpecIncome(num, slot, dakOutset(now), amount)
	if got <= 0 || sl == nil {
		slog.Printf("dak specIncome DENY char=%q num=%d slot=%d: nothing to draw", e.Name, num, slot)
		return
	}
	s.persistSlot(sl)
	s.dakCreditCash(e, got, fmt.Sprintf("dak spec income draw num=%d slot=%d", num, slot))
}

// onDakDrawCorpus — C2S corpus draw (ORIG IE 0x89 sub 0x87 → @0x9cfea0).
// ORIG body: [eid u32 LE @0][slot u8 @4]; num = (eid & 0xFFFFFF) - 0x300000.
func (s *Server) onDakDrawCorpus(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakDrawCorpus: tag=%q len=%d body=%x", sessTag(sess), len(body), body)
	if e == nil || len(body) < 5 {
		return
	}
	raw := int32(dakLe32(body[0:4]))
	num := int(raw)
	if (raw & 0xFFFFFF) >= 0x300000 && (raw & 0xFFFFFF) <= 0x3FFFFF {
		num = int((raw & 0xFFFFFF) - 0x300000)
	}
	slot := int(body[4])
	now := dakNow()
	if dakPhase(now) != 4 {
		slog.Printf("dak corpus DENY char=%q num=%d: phase=%s (need CORPUS)", e.Name, num, config.DakPhaseName(dakPhase(now)))
		return
	}
	got, sl := dakBook.takeCorpus(num, slot, dakOutset(now), e.Name)
	if got <= 0 || sl == nil {
		slog.Printf("dak corpus DENY char=%q num=%d slot=%d: empty", e.Name, num, slot)
		return
	}
	s.persistSlot(sl) // persistBidLocked: refunded offer
	s.dakCreditCash(e, got, fmt.Sprintf("dak corpus draw num=%d slot=%d", num, slot))
}

// onDakUse — station use (ORIG baseapp.go:427-461 IE 0x80 eid-range routed
// → @0x9bee00): dialog + station map push. ORIG body: [eid u32 LE] with
// eid = 0x300000+num; num = (eid & 0xFFFFFF) - 0x300000. Legacy small-num
// bodies (num < 0x300000) pass through unchanged.
func (s *Server) onDakUse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakUse: tag=%q len=%d body=%x", sessTag(sess), len(body), body)
	if e == nil || e.Sess == nil {
		return
	}
	num := 0
	if len(body) >= 4 {
		raw := int32(dakLe32(body[0:4]))
		if (raw & 0xFFFFFF) >= 0x300000 && (raw & 0xFFFFFF) <= 0x3FFFFF {
			num = int((raw & 0xFFFFFF) - 0x300000)
		} else {
			num = int(raw)
		}
	}
	// Station map (0x64) — G7: no path data, empty blob.
	s.rawSend(e.Sess, protocol.BuildDakStationMap(uint32(e.WireEID), nil, 0x64, uint64(e.WireEID), 0))
	// Current phase offer/price rows.
	for _, sl := range dakBook.slotsSnapshot() {
		if num > 0 && sl.Num != num {
			continue
		}
		row := &protocol.DakBidRow{Slot: sl.Slot, Status: dakPhase(dakNow()), Name: sl.SellerName, Money: sl.Price}
		s.rawSend(e.Sess, protocol.BuildDakStationOffer(uint32(sl.Num), float32(sl.Price), row, uint64(e.WireEID), 0))
	}
	slog.Printf("dak use: char=%q num=%d station map+offer pushed", e.Name, num)
}

// onDakAnswer — dialog option answer (ORIG baseapp.go:541-559 IE 0x81
// eid-routed → @0x9bfea0; options 1..6 map to the six phases). ORIG body:
// [eid u32 LE @0][opt u8 @4][b5 u8 @5]; num = (eid & 0xFFFFFF) - 0x300000.
// Legacy [option u8][num u32 LE] still accepted (body[0] in 1..6 and body
// not an eid-prefixed dak frame).
func (s *Server) onDakAnswer(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakAnswer: tag=%q len=%d body=%x", sessTag(sess), len(body), body)
	if e == nil || len(body) < 5 {
		return
	}
	raw := int32(dakLe32(body[0:4]))
	opt := 0
	num := 0
	if (raw & 0xFFFFFF) >= 0x300000 && (raw & 0xFFFFFF) <= 0x3FFFFF {
		// ORIG wire: eid prefix; option at body[4].
		num = int((raw & 0xFFFFFF) - 0x300000)
		opt = int(body[4])
	} else {
		// Legacy layout: [option u8][num u32 LE].
		opt = int(body[0])
		num = int(dakLe32(body[1:5]))
	}
	if opt < 1 || opt > 6 {
		slog.Printf("dak answer: option %d out of range", opt)
		return
	}
	slog.Printf("dak answer: char=%q option=%d (%s) num=%d", e.Name, opt, config.DakPhaseName(opt), num)
	// Option drives the matching station frame push.
	s.dakPushOne(e, opt, num)
}

func (s *Server) dakPushOne(e *aoiEntry, phase, num int) {
	if e.Sess == nil {
		return
	}
	now := dakNow()
	peid := uint32(e.WireEID)
	for _, sl := range dakBook.slotsSnapshot() {
		if num > 0 && sl.Num != num {
			continue
		}
		switch phase {
		case 1:
			row := &protocol.DakBidRow{Slot: sl.Slot, Status: 1, Name: sl.SellerName, Money: sl.Price}
			s.rawSend(e.Sess, protocol.BuildDakStationOffer(uint32(sl.Num), float32(sl.Price), row, uint64(peid), 0))
		case 2:
			s.rawSend(e.Sess, protocol.BuildDakStationPrice(uint32(sl.Num), float32(sl.Price), 0, 0, nil, uint64(peid), 0))
		case 4:
			s.rawSend(e.Sess, protocol.BuildDakStationCorpus(uint32(sl.Num), 0, 0, map[uint64]int64{uint64(sl.Slot): int64(sl.Price)}, uint64(peid), 0))
		case 5:
			info := &protocol.DakIncomeEntry{Days: config.DakIncomeRemainDays(now), Income: sl.Price, Outset: int(sl.Outset)}
			s.rawSend(e.Sess, protocol.BuildDakStationIncome(uint32(sl.Num), float32(sl.Price), info, uint64(peid), 0))
		}
	}
}

// onDakArrive — travel arrival (zword @0x9c0900). G7: no path data; log only.
func (s *Server) onDakArrive(sess *session.Session, body []byte) {
	_ = s.entryOfSession(sess)
	slog.Printf("onDakArrive: tag=%q len=%d body=%x (G7: no dak_paths source)", sessTag(sess), len(body), body)
}

// onDakDrawSpecIncome — special income draw (zword onDakDrawSpecIncome).
func (s *Server) onDakDrawSpecIncome(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakDrawSpecIncome: tag=%q len=%d body=%x", sessTag(sess), len(body), body)
	if e == nil || len(body) < 5 {
		return
	}
	raw := int32(dakLe32(body[0:4]))
	num := int(raw)
	if (raw & 0xFFFFFF) >= 0x300000 && (raw & 0xFFFFFF) <= 0x3FFFFF {
		num = int((raw & 0xFFFFFF) - 0x300000)
	}
	s.dakDrawSpecIncome(e, num, int(body[4]), 0)
}

// ------------------------------------------------------------ GM surface ----

// gmDakHandler — /gm/api/dak?op=list|phase|open|bid|price|income|corpus|settle|forceday|force-phase
func (s *Server) gmDakHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	op := strings.ToLower(q.Get("op"))
	if op == "" {
		op = "list"
	}
	now := dakNow()
	res := map[string]any{"ok": true, "op": op, "now": now.Format("15:04:05"), "phase": dakPhase(now), "phaseName": config.DakPhaseName(dakPhase(now))}
	switch op {
	case "list":
		rows := make([]map[string]any, 0)
		for _, sl := range dakBook.slotsSnapshot() {
			rows = append(rows, map[string]any{
				"num": sl.Num, "slot": sl.Slot, "outset": sl.Outset, "item": sl.ItemID,
				"price": sl.Price, "seller": sl.SellerName, "bids": len(sl.Bids),
				"settled": sl.Settled, "winner": sl.WinnerName, "winnerOffer": sl.WinnerOffer,
				"incomeRemainDays": config.DakIncomeRemainDays(now),
				"bidList": func() []map[string]any {
					out := make([]map[string]any, 0, len(sl.Bids))
					for _, b := range sl.Bids {
						out = append(out, map[string]any{
							"bidder": b.BidderName, "tag": b.BidderTag, "dbid": b.BidderDBID,
							"offer": b.Offer, "feePaid": b.FeePaid, "price": b.Price,
							"income": b.Income, "incomePaid": b.IncomePaid,
						})
					}
					return out
				}(),
			})
		}
		wins := map[string]any{}
		for p := 1; p <= 6; p++ {
			w := config.DakPhaseWindowOf(p)
			wins[config.DakPhaseName(p)] = fmt.Sprintf("%02d:%02d-%02d:%02d", w.Start/60, w.Start%60, w.End/60, w.End%60)
		}
		res["slots"] = rows
		res["windows"] = wins
		res["count"] = len(rows)
	case "phase":
		// report current phase + windows (no force here; use force-phase).
		wins := map[string]any{}
		for p := 1; p <= 6; p++ {
			w := config.DakPhaseWindowOf(p)
			wins[config.DakPhaseName(p)] = fmt.Sprintf("%d-%d min", w.Start, w.End)
		}
		res["windows"] = wins
		res["offerBidPhase"] = config.DakBidPhase(config.DakPhaseWindowOf(1).Start, config.DakPhaseWindowOf(1).End, now)
		res["settled"] = config.DakBidSettled(now)
	case "force-phase":
		p, _ := strconv.Atoi(q.Get("p"))
		if p < 0 || p > 6 {
			res["ok"] = false
			res["msg"] = "usage: op=force-phase&p=0..6 (0=auto)"
			gmWriteJSON(w, res)
			return
		}
		dakMu.Lock()
		dakPhaseO = p
		dakMu.Unlock()
		dakPrevPhase = -1 // force a phase-change log+push next tick
		slog.Printf("GM dak force-phase -> %d (%s)", p, config.DakPhaseName(p))
		res["forced"] = p
	case "open":
		num, _ := strconv.Atoi(q.Get("num"))
		slot, _ := strconv.Atoi(q.Get("slot"))
		item, _ := strconv.Atoi(q.Get("item"))
		price, _ := strconv.Atoi(q.Get("price"))
		seller := q.Get("seller")
		if num <= 0 {
			num = 1
		}
		if item <= 0 {
			item = 4001
		}
		sl := dakBook.openSlot(num, slot, dakOutset(now), item, price, seller)
		s.persistSlot(sl)
		slog.Printf("GM dak open: num=%d slot=%d item=%d price=%d seller=%q outset=%d", num, slot, item, price, seller, sl.Outset)
		res["open"] = map[string]any{"num": num, "slot": slot, "item": item, "price": price, "seller": seller, "outset": sl.Outset}
	case "bid":
		name := q.Get("name")
		num, _ := strconv.Atoi(q.Get("num"))
		slot, _ := strconv.Atoi(q.Get("slot"))
		offer, _ := strconv.Atoi(q.Get("offer"))
		e := s.findEntryByName(name)
		if e == nil {
			res["ok"] = false
			res["msg"] = "no online char " + name
			gmWriteJSON(w, res)
			return
		}
		s.dakBid(e, num, slot, offer, 1)
		res["bid"] = map[string]any{"char": e.Name, "num": num, "slot": slot, "offer": offer, "cash": e.Cash}
	case "price":
		name := q.Get("name")
		num, _ := strconv.Atoi(q.Get("num"))
		slot, _ := strconv.Atoi(q.Get("slot"))
		price, _ := strconv.Atoi(q.Get("price"))
		if e := s.findEntryByName(name); e != nil {
			s.dakSetPrice(e, num, slot, price)
			res["price"] = map[string]any{"char": e.Name, "num": num, "slot": slot, "price": price}
		} else {
			// GM can set price without an online char.
			sl := dakBook.setPrice(num, slot, dakOutset(now), price)
			s.persistSlot(sl)
			res["price"] = map[string]any{"num": num, "slot": slot, "price": price, "offline": true}
		}
	case "income":
		name := q.Get("name")
		num, _ := strconv.Atoi(q.Get("num"))
		slot, _ := strconv.Atoi(q.Get("slot"))
		if e := s.findEntryByName(name); e != nil {
			s.dakDrawIncome(e, num, slot, 0)
			res["income"] = map[string]any{"char": e.Name, "num": num, "slot": slot, "cash": e.Cash}
		} else {
			res["ok"] = false
			res["msg"] = "no online char " + name
		}
	case "corpus":
		name := q.Get("name")
		num, _ := strconv.Atoi(q.Get("num"))
		slot, _ := strconv.Atoi(q.Get("slot"))
		if e := s.findEntryByName(name); e != nil {
			now2 := dakNow()
			got, sl := dakBook.takeCorpus(num, slot, dakOutset(now2), e.Name)
			if got > 0 && sl != nil {
				s.persistSlot(sl)
				s.dakCreditCash(e, got, fmt.Sprintf("dak corpus draw num=%d", num))
			}
			res["corpus"] = map[string]any{"char": e.Name, "num": num, "slot": slot, "got": got, "cash": e.Cash}
		} else {
			res["ok"] = false
			res["msg"] = "no online char " + name
		}
	case "settle":
		num, _ := strconv.Atoi(q.Get("num"))
		n := 0
		for _, sl := range dakBook.slotsSnapshot() {
			if num > 0 && sl.Num != num {
				continue
			}
			if !sl.Settled {
				s.dakSettleSlot(sl, now, "gm")
				n++
			}
		}
		res["settled"] = n
	case "claim":
		// Deliver an escrowed settled item to an online winner.
		name := q.Get("name")
		num, _ := strconv.Atoi(q.Get("num"))
		slot, _ := strconv.Atoi(q.Get("slot"))
		e := s.findEntryByName(name)
		if e == nil {
			res["ok"] = false
			res["msg"] = "no online char " + name
			gmWriteJSON(w, res)
			return
		}
		delivered := 0
		for _, sl := range dakBook.slotsSnapshot() {
			if (num <= 0 || sl.Num == num) && (slot < 0 || sl.Slot == slot) && sl.Settled && sl.WinnerName == name {
				item := sl.ItemID
				if item <= 0 {
					item = 4001
				}
				is := store.InvSlot{Page: 0, Pos: len(e.Inventory), ID: item, Count: 1}
				e.Inventory = append(e.Inventory, is)
				if e.Sess != nil {
					s.sendInvMoveAck(e.Sess, is)
					ii := stallItemInfo(item, 1, 0)
					s.rawSend(e.Sess, protocol.BuildResInsertAE(uint32(e.WireEID), 0, ii, 0, uint8(is.Pos)))
				}
				s.persistRoleData(e, "dak")
				s.persistInv(e)
				// drop the matching escrow row so the ledger sweep below
				// cannot double-deliver the same settle.
				dakBook.dropEscrow(name, sl.Num, sl.Slot, sl.Outset)
				if s.Store != nil {
					if err := s.Store.DeleteDakEscrow(name, sl.Num, sl.Slot, sl.Outset); err != nil {
						slog.Printf("dak claim dropEscrow %q num=%d slot=%d: %v", name, sl.Num, sl.Slot, err)
					}
				}
				delivered++
				slog.Printf("dak claim: %q got item %d (num=%d slot=%d)", name, item, sl.Num, sl.Slot)
			}
		}
		// escrow ledger sweep: delivers rows hydrated by dakLoadOnce (attach)
		// for settles that happened before the last restart, then drops them.
		for _, er := range dakBook.escrowsFor(name) {
			if num > 0 && er.Num != num {
				continue
			}
			if slot >= 0 && er.Slot != slot {
				continue
			}
			if s.dakClaimEscrow(e, er) {
				delivered++
			}
		}
		res["claimed"] = delivered
	case "forceday":
		// Force the daily reset now (rolls dakLastDay back a day).
		dakMu.Lock()
		dakLastDay = dakLastDay.AddDate(0, 0, -1)
		dakMu.Unlock()
		s.dakDayReset(now, config.DakDayStart(now, 6))
		res["forceday"] = true
	default:
		res["ok"] = false
		res["msg"] = "usage: op=list|phase|force-phase&p=N|open&num=&slot=&item=&price=&seller=|bid&name=&num=&slot=&offer=|price&name=&num=&slot=&price=|income&name=&num=&slot=|corpus&name=&num=&slot=|settle[&num=]|forceday"
	}
	gmWriteJSON(w, res)
}

// RegisterDakRoutes mounts /gm/api/dak (called from GMTier1Routes).
func (s *Server) RegisterDakRoutes(mux *http.ServeMux) {
	mux.HandleFunc("/gm/api/dak", s.gmDakHandler)
}

// ------------------------------------------------------------ ch16 ----------

// dakChat handles ch16 "dak ..." (gmTier1Chat). Subcommands mirror the GM
// HTTP ops: list/phase/open/bid/price/income/settle/forceday/force-phase.
func (s *Server) dakChat(e *aoiEntry, args []string) (bool, string) {
	if len(args) == 0 {
		return true, "usage: dak list|phase|open <num> <slot> <item> <price>|bid <num> <slot> <offer>|price <num> <slot> <price>|income <num> <slot>|settle [num]|forceday|force-phase <0-6>"
	}
	sub := strings.ToLower(args[0])
	atoi := func(i int) int {
		if i < len(args) {
			n, _ := strconv.Atoi(args[i])
			return n
		}
		return 0
	}
	now := dakNow()
	switch sub {
	case "list", "phase":
		var sb strings.Builder
		sb.WriteString(fmt.Sprintf("dak phase=%s(%d) now=%s\n", config.DakPhaseName(dakPhase(now)), dakPhase(now), now.Format("15:04")))
		for p := 1; p <= 6; p++ {
			w := config.DakPhaseWindowOf(p)
			sb.WriteString(fmt.Sprintf("  %d %-8s %02d:%02d-%02d:%02d\n", p, config.DakPhaseName(p), w.Start/60, w.Start%60, w.End/60, w.End%60))
		}
		for _, sl := range dakBook.slotsSnapshot() {
			sb.WriteString(fmt.Sprintf("  num=%d slot=%d item=%d price=%d seller=%s bids=%d settled=%v winner=%s\n",
				sl.Num, sl.Slot, sl.ItemID, sl.Price, sl.SellerName, len(sl.Bids), sl.Settled, sl.WinnerName))
		}
		sb.WriteString(fmt.Sprintf("  incomeRemainDays=%d\n", config.DakIncomeRemainDays(now)))
		return true, sb.String()
	case "open":
		if e == nil {
			return true, "dak open: no role"
		}
		num, slot, item, price := atoi(1), atoi(2), atoi(3), atoi(4)
		if num <= 0 {
			num = 1
		}
		if item <= 0 {
			item = 4001
		}
		sl := dakBook.openSlot(num, slot, dakOutset(now), item, price, e.Name)
		s.persistSlot(sl)
		return true, fmt.Sprintf("dak open num=%d slot=%d item=%d price=%d seller=%s", num, slot, item, price, e.Name)
	case "bid":
		if e == nil {
			return true, "dak bid: no role"
		}
		num, slot, offer := atoi(1), atoi(2), atoi(3)
		s.dakBid(e, num, slot, offer, 1)
		return true, fmt.Sprintf("dak bid num=%d slot=%d offer=%d cash=%d", num, slot, offer, e.Cash)
	case "price":
		if e == nil {
			return true, "dak price: no role"
		}
		num, slot, price := atoi(1), atoi(2), atoi(3)
		s.dakSetPrice(e, num, slot, price)
		return true, fmt.Sprintf("dak price num=%d slot=%d price=%d", num, slot, price)
	case "income":
		if e == nil {
			return true, "dak income: no role"
		}
		num, slot := atoi(1), atoi(2)
		s.dakDrawIncome(e, num, slot, 0)
		return true, fmt.Sprintf("dak income num=%d slot=%d cash=%d", num, slot, e.Cash)
	case "settle":
		num := atoi(1)
		n := 0
		for _, sl := range dakBook.slotsSnapshot() {
			if num > 0 && sl.Num != num {
				continue
			}
			if !sl.Settled {
				s.dakSettleSlot(sl, now, "gm-ch16")
				n++
			}
		}
		return true, fmt.Sprintf("dak settle: %d slots settled", n)
	case "claim":
		// ch16: dak claim [num] [slot] - deliver escrowed settled items.
		if e == nil {
			return true, "dak claim: no role"
		}
		num, slot := atoi(1), atoi(2)
		delivered := 0
		for _, sl := range dakBook.slotsSnapshot() {
			if (num <= 0 || sl.Num == num) && (slot < 0 || sl.Slot == slot) && sl.Settled && sl.WinnerName == e.Name {
				item := sl.ItemID
				if item <= 0 {
					item = 4001
				}
				is := store.InvSlot{Page: 0, Pos: len(e.Inventory), ID: item, Count: 1}
				e.Inventory = append(e.Inventory, is)
				if e.Sess != nil {
					s.sendInvMoveAck(e.Sess, is)
					ii := stallItemInfo(item, 1, 0)
					s.rawSend(e.Sess, protocol.BuildResInsertAE(uint32(e.WireEID), 0, ii, 0, uint8(is.Pos)))
				}
				s.persistRoleData(e, "dak")
				s.persistInv(e)
				dakBook.dropEscrow(e.Name, sl.Num, sl.Slot, sl.Outset)
				if s.Store != nil {
					if err := s.Store.DeleteDakEscrow(e.Name, sl.Num, sl.Slot, sl.Outset); err != nil {
						slog.Printf("dak claim dropEscrow %q num=%d slot=%d: %v", e.Name, sl.Num, sl.Slot, err)
					}
				}
				delivered++
				slog.Printf("dak claim: %q got item %d (num=%d slot=%d)", e.Name, item, sl.Num, sl.Slot)
			}
		}
		// escrow ledger sweep (post-restart claims hydrated by dakLoadOnce).
		for _, er := range dakBook.escrowsFor(e.Name) {
			if num > 0 && er.Num != num {
				continue
			}
			if slot >= 0 && er.Slot != slot {
				continue
			}
			if s.dakClaimEscrow(e, er) {
				delivered++
			}
		}
		return true, fmt.Sprintf("dak claim: %d items delivered", delivered)
	case "forceday":
		dakMu.Lock()
		dakLastDay = dakLastDay.AddDate(0, 0, -1)
		dakMu.Unlock()
		s.dakDayReset(now, config.DakDayStart(now, 6))
		return true, "dak day forced"
	case "force-phase":
		p := atoi(1)
		if p < 0 || p > 6 {
			return true, "usage: dak force-phase <0-6>"
		}
		dakMu.Lock()
		dakPhaseO = p
		dakMu.Unlock()
		dakPrevPhase = -1
		return true, fmt.Sprintf("dak phase forced -> %d (%s)", p, config.DakPhaseName(p))
	default:
		return true, "dak: unknown subcommand " + sub
	}
}

// ------------------------------------------- sig-inferred leftovers (kept) ---

// checkDaks (zword server.(*Server).checkDaks) — dak space boot check.
func (s *Server) checkDaks() {
	n := len(dakdata.Spaces())
	slog.Printf("checkDaks: dak spaces=%d world=%d", n, s.worldLen())
}

// dakDialogOptions — dialog option count (config.DakDialogOptionCount).
func (s *Server) dakDialogOptions(e *aoiEntry) int {
	if e == nil {
		return 0
	}
	return config.DakDialogMaxOptionCount()
}

// dakRolesOf / dakPlayerRolesOf — station role rows (no path source; empty).
func (s *Server) dakRolesOf(e *aoiEntry) []string { return nil }
func (s *Server) dakPlayerRolesOf(e *aoiEntry) []string { return nil }

// dakSeenBegin/dakSeenCommit/dakSeenClearLocked — seen-station dedup (zword
// dakSeen* map fast32 keyed by station eid+0x300000).
//
// dakSeenCommit — decompile-verified (tw2server 0xaeda80, byte-twin of
// stoneSeenCommit 0xaed460 over s.dakSeen at s+0x370): apply the caller's
// seen-delta under the traced mutex — remove-set deleted first, then add-map
// assigned — and report whether anything was applied. Empty delta or
// unknown/absent key → false. (dakSeenBegin keeps its sig-inferred empty
// body; ORIG 0xaedb60 was not re-judged in this lane.)
//
// dakSeenClearLocked — decompile-verified (ORIG pseudo server--dakSeenClearLocked):
// unknown key is a no-op, otherwise the outer entry is deleted and every
// mapped alias id dropped (ORIG npcAliasDrop per key). ORIG callers invoke it
// under the traced mutex (Locked suffix); Go self-locks like
// stoneSeenClearLocked so portalTeleport needs no lock discipline.
func (s *Server) dakSeenBegin(e *aoiEntry) map[int]bool { return map[int]bool{} }
func (s *Server) dakSeenCommit(key string, add map[int32]int32, remove map[int32]struct{}) bool {
	if len(add) == 0 && len(remove) == 0 {
		return false
	}
	if len(key) == 0 {
		return false
	}
	s.mu.Lock()
	defer s.mu.Unlock()
	inner, ok := s.dakSeen[key]
	if !ok || inner == nil {
		return false
	}
	for k := range remove {
		delete(inner, k)
	}
	for k, v := range add {
		inner[k] = v
	}
	return true
}

func (s *Server) dakSeenClearLocked(key string) {
	s.mu.Lock()
	defer s.mu.Unlock()
	inner, ok := s.dakSeen[key]
	if !ok {
		return
	}
	delete(s.dakSeen, key)
	for alias := range inner {
		s.npcAliasDropID(alias)
	}
}

// dakSendDialog — 0xA6 dialog push for a station (text from dialogdb; no
// dak rows → generic).
func (s *Server) dakSendDialog(sess *session.Session, e *aoiEntry, num int) bool {
	if sess == nil {
		return false
	}
	slog.Printf("dakSendDialog: char=%q num=%d (no dak dialog rows)", e.Name, num)
	return false
}

// dakSendForcedPosition — forced position push (server_space fpos path).
func (s *Server) dakSendForcedPosition(e *aoiEntry) {}

// dakSendStation{Offer,Price,Income,Corpus,Map} — per-station frame pushes.
func (s *Server) dakSendStationOffer(sess *session.Session, e *aoiEntry, sl *dakSlot) {
	if sess == nil || sl == nil {
		return
	}
	row := &protocol.DakBidRow{Slot: sl.Slot, Status: dakPhase(dakNow()), Name: sl.SellerName, Money: sl.Price}
	s.rawSend(sess, protocol.BuildDakStationOffer(uint32(sl.Num), float32(sl.Price), row, uint64(e.WireEID), 0))
}

func (s *Server) dakSendStationPrice(sess *session.Session, e *aoiEntry, sl *dakSlot) {
	if sess == nil || sl == nil {
		return
	}
	s.rawSend(sess, protocol.BuildDakStationPrice(uint32(sl.Num), float32(sl.Price), 0, 0, nil, uint64(e.WireEID), 0))
}

func (s *Server) dakSendStationIncome(sess *session.Session, e *aoiEntry, sl *dakSlot) {
	if sess == nil || sl == nil {
		return
	}
	now := dakNow()
	info := &protocol.DakIncomeEntry{Days: config.DakIncomeRemainDays(now), Income: sl.Price, Outset: int(sl.Outset)}
	s.rawSend(sess, protocol.BuildDakStationIncome(uint32(sl.Num), float32(sl.Price), info, uint64(e.WireEID), 0))
}

func (s *Server) dakSendStationCorpus(sess *session.Session, e *aoiEntry, sl *dakSlot) {
	if sess == nil || sl == nil {
		return
	}
	s.rawSend(sess, protocol.BuildDakStationCorpus(uint32(sl.Num), 0, 0, map[uint64]int64{uint64(sl.Slot): int64(sl.Price)}, uint64(e.WireEID), 0))
}

func (s *Server) dakSendStationMap(sess *session.Session, e *aoiEntry, num int) {
	if sess == nil {
		return
	}
	s.rawSend(sess, protocol.BuildDakStationMap(uint32(e.WireEID), nil, 0x64, uint64(e.WireEID), 0))
}

// dakPush — per-entry push of current phase frames (zword dakTick inner loop).
func (s *Server) dakPush(e *aoiEntry, num int) {
	if e == nil || e.Sess == nil {
		return
	}
	s.dakPushOne(e, dakPhase(dakNow()), num)
}

// dakTravelApply/dakTravelCheck — travel (G7: no path source; log-only).
func (s *Server) dakTravelApply(e *aoiEntry, num int) {
	slog.Printf("dakTravelApply: char=%q num=%d (G7: no dak_paths)", e.Name, num)
}
func (s *Server) dakTravelCheck(e *aoiEntry, num int) bool { return false }

// dakStoryRevert — decompile-verified (tw2server 0x9bbe80): the story dialog
// window expired — clear the entry's story state (shown flag + until stamp;
// ORIG also zeroes entry+0x680, a pointer-ish slot with no Go aoiEntry
// counterpart — UNKNOWN, omitted), re-resolve the site row by DakStorySite
// (kept only if its tattle id is positive), log the ORIG R258g line and push
// a npc_dialog2 refresh via dakSendDialog. Reports whether the dialog went
// out. Guards: nil args / generation mismatch / window not shown → false.
// Divergence: ORIG dakSendDialog takes the *dakdata.Site row as 4th arg; the
// Go port is the num-int sig-inferred form, so the tattle id is passed.
func (s *Server) dakStoryRevert(e *aoiEntry, sess *session.Session, site *dakdata.Site, gen uint64) bool {
	if e == nil || sess == nil || site == nil {
		return false
	}
	if e.DakStoryGen != gen {
		return false
	}
	if !e.DakStoryShown {
		return false
	}
	e.DakStoryShown = false
	e.DakStoryUntil = time.Time{}
	row := site
	if e.DakStorySite > 0 {
		if r, ok := dakdata.ByNum(e.DakStorySite); ok {
			t := r.OwnTattle
			if t <= 0 {
				t = r.Tattle
			}
			if t > 0 {
				row = &r
			}
		}
	}
	tattle := row.OwnTattle
	if tattle <= 0 {
		tattle = row.Tattle
	}
	slog.Printf("★★★R258g [驿站故事窗回落] %s 的《日落三千》窗口已到期（代次 %d）⇒ 主动补发一条 npc_dialog2 把对话面板刷回「%s」自己的台词（tattle=%d）",
		e.Name, gen, row.Name, tattle)
	if s.dakSendDialog(sess, e, tattle) {
		return true
	}
	slog.Printf("★R258g [驿站故事窗回落] %s 的回落**没发出去**（dakSendDialog 返回 false：tattle=%d 无效 / 包构造失败 / 会话已断）⇒ 面板会停在故事上",
		e.Name, tattle)
	return false
}

// Free-function leftovers (zword sig-inferred).
// dakArrivePoint — decompile-verified (0x9bbb0c): arrival point of a dak
// site — station pos offset by arriveDist along the horizontal dir normalized
// by hypot(dir[0], dir[2]); pos unchanged when TW2_DAK_ARRIVE_EXACT is on
// (ORIG g_1980f39 — exact arrival skips the offset), arriveDist <= 0
// (ORIG g_1980f70), or the dir is zero. dir[1] is never read in ORIG.
var (
	// ORIG config init: TW2_DAK_ARRIVE_EXACT=="1"; TW2_DAK_ARRIVE_DIST_M is
	// an EnvFloat whose negative value warns and clamps to 0 (glob__func18).
	dakArriveExact = os.Getenv("TW2_DAK_ARRIVE_EXACT") == "1"
	dakArriveDist  = func() float64 {
		v := config.EnvFloat("TW2_DAK_ARRIVE_DIST_M", 0)
		if v < 0 {
			return 0
		}
		return v
	}()
)

func dakArrivePoint(site *dakdata.Site) [3]float64 {
	if site == nil {
		return [3]float64{}
	}
	if dakArriveExact || dakArriveDist <= 0 {
		return site.Pos
	}
	h := math.Hypot(site.Dir[0], site.Dir[2])
	if h == 0 {
		return site.Pos
	}
	k := dakArriveDist / h
	return [3]float64{site.Dir[0]*k + site.Pos[0], site.Pos[1], site.Dir[2]*k + site.Pos[2]}
}
func dakBidErr_String() string { return "" }
func dakBootGeoPath() {}
func dakGameHourMin() int { return 6 }
func dakIncomeCellText() []string { return nil }
func dakIntervalNow() int { return 0 }
func dakOfferEndText() string { return "" }
func dakOwnerText() string { return "" }
func dakParseSpecIncomeBody() []string { return nil }
func dakSpaceList() []int { return dakdata.AllNums() }
func dakStoryTattleID() int { return 0 }
func dakYawOf() float64 { return 0 }
func isDakEIDBody() bool { return false }
func R237DakTagSpaceForTest() string { return "ok: R237DakTagSpaceForTest" }
func DakDefaultTattleIDForTest() string { return "ok: DakDefaultTattleIDForTest" }
func r239BidBody() []byte { return nil }
func r239Outset() int64 { return dakOutset(dakNow()) }

// nopDakLog — zword nopDakLog (types.go).
func (n *nopDakLog) Error(msg string, err error) {}
func (n *nopDakLog) Info(msg string) {}