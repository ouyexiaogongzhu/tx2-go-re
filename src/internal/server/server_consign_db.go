// consign-db-persist (#94, 2026-12-30): wire the consign listing lifecycle
// onto the store consign_item table. ORIG verdict (pseudo-text/server):
//   - onConsignItem @0x9ae740 L467: InsertConsignItem right on listing;
//     interval tier = packet kind (0x15180/0x2a300/0x3f480 s, else reject)
//   - consignSettleDue @0x9ade20 is LAZY: single caller onShowConsign
//     @0x9b0720 L76 — no timer; LoadExpiredConsignsByOwner -> state 2,
//     LoadBuybackConsignsByOwner(now,7d,200) -> state 3; consignPersist
//     only when something settled
//   - consignPushAllMine @0x9ad3a0 reads LoadConsignsByOwner from the DB
//     at UI-open; ORIG never keeps a server-lifetime consign list
//   - onUnconsignItem @0x9b0a60 L354: DeleteConsignItem(dbId) then persist;
//     onReconsignItem @0x9b2f20 L383: UpdateConsignRelaunch then persist;
//     onModifyConsign @0x9b2000 L282: UpdateConsignPriceVendee (no persist)
package server

import (
	"fmt"
	"strconv"
	"strings"
	"time"

	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// consignIntervalOf maps the packet kind byte to the ORIG listing duration
// tier (onConsignItem: 0x15180/0x2a300/0x3f480, else -1 = reject).
func consignIntervalOf(kind int) int64 {
	switch kind {
	case 0:
		return 86400
	case 1:
		return 172800
	case 2:
		return 259200
	}
	return -1
}

// consignDbID is the wire <-> row id shape: InsertConsignItem mints dbId
// "C%d" and ORIG consignFindMine compares DbIDU64(row) — the numeric tail.
func consignDbID(id uint64) string { return fmt.Sprintf("C%d", id) }

func (s *Server) consignOwnerDBID(e *aoiEntry) int64 {
	if e == nil {
		return 0
	}
	if e.Sess != nil && e.Sess.CharDBID != 0 {
		return e.Sess.CharDBID
	}
	if s.Store != nil {
		if c, err := s.Store.FindCharacterByNameGlobal(e.Name); err == nil && c != nil {
			return c.ID
		}
	}
	return 0
}

// consignInsert: onConsignItem's store write (ORIG @0x9ae740 L441-467):
// owner tag/name/dbid + itemInfo blob + price + interval tier + startT/endT,
// state 0. The ORIG fee/cash/inventory branches (consignTakeFromInv, cash
// check) stay out — this lane only closes the restart-loss hole.
func (s *Server) consignInsert(sess *session.Session, e *aoiEntry, body []byte) {
	if s.Store == nil || e == nil {
		return
	}
	recs, err := protocol.ParseConsignItem(body)
	if err != nil || len(recs) == 0 {
		slog.Printf("consignInsert: parse fail len=%d", len(body))
		return
	}
	now := time.Now().Unix()
	for _, r := range recs {
		iv := consignIntervalOf(int(r.Kind))
		if iv < 0 {
			slog.Printf("consignInsert: acct=%q kind=%d bad interval tier — skip", sessTag(sess), r.Kind)
			continue
		}
		info, _ := hexBytes(r.NameHex)
		id, err := s.Store.InsertConsignItem(store.ConsignRec{
			OwnerTag:  sessTag(sess),
			OwnerName: e.Name,
			OwnerDBID: s.consignOwnerDBID(e),
			ItemInfo:  info,
			Price:     int(r.Price),
			Interval:  int(iv),
			StartT:    now,
			EndT:      now + iv,
			State:     0,
		})
		if err != nil {
			slog.Printf("consignInsert: acct=%q item=%d price=%d: %v", sessTag(sess), r.ID, r.Price, err)
			continue
		}
		slog.Printf("consignInsert: acct=%q item=%d price=%d interval=%d dbid=C%d", sessTag(sess), r.ID, r.Price, iv, id)
	}
}

// consignUnconsign: onUnconsignItem (ORIG @0x9b0a60 L354): DeleteConsignItem
// per wire dbId, then persist.
func (s *Server) consignUnconsign(sess *session.Session, e *aoiEntry, body []byte) {
	if s.Store == nil {
		return
	}
	for _, id := range protocol.ParseConsignUnconsign(body) {
		if err := s.Store.DeleteConsignItem(consignDbID(id)); err != nil {
			slog.Printf("consignUnconsign: dbid=C%d: %v", id, err)
			continue
		}
		slog.Printf("consignUnconsign: acct=%q dbid=C%d deleted", sessTag(sess), id)
	}
	s.consignPersist(e)
}

// consignModify: onModifyConsign (ORIG @0x9b2000 L282): price update only,
// no persist (ORIG parity). Vendee arg stays empty — the modify packet has
// no vendee field (UNKNOWN in ORIG wire).
func (s *Server) consignModify(sess *session.Session, e *aoiEntry, body []byte) {
	if s.Store == nil || e == nil {
		return
	}
	for _, r := range protocol.ParseConsignModify(body) {
		if err := s.Store.UpdateConsignPriceVendee(consignDbID(r.ID), int(r.Price), ""); err != nil {
			slog.Printf("consignModify: dbid=C%d: %v", r.ID, err)
		}
	}
}

// consignReconsign: onReconsignItem (ORIG @0x9b2f20 L383): relaunch with a
// fresh interval window + state 0, then persist.
func (s *Server) consignReconsign(sess *session.Session, e *aoiEntry, body []byte) {
	if s.Store == nil || e == nil {
		return
	}
	now := time.Now().Unix()
	for _, r := range protocol.ParseConsignReconsign(body) {
		iv := consignIntervalOf(int(r.Kind))
		if iv < 0 {
			continue
		}
		if err := s.Store.UpdateConsignRelaunch(consignDbID(r.ID), int(r.Price), "", int(iv), now, now+iv, 0); err != nil {
			slog.Printf("consignReconsign: dbid=C%d: %v", r.ID, err)
		}
	}
	s.consignPersist(e)
}

// consignSettleDue: ORIG lazy settle (@0x9ade20), called at UI-open time
// from consignRefresh. Expired (state 0 past endT) -> state 2; buyback
// reclaimable (state 2 past endT+interval, 7d window, 200 cap) -> state 3,
// credited a FIXED 1 coin per row via dakCreditCash (ORIG 0x9ae2b8
// `mov $0x1,%edi` before call 0x9ae2d3 — not the listing price).
// Returns the expired count.
func (s *Server) consignSettleDue(e *aoiEntry) int {
	if s.Store == nil || e == nil {
		return 0
	}
	owner := s.consignOwnerDBID(e)
	now := time.Now().Unix()
	settled := 0
	expired, err := s.Store.LoadExpiredConsignsByOwner(owner, e.Name, now, 200)
	if err != nil {
		slog.Printf("consignSettleDue: load expired: %v", err)
	}
	for _, r := range expired {
		if err := s.Store.UpdateConsignState(r.DbID, 2, "", 0); err != nil {
			slog.Printf("consignSettleDue: state2 dbid=%s: %v", r.DbID, err)
			continue
		}
		slog.Printf("consignSettleDue: owner=%q dbid=%s -> state 2 (expired)", e.Name, r.DbID)
		settled++
	}
	buyback, err := s.Store.LoadBuybackConsignsByOwner(owner, e.Name, now, 200)
	if err != nil {
		slog.Printf("consignSettleDue: load buyback: %v", err)
	}
	for _, r := range buyback {
		if err := s.Store.UpdateConsignState(r.DbID, 3, "", 0); err != nil {
			slog.Printf("consignSettleDue: state3 dbid=%s: %v", r.DbID, err)
			continue
		}
		// ORIG credits a fixed 1 coin per reclaimed row (0x9ae2b8
		// `mov $0x1,%edi` → dakCreditCash@0x9d17e0), not the listing
		// price; notice fmt @0xd3b4e8. dakCreditCash pushes the 0x58
		// cash prop and persists role cash (DB write-back 0x778960).
		s.dakCreditCash(e, 1, fmt.Sprintf("★[寄售] %s 到期未取回 ⇒ 系统按 %d 币回收 dbId=%s（物品已消失，钱已入袋）", e.Name, 1, r.DbID))
	}
	return settled
}

// consignPushAllMineRows: ORIG consignPushAllMine read-back (@0x9ad3a0):
// LoadConsignsByOwner from the DB at UI-open; mirrors the rows into the
// s.consigns park map keyed by owner name (only fields the row carries:
// dbid-numeric id, price, kind tier, itemInfo as NameHex).
func (s *Server) consignPushAllMineRows(e *aoiEntry) int {
	if s.Store == nil || e == nil {
		return 0
	}
	rows, err := s.Store.LoadConsignsByOwner(s.consignOwnerDBID(e), e.Name)
	if err != nil {
		slog.Printf("consignPushAllMine: load: %v", err)
		return 0
	}
	hydrated := make([]protocol.ConsignItemRec, 0, len(rows))
	for _, r := range rows {
		rec := protocol.ConsignItemRec{Price: uint32(r.Price)}
		if id, err := strconv.ParseUint(strings.TrimPrefix(r.DbID, "C"), 10, 64); err == nil {
			rec.ID = id
		}
		switch r.Interval {
		case 86400:
			rec.Kind = 0
		case 172800:
			rec.Kind = 1
		case 259200:
			rec.Kind = 2
		}
		rec.NameHex = fmt.Sprintf("%x", r.ItemInfo)
		hydrated = append(hydrated, rec)
	}
	s.consignMu.Lock()
	s.consigns[e.Name] = hydrated
	s.consignMu.Unlock()
	slog.Printf("consignPushAllMine: owner=%q rows=%d (store read-back)", e.Name, len(rows))
	return len(rows)
}

// consignRefresh: the onShowConsign flow (ORIG @0x9b0720 L76-81): settle due
// first, then push-all-mine; persist only when something settled.
func (s *Server) consignRefresh(sess *session.Session, e *aoiEntry) {
	if e == nil {
		return
	}
	if settled := s.consignSettleDue(e); settled > 0 {
		s.consignPersist(e)
	}
	s.consignPushAllMineRows(e)
}
