// aoi implements the interest-grid area-of-manager: entities enter/leave
// observer sets as they move, with hooks for enter/leave/witness events.
package aoi

import (
	"math"
	"sort"
)

// NewSpace builds an AOI space grid.
func NewSpace(id uint32, opt Options) *Space {
	cell := opt.RadiusXZ
	if cell <= 0 {
		cell = 60 // behavior-inferred: default 60m cells
	}
	return &Space{
		id:   id,
		opt:  opt,
		cell: cell,
		grid: map[cellKey][]*Entity{},
		byID: map[uint32]*Entity{},
	}
}

func (s *Space) cellKeyOf(x, z float64) cellKey {
	return cellKey{int(math.Floor(x / s.cell)), int(math.Floor(z / s.cell))}
}

func (s *Space) cellRadius() int {
	r := s.opt.RadiusXZ + s.opt.MarginXZ
	if r <= 0 {
		r = s.cell
	}
	n := int(math.Ceil(r/s.cell)) + 1
	if n < 1 {
		n = 1
	}
	return n
}

// Len returns the number of tracked entities.
func (s *Space) Len() int {
	s.mu.Lock()
	defer s.mu.Unlock()
	return len(s.byID)
}

// Add inserts an entity and fires enter hooks for its initial neighborhood.
func (s *Space) Add(e *Entity) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if _, dup := s.byID[e.ID]; dup {
		s.removeLocked(e)
	}
	e.alive = true
	e.seen = map[uint32]*Entity{}
	e.observers = map[uint32]*Entity{}
	s.byID[e.ID] = e
	s.grid[s.cellKeyOf(e.Pos.X, e.Pos.Z)] = append(s.grid[s.cellKeyOf(e.Pos.X, e.Pos.Z)], e)
	s.nextNo++
	e.order = s.nextNo
	s.order = append(s.order, e)
	s.reconcileLocked(e)
}

// Remove deletes an entity and fires leave hooks.
func (s *Space) Remove(id uint32) {
	s.mu.Lock()
	defer s.mu.Unlock()
	e, ok := s.byID[id]
	if !ok {
		return
	}
	s.removeLocked(e)
}

func (s *Space) removeLocked(e *Entity) {
	e.alive = false
	delete(s.byID, e.ID)
	k := s.cellKeyOf(e.Pos.X, e.Pos.Z)
	row := s.grid[k]
	for i, x := range row {
		if x.ID == e.ID {
			s.grid[k] = append(row[:i], row[i+1:]...)
			break
		}
	}
	if len(s.grid[k]) == 0 {
		delete(s.grid, k)
	}
	// notify observers + seen
	for _, o := range e.observers {
		delete(o.seen, e.ID)
		if s.opt.Hooks != nil {
			s.opt.Hooks.OnLeave(e, o)
		}
	}
	for _, seen := range e.seen {
		delete(seen.observers, e.ID)
		if s.opt.Hooks != nil {
			s.opt.Hooks.OnUnwitnessed(e, seen)
		}
	}
	e.observers = map[uint32]*Entity{}
	e.seen = map[uint32]*Entity{}
}

// Unsee makes oID forget ofID (both halves of the mutual link) so the next
// reconcile re-fires OnEnter for the pair. D1 inworld black hole: entry-time
// pairs were suppressed by the server's PreEntryDone dispatch guard after
// reconcileLocked had already marked seen — the hook condition checks
// o.seen, so without unmarking the pair never re-delivers.
func (s *Space) Unsee(oID, ofID uint32) {
	s.mu.Lock()
	defer s.mu.Unlock()
	o, ok := s.byID[oID]
	if !ok {
		return
	}
	if e, ok := o.seen[ofID]; ok {
		delete(o.seen, ofID)
		delete(e.observers, oID)
	}
}

// Move updates position and re-reconciles neighborhood.
func (s *Space) Move(e *Entity, pos Vec3) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if !e.alive {
		return
	}
	old := s.cellKeyOf(e.Pos.X, e.Pos.Z)
	e.Pos = pos
	new := s.cellKeyOf(pos.X, pos.Z)
	if old != new {
		row := s.grid[old]
		for i, x := range row {
			if x.ID == e.ID {
				s.grid[old] = append(row[:i], row[i+1:]...)
				break
			}
		}
		if len(s.grid[old]) == 0 {
			delete(s.grid, old)
		}
		s.grid[new] = append(s.grid[new], e)
	}
	s.reconcileLocked(e)
}

// neighborsLocked returns entities in the 3x3(+margin) cell neighborhood.
func (s *Space) neighborsLocked(e *Entity) []*Entity {
	k := s.cellKeyOf(e.Pos.X, e.Pos.Z)
	r := s.cellRadius()
	var out []*Entity
	for dx := -r; dx <= r; dx++ {
		for dz := -r; dz <= r; dz++ {
			out = append(out, s.grid[cellKey{k.x + dx, k.z + dz}]...)
		}
	}
	return out
}

