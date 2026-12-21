package server

// server_monsterai.go — monster AI ported from zword (tw2106serverc-v1.1):
//
//   monsterAITick        @0xa3a080  now=time.Now → monsterCombatIdleTick(now)
//                                   → spawnedCount/spawnedSnapshot → per-monster
//                                   dead/paused gate → monsterAIStep(m, now)
//   monsterAIStep        @0xa3a300  monsterGet → dead gate → leash hypot > radius
//                                   → monsterLeashBack; flee gate; pickTarget,
//                                   else aggroScan; no target → setChasing(0) +
//                                   pushMonsterCombatOff + idleHeal + homeStep;
//                                   target → callHelp, entry lookup (dead target →
//                                   aggroDrop + chasing off), atkVertBlocked gate,
//                                   dist > atkRange → chase, else faceTo +
//                                   attackPlayer.
//   monsterAggroScan     @0xa38120  aggro knob > 0 + monsterIsAggressive +
//                                   aggroRadius > 0 → scan worldValues for live
//                                   players in radius → nearest wins.
//   monsterCombatIdleTick @0xa414c0 combat map sweep: target gone + idle past
//                                   timeout → combat off.
//   monsterHomeStep      @0xa3e860  patrol: walk-step around the anchor inside
//                                   the patrol radius, spawnedPushMoved sync.
//   monsterChase         @0xa3bee0  step toward target, yaw = atan2, smooth sync.
//   monsterLeashBack     @0xa3c8b0  walk home; arrive + no target → drop aggro.
//   monsterAtkRangeOf    @0xa39fe0  melee 2.5m default; monsterdata AttackType==2
//                                   (ranged) → 15m.
//
// Movement is integrated at the server tick cadence (TW2_TICK_MS, default 200ms)
// and mirrored onto the monster's world aoiEntry + DetailedPosition broadcast to
// every live player within the AoI radius (the binary's spawnedPushMoved path).

import (
	"fmt"
	"math"
	"math/rand"
	"sort"
	"time"

	"tx2/internal/config"
	"tx2/internal/monsterdata"
	"tx2/internal/navgrid"
	"tx2/internal/protocol"
)

const (
	monWalkSpeed   = 2.2  // m/s idle patrol
	monChaseSpeed  = 4.0  // m/s chase
	monFleeSpeed   = 5.0  // m/s flee
	monMeleeRange  = 2.5  // m (g_100f1b8 default)
	monRangedRange = 15.0 // m
	monAtkPeriod   = 1400 * time.Millisecond
	monCallHelpR2  = 15.0 * 15.0
)

// monWander is the per-monster patrol state (binary SpawnedMonster ptTx/ptTz/
// ptHasTgt/ptRestUntil fields).
type monWander struct {
	TX, TZ    float64
	HasTgt    bool
	RestAt    time.Time
	LastAtkAt time.Time
}

var monWanderState = map[int32]*monWander{}

func (s *Server) monWanderOf(m *monsterRec) *monWander {
	w := monWanderState[m.EID]
	if w == nil {
		w = &monWander{}
		monWanderState[m.EID] = w
	}
	return w
}

// monsterTickDT returns the AI integration step in seconds.
func monsterTickDT() float64 {
	ms := config.EnvInt("TW2_TICK_MS", 200)
	if ms <= 0 {
		ms = 200
	}
	return float64(ms) / 1000.0
}

// monsterAggroRadiusOf mirrors the binary knob (g_1981960 gate + per-kind radius).
func monAggroRadiusOf(m *monsterRec) float64 {
	if !monIsAggressive(m) {
		return 0
	}
	r := float64(config.EnvInt("TW2_MON_AGGRO_R", 18))
	if r <= 0 {
		return 0
	}
	return r
}

