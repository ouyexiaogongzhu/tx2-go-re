// server_quest.go — G5: quest chain logic ported from zword
// server--__*Server.onAcceptQuestIE.c / onQuestCompleteIE.c /
// onAbandonQuestIE.c / spawnQuestMonsters.c / pushQuestList.c /
// grantItems.c + questdata--*.c (Name/FixedSpawns/SpawnMonsters/BonusExp/
// BonusMoney/BonusItems/NeedItems/HenshinOf).
//
// Binary flow (onAcceptQuestIE, decompile-verified):
//   body >= 6: [u32 LE wireNPCID][u16 LE questID]; npc name via
//   npcdata.BySpawnID(wireID^0x80000000), quest name via questdata.Name;
//   traceNPCInteract; worldGet(player key); npcFaceOnClick; then either the
//   probe loop (BuildAcceptQuestProbe per quest) or the real path:
//   append questID to the player's Quests slice (dedup), pushQuestList
//   (BuildQuestsPropUpdate with u64 ids), BuildAcceptQuest(eid, questID),
//   grant quest items (questdata.questItems -> grantItems).
package server

import (
	"encoding/binary"
	"fmt"

	"tx2/internal/monsterdata"
	"tx2/internal/npcdata"
	"tx2/internal/protocol"
	"tx2/internal/questdata"
	"tx2/internal/session"
	"tx2/internal/store"
)

// onQuestNpcTouchIE2 is the real IE 0x23 handler (replaces the sig-inferred
// stub in server_login_g.go once wired). wireNPC [u32][questID u16 optional].
func (s *Server) onQuestNpcTouchIE2(sess *session.Session, body []byte) {
	s.onNpcDialogC2S(sess, body)
}

// questName resolves the display name (questdata--Name.c: mapaccess on the
// loaded chain table; falls back to the npc row name for logging).
func questName(qid int, npcWire uint32) string {
	if n := questdata.Name(qid); n != "" {
		return n
	}
	// ORIG quest-NPC table (q7-a114-fixspec 2.3): quest table first, guide
	// export fallback below.
	if n, ok := npcdata.QuestName(wireNPCIDToSpawn(npcWire)); ok && n != "" {
		return n
	}
	if row, ok := npcdata.BySpawnID(wireNPCIDToSpawn(npcWire)); ok && row.RoleName != "" {
		return row.RoleName
	}
	return fmt.Sprintf("#%d", qid)
}

// onAcceptQuestReal: IE 0x25 accept-quest. body >= 6: [u32 wireNPC][u16 questID].
func (s *Server) onAcceptQuestReal(sess *session.Session, body []byte) {
	s.ZwordPortWiring()
	e := s.entryOfSession(sess)
	if len(body) < 6 {
		slog.Printf("onAcceptQuestIE: short body len=%d tag=%q", len(body), sessTag(sess))
		return
	}
	wire := binary.LittleEndian.Uint32(body[0:4])
	qid := int(binary.LittleEndian.Uint16(body[4:6]))
	npcName := "?"
	if row, ok := npcdata.BySpawnID(wireNPCIDToSpawn(wire)); ok {
		npcName = row.RoleName
	}
	qname := questName(qid, wire)
	s.traceNPCInteract2(sess, wire, qname, npcName)
	if e == nil {
		slog.Printf("quest accept: no world entry char tag=%q q=%d %s", sessTag(sess), qid, qname)
		return
	}
	s.questAccept(e, qid)
}

// traceNPCInteract2 mirrors traceNPCInteract (binary: kind tag + npc wire id
// + quest name + npc name).
func (s *Server) traceNPCInteract2(sess *session.Session, wire uint32, qname, npcName string) {
	slog.Printf("npc interact: tag=%q wire=%#x quest=%q npc=%q", sessTag(sess), wire, qname, npcName)
}

