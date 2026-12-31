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
	"encoding/binary"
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
	if now.Sub(lastMonAILog) > frameTickLogEvery() {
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
	// F-D auditgmf2b: LeashM is written under monstersMu by GM patrol
	// handlers; this tick path runs outside the registry lock.
	monstersMu.RLock()
	leash := m.LeashM
	monstersMu.RUnlock()
	dx := m.HomeX - m.Pos[0]
	dz := m.HomeZ - m.Pos[2]
	if math.Hypot(dx, dz) > leash {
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
	// Unsorted direct scan under RLock: the old worldValues() copy+sort ran
	// per aggressive monster per AI tick (3253 monsters x 5 ticks/s) and was
	// the remaining >50% CPU burn with zero clients after the
	// monsterWorldEntry fix (obs-f216267-r1 still 51-64%, 2026-12-28).
	// Sort order never mattered here: strict d2 < bestD2 keeps first best.
	s.worldMu.RLock()
	// R351: space census gate. The scan below skips o.Sess == nil and
	// o.SpaceID != m.SpaceOf() anyway, so a space with zero counted
	// player entries cannot yield a target. Uncached, this ran per
	// aggressive monster per AI tick (3253 x 3870 x 5/s, in every
	// process incl. gates) = the dominant idle-CPU burn (SIGQUIT
	// goroutine runnable inside this loop, obs-a9de545-r5).
	if s.spacePlayers[m.SpaceOf()] == 0 {
		s.worldMu.RUnlock()
		return 0
	}
	for _, o := range s.world {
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
	s.worldMu.RUnlock()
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
		// builder-wiring #22 0xd7 (ORIG monsterIdleHealTick.func2 @0xa3f840,
		// callback slot @:235): BuildEntityProperty(m.EID, 0x17, u32 hp) =
		// wire 0xD7 [eid][u32 HP] to in-range viewers after each idle heal
		// tick. golden-1222 0xd7 values 100 (lv1 monHpBase) / 450 (player HP)
		// confirm the value is the healed HP.
		s.spawnedBroadcastRaw(protocol.BuildChanD7EidU32(uint32(m.EID), m.Hp, 0, 0))
	}
}

// monsterHomeStep — patrol around the anchor (0xa3e860 + spawnedWalkStep
// @0xb2a300): pick a wander point inside the patrol radius, walk toward it,
// rest on arrival, then pick the next one.
func (s *Server) monsterHomeStep(m *monsterRec, now time.Time, dt float64) {
	w := s.monWanderOf(m)
	monstersMu.RLock()
	r := m.LeashM
	monstersMu.RUnlock()
	if r <= 0 {
		r = 10
	}
	// clampPatrolR @0xb2cf00: cap = config float (TW2_MON_PATROL_CAP_M,
	// 0 = off), warn-log + cap; the hardcoded 25 is gone (ORIG has no
	// fixed cap). The floor-10 above stays as the Go-side caller default
	// (ORIG homeStep default-radius source unmapped, C3 ledger B1).
	r = s.clampPatrolR(r)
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
	monstersMu.RLock()
	leash2 := m.LeashM * 2
	monstersMu.RUnlock()
	if math.Hypot(hx, hz) > leash2 {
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
		// signature glue for the 0x9ac3c0 port (attacker name added)
		s.pushCombatDodged(e, m.Name)
		// ORIG monsterAttackPlayer.func1/2 also emit the 0x83 AttackResult
		// miss frame (flag=0, dmg=0) — pcap 10/28 monster→player frames
		// (orig-combat-pvp-pet-20261231, pk-39be35c0).
		if e.Sess != nil {
			s.rawSend(e.Sess, protocol.BuildAttackResult83(uint32(m.EID), uint32(e.WireEID), false, 0, false))
		}
		return
	}
	dmg := s.monsterAttackDamageOf(m)
	// ORIG sends the 0x83 monster→player hit frame (same 27B form as
	// player→monster, atk/def order swapped; pcap 18 hit frames dmg 1..16).
	if e.Sess != nil {
		s.rawSend(e.Sess, protocol.BuildAttackResult83(uint32(m.EID), uint32(e.WireEID), true, uint32(dmg), false))
	}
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

// monsterSyncPos mirrors the monster position onto its world aoiEntry.
// DetailedPosition downlink REMOVED (fix/crash-460cb3-detailedpos,
// pk-df05c962): ORIG aoiSyncPos (0x97c100) sends this class only as the
// avupBuild==nil fallback and the ORIG golden capture has it 0 times
// (frames.json: 0x00→0, 0x33→0); the [0x00][0x00]+40B shape crashed
// tw2.exe at 0x460CB3 (client lenBE16 parse dislocation → 0x46xxxx
// entity-vector realloc flush). Viewers get movement via aoiEnter/
// createEntity paths.
func (s *Server) monsterSyncPos(m *monsterRec, now time.Time) {
	we := s.monsterWorldEntry(m)
	if we == nil {
		return
	}
	we.Pos = m.Pos
	we.LastPosSent = m.Pos
	we.HasLastPos = true
	we.LastPosSentAt = now
}

// monsterWorldEntry finds the monster's world aoiEntry (created at spawn).
// Spawn keys entries worldKey(eid, space), so the hit path is an O(1)
// worldGet2. The old sorted worldValues() scan ran per monster per AI tick
// (3253 monsters x full-world copy+sort, up to 4x/tick via monsterSyncPos)
// and pinned every process running monster AI at >50% CPU with zero clients
// online (goroutine dump 2026-12-28: sort.Slice under monsterAITick ->
// monsterSyncPos -> monsterWorldEntry -> worldValues).
func (s *Server) monsterWorldEntry(m *monsterRec) *aoiEntry {
	if m == nil {
		return nil
	}
	if e := s.worldGet2(int(m.EID), m.SpaceOf()); e != nil && e.EID == int(m.EID) && e.Sess == nil {
		return e
	}
	// Legacy entries keyed to another space: same predicate, unsorted scan.
	s.worldMu.RLock()
	defer s.worldMu.RUnlock()
	for _, e := range s.world {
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

// ---------------------------------------------------------------------------
// C2-r2 ledger port — monster combat family (ORIG pseudo, server--*.c).
// ---------------------------------------------------------------------------

// monsterSpendSp @0xa43b40 — maxSp: Lv>0 → clamp(100000, 200*Lv+100) else
// 100; spend n from Sp, report the new (Sp, Msp).
func (s *Server) monsterSpendSp(m *monsterRec, n int) (bool, uint32, uint32) {
	if m == nil || n <= 0 {
		return false, 0, 0
	}
	maxSp := 100
	if m.Lv > 0 {
		maxSp = 200*m.Lv + 100
		if maxSp > 100000 {
			maxSp = 100000
		}
	}
	if m.Msp == 0 {
		m.Msp = uint32(maxSp)
	}
	if int(m.Sp) < n {
		return false, m.Sp, m.Msp
	}
	m.Sp -= uint32(n)
	return true, m.Sp, m.Msp
}

// monsterAttackDamageOnPet @0xa3b540 — atkRangeOf → sort (lo,hi); hi<=lo →
// max(lo,1); else roll [lo,hi], final clamp ≥1.
func (s *Server) monsterAttackDamageOnPet(m *monsterRec) int {
	if m == nil {
		return 1
	}
	lo, hi := m.AtkLo, m.AtkHi
	if lo > hi {
		lo, hi = hi, lo
	}
	var dmg int
	if hi <= lo {
		dmg = lo
	} else {
		dmg = lo + rand.Intn(hi-lo+1)
	}
	if dmg < 1 {
		dmg = 1
	}
	return dmg
}

// monsterAttackRoll @0xa1f400 — damage roll for the attack (dmg-type gate
// resolves to the AtkLo..AtkHi band here).
func (s *Server) monsterAttackRoll(m *monsterRec, targetEID int32) int {
	return s.monsterAttackDamageOnPet(m)
}

// monsterShownEID @0xa43800 — nil → 0; unspawned or unbound seen map → EID
// (Go has no spawnedSeen remap for monsters yet, so the shown EID is the
// record EID — ORIG fallback branch).
func (s *Server) monsterShownEID(m *monsterRec) int32 {
	if m == nil {
		return 0
	}
	return m.EID
}

// monsterNamedTargetPos @0xa39e20 — resolve a named target eid to a position:
// pet EID range 0x700000..0x70ffff (pet registry is gameplay-owned), players
// via entryByPlayerEID.
func (s *Server) monsterNamedTargetPos(eid int32) ([3]float64, bool) {
	if eid >= 0x700000 && eid <= 0x70ffff {
		// pet lookup owned by the gameplay track (petRecordByEID stub)
		return [3]float64{}, false
	}
	if e := s.entryByPlayerEID(int(eid)); e != nil {
		return e.Pos, true
	}
	return [3]float64{}, false
}

// monsterSendCombat @0xa43600 func1 — broadcast the in-combat flag as
// BuildEntityProperty(eid, 0, flag, 0, 1, 0) (flags=0 → key slot zero,
// rawSend keystamp stamps per viewer; comment updated 2026-12-27 stub05)
// to same-space viewers.
func (s *Server) monsterSendCombat(m *monsterRec) {
	if m == nil {
		return
	}
	flag := byte(0)
	if m.CombatOn {
		flag = 1
	}
	// key slot 0: one pkt is shared by all viewers — rawSend keystamp stamps
	// each viewer's channel key (any non-zero slot would leak viewer #1's key).
	pkt := protocol.BuildEntityProperty(uint32(m.EID), 0, []byte{flag}, 0, 1, 0)
	for _, o := range s.worldValues() {
		if o == nil || o.Sess == nil || o.Dead || o.SpaceID != m.SpaceOf() {
			continue
		}
		s.rawSendQuiet(o.Sess, pkt)
	}
}

// monsterReleaseHunters @0xa3f940 — snapshot the aggro map, pushCombatOff +
// stopSwing every live hunter, clear aggro, return the hunter count.
func (s *Server) monsterReleaseHunters(m *monsterRec) int {
	if m == nil {
		return 0
	}
	hunters := make([]int32, 0, len(m.Aggro))
	for eid := range m.Aggro {
		hunters = append(hunters, eid)
	}
	for _, eid := range hunters {
		if e := s.entryByPlayerEID(int(eid)); e != nil && !e.Dead {
			s.pushCombatOff(e)
			s.stopSwing(uint32(eid))
		}
	}
	m.Aggro = map[int32]float64{}
	return len(hunters)
}

// broadcastMonsterSp @0xa43740 — SP prop frame through spawnedBroadcastRaw.

// broadcastSkillResult84 sends the 0x84 skillResult hits frame to every
// viewer of the monster (pk-e980436e/pk-c1e71a70: single pair, list2/DOT
// slot empty at construction, flag2 false — pcap 12/12).
func (s *Server) broadcastSkillResult84(casterEID, headID uint32, skillID uint16, f1 uint8, direct []int) {
	pairs := []protocol.SkillHitPair{{TargetEID: int32(headID), Direct: direct}}
	pkt := protocol.BuildSkillResultHits(casterEID, headID, skillID, f1, 0, pairs, 1, 0, 0)
	s.spawnedBroadcastRaw(pkt)
}

func (s *Server) broadcastMonsterSp(m *monsterRec) {
	if m == nil {
		return
	}
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], m.Sp)
	pkt := protocol.BuildEntityProperty(uint32(m.EID), 0, b[:], 0, 0, 0)
	s.spawnedBroadcastRaw(pkt)
}

// pushMonsterCombatOn @0xa3ef00 — idempotent combat-on (+0xa5/+0xa8), then
// broadcast the combat prop.
func (s *Server) pushMonsterCombatOn(m *monsterRec) {
	if m == nil || m.CombatOn {
		return
	}
	m.CombatOn = true
	m.CombatAt = time.Now()
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], 1)
	// key slot 0: broadcast pkt shared by viewers — keystamp stamps per sess.
	pkt := protocol.BuildEntityProperty(uint32(m.EID), 0, b[:], 0, 0, 0)
	s.spawnedBroadcastRaw(pkt)
	slog.Printf("pushMonsterCombatOn eid=%d %s", m.EID, m.Name)
}

