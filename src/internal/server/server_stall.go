// server_stall.go — G14: SystemTrader shop/stall wire 0x80-0x85 in the
// BW-CKS verified format (claim shop-wire-npc-store; reference impl
// tx2/server-emu/bin/tx2_shop_wire.py, pytest 295 passed; golden bytes
// item=4001 红花散 price=120, cash 5000→4880→4940).
//
// Wire (def 0304c62b SystemTrader type 119, servconn.cpp:1450-1464
// wire id = 0x80|exposedIndex, body starts with entityID u32 LE):
//
//	c2s  use()=0x80  turnPage(page,stamp)=0x81  detail(page,pos)=0x82
//	     buy(page,pos,count)=0x83   — 玩家把东西卖给 NPC
//	     sell(page,pos,count,destPage,destPos)=0x84 — 玩家向 NPC 买
//	     retrieve()=0x85
//	s2c  stall_open=0x80 (NPC_NO u16 + page u8 + RATIO f32 + ITEM_INFO)
//	     stall_send_keep=0x81  stall_send_semi=0x82 (PYTHON marshal
//	     [(pos,item_id,cwrap)])  stall_send_full=0x83  stall_retrieve=0x84
//	     cash = Avatar property 24 → 0x58 u32; inventory res_insert 0xAE /
//	     res_remove 0xAF (tx2_items.py ITEM_INFO 15 fields).
//
// Replaces the old BuildStallSemiArgs tagged path (protocol/tagged.go
// [u8 kind][u16 price][blob] was a go-re invention, pk-75810870).
package server

import (
	"context"
	"encoding/binary"
	"strconv"
	"sync"
	"time"

	"go.opentelemetry.io/otel/attribute"
	"go.opentelemetry.io/otel/codes"

	"tx2/internal/guidenpc"
	"tx2/internal/itemdata"
	"tx2/internal/obs"
	"tx2/internal/obstrace"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
	"tx2/internal/textenc"
)

// stallGridPage: client store grid is 8x6 (b5a3eadd.py:32 NUM_GRID).
const stallGridPage = 8 * 6

// stallDefaultGoods mirrors tx2_shop_rules.DEFAULT_GOODS (红花散/止血丹/
// 铜叶/长刀) — used when the guidenpc shop table carries no items.
var stallDefaultGoods = []int{4001, 4002, 5001, 1001}

type stallLastSold struct {
	ItemID int
	Count  int
	Price  int // 买回价 = 卖出价（reference: retrieve 扣 sell price）
}

type stallShop struct {
	mu       sync.Mutex
	EID      uint32 // wire entity id（c2s 帧里的eid）
	ShopType uint16 // stall_open NPC_NO（客户端只当 cache key）
	PlaceID  int
	Name     string
	Goods    []int        // 货架品项（协议 8x6 页布局由 pageRows 排）
	Buy      map[int]int  // item → NPC 卖价
	Sell     map[int]int  // item → NPC 收购价
	Stamps   map[int]uint64
	LastSold map[uint32]stallLastSold // player eid → 上一件卖出的东西
}

var (
	stallShopsMu sync.Mutex
	stallShops   = map[uint32]*stallShop{}
	stallByPlace = map[int]uint32{}
)

// stallItemInfo builds the ITEM_INFO wire element for an item with the
// shop price overrides (cwrap = stack count on the shelf / in bag).
// stallInfoFields maps itemdata fields onto the wire item-info struct and
// GBK-encodes the name; shared by ITEM_INFO (0x80/0x83) and res_insert 0xBB.
func stallInfoFields(itemID, cwrap, price int) (protocol.StallItemInfo, []byte) {
	it, ok := itemdata.Get(itemID)
	var info protocol.StallItemInfo
	name := ""
	if ok {
		name = it.Name
		info = protocol.StallItemInfo{
			Type:  uint8(it.Type),
			Stype: uint8(it.Stype),
			Pr:    uint32(it.Pr),
			Rpr:   uint32(it.Rpr),
			Wt:    uint16(it.Wt),
			Lv:    uint8(it.Lv),
			Mwrap: uint16(it.Mwrap),
		}
	}
	if price > 0 {
		info.Pr = uint32(price)
	}
	info.Cwrap = uint16(cwrap & 0xffff)
	nameB, err := encodeStallGBK(name)
	if err != nil {
		nameB = []byte(name)
	}
	return info, nameB
}