// questAccept: dedup-append the quest, spawn its fixed monsters, push the
// quest list, send BuildAcceptQuest, grant need/gain items, apply henshin.
func (s *Server) questAccept(e *aoiEntry, qid int) {
	if e == nil || qid <= 0 {
		return
	}
	// ORIG onAcceptQuestIE has no already-have early return: the Quests
	// dedupe loop only skips the duplicate append (pseudo-text
	// server/__*Server.onAcceptQuestIE.c 行 200-229, break at 行 227), then
	// pushQuestList/BuildAcceptQuest/rawSend still run (行 250/251/295) —
	// the accept tap must always be answered (live 2026-12-27 19:35:02:
	// "already have q=1301" + silent return left the client with no
	// downlink, live 19:39:52.733 96B frame).
	already := false
	for _, q := range e.Quests {
		if q == qid {
			slog.Printf("quest accept: already have q=%d char=%q", qid, e.Name)
			already = true
			break
		}
	}
	if !already {
		// G5 (ORIG onAcceptQuestIE__96ba40.c L200-249): the accept path has
		// NO req_lv check and no rejection frame — its only early returns
		// (short body / no world entry, L106-137) are log-only. The Go-only
		// level gate silently dropped the accept with zero downlink (the
		// 2026-12-27 "already have 靜默" bug class); removed for ORIG parity.
		e.Quests = append(e.Quests, qid)
	}
	s.spawnQuestFixed(e, qid)
	s.pushQuestListReal(e)
	if e.Sess != nil {
		// a6 lands in the b801 header key slot [2:6] (via BuildEntityClientMethodSub
		// the extra args map a5_b->a4 dropped, a6_b->BuildClientInterface a5=key
		// slot): golden-1222 downlink carries a non-zero channel key in all
		// 40,967 frames, and key0 envelopes to a keyed session are dropped by
		// the rawSend KEY0 GATE (live crash C0000005@0x460CB3) — so pass the
		// session key, not 0 (live sid=34342 quest taps never reached the client).
		s.rawSend(e.Sess, protocol.BuildAcceptQuest(uint32(e.WireEID), uint16(qid), 0, uint64(e.Sess.ChannelKey)))
		// Quest item grants (questdata.questItems -> grantItems in the binary).
		s.grantQuestItems(e, qid)
		// No QuestDataUpdate here: ORIG's accept path (onAcceptQuestIE
		// 149/189/250/251/295) sends only pushQuestList + BuildAcceptQuest +
		// grantItems - the 0x59 builder is called from repushQuestProgress /
		// creditSceneKill / killMonsterBy, and golden-1222 carries zero real
		// 0x59 downlinks (census: 124x 15B ACKs only). The 43B placeholder
		// frame had no ORIG counterpart.
	}
	// Henshin (form change) quests.
	if h, ok := questdata.HenshinOf(qid); ok {
		e.Henshin = h.Henshin
		e.HenshinQuest = qid
		slog.Printf("quest henshin: char=%q q=%d form=%d limit=%ds", e.Name, qid, h.Henshin, h.TimeLimit)
	}
	s.saveQuestsNow(e)
	slog.Printf("quest accept: char=%q q=%d (%s) total=%d", e.Name, qid, questdata.Name(qid), len(e.Quests))
}

// grantQuestItems grants the quest's gain items (and consumes nothing here —
// the binary's grantItems path hands out quest_items.json gain rows).
func (s *Server) grantQuestItems(e *aoiEntry, qid int) {
	gains := questdata.GainItems(qid)
	if len(gains) == 0 {
		return
	}
	for _, g := range gains {
		if g.ID <= 0 {
			continue
		}
		slot := store.InvSlot{Page: 0, Pos: len(e.Inventory), ID: g.ID, Count: g.Count}
		e.Inventory = append(e.Inventory, slot)
		if e.Sess != nil {
			s.sendInvMoveAck(e.Sess, slot)
		}
	}
	slog.Printf("quest items: char=%q q=%d granted=%d", e.Name, qid, len(gains))
}

// spawnQuestFixedForAccept spawns the quest's fixed monster spawns
// (questdata--FixedSpawns.c / spawnQuestFixedForAccept.c): rows at the
// spawn x/y/z in the quest's space, registered as monsters tagged QuestID.
func (s *Server) spawnQuestFixed(e *aoiEntry, qid int) {
	rows := questdata.FixedSpawns(qid)
	if len(rows) == 0 {
		return
	}
	spawned := 0
	for _, r := range rows {
		for i := 0; i < max1(r.Count, 1); i++ {
			space := r.Space
			if space == 0 && e != nil {
				space = e.SpaceID
			}
			m := s.newQuestMonster(r.Monster, qid, space, [3]float64{r.X, r.Y, r.Z}, r.LifeSec)
			if m != nil {
				spawned++
			}
		}
	}
	if spawned > 0 {
		slog.Printf("quest fixed spawns: q=%d char=%q spawned=%d", qid, e.Name, spawned)
	}
}

