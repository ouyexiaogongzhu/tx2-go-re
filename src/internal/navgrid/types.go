// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package navgrid
import (
	"sync"
)
type Cell struct {
    MinY       float64
    MaxY       float64
}

type Grid struct {
    A          int
    B          int
    mu         sync.Mutex
    terr       *Terrain
    Cells      [10000]Cell
    Tris       int
    GroundSkip int
}

type Nav struct {
    CellM      float64
    grids      map[[2]int]*Grid
    LoadedN    int
}

type Terrain struct {
    files      map[[2]int]string
    mu         sync.Mutex
    cache      map[[2]int]*terrainChunk
}

type terrainChunk struct {
    h          [676]float32
}

// --- placeholders (defs lost in reconstruction) ---
type A int // placeholder: navgrid.A def missing (empty reconstruction)
type B int // placeholder: navgrid.B def missing (empty reconstruction)
type CellM int // placeholder: navgrid.CellM def missing (empty reconstruction)
type Cells int // placeholder: navgrid.Cells def missing (empty reconstruction)
type GroundSkip int // placeholder: navgrid.GroundSkip def missing (empty reconstruction)
type LoadedN int // placeholder: navgrid.LoadedN def missing (empty reconstruction)
type MaxY int // placeholder: navgrid.MaxY def missing (empty reconstruction)
type MinY int // placeholder: navgrid.MinY def missing (empty reconstruction)
type Tris int // placeholder: navgrid.Tris def missing (empty reconstruction)