func stallItemInfo(itemID, cwrap, price int) []byte {
	info, nameB := stallInfoFields(itemID, cwrap, price)
	return protocol.BuildStallItemInfo(uint16(itemID), nameB, info)
}

func encodeStallGBK(s string) ([]byte, error) {
	return textenc.EncodeGBK(s)
}

// stallPriceText renders a price as 金(10000)/银(100)/铜(1) with zero units
// omitted — golden 25 賬目樣本：250→2银50铜、729000→72金90银、10000000→1000金。
func stallPriceText(n int) string {
	out := ""
	if g := n / 10000; g > 0 {
		out += strconv.Itoa(g) + "金"
	}
	if s := n / 100 % 100; s > 0 {
		out += strconv.Itoa(s) + "银"
	}
	if c := n % 100; c > 0 {
		out += strconv.Itoa(c) + "铜"
	}
	if out == "" {
		return "0铜" // 零金額邊界：不留空串（golden 無此樣本，約定值）
	}
	return out
}

// registerStallShop wires a world trader entry into the stall shop table.
// Called from spawnStallsAndTraders / ensureNPCsSpawned for SystemTrader
// and shop-family NPCs (stalls/traders=51 live).
func (s *Server) registerStallShop(eid uint32, placeID int, name string, goods []int) {
	if len(goods) == 0 {
		goods = stallDefaultGoods
	}
	buy := map[int]int{}
	sell := map[int]int{}
	for _, id := range goods {
		if it, ok := itemdata.Get(id); ok {
			buy[id] = it.Pr
			// reference golden (tx2_shop_wire pytest / task G14): 5000
			// →buy 1×4001@pr120→ 4880 →sell 1×4001@60→ 4940. NPC 收购价
			// = 买价的一半（pr/2），与 rpr 无关。
			sell[id] = it.Pr / 2
			if sell[id] == 0 {
				sell[id] = it.Rpr
			}
		}
	}
	sh := &stallShop{
		EID: eid, ShopType: uint16(eid & 0xffff), PlaceID: placeID,
		Name: name, Goods: goods, Buy: buy, Sell: sell,
		Stamps: map[int]uint64{}, LastSold: map[uint32]stallLastSold{},
	}
	stallShopsMu.Lock()
	stallShops[eid] = sh
	stallByPlace[placeID] = eid
	stallShopsMu.Unlock()
}

func stallShopByEid(eid uint32) *stallShop {
	stallShopsMu.Lock()
	defer stallShopsMu.Unlock()
	return stallShops[eid]
}

// stallShopForEntry resolves the shop for a world entry (propMeta side
// table carries the place id for spawned traders).
func (s *Server) stallShopForEntry(e *aoiEntry) *stallShop {
	if e == nil {
		return nil
	}
	if sh := stallShopByEid(uint32(e.WireEID)); sh != nil {
		return sh
	}
	meta := propMetaOf(e.Key)
	if meta.PlaceID > 0 {
		if eid, ok := stallByPlace[meta.PlaceID]; ok {
			return stallShopByEid(eid)
		}
		// lazily register: quest/skill NPCs with a shop family become traders
		goods := guidenpc.ShopItemsOf(meta.PlaceID)
		s.registerStallShop(uint32(e.WireEID), meta.PlaceID, e.Name, goods)
		return stallShopByEid(uint32(e.WireEID))
	}
	return nil
}

// stallStamp mirrors tx2_shop_wire._stamp: ms clock, monotonic per (eid,page).
func (sh *stallShop) stallStamp(page int) uint64 {
	s := uint64(time.Now().UnixMilli()) & 0xFFFFFFFFFFFF
	if prev := sh.Stamps[page]; s <= prev {
		s = prev + 1
	}
	sh.Stamps[page] = s
	return s
}

// stallPageRows lays goods out on the client 8x6 grid → [(pos,item,cwrap)].
// ORIG 0x82 semi rows carry cwrap=1 unconditionally — pcap 8/8 shops
// (罗三/方玄 mwrap=30 items included) send 1, same as the 0x83 detail rows
// (orig-shop-goods-20261231 §2; the old mwrap-carrying reading is falsified).
func stallPageRows(goods []int, page int) []protocol.StallSemiRow {
	start := page * stallGridPage
	var rows []protocol.StallSemiRow
	for i, id := range goods[start:] {
		if i >= stallGridPage {
			break
		}
		rows = append(rows, protocol.StallSemiRow{Pos: i, ItemID: id, Cwrap: 1})
	}
	return rows
}