// newQuestMonster builds+registers a monster for a quest spawn row.
func (s *Server) newQuestMonster(monsterNo, qid int, space uint32, pos [3]float64, lifeSec int) *monsterRec {
	if monsterNo <= 0 {
		return nil
	}
	eid := int(s.nextGeoEntry())
	lv := 1
	hp := uint32(50)
	expf, dropf := 1.0, 1.0
	if md, ok := monsterdata.Get(monsterNo); ok && md != nil {
		if md.Lv > 0 {
			lv = md.Lv
		}
		if md.Expf > 0 {
			expf = md.Expf
		}
		if md.Dropf > 0 {
			dropf = md.Dropf
		}
	}
	m := &monsterRec{
		EID: int32(eid), Space: space, Name: fmt.Sprintf("怪%d", monsterNo), Lv: lv,
		MonsterNo: monsterNo, Prototype: uint16(monsterNo), Star: 0,
		Expf: expf, Dropf: dropf,
		Hp: hp, Mhp: hp, HpBase: hp, Sp: 100, Msp: 100,
		QuestID: qid, Spawned: true,
		HomeX: pos[0], HomeZ: pos[2], LeashM: 30,
	}
	m.Pos = pos
	s.registerMonster(m)
	// world entry so aoiEnter delivers it to players like spawned monsters.
	e := &aoiEntry{
		Key: worldKey(eid, space), EID: eid, WireEID: eid,
		Name: m.Name, SpaceID: space, Pos: pos, Home: pos,
		Type: uint16(monsterNo), Level: lv,
	}
	s.worldSet(e.Key, e)
	return m
}

// onQuestCompleteReal: IE quest-complete/turn-in. body >= 7:
// [u32 wireNPC][u16 questID][u16 extra]. Rewards per questdata Bonus*.
func (s *Server) onQuestCompleteReal(sess *session.Session, body []byte) {
	s.ZwordPortWiring()
	e := s.entryOfSession(sess)
	if len(body) < 7 {
		slog.Printf("onQuestCompleteIE: short body len=%d tag=%q", len(body), sessTag(sess))
		return
	}
	wire := binary.LittleEndian.Uint32(body[0:4])
	qid := int(binary.LittleEndian.Uint16(body[4:6]))
	qname := questName(qid, wire)
	if e == nil {
		slog.Printf("quest complete: no world entry q=%d %s tag=%q", qid, qname, sessTag(sess))
		return
	}
	s.questComplete(e, qid)
}

