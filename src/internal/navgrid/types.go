// navgrid types recovered from GoReSym (tw2106serverc-v1.1) and refined
// against the decompiled tx2/internal/navgrid.Load pseudocode (0x93c320).
//
// Binary .navg layout (Load @0x93c320, all 9 shipped files parse to exact EOF):
//
//	0x00  magic   "TW2NAVGRID\0\0"   (u64 0x524756414e325754 + u32 0x4449)
//	0x0c  version u32 == 1
//	0x10  blocks  u32 (<= 0x186a0)
//	0x14  dim     u32 (== 100 shipped; Cells = dim*dim)
//	per block: i32 bx, i32 by, u32 n, then n records of 6 bytes:
//		u16 cellIdx (< dim*dim), i16 minYcm, i16 maxYcm
//
// CellM = float64(dim)/scale with scale = 100.0 (g_100f430: CellM must be
// 1.0 m for the shipped dim=100 to match the 100 m chunk pitch implied by the
// block coordinates and the ~5 km map spans). Heights are i16 centimetres
// divided by the same scale. Unlisted cells default to {0, 0} (g_100fb98).
package navgrid

// Cell is one nav-grid cell: the solid slab [MinY, MaxY] in metres.
type Cell struct {
	MinY float64
	MaxY float64
}

// Grid is one terrain chunk (dim x dim cells). A/B are the chunk
// coordinates stored in the file; the world chunk key is (A, B) with
// world (x, z) -> (floor(x/(CellM*dim)), floor(z/(CellM*dim))).
type Grid struct {
	A     int    // chunk X from the file
	B     int    // chunk Y from the file
	Dim   int    // cells per side (header dim)
	Cells []Cell // dim*dim cells, idx = lz*dim + lx (row-major; inferred)
	Tris  int    // records decoded into this grid
}

// Nav is the loaded terrain store: per-chunk grids plus the cell scale.
type Nav struct {
	CellM   float64 // metres per cell (= dim/scale, 1.0 for shipped data)
	Dim     int     // cells per chunk side (header dim)
	grids   map[[2]int]*Grid
	LoadedN int // number of .navg files discovered in the terrain dir
}