// monsterIsAggressive: act_by_trigger monsters + elite/boss stars aggression.
func monIsAggressive(m *monsterRec) bool {
	if m.ActTrg != 0 || m.StrongMark != 0 || m.Star >= 4 {
		return true
	}
	if md, ok := monsterdata.Get(m.MonsterNo); ok {
		return md.ActByTrigger != 0 || md.StrongMark != 0 || md.Star >= 4
	}
	return false
}

// monsterAtkRangeOf — decompile-verified shape @0xa39fe0: monsterdata row
// AttackType==2 → ranged range, else the melee default.
func (s *Server) monsterAtkRangeOf(m *monsterRec) float64 {
	if md, ok := monsterdata.Get(m.MonsterNo); ok && md.AttackType == 2 {
		return monRangedRange
	}
	return monMeleeRange
}

// monsterGet resolves the live monster rec (binary monsterGet: registry lookup
// + dead gate).
func (s *Server) monsterGet(eid int32) *monsterRec {
	monstersMu.RLock()
	m := monsters[eid]
	monstersMu.RUnlock()
	return m
}

// monsterAITick — ported loop body (0xa3a080).
var lastMonAILog time.Time

func (s *Server) monsterAITick() {
	now := time.Now()
	s.monsterCombatIdleTick(now)
	monstersMu.RLock()
	n := len(monsters)
	snap := make([]*monsterRec, 0, n)
	for _, m := range monsters {
		snap = append(snap, m)
	}
	monstersMu.RUnlock()
	if n == 0 {
		s.tickStats.record("monsterAITick", time.Since(s.tickT0()))
		return
	}
	dt := monsterTickDT()
	for _, m := range snap {
		if m == nil || m.Dead || !m.Spawned {
			continue
		}
		s.monsterAIStep(m, now, dt)
	}
	if now.Sub(lastMonAILog) > 10*time.Second {
		lastMonAILog = now
		sample := ""
		sortedSnap := append([]*monsterRec(nil), snap...)
		sort.Slice(sortedSnap, func(i, j int) bool { return sortedSnap[i].EID < sortedSnap[j].EID })
		for i, m := range sortedSnap {
			if i >= 3 {
				break
			}
			sample += fmt.Sprintf(" eid=%d pos=(%.1f,%.1f,%.1f)", m.EID, m.Pos[0], m.Pos[1], m.Pos[2])
		}
		slog.Printf("monsterAITick: n=%d active%s", n, sample)
	}
	s.tickStats.record("monsterAITick", time.Since(s.tickT0()))
}

// monsterAIStep — ported decision tree (0xa3a300).
func (s *Server) monsterAIStep(m *monsterRec, now time.Time, dt float64) {
	if m == nil || m.Dead {
		return
	}
	// leash gate: distance from anchor beyond the leash radius → walk home.
	dx := m.HomeX - m.Pos[0]
	dz := m.HomeZ - m.Pos[2]
	if math.Hypot(dx, dz) > m.LeashM {
		s.monsterLeashBack(m, now, dt)
		return
	}
	// flee gate.
	if now.Before(m.FleeUntil) {
		s.monsterFleeStep(m, now, dt)
		return
	}
	target := s.monsterPickTarget(m, now)
	if target == 0 {
		target = s.monsterAggroScan(m, now)
	}
	if target == 0 {
		s.setChasingMon(m, false)
		s.monsterIdleHealTick(m, now)
		s.monsterHomeStep(m, now, dt)
		return
	}
	s.monsterCallHelp(m, target, now)
	entry := s.entryByPlayerEID(int(target))
	if entry == nil || entry.Dead || entry.Sess == nil {
		// ★R284: corpse is not a target — drop aggro, resume patrol.
		s.monsterAggroDrop(m, target)
		s.setChasingMon(m, false)
		return
	}
	m.TargetEID = int32(target)
	m.CombatOn = true
	m.CombatAt = now
	// vertical blocking gate (navgrid; no-op without terrain data).
	if s.monsterAtkVertBlocked(m, entry) {
		s.setChasingMon(m, false)
		return
	}
	tdx := entry.Pos[0] - m.Pos[0]
	tdz := entry.Pos[2] - m.Pos[2]
	dist := math.Hypot(tdx, tdz)
	if dist > s.monsterAtkRangeOf(m) {
		s.setChasingMon(m, true)
		s.monsterChase(m, entry, now, dt)
		return
	}
	s.setChasingMon(m, true)
	s.monsterFaceTo(m, entry)
	s.monsterAttackPlayer(m, entry, now)
}

