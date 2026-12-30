package server

import (
	"encoding/binary"
	"time"
	"fmt"
	"math"
	"os"
	"path/filepath"
	"sync"
	"sync/atomic"

	"tx2/internal/aoi"
	"tx2/internal/navgrid"
	"tx2/internal/obs"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

// sig-inferred: tx2/internal/server.(*playerGrid).OnEnter
func (g *playerGrid) OnEnter(a, b *aoi.Entity) {
	g.mu.Lock()
	g.evtAppend(a, b, true)
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).OnLeave
func (g *playerGrid) OnLeave(a, b *aoi.Entity) {
	g.mu.Lock()
	g.evtAppend(a, b, false)
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).OnUnwitnessed
func (g *playerGrid) OnUnwitnessed(a, b *aoi.Entity) {
	// behavior-inferred: observer lost sight
	_ = a
	_ = b
}
// sig-inferred: tx2/internal/server.(*playerGrid).OnWitnessed
func (g *playerGrid) OnWitnessed(a, b *aoi.Entity) {
	// behavior-inferred: observer gained sight of entity
	_ = a
	_ = b
}
// sig-inferred: tx2/internal/server.(*playerGrid).clientHas
func (g *playerGrid) clientHas(eid uint32, key string) bool {
	g.mu.Lock()
	defer g.mu.Unlock()
	_, ok := g.byEID[eid]
	return ok
}
// sig-inferred: tx2/internal/server.(*playerGrid).clientReset
func (g *playerGrid) clientReset() {
	g.mu.Lock()
	g.byEID = map[uint32]*aoiEntry{}
	g.spc = map[uint32]uint32{}
	g.ev = nil
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).dispatch
func (g *playerGrid) dispatch() {
	g.mu.Lock()
	ev := g.ev
	g.ev = nil
	// read+reset the evtAppend truncation counter under the same lock it
	// is incremented under, so no drop is counted twice.
	drops := evtDropN.Swap(0)
	entries := make(map[uint32]*aoiEntry, len(g.byEID))
	for k, v := range g.byEID {
		entries[k] = v
	}
	direct := g.direct
	now := time.Now().UnixNano()
	g.mu.Unlock()
	s := g.s
	if s == nil {
		return
	}
	sent := 0
	dedup := 0
	spaceSkip := 0
	for _, e := range ev {
		obsE, tgtE := entries[e.obs], entries[e.tgt]
		refSess, refName := (*session.Session)(nil), ""
		if obsE != nil {
			refSess, refName = obsE.Sess, obsE.Name
		} else if tgtE != nil {
			refSess, refName = tgtE.Sess, tgtE.Name
		}
		if e.enter {
			entFact("aoi_enter", refSess, refName, map[string]any{"obs": e.obs, "tgt": e.tgt})
		} else {
			entFact("aoi_leave", refSess, refName, map[string]any{"obs": e.obs, "tgt": e.tgt})
		}
		pk := pairKey(int(e.obs), int(e.tgt))
		if ts, ok := direct[pk]; ok && now-ts < int64(time.Second) {
			dedup++
			entFact("dispatch_suppressed", refSess, refName, map[string]any{"pair": []uint32{e.obs, e.tgt}, "reason": "pair_dedup"})
			continue
		}
		obs := entries[e.obs]
		tgt := entries[e.tgt]
		if e.enter {
			if obs == nil || tgt == nil {
				entFact("dispatch_suppressed", refSess, refName, map[string]any{"pair": []uint32{e.obs, e.tgt}, "reason": "missing_entry"})
				continue
			}
			// G12: single-process multi-space — only deliver within the same space
			// (zword: one aoi.Space per map process, cross-space pairs impossible).
			if obs.SpaceID != tgt.SpaceID {
				spaceSkip++
				entFact("dispatch_suppressed", refSess, refName, map[string]any{"pair": []uint32{e.obs, e.tgt}, "reason": "cross_space"})
				continue
			}
			// G2: first world entry (PreEntryDone false) — NPC/monster visibility
			// rides the 9c01 channel storm in autoEnterAfterCreate (origF fr024+),
			// not b801/0x06 createEntity; re-entry/teleport/movement keeps this path.
			// D1 49b86a (2026-12-20): the old guard covered only obs=player/
			// tgt=NPC. probe_49b86a rerun after that fix still leaked one
			// b801 0x06 createEntity on run1 — entity eid=2, the PREVIOUS
			// probe session's zombie player entry (players keep a Sess
			// pointer after their client is gone, so tgt.Sess==nil never
			// matched). The invariant is about the RECEIVING session: a
			// first-entry player must not get a reliable-channel createEntity
			// before its 0006 createBasePlayer, whatever the pair orientation
			// (NPC target, NPC observer, or stale player entry). Guard both
			// directions on the receiving session's PreEntryDone.
			// (tw2.exe createEntity_common C0000005 @0x49B86A;
			// docs/superpowers/reports/2026-12-20-49b86a-locus.md D1)
			if (obs.Sess != nil && !obs.Sess.PreEntryDone) ||
				(tgt.Sess != nil && !tgt.Sess.PreEntryDone) {
				entFact("dispatch_suppressed", refSess, refName, map[string]any{"pair": []uint32{e.obs, e.tgt}, "reason": "pre_entry_done"})
				continue
			}
			// G2: NPC/monster target (Sess==nil) -> deliver createEntity to the observing
			// player only (zword reconcileLocked/observers event-driven, Space.ObserversOf@0x7d9fe0).
			// c1 entprop lv（ORIG BuildLvPropUpdate@0x8115a0 body=[u8 lv] →
			// onPropPacket@0x87ca60 case 1 key "lv"；props-deep-20261230 §2：
			// entprop c1 100% 跟在 createEntity 後，Go 此前只有 self 點
			// server_login attrBlock）。Level==0（未設）不發。
			if obs.Sess != nil {
				s.rawSend(obs.Sess, protocol.BuildCreateEntity(uint32(tgt.WireEID), uint16(tgt.Type),
					[3]float32{float32(tgt.Pos[0]), float32(tgt.Pos[1]), float32(tgt.Pos[2])},
					[3]float64{tgt.Yaw, tgt.Pitch, 0}, taggedBodyOf(tgt), 0x06, 0, 0))
				if tgt.Level > 0 {
					s.chanSeqSend(obs.Sess, s.chanMethodFrame(obs.Sess, 0xc1,
						append(u32le(uint32(tgt.WireEID)), byte(tgt.Level))))
				}
				sent++
			}
			if tgt.Sess != nil {
				s.rawSend(tgt.Sess, protocol.BuildCreateEntity(uint32(obs.WireEID), uint16(obs.Type),
					[3]float32{float32(obs.Pos[0]), float32(obs.Pos[1]), float32(obs.Pos[2])},
					[3]float64{obs.Yaw, obs.Pitch, 0}, taggedBodyOf(obs), 0x06, 0, 0))
				if obs.Level > 0 {
					s.chanSeqSend(tgt.Sess, s.chanMethodFrame(tgt.Sess, 0xc1,
						append(u32le(uint32(obs.WireEID)), byte(obs.Level))))
				}
				sent++
			}
		} else {
			if obs == nil || obs.Sess == nil || tgt == nil {
				continue
			}
			s.sendLeaveAoIFrame(obs.Sess, uint32(tgt.WireEID))
			sent++
		}
	}
	// G2 log evidence: the grid event path (sp.Add/Move reconcile → OnEnter/
	// OnLeave hooks → evtAppend → this drain) actually fires. Was UNVERIFIED
	// before Task L (dispatch wired in e7fedc8 but no log proof).
	if len(ev) > 0 {
		n := 0
		if g.sp != nil {
			n, _ = g.sp.Stats()
		}
		slog.Printf("grid dispatch: ev=%d sent=%d dedup=%d spaceSkip=%d gridN=%d", len(ev), sent, dedup, spaceSkip, n)
	}
	if drops > 0 {
		entFact("evt_drop", nil, "", map[string]any{"dropped": drops})
	}
}

// spLen returns the aoi.Space grid occupancy (log helper).
func (g *playerGrid) spLen() int {
	if g == nil || g.sp == nil {
		return 0
	}
	n, _ := g.sp.Stats()
	return n
}

// gridNotePair stamps a directly-delivered pair (dispatch won't re-deliver it
// within 1s), registers both entries, and queues the grid event.
func (s *Server) gridNotePair(e, o *aoiEntry, enter bool) {
	g := s.grid
	if g == nil || e == nil || o == nil {
		return
	}
	pk := pairKey(e.EID, o.EID)
	g.mu.Lock()
	if g.direct == nil {
		g.direct = map[uint64]int64{}
	}
	g.direct[pk] = time.Now().UnixNano()
	g.mu.Unlock()
	g.noteCreated(e)
	g.noteCreated(o)
	ea := &aoi.Entity{ID: uint32(e.EID), SpaceID: e.SpaceID, Pos: aoi.Vec3{X: e.Pos[0], Y: e.Pos[1], Z: e.Pos[2]}}
	ob := &aoi.Entity{ID: uint32(o.EID), SpaceID: o.SpaceID, Pos: aoi.Vec3{X: o.Pos[0], Y: o.Pos[1], Z: o.Pos[2]}}
	if enter {
		g.OnEnter(ob, ea)
	} else {
		g.OnLeave(ob, ea)
	}
}

func pairKey(a, b int) uint64 {
	x, y := uint64(uint32(a)), uint64(uint32(b))
	if x > y {
		x, y = y, x
	}
	return x<<32 | y
}
// sig-inferred: tx2/internal/server.(*playerGrid).drop
func (g *playerGrid) drop(eid uint32) {
	g.mu.Lock()
	delete(g.byEID, eid)
	delete(g.spc, eid)
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).ghostHit
func (g *playerGrid) ghostHit(eid uint32, space uint32) bool {
	g.mu.Lock()
	defer g.mu.Unlock()
	if g.ghost[space] == nil {
		return false
	}
	return g.ghost[space][eid]
}
// sig-inferred: tx2/internal/server.(*playerGrid).keepAlive
func (g *playerGrid) keepAlive(eid uint32) {
	g.mu.Lock()
	k := g.keep[eid]
	if k == nil {
		k = &gridKeep{lastCreate: map[uint32]int64{}, lastPos: map[uint32]int64{}}
		g.keep[eid] = k
	}
	k.idx = g.tickN
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).markClientHas
func (g *playerGrid) markClientHas(eid uint32, key string) {
	g.mu.Lock()
	if g.ghost[eid] == nil {
		g.ghost[eid] = map[uint32]bool{}
	}
	g.ghost[eid][0] = true
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).markGhost
func (g *playerGrid) markGhost(eid uint32, space uint32) {
	g.mu.Lock()
	if g.ghost[space] == nil {
		g.ghost[space] = map[uint32]bool{}
	}
	g.ghost[space][eid] = true
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).noteCreated
func (g *playerGrid) noteCreated(e *aoiEntry) {
	if g == nil || e == nil || g.s == nil {
		return
	}
	g.mu.Lock()
	g.byEID[uint32(e.EID)] = e
	g.spc[uint32(e.EID)] = e.SpaceID
	sp := g.sp
	if g.ents == nil {
		g.ents = map[uint32]*aoi.Entity{}
	}
	// G2: mirror into the real aoi.Space interest grid (aoi--__*Space.Add
	// @0x7d6520). Players get RangeXZ=150 (aoi.xml player), session-less
	// entries (NPC/monster) 60 (aoi.xml monster).
	var ent *aoi.Entity
	if old, ok := g.ents[uint32(e.EID)]; ok {
		ent = old
		ent.SpaceID = e.SpaceID // G12: GM space-change rekeys must refresh the grid entity
	} else {
		ent = &aoi.Entity{ID: uint32(e.EID), Name: e.Name, SpaceID: e.SpaceID}
		g.ents[uint32(e.EID)] = ent
	}
	ent.Pos = aoi.Vec3{X: e.Pos[0], Y: e.Pos[1], Z: e.Pos[2]}
	if e.Sess != nil {
		ent.Kind = 0 // player
		ent.RangeXZ = 150
	} else {
		ent.Kind = 1 // monster/npc
		ent.RangeXZ = 60
	}
	ent.RangeY = 0 // unlimited Y band (inRange: RangeY<=0 → no Y check)
	g.mu.Unlock()
	if sp != nil {
		sp.Add(ent)
	}
}

// gridSyncPos mirrors an entry position into the aoi.Space grid
// (aoi--__*Space.Move @0x7d74c0): cell rehash + reconcileLocked.
func (g *playerGrid) gridSyncPos(e *aoiEntry) {
	if g == nil || e == nil || g.s == nil {
		return
	}
	g.mu.Lock()
	sp := g.sp
	ent := g.ents[uint32(e.EID)]
	if ent != nil {
		ent.Pos = aoi.Vec3{X: e.Pos[0], Y: e.Pos[1], Z: e.Pos[2]}
	}
	g.mu.Unlock()
	if sp != nil && ent != nil {
		sp.Move(ent, ent.Pos)
	}
}

// gridRemove drops an entry from the aoi.Space grid on leave
// (aoi--__*Space.Remove @0x7d7c40).
func (g *playerGrid) gridRemove(eid int) {
	if g == nil {
		return
	}
	g.mu.Lock()
	sp := g.sp
	delete(g.ents, uint32(eid))
	g.mu.Unlock()
	if sp != nil {
		sp.Remove(uint32(eid))
	}
}

// d1ReentryReconcile — D1 inworld black hole (inworld-triage-monsters.md
// §4): world-entry AoI pairs were suppressed by the PreEntryDone dispatch
// guard AFTER reconcileLocked marked seen, so OnEnter never re-fires and
// spawned monsters (StormIn=false — the world-entry storm skips them,
// server_npc.go D10) inside aoiR2 never get createEntity. Re-arm those
// pairs and re-reconcile the player now that the guard is open; StormIn
// entities are skipped (the storm already delivered them — re-firing
// would duplicate). NOT re-callable: Unsee clears seen for ALL in-range
// pairs (already-delivered ones included) and dispatch stamps no direct[]
// dedup key on delivery, so a second call would re-send every delivered
// createEntity (F1, inworld-fix-audit.md §4) — the once-per-session flag
// below makes any future second call site a no-op.
func (s *Server) d1ReentryReconcile(p *aoiEntry) {
	if s.grid == nil || s.grid.sp == nil || p == nil || p.Sess == nil {
		return
	}
	if p.Sess.D1ReconcileDone {
		entFact("reconcile_done", p.Sess, p.Name, map[string]any{"eid": p.EID, "already_done": true})
		return
	}
	p.Sess.D1ReconcileDone = true
	entFact("reconcile_done", p.Sess, p.Name, map[string]any{"eid": p.EID, "already_done": false})
	armed := 0
	for _, m := range s.worldValues() {
		if m.Sess != nil || m.StormIn || m.SpaceID != p.SpaceID || m.EID == p.EID {
			continue
		}
		if dist2(p.Pos, m.Pos) > s.aoiR2 {
			continue
		}
		s.grid.sp.Unsee(uint32(m.EID), uint32(p.EID))
		armed++
	}
	if armed == 0 {
		return
	}
	if ent := s.grid.ents[uint32(p.EID)]; ent != nil {
		s.grid.sp.Move(ent, ent.Pos) // same-pos Move: reconcileLocked re-runs and re-fires OnEnter
	}
	s.grid.dispatch()
}
// sig-inferred: tx2/internal/server.(*playerGrid).prune
func (g *playerGrid) prune() {
	g.mu.Lock()
	for id, k := range g.keep {
		if g.tickN-k.idx > 100 {
			delete(g.keep, id)
		}
	}
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).rebuildObserver
func (g *playerGrid) rebuildObserver(eid uint32) {
	g.mu.Lock()
	delete(g.byEID, eid)
	delete(g.ents, eid)
	g.mu.Unlock()
	if g.sp != nil {
		g.sp.Remove(eid)
	}
}
// sig-inferred: tx2/internal/server.(*playerGrid).rotateEIDs
func (g *playerGrid) rotateEIDs() {
	g.mu.Lock()
	for id := range g.byEID {
		g.byEID[id].WireEID = int(id) ^ (g.tickN << 8)
	}
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).rotateForReentry
func (g *playerGrid) rotateForReentry(e *aoiEntry) {
	if e == nil {
		return
	}
	g.mu.Lock()
	g.byEID[uint32(e.EID)] = e
	g.spc[uint32(e.EID)] = e.SpaceID
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).rotateOne
func (g *playerGrid) rotateOne(eid uint32) {
	g.mu.Lock()
	if e, ok := g.byEID[eid]; ok {
		e.WireEID = int(e.WireEID) ^ 0x100
	}
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).sync
func (g *playerGrid) sync() {
	if g == nil || g.s == nil {
		return
	}
	g.mu.Lock()
	g.tickN++
	g.mu.Unlock()
	g.s.aoiScanTick()
}
// sig-inferred: tx2/internal/server.(*playerGrid).syncTeamForce
func (g *playerGrid) syncTeamForce() {
	g.mu.Lock()
	g.teamDirty = 1
	g.mu.Unlock()
}
// sig-inferred: tx2/internal/server.(*playerGrid).tick
func (g *playerGrid) tick() {
	if g == nil || g.s == nil {
		return
	}
	g.mu.Lock()
	g.tickN++
	g.teamDirty = 0
	g.mu.Unlock()
	g.s.aoiScanTick()
}
// sig-inferred: tx2/internal/server.(*playerGrid).unmarkClient
func (g *playerGrid) unmarkClient(eid uint32) {
	g.mu.Lock()
	delete(g.ghost[eid], 0)
	g.mu.Unlock()
}
// sig-inferred free helper: grid event append
func (g *playerGrid) evtAppend(a, b *aoi.Entity, enter bool) {
	g.ev = append(g.ev, gridEvent{obs: a.ID, tgt: b.ID, enter: enter})
	if len(g.ev) > 4096 {
		g.ev = g.ev[2048:]
		evtDropN.Add(2048) // facts-only counter; the silent truncation itself is unchanged
	}
}

// ---------------------------------------------------------------- pilot-B entry/AOI facts (OBS-L2)
// Records-only observation of the entry/AOI path (pilot-b-rules.md §3).
// No business branch reads these; behavior is unchanged by construction.

var (
	factsEntOnce sync.Once
	factsEntW    *obs.FactsWriter
)

// factsEnt lazily builds the process-wide facts writer (TW2_FACTS_B_FILE).
func factsEnt() *obs.FactsWriter {
	factsEntOnce.Do(func() { factsEntW = obs.NewFactsWriter() })
	return factsEntW
}

// entFact records one entry/AOI fact. sess/charName may be empty (pre-
// session rejects); names are hashed to CharRef inside the writer.
func entFact(event string, sess *session.Session, charName string, fields map[string]any) {
	factsEnt().Emit(event, sessTag(sess), charName, fields)
}

// entPosFinite marks positions the server accepted with no validation —
// NaN/Inf reaching the grid is exactly what R-ENT-07 must catch.
func entPosFinite(p [3]float64) bool {
	for _, v := range p {
		if math.IsNaN(v) || math.IsInf(v, 0) {
			return false
		}
	}
	return true
}

// evtDropN counts evtAppend's silent 2048-event truncation (R-ENT-12
// evidence); the drop behavior itself is deliberately left unchanged.
var evtDropN atomic.Int64
// ---------------------------------------------------------------- terrain WDF
// decompile-verified: tx2/internal/server.(*terrainWDF).heightAt @ 0xb51ac0,
// .chunk @ 0xb51660, .readChunk @ 0xb516e0 (tw2server.exe, zword 0.2.2 round-4B).
//
// Binary truth:
//   - chunk grid = 100 m (movsd const 100.0 @ 0x100f430); chunk key =
//     (floor(x/100), floor(z/100)) via roundsd floor + cvtsi2sd truncate.
//   - .chunk(key): mutex-guarded map lookup; on miss calls readChunk and
//     caches the result (mapassign) before returning.
//   - .readChunk(key): coord-table entry {off,size}; size must be >= 0x320
//     (800). ReadAt whole entry. Blob layout (BinSection per pk-7d546d43):
//       u32@0x00 magic == 0x42a14e65 ('BenB' BinSection)
//       u32@0x08 width  (stride, poles_w; must be >= 26 and <= 0x1000)
//       u32@0x0c height (poles_h; must be >= 26 and <= 0x1000)
//       u32@0x14 a, u32@0x18 b  (both >= 0)
//       dataStart = b*a; required len >= dataStart + height*width*4 + 0x104
//       heights: f32 LE at dataStart + 0x104 + (width*row + col)*4,
//       row,col in [0,26) — the server samples the top-left 26x26 of the
//       28x28 pole grid (pk-7d546d43: Terrain1 ver 0x101, 28x28 poles,
//       spacing 4.0, 5,213 chunks height-verified against WDF).
//       NaN height -> 0. A chunk whose 676 samples are ALL zero -> nil.
//   - .heightAt(x,z): bilinear over the 26x26 sample grid.
//       u = frac(x/100)*25, v = frac(z/100)*25   (const 25.0 @ 0x100f300)
//       i0 = clamp(int(u),0,25), i1 = clamp(i0+1,0,25)
//       j0 = clamp(int(v),0,25), j1 = clamp(j0+1,0,25)
//       tx = u - float64(i0), tz = v - float64(j0)
//       h[j*26+i] layout: row = z cell, col = x cell (readChunk store order).
//       y = (h00*(1-tx) + h10*tx)*(1-tz) + (h01*(1-tx) + h11*tx)*tz
//     NaN/inf x or z -> 0; nil receiver -> 0; missing chunk -> 0.

const terrainChunkSize = 100.0
const terrainCellScale = 25.0 // 26 samples span 25 cells
const terrainBinMagic = 0x42a14e65
const terrainMinEntrySize = 0x320

func clamp25(v int) int {
	if v < 0 {
		return 0
	}
	if v > 25 {
		return 25
	}
	return v
}

// decompile-verified: heightAt — bilinear interpolation, 100 m chunks.
func (w *terrainWDF) heightAt(x, z float64) float64 {
	if w == nil {
		return 0
	}
	if math.IsNaN(x) || math.IsNaN(z) {
		return 0
	}
	// binary: q = x/100.0; fx = q - floor(q); u = fx*25.0 (roundsd floor @0xb51b2f,
	// const 100.0 @0x100f430, const 25.0 @0x100f300). NaN-only guard; inf falls
	// through to cvttsd2si minint -> clamp 0 exactly like the binary.
	qx := x / terrainChunkSize
	qz := z / terrainChunkSize
	cx := int(math.Floor(qx))
	cz := int(math.Floor(qz))
	c := w.chunk([2]int{cx, cz})
	if c == nil {
		return 0
	}
	u := (qx - math.Floor(qx)) * terrainCellScale
	v := (qz - math.Floor(qz)) * terrainCellScale
	i0 := clamp25(int(u))
	j0 := clamp25(int(v))
	i1 := clamp25(i0 + 1)
	j1 := clamp25(j0 + 1)
	tx := u - float64(i0)
	tz := v - float64(j0)
	h00 := float64(c.h[j0*26+i0])
	h10 := float64(c.h[j0*26+i1])
	h01 := float64(c.h[j1*26+i0])
	h11 := float64(c.h[j1*26+i1])
	return (h00*(1-tx) + h10*tx) * (1-tz) + (h01*(1-tx) + h11*tx) * tz
}

// decompile-verified: chunk — mutex-guarded cache; miss => readChunk + cache.
func (w *terrainWDF) chunk(key [2]int) *terrainChunk {
	if w == nil {
		return nil
	}
	w.mu.Lock()
	defer w.mu.Unlock()
	if c, ok := w.cache[key]; ok {
		return c
	}
	c, _ := w.readChunk(key)
	w.cache[key] = c
	return c
}

// decompile-verified: readChunk — BinSection .cdata blob, 26x26 f32 sample grid.
// Binary: one mutex (w+0x20) guards cache AND coord map across chunk()->readChunk;
// caller (chunk) holds w.mu, so no re-lock here.
func (w *terrainWDF) readChunk(key [2]int) (*terrainChunk, error) {
	if w == nil || w.f == nil {
		return nil, fmt.Errorf("terrain wdf closed")
	}
	ent, ok := w.coord[key]
	if !ok || ent.size < terrainMinEntrySize {
		return nil, fmt.Errorf("chunk %v not in coord table", key)
	}
	buf := make([]byte, ent.size)
	if _, err := w.f.ReadAt(buf, int64(ent.off)); err != nil {
		return nil, err
	}
	if len(buf) < 4 || binary.LittleEndian.Uint32(buf) != terrainBinMagic {
		return nil, fmt.Errorf("chunk %v: bad BinSection magic", key)
	}
	if len(buf) < 0x1c {
		return nil, fmt.Errorf("chunk %v: short header", key)
	}
	width := binary.LittleEndian.Uint32(buf[8:])
	height := binary.LittleEndian.Uint32(buf[0xc:])
	a := binary.LittleEndian.Uint32(buf[0x14:])
	b := binary.LittleEndian.Uint32(buf[0x18:])
	if width == 0 || width > 0x1000 || height == 0 || height > 0x1000 {
		return nil, fmt.Errorf("chunk %v: bad poles %dx%d", key, width, height)
	}
	dataStart := uint64(b) * uint64(a)
	need := dataStart + uint64(height)*uint64(width)*4 + 0x104
	if uint64(len(buf)) < need || width < 26 || height < 26 {
		return nil, fmt.Errorf("chunk %v: truncated (%d < %d)", key, len(buf), need)
	}
	c := &terrainChunk{}
	anyNonZero := false
	for row := 0; row < 26; row++ {
		for col := 0; col < 26; col++ {
			off := dataStart + 0x104 + uint64(width*uint32(row)+uint32(col))*4
			bits := binary.LittleEndian.Uint32(buf[off : off+4])
			f := math.Float32frombits(bits)
			if math.IsNaN(float64(f)) {
				f = 0
				bits = 0
			}
			if bits != 0 {
				anyNonZero = true
			}
			c.h[row*26+col] = f
		}
	}
	if !anyNonZero {
		return nil, nil // binary: all-676-zero-bit chunk => nil
	}
	return c, nil
}

// ---------------------------------------------------------------- terrain free functions
// decompile-verified round-4B (tw2server.exe):
//   terrainString2ID @ 0xb50000, terrainChunkNames @ 0xb50180,
//   terrainOpenWDF @ 0xb50590 (mutex + per-space cache map g_c5bd00),
//   openTerrainWDF @ 0xb50c60 (PFDW parse + coord build),
//   terrainWDFYAt @ 0xb51ed0, terrainYAtSrc @ 0xb4fb50,
//   terrainNearest @ 0xb4f780, terrainWDFStats @ 0xb52100, terrainSrcLabel @ 0xb4fd00.

const (
	terrainHashH0 = 0xf4fa8928
	terrainHashA0 = 0x37a8470e
	terrainHashB0 = 0x7758b42b
	terrainHashX1 = 0x267b0b11
	terrainHashK1 = 0x9be74448
	terrainHashK2 = 0x66f42c48
)

func terrainFoldA(r uint64) uint32 {
	if r > 0xffffffff {
		return uint32(r + 2)
	}
	return uint32(r)
}

func terrainFoldB(r uint64) uint32 {
	if r > 0xffffffff {
		return uint32(r) + 1
	}
	return uint32(r)
}

// terrainMixRaw mirrors the decompiled mix: m1=((p+x)|0x804021)&0x7dfefbff)*q,
// r1=lo+(hi<<1)+((hi>>31)&1); m2=((q+x)|0x2040801)&0xbfef7fdf)*p,
// r2=lo2+hi2+(hi2!=0).
func terrainMixRaw(p, q, x uint32) (uint64, uint64) {
	m1 := (uint64((((p+x) | 0x804021) & 0x7dfefbff)) * uint64(q))
	lo := m1 & 0xffffffff
	hi := m1 >> 32
	r1 := lo + (hi << 1) + uint64((hi>>31)&1)
	m2 := (uint64((((q+x) | 0x2040801) & 0xbfef7fdf)) * uint64(p))
	lo2 := m2 & 0xffffffff
	hi2 := m2 >> 32
	r2 := lo2 + hi2 + uint64(b2u(hi2 != 0))
	return r1, r2
}

func b2u(b bool) uint {
	if b {
		return 1
	}
	return 0
}

// terrainHashFinal: empty/partial-chunk finalization (v19..return in decompile).
func terrainHashFinal(h, a, bb uint32, x uint32) uint32 {
	p := a ^ terrainHashK1
	q := bb ^ terrainHashK1
	r1, r2 := terrainMixRaw(p, q, x)
	v26 := rotl32(h, 1) ^ terrainHashX1
	v27 := terrainFoldB(r2) ^ terrainHashK2
	v28 := terrainFoldA(r1) ^ terrainHashK2
	m1 := (uint64((((v27+v26) | 0x804021) & 0x7dfefbff)) * uint64(v28))
	lo := m1 & 0xffffffff
	hi := m1 >> 32
	v31 := lo + (hi << 1) + uint64((hi>>31)&1)
	m2 := (uint64((((v28+v26) | 0x2040801) & 0xbfef7fdf)) * uint64(v27))
	lo2 := m2 & 0xffffffff
	hi2 := m2 >> 32
	v33 := lo2 + hi2 + uint64(b2u(hi2 != 0))
	return terrainFoldA(v31) ^ terrainFoldB(v33)
}

func rotl32(v uint32, n uint) uint32 {
	return (v << n) | (v >> (32 - n))
}

// decompile-verified: terrainString2ID @ 0xb50000 — server WDF key hash.
// 4-byte BE chunks; state h/a/b; per chunk h=rotl(h,1), x=h^0x267b0b11,
// p=a^chunk, q=chunk^b, b=foldA(r1), a=foldB(r2); partial tail adds
// h=rotl(v16,2) then final block; empty string -> final block on initial state.
func terrainString2ID(s string) uint32 {
	b := []byte(s)
	h := uint32(terrainHashH0)
	a := uint32(terrainHashA0)
	bb := uint32(terrainHashB0)
	off := 0
	for {
		var chunk [4]byte
		clen := 0
		for clen < 4 && off+clen < len(b) {
			chunk[clen] = b[off+clen]
			if chunk[clen] == 0 {
				break
			}
			clen++
		}
		v16 := h
		h = rotl32(v16, 1)
		x := h ^ terrainHashX1
		if clen == 0 {
			return terrainHashFinal(h, a, bb, x)
		}
		v35 := uint32(0)
		for i := clen - 1; i >= 0; i-- {
			v35 = (v35 << 8) | uint32(chunk[i])
		}
		p := a ^ v35
		q := v35 ^ bb
		r1, r2 := terrainMixRaw(p, q, x)
		bb = terrainFoldA(r1)
		a = terrainFoldB(r2)
		if clen >= 4 {
			off += 4
			continue
		}
		v44 := rotl32(v16, 2)
		h = v44
		x = v44 ^ terrainHashX1
		return terrainHashFinal(h, a, bb, x)
	}
}

// decompile-verified: terrainChunkNames @ 0xb50180 — two candidate WDF keys:
// "%04x%04xo.cdata" (uint16 wrap of gx,gz) and
// "%03xx%03xx\sep\%s" ((gx>>4)&0xfff, (gz>>4)&0xfff, first name).
func terrainChunkNames(gx, gz int) [2]string {
	n0 := fmt.Sprintf("%04x%04xo.cdata", uint16(gx), uint16(gz))
	n1 := fmt.Sprintf("%03xx%03xx\\sep\\%s", (gx>>4)&0xfff, (gz>>4)&0xfff, n0)
	return [2]string{n0, n1}
}

// decompile-verified: openTerrainWDF @ 0xb50c60 — PFDW wdf open + coord table.
// Header: "PFDW", count u32@4, dataEnd u32@8; index table count*16 bytes at
// dataEnd: entries <IIII> = key,off,size,_. Coord build: gx,gz in -64..64,
// terrainChunkNames -> terrainString2ID -> index lookup; entry size >= 0x320
// wins (first name that hits). Returns nil on open/index failure.
func openTerrainWDF(path string) *terrainWDF {
	f, err := os.Open(path)
	if err != nil {
		return nil
	}
	hdr := make([]byte, 12)
	if _, err := f.ReadAt(hdr, 0); err != nil {
		f.Close()
		return nil
	}
	if binary.LittleEndian.Uint32(hdr) != 0x57444650 { // "PFDW"
		f.Close()
		return nil
	}
	count := binary.LittleEndian.Uint32(hdr[4:])
	dataEnd := binary.LittleEndian.Uint32(hdr[8:])
	if count == 0 || count > 0x100000 {
		f.Close()
		return nil
	}
	table := make([]byte, count*16)
	if _, err := f.ReadAt(table, int64(dataEnd)); err != nil {
		f.Close()
		return nil
	}
	type pfdwEnt struct{ off, size uint32 }
	idx := make(map[uint32]pfdwEnt, count)
	for i := uint32(0); i < count; i++ {
		e := table[i*16:]
		idx[binary.LittleEndian.Uint32(e)] = pfdwEnt{
			off:  binary.LittleEndian.Uint32(e[4:]),
			size: binary.LittleEndian.Uint32(e[8:]),
		}
	}
	w := &terrainWDF{
		path:  path,
		f:     f,
		coord: map[[2]int]wdfEntry{},
		cache: map[[2]int]*terrainChunk{},
	}
	for gx := -64; gx <= 64; gx++ {
		for gz := -64; gz <= 64; gz++ {
			names := terrainChunkNames(gx, gz)
			for _, nm := range names {
				uid := terrainString2ID(nm)
				if ent, ok := idx[uid]; ok && ent.size >= terrainMinEntrySize {
					w.coord[[2]int{gx, gz}] = wdfEntry{off: ent.off, size: ent.size}
					break
				}
			}
		}
	}
	if len(w.coord) == 0 {
		f.Close()
		return nil
	}
	return w
}

var (
	terrainWDFMu   sync.Mutex
	terrainWDFBySp map[uint32]*terrainWDF
)

// decompile-verified: terrainOpenWDF @ 0xb50590 — per-space cached open.
// Binary resolves the space's wdf via the looks.Birthplaces table
// (err "没有几目录名（looks.Birthplaces 里没这张图）" when absent) and the
// client res dir (TW2_TERRAIN_RES, default G:/tx2-106/res; err
// "找不到客户端 res 目录"). Go-re: space->wdf path registry via
// RegisterSpaceWDF; res dir via terrainResDirPath().
func RegisterSpaceWDF(space uint32, wdfPath string) {
	terrainWDFMu.Lock()
	defer terrainWDFMu.Unlock()
	if terrainWDFBySp == nil {
		terrainWDFBySp = map[uint32]*terrainWDF{}
	}
	terrainWDFBySp[space] = nil // invalidate cache; path stored below
	terrainSpaceWDF[space] = wdfPath
}

var terrainSpaceWDF = map[uint32]string{}

func terrainOpenWDF(space uint32) *terrainWDF {
	terrainWDFMu.Lock()
	defer terrainWDFMu.Unlock()
	if w, ok := terrainWDFBySp[space]; ok && w != nil {
		return w
	}
	path, ok := terrainSpaceWDF[space]
	if !ok || path == "" {
		return nil
	}
	resDir := terrainResDirPath()
	full := path
	if !filepath.IsAbs(full) {
		full = filepath.Join(resDir, full)
	}
	w := openTerrainWDF(full)
	if w == nil {
		return nil
	}
	terrainWDFBySp[space] = w
	return w
}

// decompile-verified: terrainWDFYAt @ 0xb51ed0 — heightAt over the space's wdf.
func terrainWDFYAt(space uint32, x, z float64) float64 {
	return terrainOpenWDF(space).heightAt(x, z)
}

// decompile-verified: terrainYAtSrc @ 0xb4fb50 — wdf height when present,
// else nearest-NPC/birthplace ground fallback (terrainNearest), else 0.
// go-re: the fallback point source is the navgrid height field
// (task ③ terrain 對接 — terrainNearest @ 0xb4f780 re-derived per
// corpus Load.c cell layout: height-field nearest standable point +
// direction via navgrid.Nearest, 6 m R597 re-seat bound), then any
// explicitly registered birthplace/NPC points, else 0.
func terrainYAtSrc(space uint32, x, z float64) float64 {
	if y := terrainWDFYAt(space, x, z); y != 0 {
		return y
	}
	// navgrid height-field nearest standable point. Feet y is taken as 0:
	// a query with no carrier has no standing height yet, and a cell only
	// blocks when its solid slab straddles y (Blocked semantics).
	if hit, ok := terrainNearestAt(x, z, 0); ok {
		return hit.Y
	}
	pts := terrainNearestPoints(space)
	best := 0.0
	bestD := math.MaxFloat64
	found := false
	for _, pt := range pts {
		d := math.Hypot(pt.X-x, pt.Z-z)
		if d < bestD {
			bestD = d
			best = pt.Y
			found = true
		}
	}
	if !found || bestD > 1e300 {
		return 0
	}
	return best
}

// terrainNearestR is the terrainNearest scan bound (go.exe R597 avoidance
// re-seat radius: nearest standable cell within 6 m).
const terrainNearestR = 6.0

// terrainNav is the navgrid height field backing terrainNearest @ 0xb4f780.
// Boot path: loadNavGrid (data/nav/*.navg) installs the store; tests may
// swap it via SetTerrainNav.
var (
	terrainNavMu sync.RWMutex
	terrainNav   *navgrid.Nav
)

// SetTerrainNav installs (or clears, nil) the height field used by the
// terrainNearest fallback in terrainYAtSrc / terrainNearestAt.
func SetTerrainNav(n *navgrid.Nav) {
	terrainNavMu.Lock()
	terrainNav = n
	terrainNavMu.Unlock()
}

// terrainNearestAt: height-field nearest standable point + direction
// (terrainNearest @ 0xb4f780 semantics, navgrid.Nearest-backed).
func terrainNearestAt(x, z, y float64) (navgrid.NearHit, bool) {
	terrainNavMu.RLock()
	n := terrainNav
	terrainNavMu.RUnlock()
	if n == nil {
		return navgrid.NearHit{}, false
	}
	return n.Nearest(x, z, y, terrainNearestR)
}

type terrainPt struct{ X, Y, Z float64 }

// terrainNearestPoints: binary terrainNearest @ 0xb4f780 scans the space's
// NPC/birthplace point table (g_197e540 map, 0x28-byte entries x,y,z,src...)
// for the hypot-nearest point within g_100f8d8; go-re: registered points.
var terrainPointsMu sync.Mutex
var terrainPoints = map[uint32][]terrainPt{}

func RegisterTerrainPoints(space uint32, pts []terrainPt) {
	terrainPointsMu.Lock()
	defer terrainPointsMu.Unlock()
	terrainPoints[space] = pts
}

func terrainNearestPoints(space uint32) []terrainPt {
	terrainPointsMu.Lock()
	defer terrainPointsMu.Unlock()
	return terrainPoints[space]
}

// decompile-verified: terrainWDFStats @ 0xb52100 — per-space open stats
// (opened count vs registered). Go-re: simple counters.
func terrainWDFStats() (opened, registered int) {
	terrainWDFMu.Lock()
	defer terrainWDFMu.Unlock()
	registered = len(terrainSpaceWDF)
	for _, w := range terrainWDFBySp {
		if w != nil {
			opened++
		}
	}
	return
}

// decompile-verified: terrainSrcLabel @ 0xb4fd00 — human label for a height
// source: "npc"(3) -> "客户端 res 不在 → 用最近 NPC 地面点近似，%.0f 米内",
// "stone"(5) -> "客户端 res 不在 → 用最近神石地面点近似，%.0f 米内",
// "birth"(5) -> "客户端 res 不在 → 用出生点高度近似，%.0f 米内", else "来源未知".
func terrainSrcLabel(src string, distM float64) string {
	switch src {
	case "npc":
		return fmt.Sprintf("客户端 res 不在 → 用最近 NPC 地面点近似，%.0f 米内", distM)
	case "stone":
		return fmt.Sprintf("客户端 res 不在 → 用最近神石地面点近似，%.0f 米内", distM)
	case "birth":
		return fmt.Sprintf("客户端 res 不在 → 用出生点高度近似，%.0f 米内", distM)
	}
	return "来源未知"
}

// sig-inferred free function
func navBlockLoadAllLocked() []string {
	return nil
}
// sig-inferred free function
func navBlockLoadOneLocked() {
	slog.Printf("navBlockLoadOneLocked: called")
}
// sig-inferred free function
func navBlockTableFor() {
	slog.Printf("navBlockTableFor: called")
}
// sig-inferred free function
func navFindStandable() {
	slog.Printf("navFindStandable: called")
}
// sig-inferred free function
func spawnedSetHeight() {
	slog.Printf("spawnedSetHeight: called")
}
// terrainInit @ 0xb4f760 (lane #74 t4-stub-fill verdict, kept no-op): ORIG
// once-builds a per-space terrain registry (RWMutex g_19d7fb0, fast32 map
// g_197e540 over npcdata.Spaces + stonedata.Spaces, func1 = 671 lines) — a
// SEPARATE once from terrainResDir's (g_19d7b38 vs g_19d7b48, so the old
// "no-op gate" comment was wrong). Its only ORIG reader is terrainNearest
// @0xb4f780, whose semantics Go already re-derived lazily (terrainNearestAt /
// terrainNearestPoints over terrainWDFBySp, round-4B); an eager port here
// would build a registry nothing reads — dead code, so it stays unported.
func terrainInit() {}