// pushMonsterCombatOff @0xa3ef80 — combat-off broadcast.
func (s *Server) pushMonsterCombatOff(m *monsterRec) {
	if m == nil || !m.CombatOn {
		return
	}
	m.CombatOn = false
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], 0)
	// key slot 0: broadcast pkt shared by viewers — keystamp stamps per sess.
	pkt := protocol.BuildEntityProperty(uint32(m.EID), 0, b[:], 0, 0, 0)
	s.spawnedBroadcastRaw(pkt)
	slog.Printf("pushMonsterCombatOff eid=%d %s", m.EID, m.Name)
}

// pushMonsterMaxHp @0xa3f000 — broadcast the max-HP prop (0x12 prop shape
// from the existing stub).
func (s *Server) pushMonsterMaxHp(m *monsterRec) {
	if m == nil {
		return
	}
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], m.Mhp)
	pkt := protocol.BuildEntityProperty(uint32(m.EID), 0x12, b[:], 0, 0, 0)
	s.spawnedBroadcastRaw(pkt)
}

// monsterDamagePlayer @0xa44de0 — HP floor/max logic: dead entry revives at
// max first; god-mode caps at current HP; otherwise cap = min(dmg, HP-1)
// (never lethal through this path); wear + combat-on-hit + death handoff.
func (s *Server) monsterDamagePlayer(m *monsterRec, e *aoiEntry, dmg int) int {
	if e == nil {
		return 0
	}
	god := config.EnvInt("TW2_GOD_MODE", 0) != 0
	hp := e.HP
	if hp < 1 {
		hp = max1(e.Level*100, 1) // maxHPOfEntry fallback (gameplay stub)
	}
	if hp <= 1 && god {
		return 0
	}
	cap := dmg
	if cap < 1 {
		cap = 1
	}
	if god {
		if cap > hp {
			cap = hp
		}
	} else if cap > hp-1 {
		cap = hp - 1
	}
	if cap < 0 {
		cap = 0
	}
	e.HP = hp - cap
	if m != nil && m.Name != "" {
		s.wearEquipOnHit(e)
	}
	if e.HP > 0 {
		s.pushCombatOnHitBy(e)
		s.pushVital(e)
	} else {
		e.HP = 0
		s.pushVital(e)
		s.playerDie(e, nil)
	}
	return cap
}