// setChasingMon mirrors setChasing(m, on) @0xa3bd90: combat flag + timestamp.
func (s *Server) setChasingMon(m *monsterRec, on bool) {
	if m == nil {
		return
	}
	m.CombatOn = on
	if on {
		m.CombatAt = time.Now()
	}
}

// monsterPickTarget: nearest live aggro-table target still within 1.5× radius.
func (s *Server) monsterPickTarget(m *monsterRec, now time.Time) int32 {
	if len(m.Aggro) == 0 {
		return 0
	}
	r := monAggroRadiusOf(m)
	if r <= 0 {
		r = 18
	}
	limit2 := (r * 1.5) * (r * 1.5)
	var bestEID int32
	var bestD2 float64
	for eid, at := range m.Aggro {
		if now.Sub(time.Unix(0, int64(at))) > 30*time.Second {
			delete(m.Aggro, eid)
			continue
		}
		e := s.entryByPlayerEID(int(eid))
		if e == nil || e.Dead || e.Sess == nil {
			delete(m.Aggro, eid)
			continue
		}
		d2 := dist2(e.Pos, m.Pos)
		if d2 > limit2 {
			delete(m.Aggro, eid)
			continue
		}
		if bestEID == 0 || d2 < bestD2 {
			bestEID, bestD2 = eid, d2
		}
	}
	return bestEID
}

// monsterAggroScan — ported @0xa38120: knob gate + aggressive gate + radius,
// then nearest live player within radius joins the aggro table.
func (s *Server) monsterAggroScan(m *monsterRec, now time.Time) int32 {
	if config.EnvInt("TW2_MON_AGGRO", 1) <= 0 {
		return 0
	}
	r := monAggroRadiusOf(m)
	if r <= 0 {
		return 0
	}
	r2 := r * r
	var best *aoiEntry
	var bestD2 float64
	for _, o := range s.worldValues() {
		if o == nil || o.Sess == nil || o.Dead || o.SpaceID != m.SpaceOf() {
			continue
		}
		d2 := dist2(o.Pos, m.Pos)
		if d2 > r2 {
			continue
		}
		if best == nil || d2 < bestD2 {
			best, bestD2 = o, d2
		}
	}
	if best == nil {
		return 0
	}
	if m.Aggro == nil {
		m.Aggro = map[int32]float64{}
	}
	m.Aggro[int32(best.EID)] = float64(now.UnixNano())
	return int32(best.EID)
}

// monsterCombatIdleTick — ported @0xa414c0: monsters whose target is gone and
// which have been combat-idle past the timeout drop combat.
func (s *Server) monsterCombatIdleTick(now time.Time) {
	idleMS := config.EnvInt("TW2_MON_COMBAT_IDLE_MS", 8000)
	if idleMS <= 0 {
		return
	}
	idle := time.Duration(idleMS) * time.Millisecond
	monstersMu.RLock()
	list := make([]*monsterRec, 0, len(monsters))
	for _, m := range monsters {
		list = append(list, m)
	}
	monstersMu.RUnlock()
	for _, m := range list {
		if m == nil || !m.CombatOn || m.Dead {
			continue
		}
		if m.TargetEID != 0 {
			if e := s.entryByPlayerEID(int(m.TargetEID)); e != nil && !e.Dead {
				continue
			}
			m.TargetEID = 0
		}
		if now.Sub(m.CombatAt) >= idle {
			m.CombatOn = false
		}
	}
}

