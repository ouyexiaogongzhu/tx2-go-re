package server

import (
	"encoding/hex"
	"math"
	"os"
	"strings"
	"time"
	"tx2/internal/config"
	"tx2/internal/itemdata"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// sig-inferred: tx2/internal/server.(*Server).broadcastToViewersOfPlayer
func (s *Server) broadcastToViewersOfPlayer(e *aoiEntry, pkt []byte) {
	if e == nil || len(pkt) == 0 {
		return
	}
	for _, o := range s.worldValues() {
		if o == e || o.Sess == nil || o.SpaceID != e.SpaceID || dist2(o.Pos, e.Pos) > 2500.0 {
			continue
		}
		s.rawSend(o.Sess, pkt)
	}
}

// decompile-verified: tx2/internal/server.(*Server).broadcastPlayerHpAfterHit @ 0xa44fe0.
// Binary: e.HP = hp then broadcastToViewersOfPlayer(e, closure) — the closure
// (0xa45080, not separately decompiled) builds the packet; vital pushes in this
// binary are single-u32 propType 0x25 (HP) frames per pushVital @ 0x985d80.
// Round-7B fix: old BuildEntityProperty(0x40|162 = 0xE2) hit the >0x3f guard
// and returned nil — HP-after-hit broadcasts never reached the client. MHP tail
// was a go-re invention (no binary MHP vital push exists).
func (s *Server) broadcastPlayerHpAfterHit(e *aoiEntry, hp, mhp int) {
	if e == nil {
		return
	}
	_ = mhp
	e.HP = hp
	s.broadcastToViewersOfPlayer(e, protocol.BuildEntityProperty(uint32(e.WireEID), 0x25,
		u32le(uint32(hp)), 0, 0, 0))
}

// ORIG sendInvMoveAck @0xa7af20 (objdump tw2106serverc v1.1, 2026-12-22).
// Args (self, sess, entry, fromPage, fromPos, num, toPage, toPos, kind);
// kind=r11 selects the config msgID+SubIdx pair (NOT an invented method id,
// NOT a fixed entity 1):
//   kind 1 AvatarResExchange  0x19d6b52 + SubIdx 0x19d70a8 (=0xbd / 1, init @0x52abb7,
//        selfcheck @0xbb4fbe asserts)
//   kind 2 AvatarResMoveWhole 0x19d6b54 + SubIdx 0x19d70c0 (=0xbd / 2, init @0x52abc9)
//   else AvatarResMovePart    0x19d6b53 + SubIdx 0x19d70b8 (=0xbd / 3, init @0x52abdb)
// entry nil → return (@0xa7af49); eid = entry+0x18 (@0xa7b0c7 mov 0x18(%rcx),%rbx).
// Body kind1/2 6B [00][fromPage][fromPos][00][toPage][toPos] (@0xa7afa7
// movl $0,0x4b + movw $0,0x4f + dil/sil/r9b/r10b at +1/+2/+4/+5); kind3 7B
// [00][fromPage][fromPos][num][00][toPage][toPos] (@0xa7b05c movl zeroes +
// dil/sil/r8b/r9b/r10b at +1/+2/+3/+5/+6).
// Frame = protocol.BuildEntityClientMethodSub(msgID, eid, subIdx, body,0,0,0)
// (@0xa7b0e0: eax=msgID, rbx=eid, rcx=subIdx, rdi/rsi/r8=body, r9=r10=0).
// The wrapper keeps the give-item call sites (gm/dak/quest/dialog) on the
// kind-2 whole-slot move with from=to=slot; the old hard-coded method 0x1A /
// entity 1 / [u16 page][u16 pos][u32 id][u16 count] body had no ORIG basis.
func (s *Server) sendInvMoveAck(sess *session.Session, slot store.InvSlot) {
	if sess == nil {
		return
	}
	e := s.entryOfSession(sess)
	if e == nil {
		return
	}
	s.sendInvMoveAckKind(sess, e, invMoveKindMoveWhole, slot.Page, slot.Pos, slot.Count, slot.Page, slot.Pos)
}

// ORIG-true kind variants (evidence in sendInvMoveAck comment).
func (s *Server) sendInvMoveAckKind(sess *session.Session, e *aoiEntry, kind int, fromPage, fromPos, num, toPage, toPos int) {
	var msgID byte
	var subIdx int64
	var body []byte
	switch kind {
	case invMoveKindExchange:
		msgID, subIdx = config.AvatarResExchangeMsgID, config.AvatarResExchangeSubIdx
		body = []byte{0, byte(fromPage), byte(fromPos), 0, byte(toPage), byte(toPos)}
	case invMoveKindMoveWhole:
		msgID, subIdx = config.AvatarResMoveWholeMsgID, config.AvatarResMoveWholeSubIdx
		body = []byte{0, byte(fromPage), byte(fromPos), 0, byte(toPage), byte(toPos)}
	default:
		msgID, subIdx = config.AvatarResMovePartMsgID, config.AvatarResMovePartSubIdx
		body = []byte{0, byte(fromPage), byte(fromPos), byte(num), 0, byte(toPage), byte(toPos)}
	}
	pkt := protocol.BuildEntityClientMethodSub(uint32(msgID), uint32(e.WireEID), uint8(subIdx), body, 0, 0, 0)
	s.rawSend(sess, pkt)
}

// ORIG kind arg values (r11 @0xa7af90 / @0xa7aff3 / else @0xa7b04d).
const (
	invMoveKindExchange  = 1
	invMoveKindMoveWhole = 2
	invMoveKindMovePart  = 3
)

// sig-inferred: tx2/internal/server.(*Server).addSwordCountersAndPush
func (s *Server) addSwordCountersAndPush() {
	n := s.worldLen()
	_ = n
	slog.Printf("addSwordCountersAndPush: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).applyMonHpMulToAll
func (s *Server) applyMonHpMulToAll(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("applyMonHpMulToAll: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).applyQuestHenshin
func (s *Server) applyQuestHenshin(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("applyQuestHenshin: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).applySchoolChange
func (s *Server) applySchoolChange(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("applySchoolChange: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).applyStateFxThenIcon
func (s *Server) applyStateFxThenIcon(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("applyStateFxThenIcon: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).armHenshinExpiry
func (s *Server) armHenshinExpiry() {
	n := s.worldLen()
	_ = n
	slog.Printf("armHenshinExpiry: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).armLoadRepush
func (s *Server) armLoadRepush() {
	n := s.worldLen()
	_ = n
	slog.Printf("armLoadRepush: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).avupBuild
func (s *Server) avupBuild() {
	n := s.worldLen()
	_ = n
	slog.Printf("avupBuild: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).avupDropTag
func (s *Server) avupDropTag() {
	n := s.worldLen()
	_ = n
	slog.Printf("avupDropTag: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).avupGetAnchor
func (s *Server) avupGetAnchor() {
	n := s.worldLen()
	_ = n
	slog.Printf("avupGetAnchor: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).avupGetSelfAnchor
func (s *Server) avupGetSelfAnchor() {
	n := s.worldLen()
	_ = n
	slog.Printf("avupGetSelfAnchor: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).avupSetAnchor
func (s *Server) avupSetAnchor() {
	n := s.worldLen()
	_ = n
	slog.Printf("avupSetAnchor: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).avupSetSelfAnchor
func (s *Server) avupSetSelfAnchor() {
	n := s.worldLen()
	_ = n
	slog.Printf("avupSetSelfAnchor: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).broadcastFlashFX
func (s *Server) broadcastFlashFX(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("broadcastFlashFX: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).broadcastHenshin
func (s *Server) broadcastHenshin(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("broadcastHenshin: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).broadcastShapeshift
func (s *Server) broadcastShapeshift(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("broadcastShapeshift: eid=%d space=%d", e.EID, e.SpaceID)
}

// clampPatrolR — decompile-verified (tw2server 0xb2cf00): r<=0 passes
// through; cap = config float (TW2_MON_PATROL_CAP_M in this port; the ORIG
// config key behind g_19818a0 is unmapped) with cap<=0 meaning off —
// passes through; r<=cap passes through; else warn-log + cap. No floor
// here (ORIG has none); the floor-10 caller default lives in
// monsterHomeStep.
func (s *Server) clampPatrolR(r float64) float64 {
	if r <= 0 {
		return r
	}
	capR := config.EnvFloat("TW2_MON_PATROL_CAP_M", 0)
	if capR <= 0 {
		return r
	}
	if r <= capR {
		return r
	}
	slog.Printf("clampPatrolR: r=%.3f > cap=%.3f clamped=%.3f", r, capR, capR)
	return capR
}

// sig-inferred: tx2/internal/server.(*Server).clearQuestHenshin
func (s *Server) clearQuestHenshin() {
	n := s.worldLen()
	_ = n
	slog.Printf("clearQuestHenshin: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).consignPushAllMine
func (s *Server) consignPushAllMine(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("consignPushAllMine: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).consignPushMine
func (s *Server) consignPushMine(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("consignPushMine: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).consignTakeFromInv
func (s *Server) consignTakeFromInv(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("consignTakeFromInv: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).flushChatChannelSet
func (s *Server) flushChatChannelSet() {
	n := s.worldLen()
	_ = n
	slog.Printf("flushChatChannelSet: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).flushEquipPend
func (s *Server) flushEquipPend() {
	n := s.worldLen()
	_ = n
	slog.Printf("flushEquipPend: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).flushFriendPend
func (s *Server) flushFriendPend() {
	n := s.worldLen()
	_ = n
	slog.Printf("flushFriendPend: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).flushInventoryPend
func (s *Server) flushInventoryPend(e *aoiEntry) {
	// why: ORIG aoiEnter.func9 @0x977400 tail-calls flushInventoryPend
	// @0xa23d80 — one 0xBB res_insert per inventory cell at world entry
	// (empty bag sends 0 frames, ORIG anchor 0); Go left this a no-caller
	// stub, so the entry window carried no props family and the client
	// stopped acking (lane ⑧ props-rca f519616e).
	if e == nil || e.Sess == nil {
		return
	}
	for _, c := range e.Inventory {
		s.sendResInsertRow(e, uint16(c.ID), c.Count, 0, uint8(c.Page), uint8(c.Pos))
	}
}

// sendResInsertRow frames one 0xBB item card (ORIG sendResInsert@0xa22860
// -> BuildResInsert@0x7eca20): body = eid u32LE + BuildResInsertBBBody
// minus its own leading eid (same [4:] strip as sendExchangeItemRows).
func (s *Server) sendResInsertRow(e *aoiEntry, itemID uint16, cwrap int, kind, page, pos uint8) {
	info, nameB := stallInfoFields(int(itemID), cwrap, 0)
	body := append(u32le(uint32(e.WireEID)),
		protocol.BuildResInsertBBBody(uint32(e.WireEID), itemID, nameB, info, kind, page, pos)[4:]...)
	s.chanSeqSend(e.Sess, s.chanMethodFrame(e.Sess, 0xbb, body))
}

// sig-inferred: tx2/internal/server.(*Server).flushLoadDirty
func (s *Server) flushLoadDirty() {
	n := s.worldLen()
	_ = n
	slog.Printf("flushLoadDirty: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).flushShortcutPend
func (s *Server) flushShortcutPend() {
	n := s.worldLen()
	_ = n
	slog.Printf("flushShortcutPend: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).flushTeamPend
func (s *Server) flushTeamPend() {
	n := s.worldLen()
	_ = n
	slog.Printf("flushTeamPend: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).forceLoadRepush
func (s *Server) forceLoadRepush() {
	n := s.worldLen()
	_ = n
	slog.Printf("forceLoadRepush: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).freshRepushEID
func (s *Server) freshRepushEID() {
	n := s.worldLen()
	_ = n
	slog.Printf("freshRepushEID: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).friendPushRow
func (s *Server) friendPushRow(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendPushRow: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).friendTPAskRemote
func (s *Server) friendTPAskRemote(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPAskRemote: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).friendTPProgressDone
func (s *Server) friendTPProgressDone(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPProgressDone: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).itemCoolPush
func (s *Server) itemCoolPush(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("itemCoolPush: eid=%d space=%d", e.EID, e.SpaceID)
}

// decompile-verified: koboldCoolPush @ 0xa2b120 (orig-kobold-evidence.md
// §1.4): 0xBD/sub46 order_cool_down，order 鍵 3（orderToId(3)=格 11，格號由
// 客戶端自己算，服務端不發）；與返回神石（鍵 1）／斂財鬼（鍵 4）共用
// TW2_ORDER_CD 線、槽位不撞；只發本人。早退：entry nil／無 conn／cool<=0。
// ORIG 的 carrier(g_19d73a0)==0 早退不移植：go-re orderCoolDownWire() 是常數
// 0x50（config_impl.go），分支恆死。cd 單位與逐位元組線形屬 §3 UNVERIFIED，
// body 沿 go-re 既有 orderID+cd 雙 u32 形。
func (s *Server) koboldCoolPush(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	cool := config.KoboldCoolSec()
	if cool <= 0 {
		return
	}
	body := append(u32le(3), u32le(uint32(cool))...)
	pkt := protocol.BuildEntityClientMethodSub(uint32(config.AvatarOrderCoolDownMsgID), uint32(e.WireEID), uint8(config.AvatarOrderCoolDownSubIdx), body, 0, 0, 0)
	s.rawSend(e.Sess, s.chanWrap(pkt))
	slog.Printf("★[土地公公] order_cool_down(msgID=0x%02X sub=%d) id=3(kobold) cd=%d 秒（⚠ 与返回神石共用 TW2_ORDER_CD）", config.AvatarOrderCoolDownMsgID, config.AvatarOrderCoolDownSubIdx, cool)
}

// sig-inferred: tx2/internal/server.(*Server).landHitState
func (s *Server) landHitState() {
	n := s.worldLen()
	_ = n
	slog.Printf("landHitState: world=%d", n)
}

// decompile-verified: mammonCoolPush @ extract/pseudo-text/server/__*Server.mammonCoolPush.c
// （e152f965）: 0xBD/sub46 order_cool_down，order 鍵 4（與返回神石鍵 1／土地公公
// 鍵 3 共用 TW2_ORDER_CD 線、槽位不撞，orig-kobold-evidence.md R241）；只發本人。
// 早退：entry nil／無 conn／cool<=0。ORIG 的 carrier(g_19d73a0)==0 早退不移植：
// go-re orderCoolDownWire() 是常數 0x50（config_impl.go），分支恆死。
func (s *Server) mammonCoolPush(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	cool := config.MammonCoolSec()
	if cool <= 0 {
		return
	}
	body := append(u32le(4), u32le(uint32(cool))...)
	pkt := protocol.BuildEntityClientMethodSub(uint32(config.AvatarOrderCoolDownMsgID), uint32(e.WireEID), uint8(config.AvatarOrderCoolDownSubIdx), body, 0, 0, 0)
	s.rawSend(e.Sess, s.chanWrap(pkt))
	slog.Printf("★[斂財鬼] order_cool_down(msgID=0x%02X sub=%d) id=4(mammon) cd=%d 秒（⚠ 与返回神石/土地公公共用 TW2_ORDER_CD）", config.AvatarOrderCoolDownMsgID, config.AvatarOrderCoolDownSubIdx, cool)
}

// sig-inferred: tx2/internal/server.(*Server).markLoadDirty
func (s *Server) markLoadDirty() {
	n := s.worldLen()
	_ = n
	slog.Printf("markLoadDirty: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).maybeSendChatChannelSet
func (s *Server) maybeSendChatChannelSet() {
	n := s.worldLen()
	_ = n
	slog.Printf("maybeSendChatChannelSet: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).mountApply
func (s *Server) mountApply(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("mountApply: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).mountApplyAfterProgress
func (s *Server) mountApplyAfterProgress(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("mountApplyAfterProgress: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).onAttribUp
func (s *Server) onAttribUp(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onAttribUp: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}

// sig-inferred: tx2/internal/server.(*Server).onDiscardEquipment
func (s *Server) onDiscardEquipment(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDiscardEquipment: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}

// decompile-grounded: tx2/internal/server.(*Server).onDoEmote
// (ORIG 0xa7bec0 + ParseDoEmote 0xa7b800: body[0]=count, then count pickle
// ints; (id,target)=(ints[0],ints[1]). Parse failure = ORIG error path
// (log only, no push).
func (s *Server) onDoEmote(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDoEmote: tag=%q len=%d", sessTag(sess), len(body))
	if e == nil {
		return
	}
	// ORIG ParseDoEmote 0xa7b800: body[0]=count, then count pickle ints;
	// (id,target)=(ints[0],ints[1]). Parse failure = ORIG error path
	// (log only, no push).
	if len(body) < 1 || len(body) < 1+int(body[0]) {
		return
	}
	ints := protocol.DecodePickleInts(body[1 : 1+int(body[0])])
	if len(ints) < 2 {
		return
	}
	s.pushEmote(e, ints[0], ints[1])
}

// sig-inferred: tx2/internal/server.(*Server).onExchangeInv
func (s *Server) onExchangeInv(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onExchangeInv: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}

// decompile-grounded: tx2/internal/server.(*Server).onExchangeInvEqu
// (dispatchIE case 0x99, ORIG 0x9e2560; ParseExchangeInvEqu @0x9e03a0).
// Evidence reports/obs-v3.2/equip-state-0x99-evidence.md (sha256 ba3b54f9...)
// 1.2-1.4: parse body (tail 3B = (page,pos,part), part<0xa), gate (inv cell
// empty AND equ slot empty -> no-op, no burst), swap inv<->equ on the held
// slices, persist equipment immediately (ORIG SaveCharacterEquipment, 1.4),
// then push the own-attr burst. golden-1222: ORIG answers every accepted 0x99
// with the burst ~3-9ms later - event-driven, no schedule (D12 removed the
// timed re-push; this client-triggered path does not restore it).
// TODO(evidence): ORIG gates with proven strings but unproven internals are
// NOT implemented (evidence 1.3/3): R488 幻化閘 (@0xd426b8), 裝備類型閘
// (@0xd27668), R252 EquipGateVerdict (@0xd24355, level-field source
// unexpanded), world-table entry lookup (@0xd17d58). Rejected parses do not
// touch state and do not burst (ORIG 无法解析（不动手）@0xd16330).
func (s *Server) onExchangeInvEqu(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onExchangeInvEqu: tag=%q len=%d", sessTag(sess), len(body))
	if e == nil {
		return
	}
	page, pos, part, ok := parseExchangeInvEqu(body)
	if !ok {
		return
	}
	e.Signal++
	invBefore := append([]store.InvSlot(nil), e.Inventory...)
	equBefore := append([]store.EquipSlot(nil), e.Equipment...)
	if !exchangeInvEquState(e, page, pos, part) {
		return
	}
	s.persistExchangeInvEqu(e)
	s.sendExchangeItemRows(e, invBefore, equBefore)
	s.sendOwnAttrRows(e)
}

// sendExchangeItemRows — the item-card rows ORIG pushes between the state
// swap and the attr burst (equip-state-0x99-evidence §1.5 static order:
// syncInvCell → sendEquipRemove → sendEquipInsert+pushEquipDurAt, then the
// attr family). Rows derive from the exchangeInvEquState diff:
//   bb kind=0 — inventory cell that gained an item (equ→inv; golden win5 1st
//               bb: 木弓 kind=0 page=0 pos=4)
//   bc        — inventory cell that was emptied (inv→equ; golden win1/2/3/6
//               bodies 000000/000001/000002/000005 = [0][page][pos]). The
//               sendEquipRemove decompile (0x9e1da0, low-confidence store
//               order) shows byte0=2, contradicted 4/4 by golden — golden
//               wins (fix-log).
//   bb kind=2 — equip slot written (golden: page=0, pos=slot; resinsert-bb
//               verify §1.2 kind=2 同形 kind=0).
//   bd        — durability of that slot: [06][slot][mdur u16][mdur u16]
//               [rpr u32]. Shape from golden 6/6 windows (leading 06 and the
//               doubled u16 not ORIG-read directly, g_1725606 indirect);
//               mdur/rpr match itemdata for all five golden items (弓130/62
//               鞋210/1035 冠210/1552 袍220/2712 劍260/6412).
// NOT covered (inferred branches, evidence §2 — fix-log): golden win4/7
// re-wear (no bc, no d6) and win5's missing bc alongside the double bb.
func (s *Server) sendExchangeItemRows(e *aoiEntry, invBefore []store.InvSlot, equBefore []store.EquipSlot) {
	if e == nil || e.Sess == nil {
		return
	}
	sess := e.Sess
	eid := u32le(uint32(e.WireEID))
	mk := func(msgID byte, payload []byte) {
		body := append(append([]byte{}, eid...), payload...)
		s.chanSeqSend(sess, s.chanMethodFrame(sess, msgID, body))
	}
	invHad := func(list []store.InvSlot, page, pos int) bool {
		for _, c := range list {
			if c.Page == page && c.Pos == pos {
				return true
			}
		}
		return false
	}
	// equ→inv: the cell that gained an item (ORIG syncInvCell row).
	for _, c := range e.Inventory {
		if invHad(invBefore, c.Page, c.Pos) {
			continue
		}
		info, nameB := stallInfoFields(c.ID, c.Count, 0)
		// BuildResInsertBBBody 已含前導 eid u32，mk 會再補一份 → 取 [4:]
		mk(0xbb, protocol.BuildResInsertBBBody(uint32(e.WireEID), uint16(c.ID), nameB, info, 0, uint8(c.Page), uint8(c.Pos))[4:])
	}
	// inv→equ: the emptied cell (ORIG sendEquipRemove).
	for _, c := range invBefore {
		if invHad(e.Inventory, c.Page, c.Pos) {
			continue
		}
		mk(0xbc, []byte{0, uint8(c.Page), uint8(c.Pos)})
	}
	// equip slot written: bb kind=2 (sendEquipInsert) + bd (pushEquipDurAt).
	for _, slot := range e.Equipment {
		written := true
		for _, b := range equBefore {
			if b.Part == slot.Part && b.ID == slot.ID {
				written = false
				break
			}
		}
		if !written {
			continue
		}
		info, nameB := stallInfoFields(slot.ID, 1, 0) // golden kind=2 cwrap=1
		mk(0xbb, protocol.BuildResInsertBBBody(uint32(e.WireEID), uint16(slot.ID), nameB, info, 2, 0, uint8(slot.Part), uint16(slot.Dur))[4:])
		mdur, rpr := uint16(slot.Dur), uint32(slot.MaxDur)
		if it, ok := itemdata.Get(slot.ID); ok {
			mdur, rpr = uint16(it.Mdur), uint32(it.Rpr)
		}
		b := []byte{0x06, uint8(slot.Part)} // 前導 06：golden 6/6 窗常量（ORIG g_1725606 間接，未直讀）
		b = append(b, byte(mdur), byte(mdur>>8))
		b = append(b, byte(mdur), byte(mdur>>8))
		b = append(b, byte(rpr), byte(rpr>>8), byte(rpr>>16), byte(rpr>>24))
		mk(0xbd, b)
	}
}

// parseExchangeInvEqu — ParseExchangeInvEqu @0x9e03a0 (evidence 1.2):
// accepted shapes: len==3 minimal (直接取 3B @0xcd839b); len>=7 with tail 3B
// (page,pos,part) and prefix len-3 bytes all-zero (clean @0xd0654c) or
// non-zero (still accepted, logged suspicious @0xd0fe9f). len<3 or 4..6 ->
// reject (ORIG v6<7 branch; no accepted form in evidence for 4..6).
// part>=0xa -> reject (part 越界 @0xcfe1f0).
func parseExchangeInvEqu(body []byte) (page, pos, part int, ok bool) {
	if len(body) == 3 {
		page, pos, part = int(body[0]), int(body[1]), int(body[2])
	} else if len(body) >= 7 {
		tail := body[len(body)-3:]
		page, pos, part = int(tail[0]), int(tail[1]), int(tail[2])
		for _, b := range body[:len(body)-3] {
			if b != 0 {
				slog.Printf("parseExchangeInvEqu: 前导非全 0 —— 存疑, still accepted")
				break
			}
		}
	} else {
		return 0, 0, 0, false
	}
	if part >= 0xa {
		slog.Printf("parseExchangeInvEqu: part=%d >= 0xa 越界, reject", part)
		return 0, 0, 0, false
	}
	return page, pos, part, true
}

// exchangeInvEquState — ORIG ExchangeInvEqu (evidence 1.4): swap inv cell
// (page,pos) <-> equipment slot part on the entry's held slices (player
// +0x2e0 inventory / +0x300 equipment). Both empty -> 空閘 reject
// (@0xd10218): no state change, no burst. Returns whether the swap happened.
// TODO(evidence): ORIG InvPutInst/EquipSetInst internals (0x58-stride scan,
// cell+0/+8 keys, whether the equip landing slot is corrected by item type)
// are unproven — direct slot swap here; EquipSlot.WearMilli has no InvSlot
// column and is dropped on equ->inv moves.
func exchangeInvEquState(e *aoiEntry, page, pos, part int) bool {
	invIdx, equIdx := -1, -1
	for i := range e.Inventory {
		if e.Inventory[i].Page == page && e.Inventory[i].Pos == pos {
			invIdx = i
			break
		}
	}
	for i := range e.Equipment {
		if e.Equipment[i].Part == part {
			equIdx = i
			break
		}
	}
	if invIdx < 0 && equIdx < 0 {
		slog.Printf("exchangeInvEquState: (%d,%d)->part%d 背包空且该位无装备, reject", page, pos, part)
		return false
	}
	switch {
	case invIdx >= 0 && equIdx >= 0: // both held: swap in place
		inv := e.Inventory[invIdx]
		equ := e.Equipment[equIdx]
		e.Equipment[equIdx] = store.EquipSlot{Part: equ.Part, ID: inv.ID,
			Count: inv.Count, Star: inv.Star, Props: inv.Props,
			Dur: inv.Dur, MaxDur: inv.MaxDur, Broken: inv.Broken}
		e.Inventory[invIdx] = store.InvSlot{Page: inv.Page, Pos: inv.Pos, ID: equ.ID,
			Count: equ.Count, Star: equ.Star, Props: equ.Props,
			Dur: equ.Dur, MaxDur: equ.MaxDur, Broken: equ.Broken}
	case invIdx >= 0: // equip from the cell into the empty slot
		inv := e.Inventory[invIdx]
		e.Equipment = append(e.Equipment, store.EquipSlot{Part: part, ID: inv.ID,
			Count: inv.Count, Star: inv.Star, Props: inv.Props,
			Dur: inv.Dur, MaxDur: inv.MaxDur, Broken: inv.Broken})
		e.Inventory = append(e.Inventory[:invIdx], e.Inventory[invIdx+1:]...)
	default: // unequip into the empty cell
		equ := e.Equipment[equIdx]
		e.Inventory = append(e.Inventory, store.InvSlot{Page: page, Pos: pos, ID: equ.ID,
			Count: equ.Count, Star: equ.Star, Props: equ.Props,
			Dur: equ.Dur, MaxDur: equ.MaxDur, Broken: equ.Broken})
		e.Equipment = append(e.Equipment[:equIdx], e.Equipment[equIdx+1:]...)
	}
	slog.Printf("exchangeInvEquState: (%d,%d)->(page=%d,pos=%d,part=%d) applied", page, pos, page, pos, part)
	return true
}

// persistExchangeInvEqu — ORIG handler calls SaveCharacterEquipment
// synchronously at exchange time (evidence 1.4: player +0x300 slice written
// to the character row immediately, not at logout). The swap also mutates the
// inventory slice; evidence proves only the equipment write — the inventory
// write here is an inferred consistency guard, not a proven ORIG step.
func (s *Server) persistExchangeInvEqu(e *aoiEntry) {
	if s.Store == nil || e.Sess == nil || e.Sess.CharDBID <= 0 {
		return
	}
	c := roleToCharacter(e)
	if err := s.Store.SaveCharacterEquipment(c); err != nil {
		slog.Printf("persistExchangeInvEqu: equipment %q: %v", e.Name, err)
	}
	if err := s.Store.SaveCharacterInventory(c); err != nil { // inferred (evidence 1.4 只証 equipment)
		slog.Printf("persistExchangeInvEqu: inventory %q: %v", e.Name, err)
	}
}

// sendOwnAttrRows pushes the own-attr row set ORIG sends after each equip
// exchange. golden-1222 evidence (frames.json sha256 d8c16d73..., bursts at
// t=466.038/1073.506/1074.260/1074.786/1075.385/1076.077/1076.633, each
// 3-9ms after the upstream IE 0x99): bc,bb,bd,d6,c3,c4,e5,e6,e4,cb,cc,da,
// e9,c7. Here: the attr-family rows d6,c3,c4,e5,e6,e4,cb,cc,da,e9 in golden
// order, then c7 (weapon attack range, float32). COLANCE (evidence 5.2):
// the earlier "c7 NOT emitted" note was wrong — golden emits c7 in 7/7
// windows, win1-4 bow=30.0 / win5-7 melee=3.0 float32 (frames.json), and
// ORIG pushCombatProps tail-calls pushAtkRange (1.5). bc/bb/bd item-card
// rows are emitted by sendExchangeItemRows just before this (fix/equip-bcbd);
// golden win4/win7's missing bc/d6 conditional branch is not implemented
// (inferred, evidence 2) — d6 rides every burst here. cd never rides the burst (audit: zero
// cd frames on eid=2 9c01 stream). cb/cc are equipment-driven via
// DerivedStatsForAttrWithEquipCombat (orig-equip-derived-evidence.md 1.2,
// pk-0fefd80c); the unresolved cc1 delta+7 (3.2) is not compensated.
func (s *Server) sendOwnAttrRows(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	sess := e.Sess
	eid := u32le(uint32(e.WireEID))
	lv := e.Level
	if lv < 1 {
		lv = 1
	}
	mk := func(msgID byte, payload []byte) {
		body := append(append([]byte{}, eid...), payload...)
		s.chanSeqSend(sess, s.chanMethodFrame(sess, msgID, body))
	}
	d6 := entryAspect15B(e.AppearanceHex, e.Equipment)
	mk(0xd6, d6[:])
	mk(0xc3, u32le(uint32(config.MaxHPForSchool(e.School, lv))))
	mk(0xc4, u32le(uint32(config.MaxSPForSchool(e.School, lv))))
	mk(0xe5, u32le(uint32(e.HP)))
	mk(0xe6, u32le(uint32(e.SP)))
	base := config.AttrBaseForLevelSchool(lv, e.School)
	attrib := make([]byte, 0, 26)
	for _, v := range config.AttributeSlots13(base, e.AttribAdd) {
		attrib = append(attrib, u16le(uint16(v))...)
	}
	mk(0xe4, attrib)
	b := base
	for i := range b {
		b[i] += e.AttribAdd[i]
	}
	equipIDs := make([]int, 0, len(e.Equipment))
	for _, slot := range e.Equipment {
		equipIDs = append(equipIDs, slot.ID)
	}
	d := config.DerivedStatsForAttrWithEquipCombat(b, equipIDs)
	pmk := u32le(uint32(len(d.PhyMagic)))
	for _, v := range d.PhyMagic {
		pmk = append(pmk, u16le(uint16(v))...)
	}
	mk(0xcb, pmk)
	hac := u32le(uint32(len(d.HitAvoidCri)))
	for _, v := range d.HitAvoidCri {
		hac = append(hac, u16le(uint16(v))...)
	}
	mk(0xcc, hac)
	maxLoad := e.LoadMax
	if maxLoad <= 0 {
		maxLoad = config.MaxLoadFinal(10, lv)
	}
	mk(0xda, u32le(uint32(maxLoad)))
	mk(0xe9, u16le(uint16(e.AttribPoint)))
	// c7 tail row: eid + float32 weapon attack range. Source: itemdata
	// range col (木弓 1104=30, 天羅劍 1066=3 — matches golden float32 values);
	// the bare-hand default 3.0 matches the melee windows but is unproven
	// for a truly empty equipment slice (TODO: ORIG no-weapon value).
	rng := 3.0
	for _, slot := range e.Equipment {
		if it, ok := itemdata.Get(slot.ID); ok && it.Rng > int(rng) {
			rng = float64(it.Rng)
		}
	}
	mk(0xc7, u32le(math.Float32bits(float32(rng))))
}

// sig-inferred: tx2/internal/server.(*Server).onFriendApply
func (s *Server) onFriendApply(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onFriendApply: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}

// sig-inferred: tx2/internal/server.(*Server).onSaveShortcut
func (s *Server) onSaveShortcut(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSaveShortcut: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}

// sig-inferred: tx2/internal/server.(*Server).onShapeShift
func (s *Server) onShapeShift(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onShapeShift: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Henshin = int(u32at(body, 0))
		s.pushShapeshift(e)
	}
}

// onTeamApply (ORIG 0xb4bb40; lane #23): target OID = LE32 of the LAST 4
// body bytes (decompile :104-109); resolve entryByOIDLocked; target nil ->
// log + system notice (ORIG sendChatToPlayer with a 0x33-byte rodata text,
// bytes unrecovered — inferred notice); target == self -> log; otherwise
// sendTeamAsk(op=2, sender, targetName).
func (s *Server) onTeamApply(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onTeamApply: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	if e == nil {
		return
	}
	if len(body) < 4 {
		slog.Printf("onTeamApply: short body len=%d", len(body))
		return
	}
	oid := teamAskOIDArg(body)
	t := s.entryByOIDLocked(oid)
	if t == nil {
		slog.Printf("onTeamApply: target oid=%d not online", oid)
		s.sendChatToPlayer(e, e.Name, "組隊對象不在線上") // inferred notice text
		return
	}
	if t == e {
		slog.Printf("onTeamApply: self-ask ignored (oid=%d)", oid)
		return
	}
	s.sendTeamAsk(2, e, t.Name, 0)
}

// sig-inferred: tx2/internal/server.(*Server).portProxyPush
func (s *Server) portProxyPush(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portProxyPush: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).ppRegenTick
func (s *Server) ppRegenTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("ppRegenTick", time.Since(s.tickT0()))
}

// sig-inferred: tx2/internal/server.(*Server).progressEnd
// decompile-verified: tx2/internal/server.(*Server).progressEnd @ 0xa748e0
// (pseudo 122L): clears the entry's progress deadline (+0x198) + anchor flag
// (+0x1c0), then pushes a progress-end client-method frame and
// progressBroadcastPeers text. The ORIG method id (g_19d6b4f) / body word
// (g_19d7090) are init-time constants not yet recovered and Go
// progressBroadcastPeers is a stub — state clear only, frame omitted until
// the id is known (flagged in re/audit-status-c1r5.tsv).
func (s *Server) progressEnd(e *aoiEntry, ok bool, reason string) {
	if e == nil {
		return
	}
	e.ProgressUntil = 0
	e.ProgressAnchorOK = false
	slog.Printf("progressEnd: %q ok=%v reason=%q", e.Name, ok, reason)
}

// behavior-inferred: tx2/internal/server.(*Server).pushAspectForce — no
// pushAspectForce symbol in the 14-exe bundle. Round-7B: routed via
// BuildAvatarPropUpdate propType 0xE0 => wire msgID 0xA0 (attr channel, the
// E2E-asserted 158|0x40/160|0x40 family). G16 (2026-12-17): payload was nil
// (body [u32 eid] only) — now the real attr block per property-channel
// verified claim (lv/aspect/physique only via 0x40|propertyDataID):
// [u32 lv][aspect 15B][physique 9B][6xu32 str con dex iq vit pow]
// (protocol.BuildAttrBlockPayload). aspect/physique come from the entry's
// AppearanceHex/PhysiqueHex blobs; attrs from config.AttrBaseFinal with the
// standard grow table (buildAttrStd: 2.0/1.6/1.2/1.4/1.0/1.0).
func (s *Server) pushAspectForce(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, s.buildAvatarPropUpdate0E0(e))
	slog.Printf("pushAspectForce: eid=%d pushed payload=%dB", e.EID, len(s.attrBlockOf(e)))
}

// attrBlockOf builds the G16 0xE0 attr payload for an entry:
// lv + aspect(15B) + physique(9B) + str/con/dex/iq/vit/pow (u32 each).
func (s *Server) attrBlockOf(e *aoiEntry) []byte {
	lv := uint32(max1(e.Level, 1))
	var aspect, physique []byte
	if b, err := hexDecodeString(e.AppearanceHex); err == nil {
		aspect = b
	}
	if b, err := hexDecodeString(e.PhysiqueHex); err == nil {
		physique = b
	}
	// attrs: base(level) + equip adds, standard grow (config.buildAttrStd).
	base := config.BaseAttributeBuf(max1(e.Level, 1))
	grow := [6]float64{2.0, 1.6, 1.2, 1.4, 1.0, 1.0}
	final := config.AttrBaseFinal(base, e.AttribAdd, grow, max1(e.Level, 1))
	var attrs [6]uint32
	for i := 0; i < 6; i++ {
		attrs[i] = uint32(max1(final[i], 0))
	}
	return protocol.BuildAttrBlockPayload(lv, aspect, physique, attrs)
}

// buildAvatarPropUpdate0E0 — 0xE0 wire frame with the real attr payload.
func (s *Server) buildAvatarPropUpdate0E0(e *aoiEntry) []byte {
	return protocol.BuildAvatarPropUpdate(uint32(e.WireEID), 0xE0, s.attrBlockOf(e), 0, 0, 0)
}

func hexDecodeString(h string) ([]byte, error) {
	if h == "" {
		return nil, nil
	}
	return hex.DecodeString(h)
}

// sig-inferred: tx2/internal/server.(*Server).pushAtkRange
func (s *Server) pushAtkRange(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushAtkRange: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushAttribState
func (s *Server) pushAttribState(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarStateAdd(uint32(e.WireEID), 1, 1, nil, 0, 0, 0))
	slog.Printf("pushAttribState: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushCashTo
func (s *Server) pushCashTo(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildCashPropUpdate(uint32(e.Cash), 0, 0, 0))
	slog.Printf("pushCashTo: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushCurveOnly
func (s *Server) pushCurveOnly(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushCurveOnly: eid=%d pushed", e.EID)
}

// decompile-grounded: tx2/internal/server.(*Server).pushEmote
// (ORIG 0xa7c480: emoteID/target passed through from the caller. (0,0)
// reset/heartbeat does zero pushes under deploy defaults (TW2_EMOTE_* unset:
// self-echo skipped at 0xd5487f, broadcast skipped at 0xd5690b; R469 client
// UAF suspicion). Named emote = 0xF0 proper form (lane ㊱ golden) to self +
// AOI broadcast via broadcastToViewersOfPlayer (ORIG func_0x00978500
// per-viewer loop, same family as HP-after-hit/chat). Dedup gate
// TW2_EMOTE_ALWAYS=='0' mirrors entry+0x448/+0x450 at 0xa7bec0; unset env
// (deploy default) leaves it off. BuildEmoteProperty (0xEF) stays untouched
// as the regression reference.)
func (s *Server) pushEmote(e *aoiEntry, id, target int64) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	if id == 0 && target == 0 {
		return
	}
	if strings.TrimSpace(os.Getenv("TW2_EMOTE_ALWAYS")) == "0" &&
		e.lastEmoteID == id && e.lastEmoteParam == target {
		slog.Printf("pushEmote: eid=%d duplicate (id=%d target=%d) suppressed",
			e.EID, id, target)
		return
	}
	e.lastEmoteID, e.lastEmoteParam = id, target
	frame := protocol.BuildEmotePropertyF0(uint32(e.WireEID), uint32(id), uint32(target), 0, 0)
	s.rawSend(e.Sess, frame)
	s.broadcastToViewersOfPlayer(e, frame)
	slog.Printf("pushEmote: eid=%d id=%d target=%d pushed", e.EID, id, target)
}

// sig-inferred: tx2/internal/server.(*Server).pushEquipDurAt
func (s *Server) pushEquipDurAt(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushEquipDurAt: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushFriendFunc
func (s *Server) pushFriendFunc(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushFriendFunc: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushHenshinTo
func (s *Server) pushHenshinTo(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildShapeshiftProperty(uint32(e.WireEID), uint16(e.Henshin), 0, 0, 0))
	slog.Printf("pushHenshinTo: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushItemDurUpdate
// decompile-verified: tx2/internal/server.(*Server).pushItemDurUpdate @ 0x9d3560
// (pseudo 106L): BuildItemDurUpdate(eid, slot, itemID, dur, maxDur) via the
// entity client method sub, chanWrap + rawSend to the entry's session, with a
// NameCN-tagged log line. Go logs without NameCN (itemdata lookup stub).
func (s *Server) pushItemDurUpdate(e *aoiEntry, slot uint8, itemID, dur uint16, maxDur uint32) {
	if e == nil || e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildItemDurUpdate(uint32(e.WireEID), slot, itemID, dur, maxDur, 0, 0))
	slog.Printf("pushItemDurUpdate: eid=%d slot=%d item=%d dur=%d max=%d", e.EID, slot, itemID, dur, maxDur)
}

// sig-inferred: tx2/internal/server.(*Server).pushLevelCurve
func (s *Server) pushLevelCurve(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildLvPropUpdate(uint32(e.WireEID), uint32(e.Level), 0, 0))
	slog.Printf("pushLevelCurve: eid=%d pushed", e.EID)
}

// behavior-inferred: tx2/internal/server.(*Server).pushLoad — no pushLoad
// symbol in the binary. Round-7B: BuildAvatarPropUpdate propType 0xE4 => wire
// msgID 0xA4, body [u32 eid][u32 LoadCur][u32 LoadMax]. Old
// BuildEntityProperty(0x40|164 = 0xE4) returned nil — load pushes never sent.
// P2b (2026-12-24): 無 caller（vitalsRegenTick 週期推送依 corpus 抑制，見
// vitalsRegenTick 註解）；ORIG corpus 位形為 9c01 d9/da 變更驅動，非 b801。
func (s *Server) pushLoad(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarPropUpdate(uint32(e.WireEID), 0xE4, append(u32le(uint32(e.LoadCur)), u32le(uint32(e.LoadMax))...), 0, 0, 0))
	slog.Printf("pushLoad: eid=%d pushed", e.EID)
}

// decompile-verified: tx2/internal/server.(*Server).pushPP @ 0xb232a0.
// Binary: guard (sess==0 || e==0 || *(sess+0x28)==0 => return);
// BuildAvatarPropUpdate(e.WireEID@entry+0x18, 0x27, u16 PP@entry+0x150, len=2)
// => wire msgID 0x27-0x40 = 0xE7, body [u32 eid][u16 PP]. Old
// BuildEntityProperty(0x40|166 = 0xE6) returned nil — PP pushes never sent.
func (s *Server) pushPP(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarPropUpdate(uint32(e.WireEID), 0x27, u16le(uint16(e.PP)), 0, 0, 0))
	slog.Printf("pushPP: eid=%d pushed", e.EID)
}

// questFlagsForPush — the done bitmap (e.QuestFlags) is pushed verbatim;
// nil when no bit is set (legacy rows carry all-zero questFlags=[0,0], and
// ORIG only sends f2 once a completion has stamped a bit).
func questFlagsForPush(e *aoiEntry) []uint32 {
	for _, w := range e.QuestFlags {
		if w != 0 {
			return e.QuestFlags
		}
	}
	return nil
}

// questDoneBit — done bitmap read: slot=qid>>5, bit=1<<(qid&31)
// (ORIG onQuestCompleteIE.c:288/317). Replaces the session-scoped QuestDone
// list; the bitmap persists in the questFlags column across relogin.
func questDoneBit(e *aoiEntry, qid int) bool {
	return qid>>5 < len(e.QuestFlags) && e.QuestFlags[qid>>5]&(1<<(uint(qid)&31)) != 0
}

// G6 (quest-supply-g5g7): the sig-inferred pushQiXingReliveQuest /
// pushQuestList stubs are deleted — they forked ORIG's single pushQuestList
// entry (0xa75540) by pushing nil ids + an f2 pair (ORIG pushQuestList.c:43-45
// pushes the real Quests slice and no flag frame; the teleport-path f2 pair
// belongs to portalTeleport.func3.c:56-58, now ported in server_space.go).
// Quest paths call pushQuestListReal (server_quest.go).

// decompile-verified: tx2/internal/server.(*Server).pushReviveVital @ 0xae71a0.
// Binary: BuildAvatarPropUpdate(e.WireEID, propType, data, len); caller
// playerRevivePct @ 0xae6900 pushes propType 0x26 (4B from entry+0x160 = SP)
// then 0x27 (2B u16 PP from entry+0x150), each gated on value change.
// Wire msgIDs 0xE6/0xE7. Old single 8B [HP][SP] via BuildEntityProperty(0xE2)
// returned nil.
func (s *Server) pushReviveVital(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x26, u32le(uint32(e.SP)), 0, 0, 0))
	s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x27, u16le(uint16(e.PP)), 0, 0, 0))
	slog.Printf("pushReviveVital: eid=%d pushed", e.EID)
}

// decompile-verified: tx2/internal/server.(*Server).pushServerTime — R246
// verdict (round-6A): server_time is a 12B entity client method
// [eid u32][boot u32][now u32] (~unix sec) via BuildServerTime (recovered
// 0x7f2048), gated on TW2_SERVER_TIME (default ON). The old
// BuildUpdateEntity(...,0x12,...) emission was wrong.
func (s *Server) pushServerTime(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	if !config.ServerTimeEnabled() {
		return
	}
	boot := uint32(s.bootUnix())
	now := uint32(time.Now().Unix())
	s.rawSend(e.Sess, protocol.BuildServerTime(uint32(e.WireEID), boot, now, 0, 0))
	slog.Printf("pushServerTime: eid=%d boot=%d now=%d", e.EID, boot, now)
}

// bootUnix is the server boot timestamp in unix seconds (R246 [boot] field).
func (s *Server) bootUnix() int64 {
	if s.bootAt.IsZero() {
		return time.Now().Unix()
	}
	return s.bootAt.Unix()
}

// sig-inferred: tx2/internal/server.(*Server).pushShapeshift
func (s *Server) pushShapeshift(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildShapeshiftProperty(uint32(e.WireEID), uint16(e.Henshin), 0, 0, 0))
	slog.Printf("pushShapeshift: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushShapeshiftPoked
func (s *Server) pushShapeshiftPoked(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildShapeshiftProperty(uint32(e.WireEID), uint16(e.Henshin), 0, 0, 0))
	slog.Printf("pushShapeshiftPoked: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushShapeshiftTo
func (s *Server) pushShapeshiftTo(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildShapeshiftProperty(uint32(e.WireEID), uint16(e.Henshin), 0, 0, 0))
	slog.Printf("pushShapeshiftTo: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushShopCash
func (s *Server) pushShopCash(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildCashPropUpdate(uint32(e.Cash), 0, 0, 0))
	slog.Printf("pushShopCash: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushShortcut
func (s *Server) pushShortcut(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushShortcut: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushSitz
func (s *Server) pushSitz(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushSitz: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushSpeed
func (s *Server) pushSpeed(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildSpeedPropUpdate(uint32(e.WireEID), 100, 100, 100, 0, 0))
	slog.Printf("pushSpeed: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushStateAdd
func (s *Server) pushStateAdd(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarStateAdd(uint32(e.WireEID), 1, 1, nil, 0, 0, 0))
	slog.Printf("pushStateAdd: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushStateAddID
func (s *Server) pushStateAddID(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarStateAdd(uint32(e.WireEID), 1, 1, nil, 0, 0, 0))
	slog.Printf("pushStateAddID: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushSummonedBeast
func (s *Server) pushSummonedBeast(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildSummonedBeastPropUpdate(uint32(e.WireEID), 0, 0, 0))
	slog.Printf("pushSummonedBeast: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushSwordCounters
func (s *Server) pushSwordCounters(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushSwordCounters: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushTeamAddLocked
func (s *Server) pushTeamAddLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarTeamDBID(uint32(e.WireEID), 0, 0, 0))
	slog.Printf("pushTeamAddLocked: eid=%d pushed", e.EID)
}

// decompile-verified: tx2/internal/server.(*Server).pushTeamVitalLocked @ 0xb48740.
// Binary: stores propTypes 0x25 and 0x26, BuildAvatarPropUpdate(eid, p, u32, 4)
// for each — two 4B pushes, wire msgIDs 0xE5/0xE6. (BuildEntityProperty and
// BuildAvatarPropUpdate are wire-identical for propType <= 0x3f:
// (p&0x3f)|0xc0 == (p-0x40) mod 256.) Old 0x40|162 returned nil.
func (s *Server) pushTeamVitalLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x25, u32le(uint32(e.HP)), 0, 0, 0))
	s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x26, u32le(uint32(e.SP)), 0, 0, 0))
	slog.Printf("pushTeamVitalLocked: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushTradeFunc
func (s *Server) pushTradeFunc(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushTradeFunc: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushTradeGainTexts
func (s *Server) pushTradeGainTexts(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushTradeGainTexts: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushVehicle
func (s *Server) pushVehicle(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushVehicle: eid=%d pushed", e.EID)
}

// decompile-verified: tx2/internal/server.(*Server).pushVital @ 0x985d80.
// Binary pushVital(e, propType, u32 value) => BuildAvatarPropUpdate(e.WireEID,
// propType, u32le(value), 4). Binary callers push propType 0x25 (HP) and 0x26
// (SP) as separate 4B frames (vitalsRegenTick, foodTick, consumeSkillSP =>
// 0x26; wire msgIDs 0xE5/0xE6). Go's combined 8B [HP][SP] via 0x40|162
// returned nil — replaced with the binary's two-push shape.
func (s *Server) pushVital(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x25, u32le(uint32(e.HP)), 0, 0, 0))
	s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x26, u32le(uint32(e.SP)), 0, 0, 0))
	slog.Printf("pushVital: eid=%d pushed", e.EID)
}

// decompile-verified: tx2/internal/server.(*Server).repushQuestProgress
// (extract/pseudo-text/server/__*Server.repushQuestProgress.c:23-45).
// Per active quest: questProgressPayload(e, qid) -> BuildQuestDataUpdate
// state=0, only when the payload map is non-empty. ORIG's kill targets
// come from quest-data slot 3 (questItems(qid,3), line 31); Go loads only
// slots 0/1/2, so a quest with no need rows repushes nothing —
// exactly as ORIG (questProgressPayload @0x9a2500 returns 0 -> no
// frame). aoiEnter itself stays otherwise quest-silent on the list:
// ORIG pushQuestList has no enterWorld/login caller (its call sites are
// accept/complete/abandon/portalTeleport.func3), so the journal list is
// repushed at the teleport path, not here (G6, quest-supply-g5g7).
func (s *Server) repushQuestProgress(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	sent := 0
	for _, qid := range e.Quests {
		payload := questProgressPayload(e, qid)
		if len(payload) == 0 {
			continue
		}
		s.rawSend(e.Sess, protocol.BuildQuestDataUpdate(uint32(e.WireEID), uint16(qid), 0, payload, 0, uint64(e.Sess.ChannelKey)))
		sent++
	}
	slog.Printf("repushQuestProgress: char=%q quests=%d sent=%d", e.Name, len(e.Quests), sent)
}

// repushStateIconsAfterSceneRebuild — decompile-verified structure
// (tw2server 0xb3d100): mutex g_19d7788 + state-registry map g_197e518[EID]
// -> state-id slice (typedslicecopy under lock), sort.Slice ascending by
// state id (func1 0xb3d5c0), then expiry-aware repush. NOT patched (C3
// ledger B1 / C4 precedent pk-5a32c782): the state-registry map g_197e518
// has no mapped Go equivalent — this server keeps no per-entry state-icon
// list, so there is nothing to re-push and any repush here would be
// invented wire. Live caller: portalTeleport (world entry). Revisit when
// the registry corpus lands.
func (s *Server) repushStateIconsAfterSceneRebuild() {
	n := s.worldLen()
	_ = n
	slog.Printf("repushStateIconsAfterSceneRebuild: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).repushTagged
func (s *Server) repushTagged() {
	n := s.worldLen()
	_ = n
	slog.Printf("repushTagged: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).repushTaggedEx
func (s *Server) repushTaggedEx() {
	n := s.worldLen()
	_ = n
	slog.Printf("repushTaggedEx: world=%d", n)
}

// repushTaggedState — decompile-verified structure (tw2server 0x987460 ->
// repushTaggedEx 0x987560): env-gated debug tag selection (default tags
// {0x16,0x17,0x4b}, +0x2d appended) feeds aoiTaggedSkip, which builds the
// tagged-props payload; the frame (BuildUpdateEntity, default ciID method)
// goes to the owner when flag!=0 and to same-space AOI viewers within
// radius via rawSendQuiet. B1 (C3 ledger): aoiTaggedSkip + the tag list are
// unmapped corpus, so this port ships the TRANSPORT with an empty payload —
// an update_entity refresh envelope — until the tagged-prop serializer is
// mapped; wire-exact tagged payload deferred to B1.
func (s *Server) repushTaggedState(e *aoiEntry, flag uint8) {
	if e == nil {
		return
	}
	pkt := protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, -1, 0, 0)
	if flag != 0 && e.Sess != nil {
		s.rawSend(e.Sess, pkt)
	}
	for _, o := range s.worldValues() {
		if o == e || o.Sess == nil || o.SpaceID != e.SpaceID || dist2(o.Pos, e.Pos) > 2500.0 {
			continue
		}
		s.rawSendQuiet(o.Sess, pkt)
	}
}

// sig-inferred: tx2/internal/server.(*Server).scheduleTempBossExpiry
func (s *Server) scheduleTempBossExpiry() {
	n := s.worldLen()
	_ = n
	slog.Printf("scheduleTempBossExpiry: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).schoolExpGate
func (s *Server) schoolExpGate() {
	n := s.worldLen()
	_ = n
	slog.Printf("schoolExpGate: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).sendAccountEntity
func (s *Server) sendAccountEntity(sess *session.Session) {
	e := s.entryOfSession(sess)
	if sess == nil {
		return
	}
	if e != nil {
		s.rawSend(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	}
	slog.Printf("sendAccountEntity: tag=%q", sess.Tag)
}

// sig-inferred: tx2/internal/server.(*Server).sendChatChannelSet
func (s *Server) sendChatChannelSet(sess *session.Session) {
	e := s.entryOfSession(sess)
	if sess == nil {
		return
	}
	if e != nil {
		s.rawSend(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	}
	slog.Printf("sendChatChannelSet: tag=%q", sess.Tag)
}

// sendChatDisplayTo real body lives in server_chat.go (lane #23, ORIG
// 0x954980: BuildChatToView + chanWrap + rawSendQuiet).

// sig-inferred: tx2/internal/server.(*Server).sendChatSweepAll
func (s *Server) sendChatSweepAll(sess *session.Session) {
	e := s.entryOfSession(sess)
	if sess == nil {
		return
	}
	if e != nil {
		s.rawSend(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	}
	slog.Printf("sendChatSweepAll: tag=%q", sess.Tag)
}

// sendChatToPlayer moved to server_chat.go (lane #23, ORIG 0x987310 real
// body: system-channel chat display to one session).

// sig-inferred: tx2/internal/server.(*Server).sendEquipInsert
func (s *Server) sendEquipInsert(sess *session.Session) {
	e := s.entryOfSession(sess)
	if sess == nil {
		return
	}
	if e != nil {
		s.rawSend(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	}
	slog.Printf("sendEquipInsert: tag=%q", sess.Tag)
}

// sig-inferred: tx2/internal/server.(*Server).sendEquipRemove
func (s *Server) sendEquipRemove(sess *session.Session) {
	e := s.entryOfSession(sess)
	if sess == nil {
		return
	}
	if e != nil {
		s.rawSend(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	}
	slog.Printf("sendEquipRemove: tag=%q", sess.Tag)
}

// sig-inferred: tx2/internal/server.(*Server).sendForcedPositionSelf
func (s *Server) sendForcedPositionSelf(sess *session.Session) {
	e := s.entryOfSession(sess)
	if sess == nil {
		return
	}
	if e != nil {
		s.rawSend(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	}
	slog.Printf("sendForcedPositionSelf: tag=%q", sess.Tag)
}

// sig-inferred: tx2/internal/server.(*Server).sendResInsert
func (s *Server) sendResInsert(e *aoiEntry, slot store.InvSlot) {
	// why: the placeholder sent BuildUpdateEntity op 0x12 — wrong op; the
	// ORIG sender is the 0xBB item card of the inserted cell (lane ⑧
	// props-rca f519616e 錯位判決).
	if e == nil || e.Sess == nil {
		return
	}
	s.sendResInsertRow(e, uint16(slot.ID), slot.Count, 0, uint8(slot.Page), uint8(slot.Pos))
	slog.Printf("sendResInsert: eid=%d item=%d", e.EID, slot.ID)
}

// sig-inferred: tx2/internal/server.(*Server).sendResRemove
func (s *Server) sendResRemove(sess *session.Session) {
	e := s.entryOfSession(sess)
	if sess == nil {
		return
	}
	if e != nil {
		s.rawSend(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	}
	slog.Printf("sendResRemove: tag=%q", sess.Tag)
}

// sendTeamAsk (ORIG sendTeamAsk.c; lane #23): forwards (op, peer, name, x)
// through the onTeamAsk callback (ORIG Server+0x140). nil callback -> log
// only, exactly the ORIG nil branch — no gameplay-side wire frame exists
// for the ask notice (NO_SEND_SITE; the frame lives behind the callback).
func (s *Server) sendTeamAsk(op uint8, sender *aoiEntry, name string, x uint32) {
	if sender == nil {
		return
	}
	if s.onTeamAsk == nil {
		slog.Printf("sendTeamAsk: onTeamAsk unset (op=%d from=%q name=%q x=%d)", op, sender.Name, name, x)
		return
	}
	peer := s.teamPeerOf(sender)
	if err := s.onTeamAsk(op, peer, name, x); err != nil {
		slog.Printf("sendTeamAsk: onTeamAsk error op=%d from=%q: %v", op, sender.Name, err)
	}
}

// sig-inferred: tx2/internal/server.(*Server).setHenshin
func (s *Server) setHenshin() {
	n := s.worldLen()
	_ = n
	slog.Printf("setHenshin: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).setSitz
func (s *Server) setSitz() {
	n := s.worldLen()
	_ = n
	slog.Printf("setSitz: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).shortcutCounts
func (s *Server) shortcutCounts() {
	n := s.worldLen()
	_ = n
	slog.Printf("shortcutCounts: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).soulPush
func (s *Server) soulPush(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("soulPush: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).soulPushEndTime
func (s *Server) soulPushEndTime(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("soulPushEndTime: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).soulPushSorb
func (s *Server) soulPushSorb(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("soulPushSorb: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).stateFxTick
func (s *Server) stateFxTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("stateFxTick", time.Since(s.tickT0()))
}

// sig-inferred: tx2/internal/server.(*Server).stoneBackCoolPush
func (s *Server) stoneBackCoolPush(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("stoneBackCoolPush: eid=%d space=%d", e.EID, e.SpaceID)
}

// stonePush — decompile-verified (tw2server 0xb41f20 family): hold an NPC
// alias, send enterAoI(alias), then createEntity with the
// BuildStoneTaggedPropsN payload ([n][0][nameLen][name][1][0] when n>=2)
// and the NameBytes hex log tail.
func (s *Server) stonePush(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	e.Signal++
	alias := s.npcAliasHoldAt(e)
	s.rawSend(e.Sess, protocol.BuildEnterAoI(uint32(alias), 0, 0, 0))
	count := config.EnvInt("TW2_STONE_PROPS", 2)
	props := protocol.BuildStoneTaggedPropsN(count, e.NameHex, e.Name)
	s.rawSend(e.Sess, protocol.BuildCreateEntity(uint32(e.WireEID), uint16(e.Type),
		[3]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2])},
		[3]float64{e.Yaw, e.Pitch, 0}, props, -1, 0, 0))
	slog.Printf("stonePush: eid=%d alias=%d props=%d bytes pos=%s", e.EID, alias, len(props), posStr(e.Pos))
}

// sig-inferred: tx2/internal/server.(*Server).swingFaceRepush
func (s *Server) swingFaceRepush() {
	n := s.worldLen()
	_ = n
	slog.Printf("swingFaceRepush: world=%d", n)
}

// sig-inferred: tx2/internal/server.(*Server).syncAppearanceOfEquip
func (s *Server) syncAppearanceOfEquip() {
	n := s.worldLen()
	_ = n
	slog.Printf("syncAppearanceOfEquip: world=%d", n)
}

// syncSignal — decompile-verified (tw2server 0xaff540): signalBits(e+0x31c)
// info-log, then repushTaggedState(e, 1) — a client signal resync must also
// re-push the tagged property stream to the owner and AOI viewers.
func (s *Server) syncSignal(e *aoiEntry) {
	if e == nil {
		return
	}
	slog.Printf("syncSignal: eid=%d signal=%d bits=%03b", e.EID, e.Signal, e.Signal)
	s.repushTaggedState(e, 1)
}

// sig-inferred: tx2/internal/server.(*Server).tempBossExpireNow
func (s *Server) tempBossExpireNow() {
	n := s.worldLen()
	_ = n
	slog.Printf("tempBossExpireNow: world=%d", n)
}

// decompile-verified structure: tx2/internal/server.(*Server).tradeBroadcastCash —
// cash offer changed: rebroadcast the 0x20 state frame to both sides.
func (s *Server) tradeBroadcastCash(ts *tradeSession) {
	s.tradeBroadcastItem(ts)
}

// decompile-verified structure: tx2/internal/server.(*Server).tradePutCash —
// move amount from the side owner's live cash into the session offer pool;
// refuses when the owner cannot pay; broadcasts state.
func (s *Server) tradePutCash(ts *tradeSession, byA bool, amount int) bool {
	if ts == nil || amount <= 0 {
		return false
	}
	e := s.entryByPlayerEID(int(ts.AEID))
	pool := &ts.ACash
	if !byA {
		e = s.entryByPlayerEID(int(ts.BEID))
		pool = &ts.BCash
	}
	if e == nil || e.Cash < amount {
		return false
	}
	e.Cash -= amount
	*pool += amount
	s.tradeBroadcastItem(ts)
	return true
}

// decompile-verified structure: tx2/internal/server.(*Server).tradeSendCancel —
// cancel frame (0x20, body tag 0x6a) to both sides.
func (s *Server) tradeSendCancel(ts *tradeSession) {
	if ts == nil {
		return
	}
	s.tradeSendToEID(ts.AEID, []byte{0x6a})
	s.tradeSendToEID(ts.BEID, []byte{0x6a})
}

// decompile-verified: tx2/internal/server.(*Server).tradeSendToEID —
// binary signature (s, eid, 0x20, body, 1, 1): client-interface method 0x20
// carrying the trade state body to one participant.
func (s *Server) tradeSendToEID(eid int32, body []byte) {
	e := s.entryByPlayerEID(int(eid))
	if e == nil || e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildClientInterface(0x20, body, len(body), 0, 0, 0))
}

// decompile-verified structure: tx2/internal/server.(*Server).tradeTakeBackCash —
// return one side's whole offered cash pool back to its owner; broadcast.
func (s *Server) tradeTakeBackCash(ts *tradeSession, byA bool) int {
	if ts == nil {
		return 0
	}
	e := s.entryByPlayerEID(int(ts.AEID))
	pool := &ts.ACash
	if !byA {
		e = s.entryByPlayerEID(int(ts.BEID))
		pool = &ts.BCash
	}
	amount := *pool
	*pool = 0
	if e != nil && amount > 0 {
		e.Cash += amount
	}
	s.tradeBroadcastItem(ts)
	return amount
}

// sig-inferred: tx2/internal/server.(*Server).usePPRestoreItem
func (s *Server) usePPRestoreItem(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("usePPRestoreItem: eid=%d space=%d", e.EID, e.SpaceID)
}

// decompile-verified structure: tx2/internal/server.(*Server).vitalsRegenTick.
// Binary per loaded entry: pushLoad; vitalsRegenDecision(e) => out-of-combat regen:
// hpRegen = max(1, stat/64) doubled while eating (entry+0x458 food flag), applied to
// HP up to maxHP with pushVital(0x25); spRegen likewise with pushVital(0x26);
// decision false => pushCombatOffIdle. Regen magnitude source (combatStatsOf/
// equipCombatOf float stat /64) approximated by maxSP/maxHP here.
// P2b (2026-12-24): periodic pushLoad call REMOVED. golden-1222 shows ORIG
// load pushes are change-driven only: 9c01 d9/da appear solely in the entry
// cluster and at load-value changes (cur 0->50->53 @+102.99s/+183.13s,
// max 120->200 @+68.97s) — NO periodic S>C load push in the 502s idle window,
// while go's periodic b801 0xa4 (load 71/71 constant) has no golden
// counterpart (byte_diff_report_7.md GO-ONLY×2). pushLoad stays as the ported
// ORIG shape (no caller, mirrors pushServerTime); a future change-driven push
// must ride chanEntLoad d9/da (9c01 inline), not b801.
func (s *Server) vitalsRegenTick() {
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil || !e.RoleLoaded {
			continue
		}
		if s.sessDead(e.Sess) {
			continue // dead client: skip regen pushes (audit #2 leak guard)
		}
		if !vitalsRegenDecision(e) {
			s.pushCombatOffIdle(e)
			continue
		}
		mhp := config.MaxHPForSchool(e.School, max1(e.Level, 1))
		msp := config.MaxSPForSchool(e.School, max1(e.Level, 1))
		eating := e.FoodTicksLeft > 0
		hpRegen := max1(msp/64, 1)
		spRegen := max1(mhp/64, 1)
		if eating {
			hpRegen *= 2
			spRegen *= 2
		}
		if e.HP < mhp {
			e.HP = min2(e.HP+max1(hpRegen, 1), mhp)
			s.pushVital(e)
		}
		if e.SP < msp {
			e.SP = min2(e.SP+max1(spRegen, 1), msp)
			s.pushVital(e)
		}
	}
	s.tickStats.record("vitalsRegenTick", time.Since(s.tickT0()))
}
// (moved to server_gameplay.go — extended to the 0xb16fa0 chain call shape)
// sig-inferred: tx2/internal/server.(*Server).wearEquipOnHit
func (s *Server) wearEquipOnHit(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("wearEquipOnHit: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).wearEquipParts
func (s *Server) wearEquipParts(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("wearEquipParts: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).ApplyCharOnline
func (s *Server) ApplyCharOnline(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("ApplyCharOnline: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).ApplyTeamEvent
func (s *Server) ApplyTeamEvent(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("ApplyTeamEvent: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).ApplyTeamRoster
func (s *Server) ApplyTeamRoster(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("ApplyTeamRoster: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).friendTPApply
func (s *Server) friendTPApply(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPApply: eid=%d space=%d", e.EID, e.SpaceID)
}

// sig-inferred: tx2/internal/server.(*Server).pushTeamDBIDLocked
func (s *Server) pushTeamDBIDLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarTeamDBID(uint32(e.WireEID), 0, 0, 0))
	slog.Printf("pushTeamDBIDLocked: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).pushTeamDeltaLocked
func (s *Server) pushTeamDeltaLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarTeamDBID(uint32(e.WireEID), 0, 0, 0))
	slog.Printf("pushTeamDeltaLocked: eid=%d pushed", e.EID)
}

// sig-inferred: tx2/internal/server.(*Server).resyncTeamPanelLocked
func (s *Server) resyncTeamPanelLocked() {
	n := s.worldLen()
	_ = n
	slog.Printf("resyncTeamPanelLocked: world=%d", n)
}

// sig-inferred free function
func botChatIdlePool() []string {
	return nil
}

// sig-inferred free function
func botChatLine() {
	slog.Printf("botChatLine: called")
}

// sig-inferred free function
func botChatLinePool() []string {
	return nil
}

// sig-inferred free function
func chatAudienceLog() {
	slog.Printf("chatAudienceLog: called")
}

// sig-inferred free function
func chatDisplayLogLine() {
	slog.Printf("chatDisplayLogLine: called")
}

// sig-inferred free function
func chatScope_String() string {
	return ""
}

// sig-inferred free function
func displayWeaponID() {
	slog.Printf("displayWeaponID: called")
}

// sig-inferred free function
func npcYawForPush() {
	slog.Printf("npcYawForPush: called")
}
// (moved to server_gameplay.go — extended to the 0xb16fa0 chain call shape:
// skillDisplayName(skillID int) resolves via skilldata)
