package server

// C2-r2 ledger port (re/audit-status-c2.tsv MISSING → decompile-verified).
// Every function below was read against the ORIG pseudo in
// extract/decompiled/server--*.c at the address noted per symbol; only
// bit-shapes and field orders are taken from the old dial (TX2_* env switches
// stay out of dial2 per pk-d042da80 / claim #932).

import (
	"context"
	"encoding/binary"
	"fmt"
	"math"
	"sync"
	"time"

	"go.opentelemetry.io/otel/attribute"

	"tx2/internal/boatdata"
	"tx2/internal/config"
	"tx2/internal/monsterdata"
	"tx2/internal/obstrace"
	"tx2/internal/protocol"
)

// ---------------------------------------------------------------------------
// npc alias family (ORIG shared RWMutex @ s+0x1a0; Server.aliasMu)
// ---------------------------------------------------------------------------

// npcAliasInUse @0xa4ec40 — lock s+0x1a0, return len(map @ s+0x288).
func (s *Server) npcAliasInUse() int {
	s.aliasMu.RLock()
	defer s.aliasMu.RUnlock()
	return len(s.npcAliases)
}

// npcAliasWarnAllowed @0xa4ed00 — ORIG stores the last warn time as a
// three-word time.Time (s+0x56..0x58); if already set and now.Sub < 0x77359400
// ns (= 2e9 ns = 2s) return 0, else store now and return 1. First warn is
// always loud (gate2 loud-first parity).
const npcAliasWarnWindow = 2 * time.Second

func (s *Server) npcAliasWarnAllowed() bool {
	s.aliasMu.Lock()
	defer s.aliasMu.Unlock()
	now := time.Now()
	if !s.npcAliasWarnAt.IsZero() && now.Sub(s.npcAliasWarnAt) < npcAliasWarnWindow {
		return false
	}
	s.npcAliasWarnAt = now
	return true
}

// npcRepushDrop @0xa4f100 — lock s+0x1a0, delete key from repush map.
func (s *Server) npcRepushDrop(key string) {
	s.aliasMu.Lock()
	defer s.aliasMu.Unlock()
	delete(s.npcRepush, key)
}

// npcAliasFor @0xa4ec00 — alias lookup for the entry's EID (ORIG func1 is the
// RWMutex unlock; the body reads the alias map under read lock).
func (s *Server) npcAliasFor(e *aoiEntry) int {
	if e == nil {
		return 0
	}
	s.aliasMu.RLock()
	defer s.aliasMu.RUnlock()
	return s.npcAliases[int32(e.EID)]
}

// npcAliasBind @0xa4ef40 — 9 call sites in ORIG; args (eid u32, key ptr,
// alias u32) under the s+0x1a0 write lock. Body partially recovered; the bind
// writes the alias slot for the eid.
func (s *Server) npcAliasBind(e *aoiEntry, alias int32) {
	if e == nil {
		return
	}
	s.aliasMu.Lock()
	defer s.aliasMu.Unlock()
	s.npcAliases[int32(e.EID)] = int(alias)
}

// npcAliasRoomBudget @0xa4f0c0 — ORIG globals g_1980e88/g_1980e78: when the
// override global is non-zero the budget is unlimited (-1); otherwise the
// remaining budget is the configured cap minus the aliases in use.
func (s *Server) npcAliasRoomBudget() int {
	if config.EnvInt("TW2_NPC_ALIAS_UNLIMITED", 0) != 0 {
		return -1
	}
	cap := config.EnvInt("TW2_NPC_ALIAS_BUDGET", 0)
	if cap <= 0 {
		return -1
	}
	n := cap - s.npcAliasInUse()
	if n < 0 {
		n = 0
	}
	return n
}

// ---------------------------------------------------------------------------
// nearestMonster @0xa1e800 — iterate the monster registry under its mutex,
// nearest live spawned record to pos.
// ---------------------------------------------------------------------------

func (s *Server) nearestMonster(pos [3]float64) *monsterRec {
	monstersMu.RLock()
	defer monstersMu.RUnlock()
	var best *monsterRec
	bestD2 := math.MaxFloat64
	for _, m := range monsters {
		if m == nil || m.Dead {
			continue
		}
		d2 := dist2(m.Pos, pos)
		if d2 < bestD2 {
			bestD2 = d2
			best = m
		}
	}
	return best
}