// monsterIdleHealTick: out-of-combat regeneration (binary monsterIdleHealTick
// @0xa3f2b0: heal window gate + per-tick fraction).
func (s *Server) monsterIdleHealTick(m *monsterRec, now time.Time) {
	if m.CombatOn || m.Mhp == 0 || m.Hp >= m.Mhp {
		return
	}
	if m.HealAt.IsZero() {
		m.HealAt = now
		return
	}
	if now.Sub(m.HealAt) >= time.Second {
		m.HealAt = now
		heal := int64(m.Mhp) / 40
		if heal < 1 {
			heal = 1
		}
		m.Hp = min32(m.Hp+uint32(heal), m.Mhp)
	}
}

// monsterHomeStep — patrol around the anchor (0xa3e860 + spawnedWalkStep
// @0xb2a300): pick a wander point inside the patrol radius, walk toward it,
// rest on arrival, then pick the next one.
func (s *Server) monsterHomeStep(m *monsterRec, now time.Time, dt float64) {
	w := s.monWanderOf(m)
	r := m.LeashM
	if r <= 0 {
		r = 10
	}
	if r > 25 {
		r = 25 // clampPatrolR @0xb2cf00 caps the patrol radius
	}
	if !w.HasTgt || now.After(w.RestAt) {
		ang := rand.Float64() * 2 * math.Pi
		rad := (0.3 + 0.7*rand.Float64()) * r
		w.TX = m.HomeX + math.Cos(ang)*rad
		w.TZ = m.HomeZ + math.Sin(ang)*rad
		w.HasTgt = true
		w.RestAt = now.Add(6*time.Second + time.Duration(rand.Intn(8000))*time.Millisecond)
	}
	dx := w.TX - m.Pos[0]
	dz := w.TZ - m.Pos[2]
	d := math.Hypot(dx, dz)
	if d < 0.4 {
		w.HasTgt = false
		return
	}
	step := monWalkSpeed * dt
	if step > d {
		step = d
	}
	m.Pos[0] += dx / d * step
	m.Pos[1] += dz * 0 // Y stays terrain-locked until navg heightfield lands
	m.Pos[2] += dz / d * step
	s.monsterSyncPos(m, now)
}

// monsterChase — step toward the target (0xa3bee0), yaw follows atan2.
func (s *Server) monsterChase(m *monsterRec, e *aoiEntry, now time.Time, dt float64) {
	dx := e.Pos[0] - m.Pos[0]
	dz := e.Pos[2] - m.Pos[2]
	d := math.Hypot(dx, dz)
	if d < 0.05 {
		return
	}
	step := monChaseSpeed * dt
	if step > d {
		step = d
	}
	m.Pos[0] += dx / d * step
	m.Pos[2] += dz / d * step
	s.monsterSyncPos(m, now)
}

// monsterLeashBack — walk home; on arrival with no live target, drop aggro.
func (s *Server) monsterLeashBack(m *monsterRec, now time.Time, dt float64) {
	dx := m.HomeX - m.Pos[0]
	dz := m.HomeZ - m.Pos[2]
	d := math.Hypot(dx, dz)
	if d > 0.5 {
		step := monChaseSpeed * dt
		if step > d {
			step = d
		}
		m.Pos[0] += dx / d * step
		m.Pos[2] += dz / d * step
		s.monsterSyncPos(m, now)
		return
	}
	// arrived: clear stale aggro so patrol resumes.
	for eid, at := range m.Aggro {
		if now.Sub(time.Unix(0, int64(at))) > 20*time.Second {
			delete(m.Aggro, eid)
		}
	}
	m.CombatOn = false
	m.TargetEID = 0
}

// monsterFleeStep — run along the flee vector until FleeUntil expires.
func (s *Server) monsterFleeStep(m *monsterRec, now time.Time, dt float64) {
	dx, dz := m.FleeDX, m.FleeDZ
	d := math.Hypot(dx, dz)
	if d < 0.01 {
		return
	}
	step := monFleeSpeed * dt
	m.Pos[0] += dx / d * step
	m.Pos[2] += dz / d * step
	// leash clamp: never flee beyond 2× the leash radius.
	hx := m.HomeX - m.Pos[0]
	hz := m.HomeZ - m.Pos[2]
	if math.Hypot(hx, hz) > m.LeashM*2 {
		m.FleeUntil = now
	}
	s.monsterSyncPos(m, now)
}