func stallPageCount(goods []int) int {
	if len(goods) == 0 {
		return 1
	}
	return (len(goods) + stallGridPage - 1) / stallGridPage
}

// onStallOrAttackIE disambiguates the IE 0x82 collision: stall detail is
// [eid u32][page u8][pos u8] (6B, eid = a registered shop) while the attack
// uplink (pk-20603134) is [cellEID=0 u32][targetObjectID u32] (8B).
func (s *Server) onStallOrAttackIE(sess *session.Session, body []byte) {
	if len(body) == 6 {
		eid := binary.LittleEndian.Uint32(body[0:4])
		if stallShopByEid(eid) != nil {
			s.onStallC2S(sess, 0x82, body)
			return
		}
	}
	// G10: 7-byte corpse pickup [corpseEID u32][index u8][page u8][pos u8]
	// (MSG_C2S_GET_ITEM getItem, dial2 tx2_item_wire) vs the 8-byte attack
	// uplink [cellEID=0 u32][targetID u32] (pk-20603134). Length disambiguation.
	if len(body) == 7 {
		s.onCorpseGetItem(sess, body)
		return
	}
	s.onAttackIE(sess, body)
}

// stallOpName maps the 0x80-0x85 mid to a short op label for span attrs
// (enums only — never item ids or names).
func stallOpName(mid byte) string {
	ops := [6]string{"open", "turn_page", "detail", "buy", "sell", "retrieve"}
	if mid >= 0x80 && mid <= 0x85 {
		return ops[mid-0x80]
	}
	return "unknown"
}

// onStallC2S dispatches a client stall cell-method frame. mid = IE id
// (0x80-0x85); body = mercury IE payload ([eid u32 LE][args], possibly
// with the old-dial [00][lenBE16] gap prefix).
func (s *Server) onStallC2S(sess *session.Session, mid byte, body []byte) {
	// OBS-L5 span: stall purchase decision. Attrs: opcode/eid/op/outcome only.
	_, span := obstrace.StartSpan(context.Background(), "game.stall_op",
		attribute.Int("tx2.mid", int(mid)),
		attribute.String("tx2.op", stallOpName(mid)))
	defer span.End()
	d := make([]byte, 0, len(body)+1)
	d = append(d, mid)
	d = append(d, body...)
	eid, args, ok := protocol.ParseStallC2S(mid, d)
	if !ok {
		span.SetStatus(codes.Error, "parse_fail")
		s.logUnknownIe(mid, len(body))
		return
	}
	obstrace.SetAttrs(span, attribute.Int("tx2.eid", int(eid)))
	sh := stallShopByEid(eid)
	if sh == nil {
		// eid 也可能是 placeID（dialogShopOpen 未spawn世界實體時以
		// placeID 登記）——走 stallByPlace 别名。
		stallShopsMu.Lock()
		if aliasEid, ok := stallByPlace[int(eid)]; ok {
			sh = stallShops[aliasEid]
		}
		stallShopsMu.Unlock()
	}
	if sh == nil {
		// 帧认得是商店幀但这颗 eid 还没登记货架（例如 ensureNPCsSpawned
		// 直接生成的 SystemTrader）：尝试按世界入口登记。
		if e := s.entryByWireEID(eid); e != nil {
			sh = s.stallShopForEntry(e)
		}
	}
	if sh == nil {
		span.SetStatus(codes.Error, "no_shop")
		slog.Printf("stall c2s mid=0x%02x eid=%d: no shop registered", mid, eid)
		return
	}
	e := s.entryOfSession(sess)
	peid := uint32(0)
	if e != nil {
		peid = uint32(e.WireEID)
	}
	switch mid {
	case 0x80: // use → stall_open + cash（ORIG 無 stall 對白幀）
		s.stallOpen(sess, e, sh, peid)
	case 0x81: // turnPage(page u8|u16, stamp u64)
		s.stallTurnPage(sess, sh, args)
	case 0x82: // detail(page, pos)
		s.stallDetail(sess, sh, args)
	case 0x83: // buy(page,pos,count) — 玩家卖给 NPC
		s.stallBuyFromPlayer(sess, e, sh, args, peid)
	case 0x84: // sell(page,pos,count,destPage,destPos) — 玩家向 NPC 买
		s.stallSellToPlayer(sess, e, sh, args, peid)
	case 0x85: // retrieve — 买回上一件卖出的东西
		s.stallRetrieve(sess, e, sh, peid)
	default:
		s.logUnknownIe(mid, len(body))
	}
}