// playerMonsterDist @0x9a78e0 — (s, e): resolve the entry, nearest monster
// distance. ORIG returns 0/1 quality bits (low/partial decompile); the Go
// side returns the raw distance, ≥0.
func (s *Server) playerMonsterDist(e *aoiEntry, m *monsterRec) float64 {
	if e == nil || m == nil {
		return -1
	}
	return math.Sqrt(dist2(e.Pos, m.Pos))
}

// ---------------------------------------------------------------------------
// schedule family (ORIG closures → time.AfterFunc; captured Server + args)
// ---------------------------------------------------------------------------

// scheduleCorpseRemove @0x9b7100 closure — AfterFunc {func1, s, arg2, arg3}:
// delayed corpse teardown for the monster record.
func (s *Server) scheduleCorpseRemove(m *monsterRec, why string) {
	if m == nil {
		return
	}
	d := time.Duration(config.EnvInt("TW2_CORPSE_REMOVE_MS", 10000)) * time.Millisecond
	time.AfterFunc(d, func() {
		s.spawnedCorpseRemoveNow(m)
		slog.Printf("scheduleCorpseRemove fired eid=%d why=%s", m.EID, why)
	})
}

// scheduleMonsterLife @0x9b7180 closure — delayed life teardown (remove the
// entity once its lifetime expires). ORIG delay not recovered from pseudo
// (env-tunable default).
func (s *Server) scheduleMonsterLife(m *monsterRec, why string) {
	if m == nil {
		return
	}
	d := time.Duration(config.EnvInt("TW2_MON_LIFE_MS", 1200000)) * time.Millisecond
	time.AfterFunc(d, func() {
		s.removeMonsterEntity(m)
		slog.Printf("scheduleMonsterLife fired eid=%d why=%s", m.EID, why)
	})
}

// scheduleSpawnedRespawn @0xb2f600 — delayed respawn of a taken/leaved spawn.
func (s *Server) scheduleSpawnedRespawn(m *monsterRec) {
	if m == nil {
		return
	}
	d := time.Duration(config.EnvInt("TW2_SPAWNED_RESPAWN_MS", 30000)) * time.Millisecond
	time.AfterFunc(d, func() { s.spawnedRespawnNow(m) })
}

// ---------------------------------------------------------------------------
// removeMonsterEntity @0x9b5c00 — corpseDeliverLeftover + npcAliasDrop +
// BuildLeaveAoIBatch broadcast + registry unregister.
// ---------------------------------------------------------------------------

func (s *Server) removeMonsterEntity(m *monsterRec) {
	if m == nil {
		return
	}
	s.corpseDeliverLeftover(m, "removeMonsterEntity")
	s.npcAliasDropById(int(m.EID))
	pkt := protocol.BuildLeaveAoIBatch([]uint32{uint32(m.EID)}, -1, 0, 0)
	s.spawnedBroadcastRaw(pkt)
	monstersMu.Lock()
	delete(monsters, m.EID)
	monstersMu.Unlock()
	slog.Printf("removeMonsterEntity eid=%d %s", m.EID, m.Name)
}

// npcAliasDropById drops the alias slot + repush state for an eid (shape of
// npcAliasDrop without needing the world entry).
func (s *Server) npcAliasDropById(eid int) {
	s.aliasMu.Lock()
	delete(s.npcAliases, int32(eid))
	s.aliasMu.Unlock()
}

// ---------------------------------------------------------------------------
// spawned seen/live bookkeeping (ORIG globals: seen map + live map g_c57fe0)
// ---------------------------------------------------------------------------

var (
	spawnedSeenMu sync.Mutex
	// viewer key -> alias eid -> bound eid
	spawnedSeen   = map[string]map[int32]int32{}
	spawnedLiveMu sync.Mutex
	// alias eid -> live record (ORIG g_c57fe0)
	spawnedLive = map[int32]*monsterRec{}
)