// monsterFaceTo — yaw the monster toward its target (world entry mirror).
func (s *Server) monsterFaceTo(m *monsterRec, e *aoiEntry) {
	we := s.monsterWorldEntry(m)
	if we == nil {
		return
	}
	we.Yaw = math.Atan2(e.Pos[0]-m.Pos[0], e.Pos[2]-m.Pos[2])
}

// monsterCallHelp — battle call: nearby same-prototype monsters join the fight
// (binary monsterCallHelp @0xa3b8e0: Called gate + radius scan).
func (s *Server) monsterCallHelp(m *monsterRec, target int32, now time.Time) {
	if m.Called && now.Sub(m.CalledAt) < 10*time.Second {
		return
	}
	m.Called = true
	m.CalledAt = now
	monstersMu.RLock()
	near := make([]*monsterRec, 0, 4)
	for _, o := range monsters {
		if o == nil || o == m || o.Dead || o.MonsterNo != m.MonsterNo {
			continue
		}
		if dist2(o.Pos, m.Pos) <= monCallHelpR2 {
			near = append(near, o)
		}
	}
	monstersMu.RUnlock()
	for _, o := range near {
		if o.Aggro == nil {
			o.Aggro = map[int32]float64{}
		}
		o.Aggro[target] = float64(now.UnixNano())
		o.CombatOn = true
		o.CombatAt = now
	}
}

// monsterAggroDrop — decompile-verified (tw2server 0xa37720): remove one
// entry from the aggro table and, when it is the current target
// (monsterRec TargetEID = ORIG +0x140, right after the Aggro map at
// +0x138), zero it. ORIG holds the aggro RWMutex (g_19d7f50) for the
// whole section — the Go call sites run under the monster tick lock
// (FLAGGED: no per-call lock, same callers-locked style as c1r4).
func (s *Server) monsterAggroDrop(m *monsterRec, eid int32) {
	if m == nil {
		return
	}
	delete(m.Aggro, eid)
	if m.TargetEID == eid {
		m.TargetEID = 0
	}
}

// monsterAtkVertBlocked — navgrid vertical gate between monster and target.
// Without loaded .navg terrain this is a no-op (walkable).
func (s *Server) monsterAtkVertBlocked(m *monsterRec, e *aoiEntry) bool {
	if s.monNav == nil {
		return false
	}
	mx := (m.Pos[0] + e.Pos[0]) / 2
	mz := (m.Pos[2] + e.Pos[2]) / 2
	return s.monNav.Blocked(mx, m.Pos[1], mz)
}

// monsterAttackPlayer — melee/ranged attack tick (0xa3c0e0 chain):
// attack-period gate, damage roll, player HP drain, vital push, death gate.
func (s *Server) monsterAttackPlayer(m *monsterRec, e *aoiEntry, now time.Time) {
	w := s.monWanderOf(m)
	if !w.LastAtkAt.IsZero() && now.Sub(w.LastAtkAt) < monAtkPeriod {
		return
	}
	w.LastAtkAt = now
	m.LastAtkAt = now
	// G10: rate_mul <dodge> — player dodge roll vs the monster attack;
	// on a dodge push the combat-dodged prop and skip damage (zword
	// pushCombatDodged path).
	if dm := DodgeMultiplierOf(); dm > 0 && rand.Float64() < dm {
		s.pushCombatDodged(e)
		return
	}
	dmg := s.monsterAttackDamageOf(m)
	if e.HP > 0 {
		e.HP -= dmg
	}
	if e.HP <= 0 {
		e.HP = 0
		e.Dead = true
		e.CombatOn = true
	}
	s.pushVital(e)
	// frighten: low-HP monsters flee (binary R414 flee log @0xd3b7ab).
	if m.Mhp > 0 && float64(m.Hp)/float64(m.Mhp) <= 0.25 && !m.Called {
		if m.FleeUntil.Before(now) {
			dx := m.Pos[0] - e.Pos[0]
			dz := m.Pos[2] - e.Pos[2]
			d := math.Hypot(dx, dz)
			if d > 0.01 {
				m.FleeDX, m.FleeDZ = dx/d, dz/d
				m.FleeUntil = now.Add(4 * time.Second)
			}
		}
	}
}