// stallOpen: use() → stall_open (0x80) + cash (0x58).
// 2026-12-27：ORIG 無 stall 0xA6 對白發送路徑（orig-dialog-shape-evidence
// §3：goresym 無 BuildNpcDialogText、golden 下行 0 幀 payload-a6）——招呼语
// 幀刪除，use 直接走 stall_open + cash。
func (s *Server) stallOpen(sess *session.Session, e *aoiEntry, sh *stallShop, peid uint32) {
	npcEID := sh.EID
	pages := stallPageCount(sh.Goods)
	s.rawSend(sess, protocol.BuildStallOpen(npcEID, sh.ShopType, uint8(pages), 1.0, nil))
	if e != nil {
		// golden §1.4：開窗 cash push varlen mid=0xd8（body 8B 不變）。
		s.rawSend(sess, protocol.BuildCashSyncD8(peid, uint32(max32(e.Cash, 0))))
	}
	slog.Printf("stall open: eid=%d place=%d name=%q goods=%d pages=%d cash=%d",
		sh.EID, sh.PlaceID, sh.Name, len(sh.Goods), pages, sh.CashOf(e))
}

func (sh *stallShop) CashOf(e *aoiEntry) int {
	if e == nil {
		return 0
	}
	return e.Cash
}

// stallTurnPage: stamp 吻合缓存 → stall_send_keep (0x81)，否则 semi (0x82)。
func (s *Server) stallTurnPage(sess *session.Session, sh *stallShop, args []byte) {
	sh.mu.Lock()
	defer sh.mu.Unlock()
	var page int
	var stamp uint64
	if len(args) == 9 {
		page = int(args[0])
		stamp = binary.LittleEndian.Uint64(args[1:9])
	} else if len(args) == 10 {
		page = int(binary.LittleEndian.Uint16(args[0:2]))
		stamp = binary.LittleEndian.Uint64(args[2:10])
	} else {
		slog.Printf("stall turnPage: bad args len=%d", len(args))
		return
	}
	if cached, ok := sh.Stamps[page]; ok && stamp == cached && stamp != 0 {
		s.rawSend(sess, protocol.BuildStallKeep(sh.EID, sh.ShopType, uint8(page), cached))
		slog.Printf("stall keep: eid=%d page=%d stamp=%d", sh.EID, page, cached)
		return
	}
	newStamp := sh.stallStamp(page)
	rows := stallPageRows(sh.Goods, page)
	s.rawSend(sess, protocol.BuildStallSemi(sh.EID, sh.ShopType, uint8(page), newStamp, rows))
	slog.Printf("stall semi: eid=%d page=%d rows=%d stamp=%d", sh.EID, page, len(rows), newStamp)
}

// stallDetail: (page,pos) → stall_send_full (0x83) with the shop buy price.
func (s *Server) stallDetail(sess *session.Session, sh *stallShop, args []byte) {
	sh.mu.Lock()
	defer sh.mu.Unlock()
	var page, pos int
	if len(args) == 2 {
		page, pos = int(args[0]), int(args[1])
	} else if len(args) == 3 {
		page = int(binary.LittleEndian.Uint16(args[0:2]))
		pos = int(args[2])
	} else {
		return
	}
	rows := stallPageRows(sh.Goods, page)
	for _, r := range rows {
		if r.Pos != pos {
			continue
		}
		price := sh.Buy[r.ItemID]
		// golden §1.2（shop-replay-verify.md）：0x83 ITEM_INFO 的 cwrap 恆 1，
		// 即使 mwrap=30；貨架疊放數規則只屬 0x82 semi 行。
		ii := stallItemInfo(r.ItemID, 1, price)
		s.rawSend(sess, protocol.BuildStallFull(sh.EID, sh.ShopType, uint8(page), uint8(pos), ii))
		slog.Printf("stall full: eid=%d page=%d pos=%d item=%d price=%d", sh.EID, page, pos, r.ItemID, price)
		return
	}
	slog.Printf("stall detail miss: eid=%d page=%d pos=%d", sh.EID, page, pos)
}

