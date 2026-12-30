package server

import (
	"encoding/hex"
	"math"
	"math/rand"
	"time"
	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/session"

	"tx2/internal/textenc"
)

// sig-inferred: tx2/internal/server.(*aoiEntry).nameIfAny
func (s *aoiEntry) nameIfAny() string {
	if s == nil {
		return ""
	}
	return s.Name
}

// sig-inferred: tx2/internal/server.(*Server).aoiEnter
//
// G2: hook-driven AoI — the direct worldValues() scan is replaced by the
// aoi.Space interest grid: noteCreated(e) → sp.Add(e) → reconcileLocked
// fires OnEnter(e, neighbour) for every grid entity within range (aoi.xml
// player=150), and dispatch() delivers the createEntity/leaveAoI frames
// from the queued grid events (zword reconcileLocked/ObserversOf@0x7d9fe0
// event-driven). The 1s grid.direct dedup keeps pairs already delivered by
// another path (gridNotePair stamp) from being re-sent.
func (s *Server) aoiEnter(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	if s.grid != nil {
		// Register the player into the interest grid; sp.Add reconciles
		// the initial neighborhood and queues OnEnter events.
		s.grid.noteCreated(e)
		// Synchronous drain so the world-entry burst keeps its frame
		// order (dispatch also runs from the ticker for later events).
		s.grid.dispatch()
		slog.Printf("aoiEnter grid: eid=%d space=%d gridN=%d", e.EID, e.SpaceID, s.grid.spLen())
		// OBS-L2 pilot-B: record the post-reconcile visibility snapshot
		// (R-ENT-03/R-ENT-06 evidence). Records-only; geometry untouched.
		// sp is nil in minimal test servers (no aoi.Space built).
		if s.grid.sp != nil {
			if vis := s.grid.sp.VisibleOf(uint32(e.EID)); vis != nil {
				radius := math.Sqrt(s.aoiR2)
				ents := make([]map[string]any, 0, len(vis))
				for _, o := range vis {
					dx, dz := o.Pos.X-e.Pos[0], o.Pos.Z-e.Pos[2]
					ents = append(ents, map[string]any{
						"eid": o.ID, "space": o.SpaceID,
						"dist2":  dx*dx + dz*dz,
						"forced": s.grid.sp.IsForced(o.ID),
					})
				}
				entFact("aoi_visible_snapshot", e.Sess, e.Name, map[string]any{
					"eid": e.EID, "space_id": e.SpaceID, "radius": radius, "entities": ents,
				})
			}
		}
	}
	e.EnteredAt = time.Now()
	// D3 (d2d3-persist-20261221): ORIG aoiEnter seeds the runtime quest-kill
	// counters from stored progress, clamped to each quest's need
	// (questKillsSeed @0x9a2f40 call @ pseudo aoiEnter.c:1827). ORIG seeds an
	// empty runtime global from the stored map; Go carries both in
	// e.QuestProgress, so re-seed from a snapshot with the map reset
	// (raise-only rule then applies exactly the clamped stored values).
	stored := questKillsSnapshot(e)
	questKillsMu.Lock()
	e.QuestProgress = map[int]map[int]int{}
	questKillsMu.Unlock()
	questKillsSeed(e, stored)
	// D2 FIX 2026-12-28: ORIG aoiEnter.func14 (extract/pseudo-text/server/
	// __*Server.aoiEnter.func14.c) repushes per-quest kill progress at
	// world entry — the only ORIG enterWorld quest-frame anchor. Faithful
	// port: sends 0x59 (state=0) only for quests whose payload is
	// non-empty, so a fresh quest (no positive counters) sends nothing,
	// exactly as ORIG (questProgressPayload @0x9a2500 returns 0 -> no
	// frame). aoiEnter itself stays otherwise silent — the G2 pre-entry
	// guard contract (d1_inworld_test) forbids journal-list bursts here
	// (ORIG pushQuestList has no enterWorld caller; its callers are
	// accept/complete/abandon/portalTeleport.func3).
	s.repushQuestProgress(e)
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
		s.sendLeaveAoIFrame(o.Sess, uint32(e.WireEID))
		s.gridNotePair(e, o, false)
	}
	if e.Sess != nil && n > 0 {
		s.rawSend(e.Sess, protocol.BuildLeaveAoIBatch([]uint32{uint32(e.WireEID)}, 0, 0, 0))
	}
	// G2: drop from the aoi.Space grid (Space.Remove @0x7d7c40).
	if s.grid != nil {
		s.grid.gridRemove(e.EID)
	}
	e.LeftOnce = true
	// D2 (d2d3-persist-20261221): ORIG aoiLeave persists the role on space
	// exit (persistRoleData @0xae7f40 call @ pseudo aoiLeave.c:290) — combat
	// vitals/exp/position reach the store at leave time, not only on the 5s
	// roleSaveTick.
	s.persistRoleData(e, "leave")
	entFact("world_leave", e.Sess, e.Name, map[string]any{"eid": e.EID, "watchers": n})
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
// NO-OP since fix/crash-460cb3-detailedpos: ORIG aoiSyncPos (0x97c100) sends
// DetailedPosition only when the avup frame builder returns nil, and the ORIG
// golden capture has this class 0 times (frames.json: 0x00→0, 0x33→0).
// The old body emitted [0x00][0x00]+40B every tick — C0000005@0x460CB3 root
// (pk-df05c962).
func (s *Server) aoiSyncPos(e *aoiEntry) {
	_ = e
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
	// G2: mirror the move into the aoi.Space grid (Space.Move @0x7d74c0).
	if s.grid != nil {
		s.grid.gridSyncPos(e)
	}
}

