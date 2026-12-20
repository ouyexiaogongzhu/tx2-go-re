// navgrid query API: NewGrid / Grid.At / Nav.Blocked / Nav.Occupied
// (GoReSym symbols of the Go binary). Blocked/Occupied semantics are
// behavior-inferred (decompile unavailable); see stubs.go header.
package navgrid

import "math"

// NewGrid allocates an empty dim x dim chunk keyed (bx, by), every cell
// defaulted to {0, 0} (Load.c zero fill via g_100fb98).
func NewGrid(bx, by, dim int) *Grid {
	if dim <= 0 {
		dim = 100
	}
	return &Grid{A: bx, B: by, Dim: dim, Cells: make([]Cell, dim*dim)}
}

// At returns the cell at intra-chunk coordinates (lx, lz).
// ErrNotTerrainChunk when the coordinates fall outside the chunk.
func (g *Grid) At(lx, lz int) (Cell, error) {
	if g == nil || lx < 0 || lz < 0 || lx >= g.Dim || lz >= g.Dim {
		return Cell{}, ErrNotTerrainChunk
	}
	return g.Cells[lz*g.Dim+lx], nil
}

// cellOf maps world (x, z) to a grid plus intra-chunk cell coordinates.
func (s *Nav) cellOf(x, z float64) (*Grid, int, int) {
	g := s.gridAt(x, z)
	if g == nil || s.CellM <= 0 {
		return g, 0, 0
	}
	lx := int(math.Floor(x/s.CellM)) - g.A*g.Dim
	lz := int(math.Floor(z/s.CellM)) - g.B*g.Dim
	// floor-division remainder must be non-negative
	if lx < 0 {
		lx += g.Dim
	}
	if lz < 0 {
		lz += g.Dim
	}
	return g, lx, lz
}

// Occupied reports whether world (x, z) carries a modelled terrain cell and
// returns its solid top (MaxY). Unmodelled ground is not occupied.
// Inferred: ORIG Occupied (0x93cb80) floors the coordinates, resolves the
// chunk, and rejects out-of-range cell indices.
func (s *Nav) Occupied(x, z float64) (float64, bool) {
	g, lx, lz := s.cellOf(x, z)
	c, err := g.At(lx, lz)
	if err != nil {
		return 0, false
	}
	return c.MaxY, true
}

// HeightAt returns the terrain base height (cell MinY) at world (x, z).
func (s *Nav) HeightAt(x, z float64) (float64, bool) {
	g, lx, lz := s.cellOf(x, z)
	c, err := g.At(lx, lz)
	if err != nil {
		return 0, false
	}
	return c.MinY, true
}

// Blocked reports whether an entity with feet at y stands inside a modelled
// cell at world (x, z):
//
//	no cell                -> false (open ground, walkable)
//	y <= cell.MinY         -> false (entirely below the slab)
//	y >= cell.MaxY         -> false (standing on top)
//	else                   -> true  (inside the model volume; R597 re-seat)
//
// Inferred from the go.exe R597 avoidance log (monsters "inside a model"
// are moved to the nearest standable cell within 6 m, every 5 s).
func (s *Nav) Blocked(x, y, z float64) bool {
	g, lx, lz := s.cellOf(x, z)
	c, err := g.At(lx, lz)
	if err != nil {
		return false
	}
	if y <= c.MinY || y >= c.MaxY {
		return false
	}
	return true
}
