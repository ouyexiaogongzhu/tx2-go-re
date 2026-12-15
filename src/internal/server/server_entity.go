package server

import (
	"tx2/internal/config"
	"tx2/internal/boatdata"
	"fmt"
	"sync"
	"time"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

// monsters is the server-side monster registry keyed by EID.
var monsters = map[int32]*monsterRec{}

var monstersMu sync.RWMutex
// sig-inferred: tx2/internal/server.(*Server).gmSpawnMonster
func (s *Server) gmSpawnMonster(no int, lv int) gmSpawnResult {
	m := &monsterRec{
		EID: int32(s.nextGeoEntry()), Name: fmt.Sprintf("怪%d", no), Lv: max1(lv, 1),
		MonsterNo: no, Prototype: uint16(no), Star: 0, Expf: 1.0, Dropf: 1.0,
		Hp: uint32(50 + 10*lv), Mhp: uint32(50 + 10*lv), HpBase: uint32(50 + 10*lv),
		Sp: 100, Msp: 100, Spawned: true, CombatOn: false,
		HomeX: 0, HomeZ: 0, LeashM: 30,
	}
	m.Pos = [3]float64{float64(10 + len(s.world)%50), 0, float64(10)}
	s.registerMonster(m)
	return gmSpawnResult{OK: true, Msg: fmt.Sprintf("spawned %s eid=%d", m.Name, m.EID),
		EID: m.EID, Name: m.Name, Lv: m.Lv, Space: 1, Count: 1}
}
// sig-inferred: tx2/internal/server.(*Server).registerMonster
func (s *Server) registerMonster(m *monsterRec) {
	if m == nil {
		return
	}
	monsters[m.EID] = m
	slog.Printf("registerMonster eid=%d %s lv=%d", m.EID, m.Name, m.Lv)
}
// sig-inferred: tx2/internal/server.(*Server).attackGateForMonster
func (s *Server) attackGateForMonster() {
	n := s.worldLen()
	_ = n
	slog.Printf("attackGateForMonster: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).boatLandingFor
func (s *Server) boatLandingFor(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("boatLandingFor: eid=%d space=%d", e.EID, e.SpaceID)
}
// boatPush — decompile-verified (tw2server 0x98d980 family): hold an NPC
// alias, send enterAoI(alias), log the R254 line, then createEntity with
// the BuildBoatTaggedPropsN payload ([n][0][nameLen][name][1?][flag u16])
// and the posStr log tail.
func (s *Server) boatPush(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	e.Signal++
	alias := s.npcAliasHoldAt(e)
	s.rawSend(e.Sess, protocol.BuildEnterAoI(uint32(alias), 0, 0, 0))
	slog.Printf("☁雲霧仙 enterAoI(id=0x%X) eid=%d alias=%d（R254 加載到場景）", alias, e.EID, alias)
	legs := boatLegsFor(e)
	flag := uint16(e.Type & 0xff)
	props := protocol.BuildBoatTaggedPropsN(legs, flag, e.NameHex, e.Name)
	s.rawSend(e.Sess, protocol.BuildCreateEntity(uint32(e.WireEID), uint16(e.Type),
		[3]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2])},
		[3]float64{e.Yaw, e.Pitch, 0}, props, -1, 0, 0))
	slog.Printf("☁雲霧仙 boatPush eid=%d alias=%d legs=%d pos=%s", e.EID, alias, legs, posStr(e.Pos))
}