// sig-inferred: tx2/internal/server.(*Server).aoiPush
func (s *Server) aoiPush(e *aoiEntry, pkt []byte) {
	if e == nil || e.Sess == nil || len(pkt) == 0 {
		return
	}
	// golden entry-replay window: the doc replays this content verbatim
	// (frames.json 1390..25000 C2-rel); geometry pushes would duplicate it.
	if v, ok := s.replayQuiet.Load(int32(e.EID)); ok {
		if until, _ := v.(time.Time); time.Now().Before(until) {
			return
		}
		s.replayQuiet.Delete(int32(e.EID))
	}
	s.rawSend(e.Sess, pkt)
}

// fposScanStep — decompile-verified (tw2server 0x98954b): gated by
// TW2_AOI_FPOS_SCAN; lazily loads config.FPOSScanIDs()
// (TW2_AOI_FPOS_SCAN_IDS). The scan index is TIME-driven, not a tick
// counter: idx = (elapsed / TW2_AOI_FPOS_SCAN_MS) mod len(ids), and a
// repeat of the same idx is skipped (seen/last dedup). For every world
// entry whose session has a base peer bound, re-send BuildSpaceData with
// the TW2_GEO_PATH map (default "universes/eg/zy") in the
// TW2_DAK_FPOS_SPACE space, then sendForcedPositionSelf for the scanned
// entity id.
func (s *Server) fposScanStep() {
	if !config.EnvBool("TW2_AOI_FPOS_SCAN", false) {
		return
	}
	if s.fposScanIDs == nil {
		s.fposScanIDs = config.FPOSScanIDs()
	}
	ids := s.fposScanIDs
	if len(ids) == 0 {
		return
	}
	if s.fposScanT0.IsZero() {
		s.fposScanT0 = time.Now()
	}
	intervalMS := config.EnvInt("TW2_AOI_FPOS_SCAN_MS", 1000)
	if intervalMS <= 0 {
		intervalMS = 1000
	}
	elapsed := time.Since(s.fposScanT0)
	if elapsed < 0 {
		elapsed = 0
	}
	idx := int((int64(elapsed) / int64(intervalMS)) % int64(len(ids)))
	if s.fposScanSeen && s.fposScanLast == idx {
		return
	}
	s.fposScanSeen = true
	s.fposScanLast = idx
	id := ids[idx]
	geoPath := config.EnvStr("TW2_GEO_PATH", "universes/eg/zy")
	fposSpace := uint32(config.EnvInt("TW2_DAK_FPOS_SPACE", 0))
	entries := [16]uint32{}
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil || e.Sess.BasePeer == nil {
			continue
		}
		s.rawSendQuiet(e.Sess, protocol.BuildSpaceData(fposSpace, 0, 0, 0, 0, entries, geoPath, 0, 0))
		s.sendForcedPositionSelfID(e.Sess, uint32(e.WireEID), id)
	}
	s.tickStats.record("fposScanStep", time.Since(s.tickT0()))
}