// monsterSkillSettle @0xa44200 — settle a skill hit onto the player target.
func (s *Server) monsterSkillSettle(m *monsterRec, e *aoiEntry, dmg int) int {
	return s.monsterDamagePlayer(m, e, dmg)
}

// monsterSayTry @0xa3f9c0 — worldValues sweep; say line to in-range viewers
// via BuildMonsterSay (sayID keyed by the record).
func (s *Server) monsterSayTry(m *monsterRec) bool {
	if m == nil {
		return false
	}
	if !s.npcAliasWarnAllowed() {
		return false
	}
	pkt := protocol.BuildMonsterSay(uint32(m.EID), uint16(m.MonsterNo&0xffff), 0, 0)
	n := 0
	for _, o := range s.worldValues() {
		if o == nil || o.Sess == nil || o.Dead || o.SpaceID != m.SpaceOf() {
			continue
		}
		if dist2(o.Pos, m.Pos) > s.aoiR2 {
			continue
		}
		s.rawSendQuiet(o.Sess, pkt)
		n++
	}
	return n > 0
}

// monsterTrySkill @0xa44a00 — ProtoSkills gate then cast.
func (s *Server) monsterTrySkill(m *monsterRec) bool {
	if m == nil || m.Dead || !time.Now().After(m.SkillNextAt) {
		return false
	}
	if _, ok := monsterdata.ProtoSkills(m.SkillIdx); !ok {
		return false
	}
	return s.monsterCastSkill(m, int32(m.TargetEID), m.SkillIdx)
}

