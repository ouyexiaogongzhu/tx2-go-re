package server

import (
	"encoding/binary"
	"fmt"
	"math"
	"tx2/internal/aoi"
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
	g.mu.Unlock()
	for _, e := range ev {
		_ = e
	}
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
	g.mu.Unlock()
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
	g.mu.Unlock()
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
	}
}
// sig-inferred: tx2/internal/server.(*terrainWDF)
func (w *terrainWDF) heightAt(x, z float64) float64 {
	if w == nil {
		return 0
	}
	w.mu.Lock()
	defer w.mu.Unlock()
	key := [2]int{int(x) / 64, int(z) / 64}
	if c, ok := w.cache[key]; ok && len(c.h) > 0 {
		i := (int(x) % 64)*26 + int(z) % 64
		if i < len(c.h) {
			return float64(c.h[i])
		}
	}
	return 0
}

func (w *terrainWDF) chunk(key [2]int) *terrainChunk {
	w.mu.Lock()
	defer w.mu.Unlock()
	return w.cache[key]
}

func (w *terrainWDF) readChunk(key [2]int) (*terrainChunk, error) {
	if w == nil || w.f == nil {
		return nil, fmt.Errorf("terrain wdf closed")
	}
	w.mu.Lock()
	ent, ok := w.coord[key]
	w.mu.Unlock()
	if !ok {
		return nil, fmt.Errorf("chunk %v not in coord table", key)
	}
	buf := make([]byte, ent.size)
	if _, err := w.f.ReadAt(buf, int64(ent.off)); err != nil {
		return nil, err
	}
	c := &terrainChunk{}
	for i := 0; i+4 <= len(buf) && i/4 < len(c.h); i += 4 {
		c.h[i/4] = math.Float32frombits(binary.LittleEndian.Uint32(buf[i:]))
	}
	w.mu.Lock()
	w.cache[key] = c
	w.mu.Unlock()
	return c, nil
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
func openTerrainWDF() {
	slog.Printf("openTerrainWDF: called")
}
// sig-inferred free function
func spawnedSetHeight() {
	slog.Printf("spawnedSetHeight: called")
}
// sig-inferred free function
func terrainChunkNames() []string {
	return nil
}
// sig-inferred free function
func terrainInit() {
	slog.Printf("terrainInit: called")
}
// sig-inferred free function
func terrainNearest() {
	slog.Printf("terrainNearest: called")
}
// sig-inferred free function
func terrainOpenWDF() {
	slog.Printf("terrainOpenWDF: called")
}
// sig-inferred free function
func terrainResDir() {
	slog.Printf("terrainResDir: called")
}
// sig-inferred free function
func terrainSrcLabel() string {
	return ""
}
// sig-inferred free function
func terrainString2ID() string {
	return ""
}
// sig-inferred free function
func terrainWDFYAt() {
	slog.Printf("terrainWDFYAt: called")
}
// sig-inferred free function
func terrainYAtSrc() {
	slog.Printf("terrainYAtSrc: called")
}
// sig-inferred free function
func terrainWDFStats() {
	slog.Printf("terrainWDFStats: called")
}