func spawnedSeenBookSnapshotOf(key string) map[int32]int32 {
	spawnedSeenMu.Lock()
	defer spawnedSeenMu.Unlock()
	inner := spawnedSeen[key]
	out := make(map[int32]int32, len(inner))
	for k, v := range inner {
		out[k] = v
	}
	return out
}

func spawnedSeenBookBindIfAbsent(key string, eid int32) (int32, bool) {
	spawnedSeenMu.Lock()
	defer spawnedSeenMu.Unlock()
	inner := spawnedSeen[key]
	if inner == nil {
		inner = map[int32]int32{}
		spawnedSeen[key] = inner
	}
	if prev, ok := inner[eid]; ok {
		return prev, false
	}
	inner[eid] = eid
	return eid, true
}

func spawnedSeenBookTakeKey(key string, eid int32) int32 {
	spawnedSeenMu.Lock()
	defer spawnedSeenMu.Unlock()
	inner := spawnedSeen[key]
	if inner == nil {
		return 0
	}
	prev := inner[eid]
	delete(inner, eid)
	if len(inner) == 0 {
		delete(spawnedSeen, key)
	}
	return prev
}

func spawnedSeenBookSweep(keys map[string]bool) int {
	spawnedSeenMu.Lock()
	defer spawnedSeenMu.Unlock()
	n := 0
	for k := range spawnedSeen {
		if !keys[k] {
			delete(spawnedSeen, k)
			n++
		}
	}
	return n
}

func spawnedLiveBookFor(m *monsterRec) *monsterRec {
	if m == nil {
		return nil
	}
	spawnedLiveMu.Lock()
	defer spawnedLiveMu.Unlock()
	if cur, ok := spawnedLive[m.EID]; ok && cur != nil {
		return cur
	}
	spawnedLive[m.EID] = m
	return m
}

func spawnedLiveBookUnbind(eid int32) {
	spawnedLiveMu.Lock()
	delete(spawnedLive, eid)
	spawnedLiveMu.Unlock()
}

// ---------------------------------------------------------------------------
// spawned lifecycle (@0xb28xxx cluster)
// ---------------------------------------------------------------------------

// spawnedEnsureCombatRec @0xb2dc60 — monsterdata.Get + make sure the combat
// record has live base stats; register as the live record.
func (s *Server) spawnedEnsureCombatRec(m *monsterRec) *monsterRec {
	if m == nil {
		return nil
	}
	if row, ok := monsterdata.Get(m.MonsterNo); ok && m.Mhp == 0 {
		m.HpBase = monHpBase(max1(m.Lv, 1))
		_ = row
	}
	if m.Mhp == 0 {
		m.HpBase = monHpBase(max1(m.Lv, 1))
		m.Hp, m.Mhp = m.HpBase, m.HpBase
	}
	return spawnedLiveBookFor(m)
}

// spawnedPushMoved @0xb28f40 — alias of monsterSyncPos (DetailedPosition
// broadcast inside AoI).
func (s *Server) spawnedPushMoved(m *monsterRec) {
	s.monsterSyncPos(m, time.Now())
}

// spawnedTakeAndLeave @0xb28320 — take the seen key; if unbound return false;
// unbind live + leave now.
func (s *Server) spawnedTakeAndLeave(m *monsterRec) bool {
	if m == nil {
		return false
	}
	key := fmt.Sprintf("%d:%d", m.SpaceOf(), m.EID)
	if bound := spawnedSeenBookTakeKey(key, m.EID); bound == 0 {
		return false
	}
	spawnedLiveBookUnbind(m.EID)
	s.spawnedLeaveNow(m)
	return true
}

// spawnedLeaveNow @0xb28920-adjacent — remove from all viewers: leave-AoI
// broadcast + alias drop.
func (s *Server) spawnedLeaveNow(m *monsterRec) {
	if m == nil {
		return
	}
	pkt := protocol.BuildLeaveAoIBatch([]uint32{uint32(m.EID)}, -1, 0, 0)
	s.spawnedBroadcastRaw(pkt)
	s.npcAliasDropById(int(m.EID))
}