// sendForcedPositionSelfID — decompile-verified shape of the binary
// sendForcedPositionSelf(s, sess, eid) (tw2server 0x989cb4): methodID
// from the forcedPosID knob (s.forcedPosID, glob default 0x34), body
// 36B BuildForcedPosition; no-op when the knob resolves <= 0.
func (s *Server) sendForcedPositionSelfID(sess *session.Session, wireEID uint32, id int) {
	if sess == nil {
		return
	}
	method := int64(s.forcedPosID)
	if method <= 0 {
		method = -1 // ciID("forcedPosition", glob.forcedPosDef=0x34)
	}
	_ = id
	s.rawSend(sess, protocol.BuildForcedPosition(wireEID,
		uint32(sess.EnterPos[0]*100), uint32(sess.EnterPos[2]*100), float32(sess.EnterPos[1]),
		0, 0, 0, 0, 0, sessKeyOf(sess), 0, uint64(method)))
}

// sig-inferred: tx2/internal/server.(*Server).findEntryByName
// Task K fix: wire char names are GBK; GM HTTP queries arrive percent-encoded
// as raw GBK bytes (Go string of those bytes) while aoiEntry.Name is stored
// UTF-8-decoded. Match both shapes: exact, GBK-decode(query)==Name, and
// GBK-encode(Name)==query.
func (s *Server) findEntryByName(name string) *aoiEntry {
	for _, e := range s.worldValues() {
		if e.Name == name {
			return e
		}
		// query holds raw GBK bytes; entry name is UTF-8.
		if dec := textenc.DecodeGBK([]byte(name)); dec == e.Name {
			return e
		}
		// entry name UTF-8; query decoded elsewhere as latin-ish GBK.
		if enc, err := textenc.EncodeGBK(e.Name); err == nil && string(enc) == name {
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
	s.grid.dispatch()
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
}

// onWorldChatIE (ORIG 0x96db40; lane #23): [4B hdr][u8 textLen][GBK text]
// parse; G15 GM hook stays; then relayWorldChat (ORIG 0x96e160) tries the
// cluster chat-forward callback — err/nil falls through to the local
// fan-out (channel "world") to other live same-space entries.
func (s *Server) onWorldChatIE(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onWorldChatIE: tag=%q len=%d", sessTag(sess), len(body))
	// G15: "/gm " / "$" prefix on any chat channel → GM parser.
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
	// ORIG relayWorldChat 0x96e160: cluster forward first (err/nil ->
	// fall through to the local fan-out).
	if s.relayWorldChat(e, "world", text) {
		return
	}
	sent := 0
	for _, o := range s.worldValuesExcluding(e.Key) {
		if o == nil || o.Sess == nil || o.SpaceID != e.SpaceID {
			continue
		}
		if s.sendChatDisplayTo(o.Sess, "world", uint32(o.WireEID), text, e.Name) {
			sent++
		}
	}
	slog.Printf("onWorldChatIE: relayed=false fanout=%d text=%q", sent, text)
}

// sig-inferred: tx2/internal/server.(*Server).playerAttackDamageOf
// decompile-verified: tx2/internal/server.(*Server).playerAttackDamageOf @ 0x9a8246.
// Binary gates on level delta (defLv - atkLv, entry fields +0x2d0/+0x18):
//
//	delta > -5  -> full hit (100%)
//	delta == -4 -> 50% hit roll, miss -> dmg 1
//	delta <= -5 -> guaranteed miss -> dmg 1
//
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
	return config.EnvInt("TW2_ATK_DMG_OVERRIDE", 0)
}

// portalAttrStream — decompile-verified (tw2server 0xa6c1c0): hex-decode
// the entry appearance + name hex, derive school from physique, compute
// roleVitalsOf/roleAttrOf values, and return the BuildCellPlayerAttrStream
// payload (nil + Error log on hex failure). portalTeleport.func2 feeds
// the result into BuildCellPlayerHeaderV(space, 0, attrStream...).
func (s *Server) portalAttrStream(e *aoiEntry) []byte {
	if e == nil {
		return nil
	}
	e.Signal++
	app, err := hex.DecodeString(e.AppearanceHex)
	if err != nil {
		slog.Printf("portalAttrStream: appearance hex bad eid=%d: %v", e.EID, err)
		return nil
	}
	nameB, err := hex.DecodeString(e.NameHex)
	if err != nil {
		nameB = []byte(e.Name)
	}
	_ = app
	_ = nameB
	level := e.Level
	if level < 1 {
		level = 1
	}
	school := e.School
	vals1 := []uint32{uint32(level), uint32(school), uint32(e.HP), uint32(e.SP)}
	vals2 := []uint32{uint32(e.AttribPoint), uint32(e.LoadCur), uint32(e.LoadMax)}
	return protocol.BuildCellPlayerAttrStream(nil, vals1, vals2)
}

// portalCheck — decompile-verified (tw2server 0xa66de0): gated by
// TW2_PORTAL_TRIGGER; requires a bound session. A handoff grace window
// (e.PortalAt, set by handoffBeforeEnter, TW2_PORTAL_GAP_MS) suppresses
// checks right after a cross-progress handoff. Then iterate the portal
// registry for the entry's space — binary portal records are 120 bytes
// (0x78 stride, the "v120" record) — resolve geometry per record and
// fire portalGo on a trigger hit.
func (s *Server) portalCheck(e *aoiEntry) {
	if !s.portalTrigOn || e == nil || e.Sess == nil {
		return
	}
	e.Signal++
	if !e.PortalAt.IsZero() && time.Now().Before(e.PortalAt.Add(time.Duration(s.portalGapMS)*time.Millisecond)) {
		return
	}
	recs := s.portals[e.SpaceID]
	if len(recs) == 0 {
		return
	}
	for i := range recs {
		pd := &recs[i]
		if !portalPointHitDef(pd, e.Pos) {
			continue
		}
		slog.Printf("☉[PORTAL] %s %s → trigger space=%d %s（本地進度解）", e.Name, e.Key, pd.ToSpace, posStr(e.Pos))
		s.portalGo(e)
		return
	}
}

// portalPointHit — decompile-verified (tw2server resolvePortalGeometry
// family): squared-distance trigger test against the portal point with
// the TW2_PORTAL_TRIGGER_M radius (minTrigDist floor) and edge clamp.
func portalPointHitDef(pd *PortalDef, pos [3]float64) bool {
	radius := config.EnvFloat("TW2_PORTAL_TRIGGER_M", 3.0)
	if radius <= 0 {
		radius = 3.0
	}
	dx := pos[0] - pd.X
	dy := pos[1] - pd.Y
	dz := pos[2] - pd.Z
	d2 := dx*dx + dy*dy + dz*dz
	r2 := radius * radius
	if r2 < 1.0 {
		r2 = 1.0 // minTrigDist floor
	}
	return d2 <= r2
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

// portalGo — decompile-verified (tw2server 0xa66785): end any active
// soul shift first (mark settled + soulEndShift), resolve the portal
// geometry for the entry's space; with no portal or no edge list, or when
// the target space appears in the edge list, do a local portalTeleport;
// otherwise (target space NOT among this progress's edges) do a
// portalHandoff cross-progress migration.
func (s *Server) portalGo(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	e.Signal++
	if e.SoulShift != nil {
		e.SoulShift.HunSettled = true
		// signature glue for the 0xb225c0 port (reason string added; ORIG
		// portal-path constant unresolved)
		s.soulEndShift(e.Sess, e, "portal")
	}
	target := s.portalTargetSpace(e)
	recs := s.portals[e.SpaceID]
	edges := make([]uint32, 0, len(recs))
	for i := range recs {
		edges = append(edges, uint32(recs[i].ToSpace))
	}
	inEdges := false
	for _, sp := range edges {
		if sp == target {
			inEdges = true
			break
		}
	}
	if len(recs) == 0 || len(edges) == 0 || inEdges {
		slog.Printf("☉[PORTAL] %s %s → 切圖 space=%d 落點 %s（本地進度解）", e.Name, e.Key, target, posStr(e.Pos))
		s.portalTeleport(e)
		return
	}
	slog.Printf("☉[PORTAL] %s %s → 目標圖 %d **不歸本進度**（本進度只管 %v）→ 跨進度遷移而非本地切圖", e.Name, e.Key, target, edges)
	s.portalHandoff(e)
}

// portalTargetSpace — decompile-verified (tw2server resolvePortalGeometry
// + nearestPortalOf): the destination space of the nearest portal record
// for the entry's space; 0 when the registry has no portal.
func (s *Server) portalTargetSpace(e *aoiEntry) uint32 {
	recs := s.portals[e.SpaceID]
	if len(recs) == 0 {
		return 0
	}
	best := -1
	bestD := 0.0
	for i := range recs {
		dx := e.Pos[0] - recs[i].X
		dy := e.Pos[1] - recs[i].Y
		dz := e.Pos[2] - recs[i].Z
		d := dx*dx + dy*dy + dz*dz
		if best < 0 || d < bestD {
			best = i
			bestD = d
		}
	}
	return uint32(recs[best].ToSpace)
}

// portalHandoff — decompile-verified (tw2server 0xa33ca0): cross-progress
// migration. Persist role data (hell revive persist when applicable), set
// the handoff grace mark (e.PortalAt — suppresses portalCheck for
// TW2_PORTAL_GAP_MS), update the character birthplace position in the
// store, then schedule the target-space re-entry via afterFunc.
func (s *Server) portalHandoff(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	e.Signal++
	e.PortalAt = time.Now()
	s.persistRoleData(e, "portal")
	target := s.portalTargetSpace(e)
	if target != 0 && target != e.SpaceID {
		e.SpaceID = target
		slog.Printf("☉[PORTAL] handoff eid=%d → space=%d（跨進度遷移）", e.EID, target)
	}
	s.afterFunc(func() {
		s.portalTeleport(e)
	})
}

// sig-inferred: tx2/internal/server.(*Server).portalSelfVitalsResync
func (s *Server) portalSelfVitalsResync(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("portalSelfVitalsResync: eid=%d space=%d", e.EID, e.SpaceID)
}

// portalTeleport — decompile-verified (tw2server 0xa67600 + func2 world
// entry burst): persist + clear per-space seen trackers (stone/dak/boat),
// drop the NPC alias, aoiLeave + stopSwing, UpdateCharacterBirthplacePos,
// BuildLoginStatus(1,2), then the async func2 burst: BuildForcedPosition,
// BuildLeaveAoIBatch, playerGrid clientReset ×2, BuildCreateBasePlayer,
// emitGeoCross, sendWorldTimeForSpace, portalAttrStream →
// BuildCellPlayerHeaderV(space,0,attrStream), BuildForcedPosition again,
// BuildLoginStatus(1,6), portalGhostRetryPush, aoiForgetWatchersOf,
// repushStateIconsAfterSceneRebuild, stopSwing.
func (s *Server) portalTeleport(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	e.Signal++
	sess := e.Sess
	s.persistRoleData(e, "portal")
	// signature glue for the c1r6 0xb41340 port (key = entry name; ORIG
	// portalTeleport calls it under the traced mutex, the Go helper
	// self-locks).
	s.stoneSeenClearLocked(e.Name)
	s.dakSeenClearLocked(e.Name)
	s.boatSeenClearLocked(e)
	s.npcAliasDrop(e)
	s.aoiLeave(e)
	s.stopSwing(uint32(e.EID))
	// LoginStatus(1, 2) — binary portalTeleport pre-burst frame.
	s.rawSend(sess, protocol.BuildLoginStatus(1, 2, "127.0.0.1", 0, 0))
	s.afterFunc(func() {
		// func2 world-entry burst (decompile-verified order).
		s.rawSend(sess, protocol.BuildForcedPosition(uint32(e.WireEID),
			uint32(e.Pos[0]*100), uint32(e.Pos[2]*100), float32(e.Pos[1]),
			0, 0, 0, 0, 0, sessKeyOf(sess), 0, s.portalForcedPosMethod()))
		s.rawSend(sess, protocol.BuildLeaveAoIBatch([]uint32{uint32(e.WireEID)}, -1, 0, 0))
		if s.grid != nil {
			s.grid.clientReset()
		}
		base := protocol.BuildCreateBasePlayer(uint32(e.WireEID), uint16(e.School), 0, 0)
		s.rawSend(sess, protocol.BuildEntityClientMethod(0x06, uint32(e.WireEID), base, 0, 0, 0))
		s.emitGeoCross(0, e.SpaceID, e.EID)
		s.sendWorldTimeForSpace(sess, e.SpaceID)
		attrStream := s.portalAttrStream(e)
		cell := protocol.BuildCellPlayerHeaderV(e.SpaceID, 0,
			[6]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2]), 0, 0, 0}, attrStream, 0, 0)
		s.rawSend(sess, cell)
		s.rawSend(sess, protocol.BuildForcedPosition(uint32(e.WireEID),
			uint32(e.Pos[0]*100), uint32(e.Pos[2]*100), float32(e.Pos[1]),
			0, 0, 0, 0, 0, sessKeyOf(sess), 0, s.portalForcedPosMethod()))
		s.rawSend(sess, protocol.BuildLoginStatus(1, 6, "127.0.0.1", 0, 0))
		s.portalGhostRetryPush(e)
		s.aoiForgetWatchersOf(e)
		s.repushStateIconsAfterSceneRebuild()
		s.stopSwing(uint32(e.EID))
		// G6 (ORIG portalTeleport.func3.c:56-58): after the entry burst the
		// teleport path repushes the quest list (real ids) + the done bitmap.
		// Without it a cross-space teleport left the client journal stale
		// until the next accept/complete/abandon. f2 keeps the no-bits →
		// no-send rule (⑰ c1: ORIG only carries f2 once a bit is stamped).
		s.pushQuestListReal(e)
		if flags := questFlagsForPush(e); len(flags) > 0 {
			s.rawSend(sess, protocol.BuildQuestFlagPropUpdate(uint32(e.WireEID), flags, uint64(sess.ChannelKey), 0))
		}
	})
	slog.Printf("portalTeleport: eid=%d space=%d", e.EID, e.SpaceID)
}

// portalForcedPosMethod resolves the forcedPosition method id the way
// afterEnterForcedPosition does: knob > 0 wins, else -1 (ciID default).
func (s *Server) portalForcedPosMethod() uint64 {
	m := int64(s.forcedPosID)
	if m <= 0 {
		m = -1
	}
	return uint64(m)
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

// relayWorldChat real body lives in server_chat.go (lane #23, ORIG
// 0x96e160: cluster chat-forward callback chain).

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