// monsterCastSkill @0xa43c20 — SP spend → broadcast SP → attack roll →
// settle onto the player target → HP-after-hit broadcast → say.
func (s *Server) monsterCastSkill(m *monsterRec, targetEID int32, skillID int) bool {
	if m == nil || m.Dead {
		return false
	}
	ok, sp, msp := s.monsterSpendSp(m, 10)
	if !ok {
		return false
	}
	_ = sp
	_ = msp
	s.broadcastMonsterSp(m)
	dmg := s.monsterAttackRoll(m, targetEID)
	if e := s.entryByPlayerEID(int(targetEID)); e != nil {
		dealt := s.monsterSkillSettle(m, e, dmg)
		// skillResult 0x84 hits frame, monster-chain shape wire-verified
		// 7/7 (pk-c1e71a70): headID = hit player wire eid, tail=1
		// (caster-label constant for monsterCastSkill.func1:72), flag1 =
		// target-died. Damage list empty when settle dealt nothing.
		direct := []int{}
		if dealt > 0 {
			direct = []int{dealt}
		}
		f1 := uint8(0)
		if e.HP <= 0 {
			f1 = 1
		}
		s.broadcastSkillResult84(uint32(m.EID), uint32(e.WireEID), uint16(skillID), f1, direct)
		s.broadcastPlayerHpAfterHit(e, e.HP, max1(e.Level*100, 1))
		slog.Printf("monsterCastSkill eid=%d skill=%d target=%d dealt=%d", m.EID, skillID, targetEID, dealt)
	}
	s.monsterSayTry(m)
	m.SkillNextAt = time.Now().Add(time.Duration(config.EnvInt("TW2_MON_SKILL_CD_MS", 6000)) * time.Millisecond)
	return true
}