// stallSellToPlayer: c2s sell(0x84) = 玩家向 NPC 买。扣钱 + res_insert 0xBB
// + 0x9a 賬目 + cash 0xd8。Golden 時序 up0x84 → BB → 0x9a → 0xd8
// (shop-bag-insert-verify.md §1.4)。Golden: 5000 →买 1×4001@120→ 4880。
func (s *Server) stallSellToPlayer(sess *session.Session, e *aoiEntry, sh *stallShop, args []byte, peid uint32) {
	sh.mu.Lock()
	defer sh.mu.Unlock()
	if e == nil {
		return
	}
	var page, pos int
	var count uint32
	var destPage, destPos int
	switch len(args) {
	case 5: // page u8 pos u8 count u8 destPage destPos
		page, pos, count = int(args[0]), int(args[1]), uint32(args[2])
		destPage, destPos = int(args[3]), int(args[4])
	case 6: // count u16
		page, pos = int(args[0]), int(args[1])
		count = uint32(binary.LittleEndian.Uint16(args[2:4]))
		destPage, destPos = int(args[4]), int(args[5])
	case 8: // count u32
		page, pos = int(args[0]), int(args[1])
		count = binary.LittleEndian.Uint32(args[2:6])
		destPage, destPos = int(args[6]), int(args[7])
	default:
		slog.Printf("stall sell: bad args len=%d", len(args))
		return
	}
	if count == 0 {
		count = 1
	}
	var itemID int
	for _, r := range stallPageRows(sh.Goods, page) {
		if r.Pos == pos {
			itemID = r.ItemID
			break
		}
	}
	if itemID == 0 {
		// obs-l2: boundary fact only — the business return is unchanged.
		act := s.factNewAction()
		att := factAttemptID(sessTagOf(sess), 0, page, pos, count, destPos)
		// F3: snapshot the real state — a deny with fabricated zeros would
		// read as "untouched" to R-PUR-01.
		cashBefore, invBefore := e.Cash, len(e.Inventory)
		req := s.factCtx(sess, e, act, att, obs.FactPurchaseRequested)
		req.Page, req.Pos, req.Count = int64(page), int64(pos), int64(count)
		s.factEmit(req)
		d := s.factCtx(sess, e, act, att, obs.FactPurchaseDecision)
		d.Decision, d.Reason = "deny", "no_item"
		d.Page, d.Pos, d.Count = int64(page), int64(pos), int64(count)
		d.CashBefore, d.CashAfter = int64(cashBefore), int64(cashBefore)
		d.InvLenBefore, d.InvLenAfter = int64(invBefore), int64(invBefore)
		d.SnapKnown = true
		s.factEmit(d)
		slog.Printf("stall sell reject: no item page=%d pos=%d", page, pos)
		return
	}
	unit := sh.Buy[itemID]
	total := unit * int(count)
	// obs-l2: request/decision facts — snapshot before any mutation.
	act := s.factNewAction()
	att := factAttemptID(sessTagOf(sess), itemID, page, pos, count, destPos)
	if att == e.lastBuyAtt {
		// D5 (fix-w1/stall-dedup): identical attempt id is always a resend,
		// not a repurchase — refuse before any mutation. Deterministic on
		// purpose: att folds destPos in, but destPos is only a client frame
		// field (0x84 args destPage/destPos), not the placement outcome:
		// granted items go through stallFindSlot, which may stack onto an
		// existing slot, so a repeated att means the same client frame
		// replayed (inferred from golden: two real buys differ in destPos).
		dup := s.factCtx(sess, e, act, att, obs.FactPurchaseDecision)
		dup.Decision, dup.Reason = "deny", "duplicate_attempt"
		dup.ItemID, dup.Unit, dup.Count, dup.Total = int64(itemID), int64(unit), int64(count), int64(total)
		dup.Page, dup.Pos = int64(page), int64(pos)
		dup.CashBefore, dup.CashAfter = int64(e.Cash), int64(e.Cash)
		dup.InvLenBefore, dup.InvLenAfter = int64(len(e.Inventory)), int64(len(e.Inventory))
		dup.SnapKnown = true
		s.factEmit(dup)
		slog.Printf("stall sell DUP: char=%q att=%s item=%d count=%d, no re-charge", e.Name, att, itemID, count)
		return
	}
	e.factNoteAction(act)
	cashBefore, invBefore := e.Cash, len(e.Inventory)
	req := s.factCtx(sess, e, act, att, obs.FactPurchaseRequested)
	req.ItemID, req.Page, req.Pos, req.Count = int64(itemID), int64(page), int64(pos), int64(count)
	s.factEmit(req)
	if e.Cash < total {
		d := s.factCtx(sess, e, act, att, obs.FactPurchaseDecision)
		d.Decision, d.Reason = "deny", "insufficient_cash"
		d.ItemID, d.Unit, d.Count, d.Total = int64(itemID), int64(unit), int64(count), int64(total)
		d.Page, d.Pos = int64(page), int64(pos)
		d.CashBefore, d.CashAfter = int64(e.Cash), int64(e.Cash)
		d.InvLenBefore, d.InvLenAfter = int64(invBefore), int64(len(e.Inventory))
		d.SnapKnown = true
		s.factEmit(d)
		slog.Printf("stall sell DENY cash: char=%q need=%d have=%d item=%d", e.Name, total, e.Cash, itemID)
		return
	}
	d := s.factCtx(sess, e, act, att, obs.FactPurchaseDecision)
	d.Decision, d.ItemID, d.Unit, d.Count, d.Total = "accept", int64(itemID), int64(unit), int64(count), int64(total)
	d.Page, d.Pos = int64(page), int64(pos)
	d.CashBefore, d.InvLenBefore = int64(cashBefore), int64(invBefore)
	d.SnapKnown = true
	s.factEmit(d)
	e.Cash -= total
	db := s.factCtx(sess, e, act, att, obs.FactCurrencyDebited)
	db.ItemID, db.Unit, db.Count, db.Total = int64(itemID), int64(unit), int64(count), int64(total)
	db.CashBefore, db.CashAfter, db.DeltaCash = int64(cashBefore), int64(e.Cash), int64(e.Cash-cashBefore)
	s.factEmit(db)
	e.lastBuyAtt = att // D5 (fix-w1/stall-dedup): arm the resend guard
	// 背包入账：堆叠先找同 item 的 slot，否则新格。
	slot := stallFindSlot(e, itemID, int(count))
	var newPage, newPos int
	if slot < 0 {
		newPos = len(e.Inventory) & 0xff
		e.Inventory = append(e.Inventory, store.InvSlot{Page: 0, Pos: newPos, ID: itemID, Count: int(count)})
	} else {
		e.Inventory[slot].Count += int(count)
		newPage, newPos = e.Inventory[slot].Page, e.Inventory[slot].Pos
	}
	gr := s.factCtx(sess, e, act, att, obs.FactInventoryGranted)
	gr.ItemID, gr.Count, gr.Unit, gr.Total = int64(itemID), int64(count), int64(unit), int64(total)
	gr.Page, gr.Pos, gr.Slot = int64(newPage), int64(newPos), int64(slot)
	gr.InvLenBefore, gr.InvLenAfter = int64(invBefore), int64(len(e.Inventory))
	s.factEmit(gr)
	s.pushStallResInsertBB(e.Sess, peid, itemID, int(count), newPage, newPos)
	// golden §1.3：購入後 0x9a 賬目，文本恆「买下 %s ×%d，花费 %s。」。
	name := ""
	if it, ok := itemdata.Get(itemID); ok {
		name = it.Name
	}
	ledger := "买下 " + name + " ×" + strconv.Itoa(int(count)) +
		"，花费 " + stallPriceText(total) + "。"
	lb, err := encodeStallGBK(ledger)
	if err != nil {
		lb = []byte(ledger)
	}
	s.rawSend(e.Sess, protocol.BuildStallLedger(peid, lb))
	s.rawSend(e.Sess, protocol.BuildCashSyncD8(peid, uint32(max32(e.Cash, 0))))
	resp := s.factCtx(sess, e, act, att, obs.FactResponseSent)
	resp.ResultCode, resp.FrameOps = "ok", []string{"0xBB res_insert", "0x9a ledger", "0xd8 cash"}
	s.factEmit(resp)
	slog.Printf("stall sell OK: char=%q item=%d x%d unit=%d total=%d cash=%d dest=(%d,%d)",
		e.Name, itemID, count, unit, total, e.Cash, destPage, destPos)
}