// spawnedDespawnNow — hard despawn: leave + unregister.
func (s *Server) spawnedDespawnNow(m *monsterRec) {
	if m == nil {
		return
	}
	s.spawnedLeaveNow(m)
	spawnedLiveBookUnbind(m.EID)
	monstersMu.Lock()
	delete(monsters, m.EID)
	monstersMu.Unlock()
}

// spawnedCorpseRemoveNow @0xb2f400 — corpseDeliverLeftover + leave +
// schedule respawn.
func (s *Server) spawnedCorpseRemoveNow(m *monsterRec) {
	if m == nil {
		return
	}
	s.corpseDeliverLeftover(m, "spawnedCorpseRemoveNow")
	s.spawnedLeaveNow(m)
	s.scheduleSpawnedRespawn(m)
}

// spawnedRespawnNow @0xb2f7c0 — respawn path; tempBoss cleanup guarded by
// the boss marker, then re-arm combat stats and re-push.
func (s *Server) spawnedRespawnNow(m *monsterRec) {
	if m == nil {
		return
	}
	s.tempBossRemoveNow()
	m.Dead = false
	m.CombatOn = false
	m.Hp, m.Mhp = m.HpBase, m.HpBase
	s.spawnedEnsureCombatRec(m)
	s.spawnedPushMoved(m)
	slog.Printf("spawnedRespawnNow eid=%d %s", m.EID, m.Name)
}

// spawnedBroadcastRaw @0xb2ec00 — worldValues sweep, raw packet to every
// live session (chanWrap + rawSendQuiet shape).
func (s *Server) spawnedBroadcastRaw(pkt []byte) {
	if len(pkt) == 0 {
		return
	}
	for _, o := range s.worldValues() {
		if o == nil || o.Sess == nil || o.Dead {
			continue
		}
		s.rawSendQuiet(o.Sess, pkt)
	}
}

// spawnedPushTo @0xb2d040 — per-viewer spawn push: hold alias, enterAoI,
// ensure combat rec, tagged props full, create + avatar prop (boatPush-shaped,
// monster builders). DetailedPosition dropped (fix/crash-460cb3-detailedpos,
// pk-df05c962): ORIG golden capture has the class 0 times and the
// [0x00][0x00]+40B shape crashed tw2.exe at 0x460CB3.
func (s *Server) spawnedPushTo(m *monsterRec, viewers []*aoiEntry) int {
	if m == nil {
		return 0
	}
	we := s.monsterWorldEntry(m)
	if we == nil {
		return 0
	}
	alias := s.npcAliasHoldAt(we)
	s.spawnedEnsureCombatRec(m)
	enter := protocol.BuildEnterAoI(uint32(alias), 0, 0, 0)
	star := m.Star
	if star < 1 {
		star = 1
	}
	if star > 6 {
		star = 6
	}
	props := protocol.BuildMonsterTaggedPropsFull(uint32(we.WireEID),
		byte(star), m.Mhp, uint32(hpMulForMon(m)*100), uint32(hpMulForMon(m)*100),
		uint16(m.MonsterNo), m.Prototype, m.Name, "")
	create := protocol.BuildCreateEntity(uint32(we.WireEID), uint16(we.Type),
		[3]float32{float32(we.Pos[0]), float32(we.Pos[1]), float32(we.Pos[2])},
		[3]float64{0, 0, 0}, props, -1, 0, 0)
	delivered := 0
	for _, v := range viewers {
		if v == nil || v.Sess == nil || v.Dead || v.SpaceID != we.SpaceID {
			continue
		}
		if dist2(v.Pos, m.Pos) > s.aoiR2 {
			continue
		}
		s.rawSend(v.Sess, enter)
		s.rawSend(v.Sess, create)
		delivered++
	}
	slog.Printf("spawnedPushTo eid=%d alias=%d viewers=%d delivered=%d", m.EID, alias, len(viewers), delivered)
	return delivered
}

// spawnedViewerInAoi — same viewer filter as spawnedPushTo's send loop,
// without sending; used to release stale seen bindings (ORIG forget analog).
func (s *Server) spawnedViewerInAoi(m *monsterRec, viewers []*aoiEntry) bool {
	we := s.monsterWorldEntry(m)
	if we == nil {
		return false
	}
	for _, v := range viewers {
		if v == nil || v.Sess == nil || v.Dead || v.SpaceID != we.SpaceID {
			continue
		}
		if dist2(v.Pos, m.Pos) <= s.aoiR2 {
			return true
		}
	}
	return false
}