// questComplete: turn-in — verify the quest is held, pay out money/exp/items,
// drop it from the active list, stamp the done bitmap, push the updated list.
func (s *Server) questComplete(e *aoiEntry, qid int) {
	if e == nil || qid <= 0 {
		return
	}
	idx := -1
	for i, q := range e.Quests {
		if q == qid {
			idx = i
			break
		}
	}
	if idx < 0 {
		slog.Printf("quest complete: not held char=%q q=%d", e.Name, qid)
		return
	}
	// Need-item check (questdata.NeedItems): soft-gate — log when short.
	if need := questdata.NeedItems(qid); len(need) > 0 {
		have := map[int]int{}
		for _, sl := range e.Inventory {
			have[sl.ID] += sl.Count
		}
		for _, n := range need {
			if have[n.ID] < n.Count {
				slog.Printf("quest complete: short items char=%q q=%d need %d x%d", e.Name, qid, n.ID, n.Count)
			}
		}
	}
	// Rewards. Cash/exp push rides the a5 key slot — key0 would be
	// gate-dropped (see questAccept).
	if money := questdata.BonusMoney(qid); money > 0 {
		e.Cash += int(money)
		if e.Sess != nil {
			s.rawSend(e.Sess, protocol.BuildCashPropUpdate(uint32(money), 0, uint64(e.Sess.ChannelKey), 0))
		}
	}
	if exp := questdata.BonusExp(qid); exp > 0 {
		e.Exp += int(exp)
		if e.Sess != nil {
			s.rawSend(e.Sess, protocol.BuildExpPropUpdate(uint32(e.WireEID), uint32(e.Exp), uint64(e.Sess.ChannelKey), 0))
		}
		// Level walk after quest exp — same table-A derivation as
		// applyExpGain (kill path). User report 2026-12-29: quest exp
		// reached expCurveCum[2]=40 but level stayed 1 — this function
		// added exp without ever walking the curve. BuildLevelUp drops
		// the key argument (BuildEntityClientMethod family: front slot
		// always 0), so it goes out as zero-slot b8 stamped by the KEY0
		// gate — identical wire shape to applyExpGain. BuildLvPropUpdate
		// keeps the channel key like the exp push beside it.
		lv := e.Level
		for lv < 100 {
			need := expCurveCum[lv+1]
			if need == 0 || uint64(e.Exp) < need {
				break
			}
			lv++
			e.AttribPoint += 5
			if e.Sess != nil {
				// ORIG upgrade order (pk-81135520 §1.3): level prop 0xC1
				// (u8) first, then the 0xBD/sub 0x2D notify.
				s.rawSend(e.Sess, protocol.BuildLvPropUpdate(uint32(e.WireEID), uint32(lv), uint64(e.Sess.ChannelKey), 0))
				s.rawSend(e.Sess, protocol.BuildLevelUp(uint32(e.WireEID), uint32(lv), 0, 0))
			}
			slog.Printf("levelup(e quest) eid=%d lv=%d totalExp=%d", e.EID, lv, e.Exp)
		}
		e.Level = lv
	}
	s.grantQuestItems(e, qid)
	// Remove from active list; stamp the ORIG done bitmap so NPC offers skip
	// the quest and relogin keeps it (user report 2026-12-29: completed 1301
	// was re-offered unchanged).
	e.Quests = append(e.Quests[:idx], e.Quests[idx+1:]...)
	// G1 (ORIG onQuestCompleteIE.c:283-336): done bitmap slot=qid>>5,
	// bit=1<<(qid&31); the avatar +0xf8 word slice grows to slot+1, zero fill.
	if slot := qid >> 5; slot >= len(e.QuestFlags) {
		grown := make([]uint32, slot+1)
		copy(grown, e.QuestFlags)
		e.QuestFlags = grown
	}
	e.QuestFlags[qid>>5] |= 1 << (uint(qid) & 31)
	s.pushQuestListReal(e)
	if e.Sess != nil {
		// Same gate rule as questAccept: entity-method frames take the a6
		// key slot — key0 would be gate-dropped.
		// G1 continued (ORIG :341-392): the fresh bitmap goes out as f2
		// before BuildFinishQuest (:506).
		s.rawSend(e.Sess, protocol.BuildQuestFlagPropUpdate(uint32(e.WireEID), e.QuestFlags, uint64(e.Sess.ChannelKey), 0))
		s.rawSend(e.Sess, protocol.BuildFinishQuest(uint32(e.WireEID), uint16(qid), 0, uint64(e.Sess.ChannelKey)))
		// G3/G4: no 0x59 QuestDataUpdate state=2 and no chain-next auto-offer
		// here — ORIG's complete path (pseudo onQuestCompleteIE.c
		// :267/282/341/392/400/434/506/572/593) ends at grantItems; both
		// frames had no ORIG counterpart (72 report §5).
	}
	s.saveQuestsNow(e)
	slog.Printf("quest complete: char=%q q=%d (%s) money+=%d exp+=%d remaining=%d",
		e.Name, qid, questdata.Name(qid), questdata.BonusMoney(qid), questdata.BonusExp(qid), len(e.Quests))
}

// onAbandonQuestReal: abandon — body >= 6: [u32 wireNPC][u16 questID].
func (s *Server) onAbandonQuestReal(sess *session.Session, body []byte) {
	s.ZwordPortWiring()
	e := s.entryOfSession(sess)
	if len(body) < 6 {
		slog.Printf("onAbandonQuestIE: short body len=%d tag=%q", len(body), sessTag(sess))
		return
	}
	wire := binary.LittleEndian.Uint32(body[0:4])
	qid := int(binary.LittleEndian.Uint16(body[4:6]))
	if e == nil {
		return
	}
	for i, q := range e.Quests {
		if q == qid {
			e.Quests = append(e.Quests[:i], e.Quests[i+1:]...)
			break
		}
	}
	// D3 (d2d3-persist-20261221): ORIG onAbandonQuestIE drops the quest's
	// runtime kill counters before the save (questKillsDrop @0x9a33c0 call @
	// pseudo onAbandonQuestIE.c:232, saveQuestsNow @:321).
	questKillsDrop(e, qid)
	s.pushQuestListReal(e)
	s.saveQuestsNow(e)
	slog.Printf("quest abandon: char=%q q=%d (%s)", e.Name, qid, questName(qid, wire))
}