// stallBuyFromPlayer: c2s buy(0x83) = 玩家把 (page,pos) 背包格卖给 NPC。
// ORIG decomp onGuideBuy@0xafc540（shop-sell-evidence.md §1.5/§4）：page=payload[4]、
// pos=payload[5]、count=連續寬 LE 寬=len-6（decomp :141-143 遞減迴圈）、payload 長度閘≤15；
// count==0→1、count>疊量→clamp、
// cash(0x148)+=total。下行 mid 對齊 ORIG builders 0xBC/0xBB/0xD8（§1.4）。
// golden 全 session 賣出 0 幀 ⇒ 賣出路徑幀序無 golden 對窗（decomp 單源；實測 NOT_RUN）。
// ORIG 逐疊 20B/14B blob 與 func_afe280 身分未追符號（§3 NOT_RUN）——TODO 待補，不硬猜。
func (s *Server) stallBuyFromPlayer(sess *session.Session, e *aoiEntry, sh *stallShop, args []byte, peid uint32) {
	sh.mu.Lock()
	defer sh.mu.Unlock()
	if e == nil {
		return
	}
	// ORIG payload 長度閘 len-7>8 → 拒收（§1.5 :124-125，0x4D 路徑 :126-137）；args 為去 eid u32 尾段。
	if len(args) < 3 || len(args) > 11 {
		slog.Printf("stall buy: bad args len=%d", len(args))
		return
	}
	page, pos := int(args[0]), int(args[1])
	var count uint32
	for i := len(args) - 1; i >= 2; i-- { // ORIG decomp :141-143 遞減迴圈 ⇒ 連續寬 LE，寬=len-6（objdump afc771-afc788 同證）
		count = count<<8 | uint32(args[i])
	}
	// 注：ORIG binary 以 64-bit %rax 累進；此處 uint32 於寬 5..9 且值>2^31 時回繞（多被 clamp 掩蓋，auditsell nits#3）。
	if count == 0 {
		count = 1
	}
	// 背包 (page,pos) 格
	idx := -1
	for i := range e.Inventory {
		if e.Inventory[i].Page == page && e.Inventory[i].Pos == pos {
			idx = i
			break
		}
	}
	if idx < 0 {
		slog.Printf("stall buy reject: invalid slot page=%d pos=%d", page, pos)
		return
	}
	slot := e.Inventory[idx]
	if int(count) > slot.Count {
		count = uint32(slot.Count)
	}
	unit := sh.Sell[slot.ID]
	if unit == 0 {
		if it, ok := itemdata.Get(slot.ID); ok {
			unit = it.Rpr
			if unit == 0 {
				unit = it.Pr / 2
			}
		}
	}
	total := unit * int(count)
	e.Cash += total
	slot.Count -= int(count)
	e.Inventory[idx].Count = slot.Count // slot 是值拷貝，不寫回 bag 永遠不減
	// lastSold（retrieve 用）
	sh.LastSold[peid] = stallLastSold{ItemID: slot.ID, Count: int(count), Price: unit}
	if slot.Count <= 0 {
		e.Inventory = append(e.Inventory[:idx], e.Inventory[idx+1:]...)
		s.pushStallResRemove(e.Sess, peid, page, pos)
	} else {
		s.pushStallResInsertBB(e.Sess, peid, slot.ID, slot.Count, slot.Page, slot.Pos)
	}
	s.rawSend(e.Sess, protocol.BuildCashSyncD8(peid, uint32(max32(e.Cash, 0))))
	slog.Printf("stall buy OK: char=%q item=%d x%d unit=%d total=%d cash=%d",
		e.Name, slot.ID, count, unit, total, e.Cash)
}