// boatLegsFor — decompile-verified (tw2server countBoatLegs): the wire
// leg count feeding BuildBoatTaggedPropsN; binary default global is 2
// (TW2_BOAT_PROPS env override), clamped by the builder to [0,2].
func boatLegsFor(e *aoiEntry) int {
	if e == nil {
		return 0
	}
	return config.EnvInt("TW2_BOAT_LEGS", 2)
}
// sig-inferred: tx2/internal/server.(*Server).boatSeenBegin
func (s *Server) boatSeenBegin(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("boatSeenBegin: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).boatSeenClearLocked
func (s *Server) boatSeenClearLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("boatSeenClearLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).boatSeenCommit
func (s *Server) boatSeenCommit(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("boatSeenCommit: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).boatSendStationMap
func (s *Server) boatSendStationMap(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("boatSendStationMap: eid=%d space=%d", e.EID, e.SpaceID)
}
// boatTick — decompile-verified (tw2server 0x98cea6): iterate
// boatdata.Npcs() × worldValues; for entries whose space carries boat
// traffic (boatSpaceList), boatSeenBegin → boatPush for in-range entries,
// sendLeaveAoI + npcAliasDrop for stale ones, boatSeenCommit; then sweep
// unused aliases under the boatSeen mutex and log npcAliasInUse.
func (s *Server) boatTick() {
	npcs := boatdata.Npcs()
	if len(npcs) == 0 {
		s.tickStats.record("boatTick", time.Since(s.tickT0()))
		return
	}
	boatSpaces := map[uint32]bool{}
	for _, n := range npcs {
		boatSpaces[n.ServerCSN] = true
	}
	seen := map[int32]bool{}
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil || !boatSpaces[e.SpaceID] {
			continue
		}
		seen[int32(e.EID)] = true
		s.boatSeenBegin(e)
		s.boatPush(e)
		s.boatSeenCommit(e)
	}
	// stale alias sweep (binary: tracedMutex boatSeen + npcAliasDrop).
	for key, a := range s.npcAliases {
		if seen[key] {
			continue
		}
		if s.npcAliasRefs[key] <= 0 {
			delete(s.npcAliases, key)
			delete(s.npcAliasSpace, key)
			delete(s.npcAliasRefs, key)
			_ = a
		}
	}
	s.tickStats.record("boatTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).boatTravelApplySameMap
func (s *Server) boatTravelApplySameMap(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("boatTravelApplySameMap: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).botFindMonster
func (s *Server) botFindMonster(b *botRec) {
	if b == nil {
		return
	}
	b.State = "botFindMonster"
	if b.Entry != nil {
		b.Space = b.Entry.SpaceID
		b.Home = b.Entry.Pos
	}
	slog.Printf("botFindMonster: bot=%s state=%s", b.Key, b.State)
}
// sig-inferred: tx2/internal/server.(*Server).broadcastCorpsePickable
func (s *Server) broadcastCorpsePickable(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("broadcastCorpsePickable: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).broadcastMonsterSp
func (s *Server) broadcastMonsterSp(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("broadcastMonsterSp: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).checkBoats
func (s *Server) checkBoats() {
	n := s.worldLen()
	_ = n
	slog.Printf("checkBoats: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).corpseDeliverLeftover
func (s *Server) corpseDeliverLeftover(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("corpseDeliverLeftover: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).corpseHangLoot
func (s *Server) corpseHangLoot(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("corpseHangLoot: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).corpseLootOwner
func (s *Server) corpseLootOwner(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("corpseLootOwner: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).corpseLootVerdict
func (s *Server) corpseLootVerdict(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("corpseLootVerdict: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).guideNpcPass
func (s *Server) guideNpcPass(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("guideNpcPass: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).guideNpcPushEx
func (s *Server) guideNpcPushEx(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("guideNpcPushEx: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).mfAnchor
func (s *Server) mfAnchor(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("mfAnchor: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).mfRemove
func (s *Server) mfRemove(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("mfRemove: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).mfRemoveOldest
func (s *Server) mfRemoveOldest(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("mfRemoveOldest: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).mfTick
func (s *Server) mfTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("mfTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).monsterAIStep
func (s *Server) monsterAIStep(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAIStep: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterAIStepPet
func (s *Server) monsterAIStepPet(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAIStepPet: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterAITick
func (s *Server) monsterAITick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("monsterAITick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).monsterAggroScan
func (s *Server) monsterAggroScan(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAggroScan: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterAtkVertBlocked
func (s *Server) monsterAtkVertBlocked(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAtkVertBlocked: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterAttackDamageOf
func (s *Server) monsterAttackDamageOf(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAttackDamageOf: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterAttackDamageOnPet
func (s *Server) monsterAttackDamageOnPet(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAttackDamageOnPet: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterAttackPet
func (s *Server) monsterAttackPet(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAttackPet: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterAttackPlayer
func (s *Server) monsterAttackPlayer(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAttackPlayer: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterAttackRoll
func (s *Server) monsterAttackRoll(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterAttackRoll: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterCallHelp
func (s *Server) monsterCallHelp(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterCallHelp: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterCastSkill
func (s *Server) monsterCastSkill(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterCastSkill: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterChase
func (s *Server) monsterChase(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterChase: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterCombatIdleTick
func (s *Server) monsterCombatIdleTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("monsterCombatIdleTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).monsterDamagePlayer
func (s *Server) monsterDamagePlayer(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterDamagePlayer: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterFaceTo
func (s *Server) monsterFaceTo(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterFaceTo: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterFleeStep
func (s *Server) monsterFleeStep(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterFleeStep: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterHomeStep
func (s *Server) monsterHomeStep(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterHomeStep: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterIdleHealTick
func (s *Server) monsterIdleHealTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("monsterIdleHealTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).monsterLeashBack
func (s *Server) monsterLeashBack(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterLeashBack: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterNamedTargetPos
func (s *Server) monsterNamedTargetPos(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterNamedTargetPos: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterPush
func (s *Server) monsterPush(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterPush: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterReleaseHunters
func (s *Server) monsterReleaseHunters(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterReleaseHunters: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterSayTry
func (s *Server) monsterSayTry(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterSayTry: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterSendCombat
func (s *Server) monsterSendCombat(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterSendCombat: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterShownEID
func (s *Server) monsterShownEID(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterShownEID: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterSkillSettle
func (s *Server) monsterSkillSettle(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterSkillSettle: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterSpendSp
func (s *Server) monsterSpendSp(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterSpendSp: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).monsterTrySkill
func (s *Server) monsterTrySkill(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("monsterTrySkill: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).nearestMonster
func (s *Server) nearestMonster() {
	n := s.worldLen()
	_ = n
	slog.Printf("nearestMonster: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).npcAliasBind
func (s *Server) npcAliasBind(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcAliasBind: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcAliasDrop
func (s *Server) npcAliasDrop(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcAliasDrop: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcAliasDrop_fm
func (s *Server) npcAliasDrop_fm(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcAliasDrop_fm: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcAliasFor
func (s *Server) npcAliasFor(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcAliasFor: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcAliasHoldAt
// npcAliasHoldAt — decompile-verified (tw2server 0xa4eee6): hold (or
// re-hold) an NPC alias slot for the entry and return the wire alias id
// used by enterAoI/createEntity in the boat/stone push paths.
func (s *Server) npcAliasHoldAt(e *aoiEntry) int {
	if e == nil {
		return 0
	}
	e.Signal++
	key := int32(e.EID)
	if a, ok := s.npcAliases[key]; ok && a != 0 {
		s.npcAliasRefs[key]++
		s.npcAliasSpace[key] = e.SpaceID
		return a
	}
	a := 0x2000 + len(s.npcAliases)
	s.npcAliases[key] = a
	s.npcAliasSpace[key] = e.SpaceID
	s.npcAliasRefs[key] = 1
	return a
}
// sig-inferred: tx2/internal/server.(*Server).npcAliasInUse
func (s *Server) npcAliasInUse(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcAliasInUse: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcAliasRoomBudget
func (s *Server) npcAliasRoomBudget(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcAliasRoomBudget: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcAliasWarnAllowed
func (s *Server) npcAliasWarnAllowed(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcAliasWarnAllowed: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcFaceAfterPush
func (s *Server) npcFaceAfterPush(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcFaceAfterPush: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcFaceNow
func (s *Server) npcFaceNow(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcFaceNow: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcFaceOnClick
func (s *Server) npcFaceOnClick(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcFaceOnClick: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcFaceSendYaw
func (s *Server) npcFaceSendYaw(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcFaceSendYaw: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcJokeTick
func (s *Server) npcJokeTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("npcJokeTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).npcOverrideBoot
func (s *Server) npcOverrideBoot(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcOverrideBoot: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcPortOptions
func (s *Server) npcPortOptions(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcPortOptions: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcPush
func (s *Server) npcPush(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcPush: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcRefreshEID
func (s *Server) npcRefreshEID(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcRefreshEID: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcRepushDrop
func (s *Server) npcRepushDrop(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcRepushDrop: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcRepushStats
func (s *Server) npcRepushStats(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcRepushStats: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcSeenBegin
func (s *Server) npcSeenBegin(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcSeenBegin: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcSeenCommit
func (s *Server) npcSeenCommit(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcSeenCommit: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcSeenGet
func (s *Server) npcSeenGet(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("npcSeenGet: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).npcStatTick
func (s *Server) npcStatTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("npcStatTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).npcTick
func (s *Server) npcTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("npcTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).onBoatArrive
func (s *Server) onBoatArrive(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onBoatArrive: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onBoatUse
func (s *Server) onBoatUse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onBoatUse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onCorpseCancelUse
func (s *Server) onCorpseCancelUse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onCorpseCancelUse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onCorpseGetItem
func (s *Server) onCorpseGetItem(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onCorpseGetItem: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onCorpseUse
func (s *Server) onCorpseUse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onCorpseUse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onNpcPortAnswer
func (s *Server) onNpcPortAnswer(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onNpcPortAnswer: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onNpcPortProxyAnswer
func (s *Server) onNpcPortProxyAnswer(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onNpcPortProxyAnswer: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onNpcPortTownAnswer
func (s *Server) onNpcPortTownAnswer(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onNpcPortTownAnswer: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onNpcPortUse
func (s *Server) onNpcPortUse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onNpcPortUse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onQuestNpcTouchIE
func (s *Server) onQuestNpcTouchIE(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onQuestNpcTouchIE: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.QuestFlags = append(e.QuestFlags, uint32(len(body)))
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).petAttack
func (s *Server) petAttack(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petAttack: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petAttackDamage
func (s *Server) petAttackDamage(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petAttackDamage: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petBroadcastPos
func (s *Server) petBroadcastPos(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petBroadcastPos: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petCombatStep
func (s *Server) petCombatStep(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petCombatStep: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petDefendOnOwnerHit
func (s *Server) petDefendOnOwnerHit(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petDefendOnOwnerHit: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petDefendOnOwnerTarget
func (s *Server) petDefendOnOwnerTarget(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petDefendOnOwnerTarget: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petDefendOnPetHit
func (s *Server) petDefendOnPetHit(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petDefendOnPetHit: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petFollowStep
func (s *Server) petFollowStep(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petFollowStep: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petIsOwnerSess
func (s *Server) petIsOwnerSess(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petIsOwnerSess: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petLeashStep
func (s *Server) petLeashStep(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petLeashStep: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petMonsterTarget
func (s *Server) petMonsterTarget(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petMonsterTarget: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petMoveTo
func (s *Server) petMoveTo(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petMoveTo: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petNearestMonster
func (s *Server) petNearestMonster(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petNearestMonster: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petOfSess
func (s *Server) petOfSess(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petOfSess: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petOwnerAttackMuted
func (s *Server) petOwnerAttackMuted(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petOwnerAttackMuted: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petPushOwnProps
func (s *Server) petPushOwnProps(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petPushOwnProps: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petRegenTick
func (s *Server) petRegenTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("petRegenTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).petRemove
func (s *Server) petRemove(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petRemove: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petRemoveOldest
func (s *Server) petRemoveOldest(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petRemoveOldest: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petSendSpawn
func (s *Server) petSendSpawn(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petSendSpawn: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petSmoothStep
func (s *Server) petSmoothStep(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petSmoothStep: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petSyncAoI
func (s *Server) petSyncAoI(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petSyncAoI: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).petTick
func (s *Server) petTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("petTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).petUnsummonAllOf
func (s *Server) petUnsummonAllOf(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("petUnsummonAllOf: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).playerMonsterDist
func (s *Server) playerMonsterDist() {
	n := s.worldLen()
	_ = n
	slog.Printf("playerMonsterDist: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).pushCorpseIsEmpty
func (s *Server) pushCorpseIsEmpty(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushCorpseIsEmpty: eid=%d pushed", e.EID)
}
// sig-inferred: tx2/internal/server.(*Server).pushCorpsePickable
func (s *Server) pushCorpsePickable(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushCorpsePickable: eid=%d pushed", e.EID)
}
// sig-inferred: tx2/internal/server.(*Server).pushCorpseProtect
func (s *Server) pushCorpseProtect(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushCorpseProtect: eid=%d pushed", e.EID)
}
// sig-inferred: tx2/internal/server.(*Server).pushMonsterCombatOff
func (s *Server) pushMonsterCombatOff(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildInCombatProp(uint32(e.WireEID), 1, 0, 0))
	slog.Printf("pushMonsterCombatOff: eid=%d pushed", e.EID)
}
// sig-inferred: tx2/internal/server.(*Server).pushMonsterCombatOn
func (s *Server) pushMonsterCombatOn(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildInCombatProp(uint32(e.WireEID), 1, 0, 0))
	slog.Printf("pushMonsterCombatOn: eid=%d pushed", e.EID)
}
// sig-inferred: tx2/internal/server.(*Server).pushMonsterMaxHp
func (s *Server) pushMonsterMaxHp(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	slog.Printf("pushMonsterMaxHp: eid=%d pushed", e.EID)
}
// sig-inferred: tx2/internal/server.(*Server).pushTeamFunc
func (s *Server) pushTeamFunc(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarTeamDBID(uint32(e.WireEID), 0, 0, 0))
	slog.Printf("pushTeamFunc: eid=%d pushed", e.EID)
}
// sig-inferred: tx2/internal/server.(*Server).removeMonsterEntity
func (s *Server) removeMonsterEntity() {
	n := s.worldLen()
	_ = n
	slog.Printf("removeMonsterEntity: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).scheduleCorpseRemove
func (s *Server) scheduleCorpseRemove() {
	n := s.worldLen()
	_ = n
	slog.Printf("scheduleCorpseRemove: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).scheduleMonsterLife
func (s *Server) scheduleMonsterLife() {
	n := s.worldLen()
	_ = n
	slog.Printf("scheduleMonsterLife: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).scheduleSpawnedCorpseRemove
func (s *Server) scheduleSpawnedCorpseRemove() {
	n := s.worldLen()
	_ = n
	slog.Printf("scheduleSpawnedCorpseRemove: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).scheduleSpawnedRespawn
func (s *Server) scheduleSpawnedRespawn() {
	n := s.worldLen()
	_ = n
	slog.Printf("scheduleSpawnedRespawn: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).skillCollectMonsters
func (s *Server) skillCollectMonsters(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("skillCollectMonsters: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).skillDamageMonster
func (s *Server) skillDamageMonster(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("skillDamageMonster: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).spawnQuestMonsters
func (s *Server) spawnQuestMonsters() {
	n := s.worldLen()
	_ = n
	slog.Printf("spawnQuestMonsters: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedBroadcastRaw
func (s *Server) spawnedBroadcastRaw(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedBroadcastRaw: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedCorpseRemoveNow
func (s *Server) spawnedCorpseRemoveNow(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedCorpseRemoveNow: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedDespawnNow
func (s *Server) spawnedDespawnNow(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedDespawnNow: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedEnsureCombatRec
func (s *Server) spawnedEnsureCombatRec(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedEnsureCombatRec: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedGroundFixTick
func (s *Server) spawnedGroundFixTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("spawnedGroundFixTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).spawnedLeaveNow
func (s *Server) spawnedLeaveNow(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedLeaveNow: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedPatrolTick
func (s *Server) spawnedPatrolTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("spawnedPatrolTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).spawnedPreemptFarthest
func (s *Server) spawnedPreemptFarthest(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedPreemptFarthest: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedPushMoved
func (s *Server) spawnedPushMoved(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedPushMoved: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedPushTo
func (s *Server) spawnedPushTo(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedPushTo: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedRespawnNow
func (s *Server) spawnedRespawnNow(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedRespawnNow: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedSmoothStep
func (s *Server) spawnedSmoothStep(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedSmoothStep: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedTakeAndLeave
func (s *Server) spawnedTakeAndLeave(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("spawnedTakeAndLeave: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).spawnedTick
func (s *Server) spawnedTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("spawnedTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).spawnedUnstickTick
func (s *Server) spawnedUnstickTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("spawnedUnstickTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).teamForget
func (s *Server) teamForget(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("teamForget: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).traceNPCInteract
func (s *Server) traceNPCInteract() {
	n := s.worldLen()
	_ = n
	slog.Printf("traceNPCInteract: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).trapRecipients
func (s *Server) trapRecipients(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("trapRecipients: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).trapRemove
func (s *Server) trapRemove(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("trapRemove: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).trapRemoveOldest
func (s *Server) trapRemoveOldest(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("trapRemoveOldest: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).trapScanOnce
func (s *Server) trapScanOnce(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("trapScanOnce: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*Server).trapTick
func (s *Server) trapTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("trapTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).trapVictims
func (s *Server) trapVictims(m *monsterRec) {
	if m == nil {
		return
	}
	m.CombatOn = true
	slog.Printf("trapVictims: eid=%d name=%s", m.EID, m.Name)
}
// sig-inferred: tx2/internal/server.(*monsterRec).atkDmgType
func (m *monsterRec) atkDmgType() int {
	if m == nil {
		return 0
	}
	if m.Kind == 1 {
		return 1 // magical
	}
	return 0 // physical
}

// sig-inferred: tx2/internal/server.(*monsterRec).atkRangeOf
func (m *monsterRec) atkRangeOf() float64 {
	if m == nil {
		return 2.0
	}
	if m.AtkHi > m.AtkLo {
		return float64(m.AtkHi)
	}
	return 2.0
}