// inRange — ported from aoi--__*Space.inRange @0x7d88a0:
//
//	dx = a.X - b.X; dz = a.Z - b.Z
//	vy = b.RangeY (+ a.RangeY when the kind flag rdi != 0)
//	inXZ := dx*dx + dz*dz <= vy*vy   // NOTE: the original compares the XZ
//	                                 // squared distance against the Y-range
//	                                 // value squared (decompile quirk kept)
//	if !inXZ → false
//	if b.RangeY <= 0 → true (unlimited Y band)
//	otherwise |a.Y - b.Y| <= b.RangeY
func (s *Space) inRange(a, b *Entity) bool {
	dx := a.Pos.X - b.Pos.X
	dz := a.Pos.Z - b.Pos.Z
	d2 := dx*dx + dz*dz
	vy := b.RangeY
	if a.RangeY > vy {
		vy = a.RangeY
	}
	if vy <= 0 {
		vy = s.opt.RadiusXZ
	}
	if d2 > vy*vy {
		return false
	}
	if b.RangeY <= 0 && a.RangeY <= 0 {
		return true
	}
	ry := math.Max(a.RangeY, b.RangeY)
	if ry <= 0 {
		return true
	}
	return math.Abs(a.Pos.Y-b.Pos.Y) <= ry
}

// reconcileLocked recomputes seen/observers for e and fires hooks.
func (s *Space) reconcileLocked(e *Entity) {
	near := s.neighborsLocked(e)
	forced := len(e.forced) > 0
	nowSeen := map[uint32]*Entity{}
	for _, o := range near {
		if o.ID == e.ID || !o.alive {
			continue
		}
		if !forced && !s.inRange(e, o) {
			continue
		}
		nowSeen[o.ID] = o
		// mutual: o sees e
		if _, was := o.seen[e.ID]; !was {
			o.seen[e.ID] = e
			if s.opt.Hooks != nil {
				s.opt.Hooks.OnEnter(e, o)
			}
		}
		e.observers[o.ID] = o
	}
	// drops
	for id, prev := range e.seen {
		if _, still := nowSeen[id]; !still {
			delete(prev.observers, e.ID)
			if s.opt.Hooks != nil {
				s.opt.Hooks.OnLeave(prev, e)
			}
		}
	}
	e.seen = nowSeen
}

// relinkLocked rebuilds mutual observer links after a grid rebuild.
func (s *Space) relinkLocked(e *Entity) { s.reconcileLocked(e) }

// enterLocked forces e into visibility of target.
func (s *Space) enterLocked(e, target *Entity) {
	if e.seen == nil {
		e.seen = map[uint32]*Entity{}
	}
	if target.observers == nil {
		target.observers = map[uint32]*Entity{}
	}
	e.seen[target.ID] = target
	target.observers[e.ID] = e
	if s.opt.Hooks != nil {
		s.opt.Hooks.OnEnter(e, target)
	}
}

// leaveLocked drops the mutual link.
func (s *Space) leaveLocked(e, target *Entity) {
	delete(e.seen, target.ID)
	delete(target.observers, e.ID)
	if s.opt.Hooks != nil {
		s.opt.Hooks.OnLeave(e, target)
	}
}

// SetForced pins an entity so it is always witnessed regardless of range.
func (s *Space) SetForced(id uint32, on bool) {
	s.mu.Lock()
	defer s.mu.Unlock()
	e, ok := s.byID[id]
	if !ok {
		return
	}
	if e.forced == nil {
		e.forced = map[uint32]bool{}
	}
	if on {
		e.forced[1] = true
	} else {
		delete(e.forced, 1)
	}
	s.relinkLocked(e)
}

// IsForced reports whether an entity is pinned visible regardless of
// range, so OBS-L2 fact snapshots can annotate out-of-radius entries
// (R-ENT-03) without exposing the unexported forced map.
func (s *Space) IsForced(id uint32) bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	e, ok := s.byID[id]
	return ok && len(e.forced) > 0
}

// VisibleOf returns entities e currently sees (sorted by order).
func (s *Space) VisibleOf(id uint32) []*Entity {
	s.mu.Lock()
	defer s.mu.Unlock()
	e, ok := s.byID[id]
	if !ok {
		return nil
	}
	return sortedSeen(e)
}

// ObserversOf returns entities that currently see e.
func (s *Space) ObserversOf(id uint32) []*Entity {
	s.mu.Lock()
	defer s.mu.Unlock()
	e, ok := s.byID[id]
	if !ok {
		return nil
	}
	out := make([]*Entity, 0, len(e.observers))
	for _, o := range e.observers {
		out = append(out, o)
	}
	sortByOrder(out)
	return out
}

// Tick fires periodic witness hooks (burst sync).
func (s *Space) Tick() {
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.opt.Hooks == nil {
		return
	}
	for _, e := range s.order {
		if !e.alive {
			continue
		}
		for _, o := range e.seen {
			s.opt.Hooks.OnWitnessed(e, o)
		}
	}
}

// Stats returns grid occupancy diagnostics.
func (s *Space) Stats() (n int, cells int) {
	s.mu.Lock()
	defer s.mu.Unlock()
	return len(s.byID), len(s.grid)
}

func sortByOrder(es []*Entity) {
	sort.Slice(es, func(i, j int) bool { return es[i].order < es[j].order })
}

func sortedSeen(e *Entity) []*Entity {
	out := make([]*Entity, 0, len(e.seen))
	for _, o := range e.seen {
		out = append(out, o)
	}
	sortByOrder(out)
	return out
}

// Kind.String names the entity kind.
func (k Kind) String() string {
	switch k {
	case 0:
		return "player"
	case 1:
		return "monster"
	case 2:
		return "npc"
	case 3:
		return "pet"
	case 4:
		return "vehicle"
	}
	return "unknown"
}

// Kind_String is the value-receiver form recovered from symbols.
func Kind_String(k Kind) string { return k.String() }
