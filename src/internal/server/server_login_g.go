package server

import (
	"encoding/binary"
	"tx2/internal/config"
	"tx2/internal/guidenpc"
	"tx2/internal/npcdata"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/textenc"
)

// sig-inferred: tx2/internal/server.(*Server).actCodeManager
func (s *Server) actCodeManager() {
	n := s.worldLen()
	_ = n
	slog.Printf("actCodeManager: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).friendAnnounceOffline
func (s *Server) friendAnnounceOffline(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendAnnounceOffline: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendAnnounceOnline
func (s *Server) friendAnnounceOnline(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendAnnounceOnline: eid=%d space=%d", e.EID, e.SpaceID)
}
// friendNotice / friendEntryOfArg: decompile-verified deep ports
// (fix/friendparse) live in server_friendtp.go.
// sig-inferred: tx2/internal/server.(*Server).friendPendFind
func (s *Server) friendPendFind(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendPendFind: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendPendSole
func (s *Server) friendPendSole(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendPendSole: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendRowOf
func (s *Server) friendRowOf(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendRowOf: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendSaveSide
func (s *Server) friendSaveSide(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendSaveSide: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPAbortReaders
func (s *Server) friendTPAbortReaders(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPAbortReaders: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPAbortReadersLocked
func (s *Server) friendTPAbortReadersLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPAbortReadersLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPAfterBar
func (s *Server) friendTPAfterBar(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPAfterBar: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPAskConsent
func (s *Server) friendTPAskConsent(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPAskConsent: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPAskTimeout
func (s *Server) friendTPAskTimeout(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPAskTimeout: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPBegin
func (s *Server) friendTPBegin(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPBegin: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPConsentLocal
func (s *Server) friendTPConsentLocal(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPConsentLocal: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPConsentReply
func (s *Server) friendTPConsentReply(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPConsentReply: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPDeliverAsk
func (s *Server) friendTPDeliverAsk(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPDeliverAsk: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPItemRefund
func (s *Server) friendTPItemRefund(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPItemRefund: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPItemTake
func (s *Server) friendTPItemTake(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPItemTake: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPStart
func (s *Server) friendTPStart(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPStart: eid=%d space=%d", e.EID, e.SpaceID)
}
// friendTeleportAct: decompile-verified deep port (fix/friendparse) lives
// in server_friendtp.go.
// sig-inferred: tx2/internal/server.(*Server).friendTeleportGo
func (s *Server) friendTeleportGo(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTeleportGo: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTeleportTo
func (s *Server) friendTeleportTo(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTeleportTo: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendlyTargetOf
func (s *Server) friendlyTargetOf(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendlyTargetOf: eid=%d space=%d", e.EID, e.SpaceID)
}
// onAbandonQuestIE — real implementation (zword server--__*Server.
// onAbandonQuestIE.c): [u32 wireNPC][u16 questID] -> drop + pushQuestList.
func (s *Server) onAbandonQuestIE(sess *session.Session, body []byte) {
	s.onAbandonQuestReal(sess, body)
}

// onAcceptQuestIE — real implementation (zword server--__*Server.
// onAcceptQuestIE.c): [u32 wireNPC][u16 questID] -> questAccept.
func (s *Server) onAcceptQuestIE(sess *session.Session, body []byte) {
	s.onAcceptQuestReal(sess, body)
}
// decompile-verified: tx2/internal/server.(*Server).onAttackIE @ 0x9a76e4.
// Body layout (>= 8 bytes else log+drop): u32 cellEID @0 — conventionally 0
// (pk-20603134, servconn.cpp:1439: cell messages carry entityID 0; the real
// target is the OBJECT_ID field), u32 targetObjectID @4.
// Binary flow: target==0 -> stopSwing + pushCombatOff (combat off);
// else hellOrderBlocked gate -> cancelProgress -> monsterGet(target)
// (fallback spawnedGet) -> dead check -> summonAttackVerdict ->
// playerEIDBySess -> petOwnerAttackMuted -> distance gate (playerMonsterDist
// vs attackDistFor) -> cooldown gate (atkSinceMS vs attackCooldownMS) ->
// startSwing -> landHit(sess, playerEID, monsterRec).
func (s *Server) onAttackIE(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	if len(body) < 8 {
		slog.Printf("onAttackIE: short body len=%d tag=%q", len(body), sessTag(sess))
		return
	}
	cellEID := binary.LittleEndian.Uint32(body[0:4])
	targetID := binary.LittleEndian.Uint32(body[4:8])
	_ = cellEID // pk-20603134: cell entityID always 0 by convention
	if targetID == 0 {
		// combat off
		s.pushCombatOff(e)
		return
	}
	if e == nil {
		return
	}
	s.hellOrderBlocked(e)
	monstersMu.RLock()
	m := monsters[int32(targetID)]
	monstersMu.RUnlock()
	if m == nil || m.Dead {
		slog.Printf("onAttackIE: monster %d not found or dead (eid=%d)", targetID, e.EID)
		return
	}
	dmg := s.playerAttackDamageOf(e, m)
	s.landHitMonster(e, m, dmg)
}

// landHitMonster applies player damage to a monsterRec, mirrors landHit
// @0x9a8280 wire shape (BuildAttackResult result 1=hit 2=kill, dmg blob u32le)
// and routes kills through killMonsterBy (exp + drops + credit).
func (s *Server) landHitMonster(atk *aoiEntry, m *monsterRec, dmg int) {
	if atk == nil || m == nil {
		return
	}
	m.CombatOn = true
	d := max1(dmg, 0)
	if int(m.Hp) <= d {
		m.Hp = 0
	} else {
		m.Hp -= uint32(d)
	}
	// ORIG landHit sends the 27B damage AttackResult (flag=1, real dmg,
	// kill-byte=0); the kill frame (dmg=100 const) comes from killMonsterBy.
	pkt := protocol.BuildAttackResult83(uint32(atk.WireEID), uint32(m.EID), d > 0, uint32(d), false)
	if atk.Sess != nil {
		s.rawSend(atk.Sess, pkt)
	}
	s.broadcastToViewersOfPlayer(atk, pkt)
	slog.Printf("landHitMonster atk=%d mon=%d dmg=%d hp=%d", atk.EID, m.EID, d, m.Hp)
	if m.Hp == 0 {
		s.killMonsterBy(atk, m)
	}
}
// sig-inferred: tx2/internal/server.(*Server).onBackStone
func (s *Server) onBackStone(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onBackStone: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		s.stonePush(e)
	}
}
// onChatChannelIE (ORIG 0x96a820; lane #23): same [4B hdr][u8 textLen][GBK
// text] parse family (decompile :78 v7[4]); G15 GM hook stays; otherwise
// fan-out like onChatIE — the channel label pair the pseudo carries is
// unrecovered, so the display rides "space" (inferred) to other live
// same-space entries. The old self-echo BuildChatDirect is gone (ORIG
// onChatIE excludes the sender from the fan-out).
func (s *Server) onChatChannelIE(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onChatChannelIE: tag=%q len=%d", sessTag(sess), len(body))
	// G15: channel-16 (CHAT_CHANNEL_GM 客服) / "/gm " prefix → GM parser.
	if s.maybeGMChat(sess, body) {
		return
	}
	if len(body) < 5 || e == nil || e.Sess == nil {
		return
	}
	n := int(body[4])
	if n > len(body)-5 {
		return
	}
	text := textenc.DecodeGBK(body[5 : 5+n])
	sent := 0
	for _, o := range s.worldValuesExcluding(e.Key) {
		if o == nil || o.Sess == nil || o.SpaceID != e.SpaceID {
			continue
		}
		if s.sendChatDisplayTo(o.Sess, "space", uint32(o.WireEID), text, e.Name) {
			sent++
		}
	}
	slog.Printf("onChatChannelIE: fanout=%d text=%q", sent, text)
}
// onChatIE (ORIG 0x956000; lane #23 chat-team-wiring): body = [4B hdr][u8
// textLen][GBK text] (decompile :119-138). Short/malformed -> log+drop. G15
// GM hook stays (ORIG tryPlayerCommand branch). Otherwise the text fans out
// to every OTHER live same-space entry (ORIG worldValuesExcluding + chanWrap
// + rawSendQuiet loop :403-456) as a channel display; bots hear the decoded
// text (Task 8, botHearChat 0x99b400). Channel label "space" is inferred —
// ORIG builds a 0x8c blob whose type byte the partial pseudo does not pin.
func (s *Server) onChatIE(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onChatIE: tag=%q len=%d", sessTag(sess), len(body))
	// G15: channel-16 / "/gm " / "$" prefix → GM parser (0x93 echo).
	if s.maybeGMChat(sess, body) {
		return
	}
	if len(body) < 5 {
		slog.Printf("onChatIE: short frame len=%d", len(body))
		return
	}
	n := int(body[4])
	if n > len(body)-5 {
		slog.Printf("onChatIE: textLen %d overruns body len=%d", n, len(body))
		return
	}
	text := textenc.DecodeGBK(body[5 : 5+n])
	if e == nil || e.Sess == nil {
		return
	}
	// Task 8: bots hear world chat (zword botHearChat @0x99b400).
	s.botHearChat(e, text)
	// ORIG fan-out: worldValuesExcluding(sender), live same-space entries.
	sent := 0
	for _, o := range s.worldValuesExcluding(e.Key) {
		if o == nil || o.Sess == nil || o.SpaceID != e.SpaceID {
			continue
		}
		if s.sendChatDisplayTo(o.Sess, "space", uint32(o.WireEID), text, e.Name) {
			sent++
		}
	}
	slog.Printf("onChatIE: fanout=%d text=%q", sent, text)
}
// sig-inferred: tx2/internal/server.(*Server).onCloseConsign
func (s *Server) onCloseConsign(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onCloseConsign: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.consignPersist(nil)
}
// decompile-verified structure: tx2/internal/server.(*Server).onConfirmRelive —
// revive confirm: playerRevivePct(e, pct from body or default 20); no cash fee
// (復活無費). Body layout per binary relive path: optional u8/u16 pct.
func (s *Server) onConfirmRelive(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onConfirmRelive: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
		pct := 0
		if len(body) >= 2 {
			pct = int(body[1])
		} else if len(body) == 1 {
			pct = int(body[0])
		}
		s.playerRevivePct(e, pct)
	}
}
// sig-inferred: tx2/internal/server.(*Server).onConsignItem
func (s *Server) onConsignItem(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onConsignItem: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.consignInsert(sess, e, body)
	s.consignPersist(e)
}
// sig-inferred: tx2/internal/server.(*Server).onDeadMoveBlocked
func (s *Server) onDeadMoveBlocked(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDeadMoveBlocked: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onDiscardItem
func (s *Server) onDiscardItem(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDiscardItem: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onFriendAccept
func (s *Server) onFriendAccept(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onFriendAccept: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onFriendDel
func (s *Server) onFriendDel(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onFriendDel: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onFriendLeadBy
func (s *Server) onFriendLeadBy(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onFriendLeadBy: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onFriendReject
func (s *Server) onFriendReject(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onFriendReject: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onGoToHell
func (s *Server) onGoToHell(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onGoToHell: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onGuideBuy
func (s *Server) onGuideBuy(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onGuideBuy: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onGuideDetail
func (s *Server) onGuideDetail(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onGuideDetail: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onGuideRepair
func (s *Server) onGuideRepair(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onGuideRepair: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onGuideSell
func (s *Server) onGuideSell(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onGuideSell: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onGuideTurnPage
func (s *Server) onGuideTurnPage(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onGuideTurnPage: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onGuideUse
func (s *Server) onGuideUse(sess *session.Session, body []byte) {
	// Same lazy wiring contract as onNpcDialogC2S: a guide NPC click is a
	// first NPC interaction and boots the world services.
	s.ZwordPortWiring()
	e := s.entryOfSession(sess)
	slog.Printf("onGuideUse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	// GUIDE-DIALOG FIX 2026-12-26 (live 21:55:44.830 eid 0x210087): the
	// client's click on a guide-range NPC (0x210000-0x210FFF) rides 0x80
	// use and NO IE 0x23 follows. Shop traders go straight to the stall
	// window (ORIG onGuideUse→shopOpen, lane #26 above); every other
	// family opens the same dialog as onNpcDialogC2S. The eid low bits
	// are the npcdata placeId (135 = 王得力), not the clientIndex key
	// BySpawnID uses (王得力's is 122), so the row is looked up by
	// placeId in the player's space; no row → keep the legacy stub ack.
	if isGuideEIDBodyLen(body) && e != nil {
		placeID := int(eidOfBody(body)) & 0xFFF
		if row, ok := guideSpawnByPlace(e, placeID); ok {
			if npcE := s.npcWorldEntry(e.SpaceID, row); npcE != nil {
				s.faceEntryAt(npcE, e)
			}
			// NPC-MERCHANT-FEEDBACK 2026-12-30 (lane #26): ORIG onGuideUse
			// (0xafa1e0, onGuideUse.c:95-154) sends a shop trader straight
			// to shopOpen — guideShopOf→SystemTrader→shopOpen (entity-method
			// 0x80 shop window + cash), NO dialog on the use path. The old
			// dialog-only fallback left the trader click with no feedback
			// (tw2cluster-20261230.log 13:31:10 / 13:42:07: b3 dialog, no
			// answer ever followed). stall_open echoes the clicked guide eid
			// so the follow-up 0x81/0x82/0x83-0x85 frames re-resolve
			// stallShopByEid.
			// BATCH7-MINFIXES 2026-12-30 (#33 major): ORIG guideShopOf
			// (guideShopOf.c:24) admits only EntityType=="SystemTrader"
			// (len 0xc + "SystemTr"/"ader"); Function=="钱庄" rows are
			// EntityType Custos (19 rows) and must fall through to the
			// dialog, never open a shop. FunctionFamily("钱庄")=="shop"
			// was too wide.
			if row.EntityType == "SystemTrader" {
				eid := uint32(eidOfBody(body))
				s.registerStallShop(eid, placeID, row.RoleName, guidenpc.ShopItemsOf(placeID))
				if sh := stallShopByEid(eid); sh != nil {
					s.stallOpen(sess, e, sh, uint32(e.WireEID))
				}
				return
			}
			s.sendNpcDialogOpen(sess, e, placeID, row)
			return
		}
	}
}

// guideSpawnByPlace finds the npcdata spawn row whose placeId == placeID
// in the player's space (guide eids encode the placeId, not the BySpawnID
// clientIndex key).
func guideSpawnByPlace(e *aoiEntry, placeID int) (npcdata.Spawn, bool) {
	for _, id := range npcdata.Spaces()[e.SpaceID] {
		if row, ok := npcdata.BySpawnID(id); ok && row.PlaceID == placeID {
			return row, true
		}
	}
	return npcdata.Spawn{}, false
}
// sig-inferred: tx2/internal/server.(*Server).onInquireStone
func (s *Server) onInquireStone(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onInquireStone: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		s.stonePush(e)
	}
}
// sig-inferred: tx2/internal/server.(*Server).onMentorAnswer
func (s *Server) onMentorAnswer(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onMentorAnswer: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onMentorUse
func (s *Server) onMentorUse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onMentorUse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onModifyConsign
func (s *Server) onModifyConsign(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onModifyConsign: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.consignModify(sess, e, body)
}
// (removed: sig-inferred zero-arg stub; the real onQiXingHuanHun ORIG call
// shape (e, level, targetEID) now lives in server_gameplay.go per the
// 0xb16fa0 chain — the old (sess, body) guess had no dispatch route, c1b
// ledger dead-code list)
// sig-inferred: tx2/internal/server.(*Server).onQuestCompleteIE
// D1 FIX 2026-12-28 (run/cluster-manual-obs-07fb8da-r2.log:41651/42189):
// the legacy stub only logged and appended uint32(len(body)) into
// QuestFlags — DB id=13 questFlags=[0,0] is exactly that pollution (two
// len=0 turn-ins). Delegate to the real handler, same house pattern as
// onAcceptQuestIE/onAbandonQuestIE above.
func (s *Server) onQuestCompleteIE(sess *session.Session, body []byte) {
	s.onQuestCompleteReal(sess, body)
}
// sig-inferred: tx2/internal/server.(*Server).onReconsignItem
func (s *Server) onReconsignItem(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onReconsignItem: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.consignReconsign(sess, e, body)
}
// sig-inferred: tx2/internal/server.(*Server).onSBOrderAttack
func (s *Server) onSBOrderAttack(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSBOrderAttack: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onSBOrderComeBack
func (s *Server) onSBOrderComeBack(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSBOrderComeBack: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onSBSetMode
func (s *Server) onSBSetMode(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSBSetMode: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onSBUnsummon
func (s *Server) onSBUnsummon(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSBUnsummon: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onSetSignal
func (s *Server) onSetSignal(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSetSignal: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal = u32at(body, 0)
		s.syncSignal(e)
	}
}
// sig-inferred: tx2/internal/server.(*Server).onShowConsign
func (s *Server) onShowConsign(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onShowConsign: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.consignRefresh(sess, e)
}
// sig-inferred: tx2/internal/server.(*Server).onSitDown
func (s *Server) onSitDown(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSitDown: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Sitz = !e.Sitz
		s.pushSitz(e)
	}
}
// sig-inferred: tx2/internal/server.(*Server).onSitRotateBlocked
func (s *Server) onSitRotateBlocked(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSitRotateBlocked: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Sitz = !e.Sitz
		s.pushSitz(e)
	}
}
// sig-inferred: tx2/internal/server.(*Server).onStandUp
func (s *Server) onStandUp(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onStandUp: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// sig-inferred: tx2/internal/server.(*Server).onStoneBind
func (s *Server) onStoneBind(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onStoneBind: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		s.stonePush(e)
	}
}
// sig-inferred: tx2/internal/server.(*Server).onStoneUse
func (s *Server) onStoneUse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onStoneUse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		s.stonePush(e)
	}
}
// decompile-verified: onSummonKobold @ 0xa2ab60 (orig-kobold-evidence.md
// §1.2, 逐分支): 0xBD/sub122（0x7a）C→S，Exposed183 无参。
//   a 帶體只進 log、不消費、繼續往下；b world 表無本會話條目 ⇒ 忽略；
//   c TW2_KOBOLD=0 ⇒ 不回包；d SpaceID==tpHellSpace（黃泉幽境 0x0e）拒＋combat notice
//   「此界尚無土地神」（擋手打 0xBD/sub122）；e 無 conn ⇒ 不回包；
//   f 回包 0xBD/sub20 kobold_summon 零參 eid=playerEid（客戶端
//   residentCmd.showKoboldEnd() 本地造物，服務端不下發實體），只發本人，
//   隨後 koboldCoolPush。線形走 sendInvMoveAckKind 同款
//   BuildEntityClientMethodSub(msgID, eid, subIdx, …)（ORIG g_19d6b47/
//   g_19d7050 = 0xbd/0x14；builders_b 的 0x57 形建構器線形不符，留置不動）。
func (s *Server) onSummonKobold(sess *session.Session, body []byte) {
	if len(body) != 0 {
		slog.Printf("★[土地公公] summonKobold 带 %dB 额外参数（def 声明无参，忽略）: % X", len(body), body)
	}
	e := s.entryOfSession(sess)
	if e == nil {
		slog.Printf("★[土地公公] summonKobold world 表里没有本会话条目 ⇒ 忽略 tag=%q", sessTag(sess))
		return
	}
	if !config.KoboldEnabled() {
		slog.Printf("★[土地公公] summonKobold TW2_KOBOLD=0 ⇒ 不回包 tag=%q", sessTag(sess))
		return
	}
	if e.SpaceID == tpHellSpace {
		slog.Printf("★[土地公公] %s 在黃泉幽境（SpaceID=%d）发了 summonKobold ⇒ 拒绝（此界无土地神；挡手打 0xBD/sub122）", e.Name, e.SpaceID)
		s.pushCombatNotice(e, "此界尚無土地神")
		return
	}
	if e.Sess == nil {
		slog.Printf("★[土地公公] summonKobold 会话没有 BasePeer（未登录完/已断）⇒ 不回包 tag=%q", sessTag(sess))
		return
	}
	pkt := protocol.BuildEntityClientMethodSub(uint32(config.AvatarKoboldSummonMsgID), uint32(e.WireEID), uint8(config.AvatarKoboldSummonSubIdx), nil, 0, 0, 0)
	s.rawSend(e.Sess, s.chanWrap(pkt))
	slog.Printf("★★[土地公公] kobold_summon(msgID=0x%02X sub=%d) playerEid=%d 零参 ⇒ 客户端 residentCmd.showKoboldEnd() 本地造出土地神（服务端不下发任何实体/属性）", config.AvatarKoboldSummonMsgID, config.AvatarKoboldSummonSubIdx, e.WireEID)
	s.koboldCoolPush(e)
}
// decompile-verified: onSummonMammon @ extract/pseudo-text/server/__*Server.onSummonMammon.c
// （6bd8b48a；dispatch 0x7b，server_login.go）: a 帶體只進 log、不消費、繼續往下；
// b world 表無本會話條目 ⇒ 忽略；c TW2_MAMMON=0 ⇒ 不回包；d SpaceID==tpHellSpace
// （黃泉幽境 0x0e）⇒ hellOrderBlocked 靜默拒絕（直接 return，無 combat notice，
// 與 kobold 的擋手打不同）；e 無 conn ⇒ 不回包；f 回包 0xBD/sub21 mammon_summon
// 零參 eid=playerEid，只發本人，隨後 mammonCoolPush（鍵4）。
// ORIG 的 cancelProgress（「使用指令·召喚斂財鬼」進度簿記，L93-94）Go 端未移植
// （kobold 同款未移植）；0x58 形 BuildAvatarMammonSummon 線形與 ORIG smoke 9B 形
// 不符，留置不動（同 kobold 0x57 慣例），改走 kobold 同款 BuildEntityClientMethodSub。
func (s *Server) onSummonMammon(sess *session.Session, body []byte) {
	if len(body) != 0 {
		slog.Printf("★[斂財鬼] summonMammon 带 %dB 额外参数（def 声明无参，忽略）: % X", len(body), body)
	}
	e := s.entryOfSession(sess)
	if e == nil {
		slog.Printf("★[斂財鬼] summonMammon world 表里没有本会话条目 ⇒ 忽略 tag=%q", sessTag(sess))
		return
	}
	if !config.MammonEnabled() {
		slog.Printf("★[斂財鬼] summonMammon TW2_MAMMON=0 ⇒ 不回包 tag=%q", sessTag(sess))
		return
	}
	if e.SpaceID == tpHellSpace {
		slog.Printf("★[斂財鬼] %s 在黃泉幽境（SpaceID=%d）发了 summonMammon ⇒ 静默拒绝（ORIG hellOrderBlocked 直接返回，无 combat notice）", e.Name, e.SpaceID)
		return
	}
	if e.Sess == nil {
		slog.Printf("★[斂財鬼] summonMammon 会话没有 BasePeer（未登录完/已断）⇒ 不回包 tag=%q", sessTag(sess))
		return
	}
	pkt := protocol.BuildEntityClientMethodSub(uint32(config.AvatarMammonSummonMsgID), uint32(e.WireEID), uint8(config.AvatarMammonSummonSubIdx), nil, 0, 0, 0)
	s.rawSend(e.Sess, s.chanWrap(pkt))
	slog.Printf("★★[斂財鬼] mammon_summon(msgID=0x%02X sub=%d) playerEid=%d 零参 ⇒ 客户端本地造出斂財鬼（服务端不下发任何实体/属性）", config.AvatarMammonSummonMsgID, config.AvatarMammonSummonSubIdx, e.WireEID)
	s.mammonCoolPush(e)
}
// sig-inferred: tx2/internal/server.(*Server).onSwitchChannel
func (s *Server) onSwitchChannel(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onSwitchChannel: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// onTeamSub (ORIG 0xb4bfa0; lane #23): the 0xbd family sub-op table; the
// sub byte is re-attached at body[0] by onC2SSubSlotOp (ORIG passes the sub
// separately from body+5; port convention matches onTradeSub). Dispatch per
// decompile:
//
//	0x00/01/02 -> teamAskPeerLocked op 3/4/5 (OID target)
//	0x11 -> sendTeamAsk op 8 (name)    0x12 -> op 0xa (name)
//	0x13 -> op 0xb (x = last byte)     0x14 -> op 6     0x15 -> op 7
//	0x16 -> op 9 (name); others -> unknown-sub log
func (s *Server) onTeamSub(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onTeamSub: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++ // dispatch-family bump kept (d20 dispatch contract)
	}
	if e == nil || len(body) == 0 {
		return
	}
	sub, args := body[0], body[1:]
	switch sub {
	case 0x00:
		s.teamAskPeerLocked(3, e, args)
	case 0x01:
		s.teamAskPeerLocked(4, e, args)
	case 0x02:
		s.teamAskPeerLocked(5, e, args)
	case 0x11:
		if name, ok := teamAskNameArg(args); ok {
			s.sendTeamAsk(8, e, name, 0)
		}
	case 0x12:
		if name, ok := teamAskNameArg(args); ok {
			s.sendTeamAsk(0xa, e, name, 0)
		}
	case 0x13:
		if len(args) > 0 {
			s.sendTeamAsk(0xb, e, "", uint32(args[len(args)-1]))
		}
	case 0x14:
		s.sendTeamAsk(6, e, "", 0)
	case 0x15:
		s.sendTeamAsk(7, e, "", 0)
	case 0x16:
		if name, ok := teamAskNameArg(args); ok {
			s.sendTeamAsk(9, e, name, 0)
		}
	default:
		slog.Printf("onTeamSub: unknown sub=0x%02x", sub)
	}
}
// decompile-verified: tx2/internal/server.(*Server).onTradeSub @ 0xb54650.
// Binary: resolve sender entry (worldValues scan, entry+0x10 == sender char),
// then dispatch on body[0] sub-opcode:
//
//	0x6a put items batch (count byte capped 24, per-item table lookup -> tradePutItem chain)
//	0x6b reject (reason label len 9)
//	0x6c tradeRequest
//	0x6d tradeAccept
//	0x6e tradePutCash
//	0x6f reject (reason label len 0xb)
//	0x70 tradeTakeBackCash
//	0x71 tradePutItem
//	0x72 tradeTakeBackItem
//	0x73 tradeConfirm
//	0x74 tradeFinal
//	0x75 tradeCancel
func (s *Server) onTradeSub(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onTradeSub: tag=%q len=%d", sessTag(sess), len(body))
	if e == nil || len(body) == 0 {
		return
	}
	e.Signal++
	sub := body[0]
	rest := body[1:]
	ts := s.tradeOf(e)
	byA := ts != nil && int(ts.AEID) == e.EID
	switch sub {
	case 0x6a: // put items batch: [count][item bytes...]
		if len(rest) == 0 {
			break
		}
		n := int(rest[0])
		if n > 24 {
			n = 24
		}
		for i := 1; i <= n && i < len(rest); i++ {
			b := rest[i]
			// binary maps each byte through the item table at 0xcde343 (hi/lo nibble);
			// here: low nibble = inventory pos, hi nibble = page.
			page := int(b >> 4)
			pos := int(b & 0xf)
			for _, sl := range e.Inventory {
				if sl.Page == page && sl.Pos == pos {
					s.tradePutItem(ts, byA, sl, sl.Count)
					break
				}
			}
		}
	case 0x6b, 0x6f: // reject with reason label
		s.tradeReject(ts)
	case 0x6c: // request: target = next u32 (OID/eid)
		if len(rest) >= 4 {
			target := int32(binary.LittleEndian.Uint32(rest[:4]))
			s.tradeRequest(int32(e.EID), target)
		}
	case 0x6d:
		s.tradeAccept(ts, byA)
	case 0x6e: // put cash: u32 amount
		if len(rest) >= 4 && ts != nil {
			s.tradePutCash(ts, byA, int(binary.LittleEndian.Uint32(rest[:4])))
		}
	case 0x70:
		s.tradeTakeBackCash(ts, byA)
	case 0x71: // put item: u16 page/pos pair
		if len(rest) >= 2 && ts != nil {
			page := int(rest[0])
			pos := int(rest[1])
			for _, sl := range e.Inventory {
				if sl.Page == page && sl.Pos == pos {
					s.tradePutItem(ts, byA, sl, sl.Count)
					break
				}
			}
		}
	case 0x72:
		s.tradeTakeBackItem(ts, byA)
	case 0x73:
		s.tradeConfirm(ts, byA)
	case 0x74:
		s.tradeFinal(ts)
	case 0x75:
		s.tradeCancel(ts)
	}
}
// sig-inferred: tx2/internal/server.(*Server).onUnconsignItem
func (s *Server) onUnconsignItem(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onUnconsignItem: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.consignUnconsign(sess, e, body)
}
// sig-inferred: tx2/internal/server.(*Server).onUseCommonItem
func (s *Server) onUseCommonItem(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onUseCommonItem: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
}
// decompile-verified structure: tx2/internal/server.(*Server).tradeDropSession —
// remove the session from the trades map (keyed by target BEID per binary
// mapaccess) under the trade mutex.
func (s *Server) tradeDropSession(ts *tradeSession) {
	if ts == nil {
		return
	}
	s.tradeMu.Lock()
	if cur, ok := s.trades[ts.BEID]; ok && cur == ts {
		delete(s.trades, ts.BEID)
	}
	s.tradeMu.Unlock()
}
// sig-inferred: tx2/internal/server.(*Server).unknownIeLogAllowed
func (s *Server) unknownIeLogAllowed() {
	n := s.worldLen()
	_ = n
	slog.Printf("unknownIeLogAllowed: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).FriendTPFromCluster
func (s *Server) FriendTPFromCluster(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("FriendTPFromCluster: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPAnswerLocked
func (s *Server) friendTPAnswerLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPAnswerLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPFailLocked
func (s *Server) friendTPFailLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPFailLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPOnFoundLocked
func (s *Server) friendTPOnFoundLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPOnFoundLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPOnPulledLocked
func (s *Server) friendTPOnPulledLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPOnPulledLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).friendTPReply
func (s *Server) friendTPReply(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendTPReply: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred free function
func shapeOfActCodeInput() {
	slog.Printf("shapeOfActCodeInput: called")
}