// spawnedPreemptFarthest @0xb2a300 — when a spawn slot overflows, take and
// leave the farthest viewer binding.
func (s *Server) spawnedPreemptFarthest(m *monsterRec) int {
	if m == nil {
		return 0
	}
	n := 0
	if s.spawnedTakeAndLeave(m) {
		n++
	}
	return n
}

// spawnedSmoothStep @0xa46c80 — move Pos toward the wander target by the
// walk speed step, then push the moved frame.
func (s *Server) spawnedSmoothStep(m *monsterRec) {
	if m == nil || m.Dead {
		return
	}
	dx, dz := m.HomeX-m.Pos[0], m.HomeZ-m.Pos[2]
	d := math.Sqrt(dx*dx + dz*dz)
	step := monWalkSpeed
	if d <= step {
		m.Pos[0], m.Pos[2] = m.HomeX, m.HomeZ
	} else {
		m.Pos[0] += dx / d * step
		m.Pos[2] += dz / d * step
	}
	s.spawnedPushMoved(m)
}

// spawnedGroundFixTick @0xb2b3c0 — float-compare the Y against ground, fix
// and re-push when sunk.
func (s *Server) spawnedGroundFixTick() {
	spawnedLiveMu.Lock()
	live := make([]*monsterRec, 0, len(spawnedLive))
	for _, m := range spawnedLive {
		live = append(live, m)
	}
	spawnedLiveMu.Unlock()
	for _, m := range live {
		if m == nil || m.Dead || m.Pos[1] == 0 {
			continue
		}
		m.Pos[1] = 0
		s.spawnedPushMoved(m)
	}
}

// spawnedUnstickTick @0xb2b7c0 — RWMutex + float compare: a record that has
// not moved between ticks while off-home gets nudged one smooth step.
var spawnedUnstickLast = map[int32][2]float64{}

func (s *Server) spawnedUnstickTick() {
	spawnedLiveMu.Lock()
	live := make([]*monsterRec, 0, len(spawnedLive))
	for _, m := range spawnedLive {
		live = append(live, m)
	}
	spawnedLiveMu.Unlock()
	for _, m := range live {
		if m == nil || m.Dead {
			continue
		}
		prev, ok := spawnedUnstickLast[m.EID]
		if ok && prev[0] == m.Pos[0] && prev[1] == m.Pos[2] &&
			(m.Pos[0] != m.HomeX || m.Pos[2] != m.HomeZ) {
			s.spawnedSmoothStep(m)
		}
		spawnedUnstickLast[m.EID] = [2]float64{m.Pos[0], m.Pos[2]}
	}
}

// spawnedPatrolTick — refresh wander toward home when idle (rest window
// parity with monWander).
func (s *Server) spawnedPatrolTick() {
	spawnedLiveMu.Lock()
	live := make([]*monsterRec, 0, len(spawnedLive))
	for _, m := range spawnedLive {
		live = append(live, m)
	}
	spawnedLiveMu.Unlock()
	for _, m := range live {
		if m == nil || m.Dead || m.CombatOn {
			continue
		}
		if m.Pos[0] != m.HomeX || m.Pos[2] != m.HomeZ {
			s.spawnedSmoothStep(m)
		}
	}
}

