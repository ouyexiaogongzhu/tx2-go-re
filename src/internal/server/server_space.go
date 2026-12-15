package server

import (
	"math/rand"
	"time"
	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

// sig-inferred: tx2/internal/server.(*aoiEntry).nameIfAny
func (s *aoiEntry) nameIfAny() string {
	if s == nil {
		return ""
	}
	return s.Name
}
// sig-inferred: tx2/internal/server.(*Server).aoiEnter
func (s *Server) aoiEnter(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	for _, o := range s.worldValues() {
		if o == e || o.Sess == nil || o.SpaceID != e.SpaceID || dist2(o.Pos, e.Pos) > 2500.0 {
			continue
		}
		s.rawSend(e.Sess, protocol.BuildCreateEntity(uint32(o.WireEID), uint16(o.Type),
			[3]float32{float32(o.Pos[0]), float32(o.Pos[1]), float32(o.Pos[2])},
			[3]float64{o.Yaw, o.Pitch, 0}, nil, 0x06, 0, 0))
		s.rawSend(o.Sess, protocol.BuildCreateEntity(uint32(e.WireEID), uint16(e.Type),
			[3]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2])},
			[3]float64{e.Yaw, e.Pitch, 0}, nil, 0x06, 0, 0))
	}
	e.EnteredAt = time.Now()
}
// sig-inferred: tx2/internal/server.(*Server).aoiLeave
func (s *Server) aoiLeave(e *aoiEntry) {
	if e == nil {
		return
	}
	n := 0
	for _, o := range s.worldValues() {
		if o == e || o.Sess == nil || o.SpaceID != e.SpaceID {
			continue
		}
		n++
		s.rawSend(o.Sess, protocol.BuildLeaveAoI(uint32(e.WireEID), 0, 0))
	}
	if e.Sess != nil && n > 0 {
		s.rawSend(e.Sess, protocol.BuildLeaveAoIBatch([]uint32{uint32(e.WireEID)}, 0, 0, 0))
	}
	e.LeftOnce = true
	slog.Printf("aoiLeave eid=%d watchers=%d", e.EID, n)
}
// sig-inferred: tx2/internal/server.(*Server).aoiSyncTick
func (s *Server) aoiSyncTick() {
	for _, e := range s.worldValues() {
		if e.Sess == nil {
			continue
		}
		if time.Since(e.RateAt) > time.Second {
			e.RateAt = time.Now()
			e.RateCount = 0
		}
		if e.RateCount > 30 && time.Now().Before(e.BurstUntil) {
			continue
		}
		e.RateCount++
		if e.HasDir && !e.TurnOnly {
			s.aoiSyncPos(e)
		}
	}
	s.tickStats.record("aoiSyncTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).aoiSyncPos
func (s *Server) aoiSyncPos(e *aoiEntry) {
	if e == nil {
		return
	}
	// detailedPosition (client_interface.hpp:182)
	pkt := protocol.BuildDetailedPosition(uint32(e.WireEID),
		[3]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2])},
		[3]float32{float32(e.Yaw), float32(e.Pitch), 0},
		[3]float32{0, 0, 0}, 0, 0)
	s.rawSend(e.Sess, pkt)
}
// sig-inferred: tx2/internal/server.(*Server).aoiUpdatePos
func (s *Server) aoiUpdatePos(e *aoiEntry) {
	if e == nil {
		return
	}
	e.LastPosSent = e.Pos
	e.HasLastPos = true
	e.LastPosSentAt = time.Now()
	e.SentCount++
}
// sig-inferred: tx2/internal/server.(*Server).aoiPush
func (s *Server) aoiPush(e *aoiEntry, pkt []byte) {
	if e == nil || e.Sess == nil || len(pkt) == 0 {
		return
	}
	s.rawSend(e.Sess, pkt)
}
// sig-inferred: tx2/internal/server.(*Server).fposScanStep
func (s *Server) fposScanStep() {
	s.fposScanIdx = (s.fposScanIdx + 1) % 64
	s.tickStats.record("fposScanStep", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).findEntryByName
func (s *Server) findEntryByName(name string) *aoiEntry {
	for _, e := range s.worldValues() {
		if e.Name == name {
			return e
		}
	}
	return nil
}
// sig-inferred: tx2/internal/server.(*Server).aoiEnterResendTick
func (s *Server) aoiEnterResendTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("aoiEnterResendTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).aoiFixSchedule
func (s *Server) aoiFixSchedule(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiFixSchedule: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiFixTick
func (s *Server) aoiFixTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("aoiFixTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).aoiForgetWatchersOf
func (s *Server) aoiForgetWatchersOf(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiForgetWatchersOf: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiIdleTick
func (s *Server) aoiIdleTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("aoiIdleTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).aoiNearOf
func (s *Server) aoiNearOf(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiNearOf: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiProbeExpectedLocked
func (s *Server) aoiProbeExpectedLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiProbeExpectedLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiProbeOn0x07Locked
func (s *Server) aoiProbeOn0x07Locked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiProbeOn0x07Locked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiReenter
func (s *Server) aoiReenter(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiReenter: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiResendEntity
func (s *Server) aoiResendEntity(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiResendEntity: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiResendPos
func (s *Server) aoiResendPos(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiResendPos: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiResetObserver
func (s *Server) aoiResetObserver(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiResetObserver: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiScan
func (s *Server) aoiScan(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiScan: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiScanTick
func (s *Server) aoiScanTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("aoiScanTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).aoiSlot
func (s *Server) aoiSlot(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiSlot: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiSlotIsCreateNow
func (s *Server) aoiSlotIsCreateNow(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiSlotIsCreateNow: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiSpaceBoot
func (s *Server) aoiSpaceBoot(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiSpaceBoot: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiTaggedSkip
func (s *Server) aoiTaggedSkip(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiTaggedSkip: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiVisCandidates
func (s *Server) aoiVisCandidates(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiVisCandidates: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiVisOne
func (s *Server) aoiVisOne(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiVisOne: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiVisSplitNote
func (s *Server) aoiVisSplitNote(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("aoiVisSplitNote: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).aoiVisTick
func (s *Server) aoiVisTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("aoiVisTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).broadcastWorldChatLocal
func (s *Server) broadcastWorldChatLocal(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("broadcastWorldChatLocal: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).cellOf
func (s *Server) cellOf(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("cellOf: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).enterProbeTick
func (s *Server) enterProbeTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("enterProbeTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).friendWatchersLocked
func (s *Server) friendWatchersLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("friendWatchersLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).leaveScanTick
func (s *Server) leaveScanTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("leaveScanTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).onLeaveHorse
func (s *Server) onLeaveHorse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onLeaveHorse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onWorldChatIE
func (s *Server) onWorldChatIE(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onWorldChatIE: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil && e.Sess != nil {
		s.rawSend(e.Sess, protocol.BuildChatDirect(uint32(e.WireEID), string(body), 0, 0))
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).playerAttackDamageOf
// decompile-verified: tx2/internal/server.(*Server).playerAttackDamageOf @ 0x9a8246.
// Binary gates on level delta (defLv - atkLv, entry fields +0x2d0/+0x18):
//   delta > -5  -> full hit (100%)
//   delta == -4 -> 50% hit roll, miss -> dmg 1
//   delta <= -5 -> guaranteed miss -> dmg 1
// then damage = combatStatsOf atk/def min-max weapon roll (sig-inferred scale).
func (s *Server) playerAttackDamageOf(e *aoiEntry, m *monsterRec) int {
	if e == nil || m == nil {
		return 0
	}
	if g_override := s.attackDmgOverride(); g_override > 0 {
		return g_override
	}
	delta := m.Lv - e.Level
	if delta <= -5 {
		return 1 // target far below level: chip damage only
	}
	if delta == -4 {
		if rand.Intn(100) >= 50 {
			return 1
		}
	}
	base := 10 + 5*e.Level
	dmg := int(float64(base) * (1.0 + rand.Float64()))
	if dmg < 1 {
		dmg = 1
	}
	return dmg
}

// attackDmgOverride mirrors g_19d71c8 (GM/config flat damage override; 0=off).
func (s *Server) attackDmgOverride() int {
	return config.EnvInt("TX2_ATK_DMG_OVERRIDE", 0)
}
// sig-inferred: tx2/internal/server.(*Server).portalAttrStream
func (s *Server) portalAttrStream(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalAttrStream: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).portalCheck
func (s *Server) portalCheck(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalCheck: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).portalEdgePos
func (s *Server) portalEdgePos(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalEdgePos: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).portalGhostRetryPush
func (s *Server) portalGhostRetryPush(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalGhostRetryPush: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).portalGo
func (s *Server) portalGo(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalGo: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).portalHandoff
func (s *Server) portalHandoff(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalHandoff: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).portalSelfVitalsResync
func (s *Server) portalSelfVitalsResync(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalSelfVitalsResync: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).portalTeleport
func (s *Server) portalTeleport(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalTeleport: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).porterAfterProgress
func (s *Server) porterAfterProgress(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("porterAfterProgress: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).porterArrive
func (s *Server) porterArrive(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("porterArrive: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).pushTeamEnterLocked
func (s *Server) pushTeamEnterLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	if e.Sess == nil {
		return
	}
	s.rawSend(e.Sess, protocol.BuildAvatarTeamDBID(uint32(e.WireEID), 0, 0, 0))
	slog.Printf("pushTeamEnterLocked: eid=%d pushed", e.EID)
}
// sig-inferred: tx2/internal/server.(*Server).relayWorldChat
func (s *Server) relayWorldChat(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("relayWorldChat: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).repushShiftVisual
func (s *Server) repushShiftVisual() {
	n := s.worldLen()
	_ = n
	slog.Printf("repushShiftVisual: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).sendLeaveAoI
func (s *Server) sendLeaveAoI(sess *session.Session) {
	e := s.entryOfSession(sess)
	if sess == nil {
		return
	}
	if e != nil {
		s.rawSend(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x12, 0, 0))
	}
	slog.Printf("sendLeaveAoI: tag=%q", sess.Tag)
}
// sig-inferred: tx2/internal/server.(*Server).spawnQuestFixedForAccept
func (s *Server) spawnQuestFixedForAccept() {
	n := s.worldLen()
	_ = n
	slog.Printf("spawnQuestFixedForAccept: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).syncInvCell
func (s *Server) syncInvCell() {
	n := s.worldLen()
	_ = n
	slog.Printf("syncInvCell: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).usePorterTalisman
func (s *Server) usePorterTalisman(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("usePorterTalisman: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred free function
func aoiPlanDropped() {
	slog.Printf("aoiPlanDropped: called")
}
// sig-inferred free function
func aoiPlanSlots() []string {
	return nil
}
// sig-inferred free function
func aoiProbeCollect() {
	slog.Printf("aoiProbeCollect: called")
}
// sig-inferred free function
func aoiProbeCompare() {
	slog.Printf("aoiProbeCompare: called")
}
// sig-inferred free function
func friendLeaveIsOffline() {
	slog.Printf("friendLeaveIsOffline: called")
}
// sig-inferred free function
func invConsumeSlot() int {
	return 0
}
// sig-inferred free function
func newPlayerGrid() {
	slog.Printf("newPlayerGrid: called")
}
// sig-inferred free function
func skillslotDump() {
	slog.Printf("skillslotDump: called")
}
// sig-inferred free function
func soulSlotFix() {
	slog.Printf("soulSlotFix: called")
}