// stallRetrieve: c2s retrieve(0x85) → stall_retrieve 0x84 + cash + res_insert。
func (s *Server) stallRetrieve(sess *session.Session, e *aoiEntry, sh *stallShop, peid uint32) {
	sh.mu.Lock()
	defer sh.mu.Unlock()
	if e == nil {
		return
	}
	ls, ok := sh.LastSold[peid]
	if !ok || ls.ItemID == 0 {
		slog.Printf("stall retrieve: nothing to retrieve char=%q", e.Name)
		return
	}
	total := ls.Price * ls.Count
	if e.Cash < total {
		slog.Printf("stall retrieve DENY cash: need=%d have=%d", total, e.Cash)
		return
	}
	e.Cash -= total
	slot := stallFindSlot(e, ls.ItemID, ls.Count)
	var newPage, newPos int
	if slot < 0 {
		newPos = len(e.Inventory) & 0xff
		e.Inventory = append(e.Inventory, store.InvSlot{Page: 0, Pos: newPos, ID: ls.ItemID, Count: ls.Count})
	} else {
		e.Inventory[slot].Count += ls.Count
		newPage, newPos = e.Inventory[slot].Page, e.Inventory[slot].Pos
	}
	ii := stallItemInfo(ls.ItemID, ls.Count, 0)
	s.rawSend(sess, protocol.BuildStallRetrieve(sh.EID, ii))
	s.pushStallResInsert(e.Sess, peid, ls.ItemID, ls.Count, newPage, newPos)
	s.rawSend(e.Sess, protocol.BuildCashProp24(peid, uint32(max32(e.Cash, 0))))
	delete(sh.LastSold, peid)
	slog.Printf("stall retrieve OK: char=%q item=%d x%d price=%d cash=%d",
		e.Name, ls.ItemID, ls.Count, ls.Price, e.Cash)
}