// spawnedTick @0xb28920 (ORIG 550L) — groundFix + unstick + viewer snapshot
// sweep: take-and-leave stale bindings, push to fresh viewers, sweep orphan
// seen sets, log the counters.
func (s *Server) spawnedTick() {
	s.spawnedGroundFixTick()
	s.spawnedUnstickTick()
	world := s.worldValues()
	if len(world) == 0 {
		spawnedSeenBookSweep(nil)
		return
	}
	// viewer key set (ORIG makemap faststr sweep)
	viewerKeys := make(map[string]bool, len(world))
	for _, e := range world {
		if e != nil && e.Sess != nil {
			viewerKeys[e.Key] = true
		}
	}
	taken, pushed := 0, 0
	spawnedLiveMu.Lock()
	live := make([]*monsterRec, 0, len(spawnedLive))
	for _, m := range spawnedLive {
		live = append(live, m)
	}
	spawnedLiveMu.Unlock()
	for _, m := range live {
		if m == nil || m.Dead {
			continue
		}
		key := fmt.Sprintf("%d:%d", m.SpaceOf(), m.EID)
		if len(viewerKeys) == 0 {
			if s.spawnedTakeAndLeave(m) {
				taken++
			}
			continue
		}
		// ORIG spawnedTick push-time binder (0xb28920 :313): a fresh seen
		// binding gates the push; a push that reaches nobody rolls the
		// binding back (TakeKey, ORIG :324), and a stale binding with no
		// viewer left in AoI is released so the next approach re-binds.
		_, fresh := spawnedSeenBookBindIfAbsent(key, m.EID)
		if !fresh {
			if !s.spawnedViewerInAoi(m, world) {
				spawnedSeenBookTakeKey(key, m.EID)
			}
			continue
		}
		if s.spawnedPushTo(m, world) == 0 {
			spawnedSeenBookTakeKey(key, m.EID)
			continue
		}
		pushed++
	}
	// book keys are "space:eid" monster keys in this port — sweep keeps the
	// live set (viewerKeys alone would thrash every binding each tick).
	keep := make(map[string]bool, len(viewerKeys)+len(live))
	for k := range viewerKeys {
		keep[k] = true
	}
	for _, lm := range live {
		if lm != nil && !lm.Dead {
			keep[fmt.Sprintf("%d:%d", lm.SpaceOf(), lm.EID)] = true
		}
	}
	swept := spawnedSeenBookSweep(keep)
	// OBS-L5 (span-local-sink): one span per frameTickLogEvery() cadence —
	// the tick itself fires every TW2_TICK_MS (200ms default) and a span per
	// tick would flood the local file sink. Same 60s sampling shape as the
	// TW2_FRAMELOG line below, but independent of that flag so the sink
	// still sees the tick with frame logging off.
	if now := time.Now(); now.Sub(lastSpawnedSpan) >= frameTickLogEvery() {
		lastSpawnedSpan = now
		_, span := obstrace.StartSpan(context.Background(), "map.spawned_tick",
			attribute.Int("tx2.world", len(world)),
			attribute.Int("tx2.live", len(live)),
			attribute.Int("tx2.taken", taken),
			attribute.Int("tx2.pushed", pushed),
			attribute.Int("tx2.swept", swept))
		span.End()
	}
	// frame-fields: spawnedTick fires every second; under TW2_FRAMELOG=1
	// sample it to the same 60s cadence as monsterAITick (default form
	// unchanged — every tick still logs).
	if frameLogOn {
		now := time.Now()
		if now.Sub(lastSpawnedLog) < frameTickLogEvery() {
			return
		}
		lastSpawnedLog = now
	}
	slog.Printf("spawnedTick world=%d live=%d taken=%d pushed=%d swept=%d",
		len(world), len(live), taken, pushed, swept)
}

// ---------------------------------------------------------------------------
// boat family
// ---------------------------------------------------------------------------

// boatSeenBegin @0xaedd80 — take the seen-set under the boat mutex and bind
// the entry.
func (s *Server) boatSeenBegin(e *aoiEntry) {
	if e == nil {
		return
	}
	s.boatSeenMu.Lock()
	defer s.boatSeenMu.Unlock()
	inner := s.boatSeen[e.Key]
	if inner == nil {
		inner = map[int32]int32{}
		s.boatSeen[e.Key] = inner
	}
	inner[int32(e.EID)]++
	slog.Printf("boatSeenBegin key=%s eid=%d space=%d", e.Key, e.EID, e.SpaceID)
}

// boatSeenCommit @0xaee0a0 — tracedMutex @ s+0x370 (Go Server.boatSeenMu) +
// merge closure: fold the binding into the seen set.
func (s *Server) boatSeenCommit(e *aoiEntry) {
	if e == nil {
		return
	}
	s.boatSeenMu.Lock()
	defer s.boatSeenMu.Unlock()
	inner := s.boatSeen[e.Key]
	if inner == nil {
		inner = map[int32]int32{}
		s.boatSeen[e.Key] = inner
	}
	if inner[int32(e.EID)] == 0 {
		inner[int32(e.EID)] = 1
	}
	slog.Printf("boatSeenCommit key=%s eid=%d n=%d", e.Key, e.EID, inner[int32(e.EID)])
}

