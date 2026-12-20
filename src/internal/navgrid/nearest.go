// Height-field nearest-point + direction (task ③ terrain 對接,
// terrainNearest @ 0xb4f780). The binary scans a per-space NPC/birthplace
// point table and returns the hypot-nearest point within a distance bound;
// go-re derives the point source from the navgrid height field itself
// (corpus Load.c 0x93c320 cell layout: row-major cells, world
// (x, z) -> chunk (floor(x/size), floor(z/size)), intra-chunk cell
// floor(x/CellM)). "Standable" reuses Grid.At + Blocked exactly like the
// go.exe R597 avoidance re-seat (nearest standable cell within 6 m).
package navgrid

import "math"

// terrainNearestDefaultR is the re-seat radius the go.exe R597 avoidance
// log shows (monsters inside a model are moved to the nearest standable
// cell within 6 m); terrainNearest applies the same bound to its scan.
const terrainNearestDefaultR = 6.0

// NearHit is one height-field nearest-point result. X/Z is the standable
// cell centre, Y its solid top (MaxY). DX/DZ is the unit direction from
// the query point to the hit (0,0 when the query sits inside the hit).
type NearHit struct {
	X, Y, Z float64
	DX, DZ  float64
	Dist    float64
}

// Nearest scans the height field outward from world (x, z) for the nearest
// standable cell for an entity with feet at y: the cell must exist in a
// loaded chunk (Grid.At) and not swallow the entity (Blocked). maxR bounds
// the search in metres (<= 0 -> the 6 m R597 default). Deterministic: the
// exhaustive window scan with a strict `<` keeps the first hit on ties
// (scan order z-outer, x-inner).
func (s *Nav) Nearest(x, z, y float64, maxR float64) (NearHit, bool) {
	if s == nil || s.CellM <= 0 || s.Dim <= 0 {
		return NearHit{}, false
	}
	if maxR <= 0 {
		maxR = terrainNearestDefaultR
	}
	maxCells := int(math.Ceil(maxR / s.CellM))
	size := s.CellM * float64(s.Dim)
	best := NearHit{}
	bestD2 := math.MaxFloat64
	found := false
	grids := make(map[[2]int]*Grid, 4)
	for dz := -maxCells; dz <= maxCells; dz++ {
		for dx := -maxCells; dx <= maxCells; dx++ {
			// candidate cell centre one cell per step from the query
			cx := (math.Floor(x/s.CellM) + float64(dx) + 0.5) * s.CellM
			cz := (math.Floor(z/s.CellM) + float64(dz) + 0.5) * s.CellM
			d2 := (cx - x) * (cx - x) + (cz - z) * (cz - z)
			if d2 > maxR*maxR || d2 >= bestD2 {
				continue
			}
			key := [2]int{int(math.Floor(cx / size)), int(math.Floor(cz / size))}
			g, ok := grids[key]
			if !ok {
				g = s.gridAt(cx, cz)
				grids[key] = g
			}
			if g == nil {
				continue
			}
			lx := int(math.Floor(cx/s.CellM)) - g.A*g.Dim
			lz := int(math.Floor(cz/s.CellM)) - g.B*g.Dim
			c, err := g.At(lx, lz)
			if err != nil {
				continue
			}
			if s.Blocked(cx, y, cz) {
				continue
			}
			bestD2 = d2
			dist := math.Sqrt(d2)
			best = NearHit{X: cx, Y: c.MaxY, Z: cz, Dist: dist}
			if dist > 0 {
				best.DX = (cx - x) / dist
				best.DZ = (cz - z) / dist
			}
			found = true
		}
	}
	return best, found
}