// pushStallResInsert: Role res_insert 0xAE (kind=INV 0, ITEM_INFO, page, pos).
func (s *Server) pushStallResInsert(sess *session.Session, peid uint32, itemID, count, page, pos int) {
	if sess == nil {
		return
	}
	ii := stallItemInfo(itemID, count, 0)
	s.rawSend(sess, protocol.BuildResInsertAE(peid, 0, ii, uint8(page), uint8(pos)))
}

// pushStallResInsertBB: Role res_insert 0xBB（kind=0 背包格插入，golden 購入
// 時序 up0x84→BB→0x9a→0xd8，shop-bag-insert-verify.md §1.4；
// orig-resinsert-bb-evidence.md §1.2）。
func (s *Server) pushStallResInsertBB(sess *session.Session, peid uint32, itemID, count, page, pos int) {
	if sess == nil {
		return
	}
	info, nameB := stallInfoFields(itemID, count, 0)
	s.rawSend(sess, protocol.BuildResInsertBB(peid, uint16(itemID), nameB, info, uint8(page), uint8(pos)))
}

// pushStallResRemove: Role res_remove 0xBC（ORIG BuildResRemove__810200.c →
// func_803a60(0xffffffbc)；golden 0xBC×23 帶體 7B，shop-sell-evidence.md §1.3/§1.4）。
func (s *Server) pushStallResRemove(sess *session.Session, peid uint32, page, pos int) {
	if sess == nil {
		return
	}
	s.rawSend(sess, protocol.BuildResRemoveBC(peid, 0, uint8(page), uint8(pos)))
}

func stallInvSlot(page, itemID, count int) store.InvSlot {
	return store.InvSlot{Page: page, Pos: 0, ID: itemID, Count: count}
}

func max32(v, lo int) int {
	if v < lo {
		return lo
	}
	return v
}

// entryByWireEID finds a world entry by wire entity id.
func (s *Server) entryByWireEID(wire uint32) *aoiEntry {
	for _, e := range s.worldValues() {
		if e != nil && uint32(e.WireEID) == wire {
			return e
		}
	}
	return nil
}

func stallFindSlot(e *aoiEntry, itemID, count int) int {
	for i := range e.Inventory {
		if e.Inventory[i].ID == itemID && e.Inventory[i].Count+count <= stallStackCap(itemID) {
			return i
		}
	}
	return -1
}

func stallStackCap(itemID int) int {
	if it, ok := itemdata.Get(itemID); ok && it.Mwrap > 0 {
		return it.Mwrap
	}
	return 1
}