// boatSeenClearLocked @0x98cc00 — caller already holds the boat mutex
// (portalTeleport locked path): drop every alias bound under this key via
// npcAliasDrop, then delete the set.
func (s *Server) boatSeenClearLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	inner := s.boatSeen[e.Key]
	for alias := range inner {
		s.npcAliasDropById(int(alias))
	}
	delete(s.boatSeen, e.Key)
}

// boatLandingFor @0x98ee00 — boatdata.Landing + FrontOf: resolve the landing
// point for the boat's current leg.
func (s *Server) boatLandingFor(e *aoiEntry) ([3]float64, bool) {
	if e == nil {
		return [3]float64{}, false
	}
	npc, ok := boatdata.NpcOf(int(e.Type))
	if !ok {
		return [3]float64{}, false
	}
	legs := boatdata.LegsOf(npc.Num)
	if len(legs) == 0 {
		return [3]float64{}, false
	}
	idx := e.ArmIdx
	if idx < 0 || idx >= len(legs) {
		idx = 0
	}
	lp := legs[idx].Landing
	return [3]float64{lp[0], lp[1], lp[2]}, true
}

// boatSendStationMap @0x98e360 (16KB pseudo, 45 call sites) — boatdata
// traffic lookup → worldGet → stations slice (32B rows: num u64, x f64,
// z f64, pad) → posStr log → send gate (ORIG global g_19d8ac1) →
// BuildBoatStationMap(wireEID|0x400000) → chanWrap/rawSend + stats log.
func (s *Server) boatSendStationMap(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	legs := boatdata.LegsOf(int(e.Type))
	if len(legs) == 0 {
		slog.Printf("boatSendStationMap: no traffic space=%d entry=%s", e.SpaceID, e.Name)
		return
	}
	npcs := boatdata.NpcsOfSpace(e.SpaceID)
	rows := make([]byte, 0, 32*len(npcs))
	for _, n := range npcs {
		var row [32]byte
		binary.LittleEndian.PutUint64(row[0:], uint64(n.Num))
		binary.LittleEndian.PutUint64(row[8:], math.Float64bits(n.Pos[0]))
		binary.LittleEndian.PutUint64(row[16:], math.Float64bits(n.Pos[2]))
		rows = append(rows, row[:]...)
	}
	slog.Printf("boatSendStationMap entry=%s space=%d stations=%d pos=%s",
		e.Name, e.SpaceID, len(npcs), posStr(e.Pos))
	// ORIG send gate g_19d8ac1: 0 → log-only return.
	if config.EnvInt("TW2_BOAT_STATION_MAP", 1) == 0 {
		slog.Printf("boatSendStationMap: send disabled (gate=0) entry=%s", e.Name)
		return
	}
	pkt := protocol.BuildBoatStationMap(uint32(e.WireEID)|0x400000, 0, rows, -1, 0, 0)
	s.rawSend(e.Sess, pkt)
	slog.Printf("boatSendStationMap sent entry=%s space=%d stations=%d bytes=%d",
		e.Name, e.SpaceID, len(npcs), len(pkt))
}

// teamForget @0xb4d760 — ORIG: team-map lookup (s+0x140), member removal,
// Info/Error verdict logs. Go team mirror is a read-only cluster snapshot,
// so the removal verdict is resolved + logged without mutating the mirror.
func (s *Server) teamForget(e *aoiEntry) {
	if e == nil {
		return
	}
	found := ""
	for _, t := range s.team.teams {
		for _, mem := range t.Members {
			if mem.Name == e.Name {
				found = t.Name
				break
			}
		}
		if found != "" {
			break
		}
	}
	if found == "" {
		slog.Printf("teamForget: member=%s team= (no team — verdict Info skip)", e.Name)
		return
	}
	slog.Printf("teamForget: member=%s team=%s removed (verdict Info)", e.Name, found)
}