// pushQuestListReal is the single quest-list push entry (the ORIG shape is
// one entry 0xa75540: guard, BuildQuestsPropUpdate with the avatar's real
// Quests slice, rawSend — no f2 pair; pseudo pushQuestList.c:43-45). The
// sig-inferred nil-id stubs that used to fork it (server_sync.go) are gone;
// the teleport-path f2 pair lives at its ORIG call site (portalTeleport.
// func3.c:56-58), and questComplete pushes f2 itself (ORIG :375-377).
func (s *Server) pushQuestListReal(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	ids := make([]uint64, 0, len(e.Quests))
	for _, q := range e.Quests {
		ids = append(ids, uint64(q))
	}
	// a5 = b801 header key slot (see questAccept) — key0 would be gate-dropped.
	s.rawSend(e.Sess, protocol.BuildQuestsPropUpdate(uint32(e.WireEID), ids, uint64(e.Sess.ChannelKey), 0))
}

// pushQuestBookEntry — the login/cluster-adoption world-entry journal push.
// ORIG parity (⑮ tw2106serverc pseudocode): AdoptMigratedSession (the
// cluster map-adoption path every login into the world takes) runs aoiEnter
// (:314) then portalTeleport (:415); portalTeleport.func3
// (extract/pseudo-text/server/__*Server.portalTeleport.func3.c:56-77)
// pushes the quest list (pushQuestList -> 0x00f1 [eid u32][count u8][3x00]
// [qid u32 xcount]) then the flag bitmap (BuildQuestFlagPropUpdate), and
// func4 -> repushQuestProgress (already on the Go entry path at
// server_space.go:87, aoiEnter.func14 parity: zero-progress quests send
// nothing). Go's selectCharacterImpl ran aoiEnter only, so a relogin with a
// zero-progress quest emitted no quest frame at all
// (tw2cluster-20261230.log "repushQuestProgress quests=1 sent=0") and the
// client journal rendered empty — read as a quest reset.
// Call point (relogin-state-restore 2026-12-30): a paced post-entry step in
// autoEnterAfterCreate (+2.2s), NOT end-of-select — pre-RESET the journal
// was wiped and completed-chain quests re-offered (probe1 f1/f2 @#9/#10
// before the 0005 RESET @#11). Flags keep the
// no-bits -> no-send rule (portalTeleport G6 / ⑰ c1: ORIG only carries f2
// once a bit is stamped).
func (s *Server) pushQuestBookEntry(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	s.pushQuestListReal(e)
	flags := questFlagsForPush(e)
	if len(flags) > 0 {
		s.rawSend(e.Sess, protocol.BuildQuestFlagPropUpdate(uint32(e.WireEID), flags, uint64(e.Sess.ChannelKey), 0))
	}
	slog.Printf("pushQuestBookEntry: char=%q quests=%d flags=%d", e.Name, len(e.Quests), len(flags))
}

// questSpawnMonstersAll mirrors spawnQuestMonsters.c: spawn the monster list
// for a quest (questdata.SpawnMonsters: monster numbers) around the player.
func (s *Server) questSpawnMonstersAll(e *aoiEntry, qid int) {
	if e == nil {
		return
	}
	nos := questdata.SpawnMonsters(qid)
	for _, no := range nos {
		pos := [3]float64{e.Pos[0] + 2, e.Pos[1], e.Pos[2] + 2}
		s.newQuestMonster(no, qid, e.SpaceID, pos, 0)
	}
}

// questHenshinApply mirrors applyQuestHenshin.c.
func (s *Server) questHenshinApply(e *aoiEntry, qid int) {
	h, ok := questdata.HenshinOf(qid)
	if !ok || e == nil {
		return
	}
	e.Henshin = h.Henshin
	e.HenshinQuest = qid
	if e.HenshinUntil == 0 && h.TimeLimit > 0 {
		e.HenshinUntil = 1 // persistent until cleared
	}
}

var _ = session.Session{}