// monsterAttackDamageOf — damage roll from the monster attack stats.
func (s *Server) monsterAttackDamageOf(m *monsterRec) int {
	lo, hi := m.AtkLo, m.AtkHi
	if lo <= 0 && hi <= 0 {
		lo = 4 + 2*m.Lv
		hi = 8 + 4*m.Lv
	}
	if lo > hi {
		lo, hi = hi, lo
	}
	base := lo + rand.Intn(hi-lo+1)
	d := float64(base) * (1.0 + 0.15*float64(m.Star))
	// G10: rate_mul atk tier mul (atk/atk_normal/atk_elite/atk_boss by monster tier)
	if mul := atkMulForMon(m); mul > 0 {
		d *= mul
	}
	if d < 1 {
		d = 1
	}
	return int(d)
}

// monsterSyncPos mirrors the monster position onto its world aoiEntry and
// broadcasts DetailedPosition to every live player within the AoI radius
// (binary spawnedPushMoved @0xb28f40 path).
func (s *Server) monsterSyncPos(m *monsterRec, now time.Time) {
	we := s.monsterWorldEntry(m)
	if we == nil {
		return
	}
	we.Pos = m.Pos
	we.LastPosSent = m.Pos
	we.HasLastPos = true
	we.LastPosSentAt = now
	pkt := protocol.BuildDetailedPosition(uint32(we.WireEID),
		[3]float32{float32(m.Pos[0]), float32(m.Pos[1]), float32(m.Pos[2])},
		[3]float32{float32(we.Yaw), float32(we.Pitch), 0},
		[3]float32{0, 0, 0}, 0, 0)
	for _, o := range s.worldValues() {
		if o == nil || o.Sess == nil || o.Dead || o.SpaceID != we.SpaceID {
			continue
		}
		if dist2(o.Pos, m.Pos) > s.aoiR2 {
			continue
		}
		s.rawSend(o.Sess, pkt)
	}
}

// monsterWorldEntry finds the monster's world aoiEntry (created at spawn).
func (s *Server) monsterWorldEntry(m *monsterRec) *aoiEntry {
	if m == nil {
		return nil
	}
	for _, e := range s.worldValues() {
		if e.EID == int(m.EID) && e.Sess == nil {
			return e
		}
	}
	return nil
}

// SpaceOf resolves the monster's space from its world entry.
func (m *monsterRec) SpaceOf() uint32 {
	// G12: monsterRec.Space is set at every construction site (loadSpawnedOnce
	// per-row space, gmSpawnMonster ownSpaces[0], quest spawn space). 0 means
	// unset (legacy path) — fall back to space 1 like the old single-zone code.
	if m == nil || m.Space == 0 {
		return 1
	}
	return m.Space
}

func min32(a, b uint32) uint32 {
	if a < b {
		return a
	}
	return b
}

// loadNavGrid loads terrain navgrid from data/nav/*.navg (G3 walkability)
// and installs it as the terrainNearest height field (task ③ terrain 對接).
func (s *Server) loadNavGrid() {
	s.monNav = navgrid.Load("")
	SetTerrainNav(s.monNav)
	if s.monNav != nil {
		slog.Printf("navgrid: LoadedN=%d terrain files (data/nav)", s.monNav.LoadedN)
	} else {
		slog.Printf("navgrid: load returned nil (no data/nav)")
	}
}
