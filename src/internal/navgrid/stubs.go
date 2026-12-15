// navgrid loads .navg terrain height grids for walkability checks.
package navgrid

import (
	"encoding/binary"
	"math"
	"os"
	"path/filepath"
	"strconv"
	"sync"
)

var (
	storeTerr *Terrain
	loadOnce  sync.Once
)

func init() {
	loadOnce.Do(func() { storeTerr = loadTerrain("") })
}

func loadTerrain(dir string) *Terrain {
	terr := &Terrain{files: map[[2]int]string{}, cache: map[[2]int]*terrainChunk{}}
	if dir == "" {
		dir = os.Getenv("TW2_NAV_DIR")
	}
	if dir == "" {
		dir = filepath.Join(dataRoot(), "nav")
	}
	ents, err := os.ReadDir(dir)
	if err != nil {
		return terr
	}
	for _, e := range ents {
		if e.IsDir() || filepath.Ext(e.Name()) != ".navg" {
			continue
		}
		key, ok := navKeyFor(e.Name())
		if !ok {
			continue
		}
		terr.files[key] = filepath.Join(dir, e.Name())
	}
	return terr
}

func navKeyFor(name string) ([2]int, bool) {
	// behavior-inferred: map file stems to space numbers (ports.xml order).
	m := map[string][2]int{
		"jn": {1, 1}, "zy": {2, 2}, "yq": {3, 3}, "bs": {4, 4},
		"lz": {5, 5}, "jl": {6, 6}, "hq": {14, 14}, "yl": {16, 16},
		"tl": {17, 17}, "zz": {7, 7}, "zb": {8, 8},
	}
	stem := name[:len(name)-len(filepath.Ext(name))]
	if k, ok := m[stem]; ok {
		return k, true
	}
	return [2]int{0, 0}, false
}

func dataRoot() string {
	if r := os.Getenv("TW2_ROOT"); r != "" {
		return r
	}
	return "."
}

func (t *Terrain) chunk(key [2]int) *terrainChunk {
	t.mu.Lock()
	defer t.mu.Unlock()
	if c, ok := t.cache[key]; ok {
		return c
	}
	f, ok := t.files[key]
	if !ok {
		return nil
	}
	b, err := os.ReadFile(f)
	if err != nil || len(b) < 12 {
		return nil
	}
	a := int(binary.LittleEndian.Uint32(b[0:4]))
	c := int(binary.LittleEndian.Uint32(b[4:8]))
	if a <= 0 || c <= 0 || a*c > 676 {
		a, c = 26, 26
	}
	var ch terrainChunk
	off := 12
	for i := 0; i < a*c && off+4 <= len(b); i++ {
		ch.h[i] = math.Float32frombits(binary.LittleEndian.Uint32(b[off : off+4]))
		off += 4
	}
	t.cache[key] = &ch
	return &ch
}

// Load builds a Nav over the terrain store (cell size from env, default 2m).
func Load(dir string) *Nav {
	if storeTerr == nil {
		storeTerr = loadTerrain(dir)
	}
	cm := 2.0
	if v := os.Getenv("TW2_NAV_CELL_M"); v != "" {
		if f, err := parseFloat(v); err == nil && f > 0 {
			cm = f
		}
	}
	return &Nav{CellM: cm, grids: map[[2]int]*Grid{}, LoadedN: len(storeTerr.files)}
}

func parseFloat(s string) (float64, error) { return strconv.ParseFloat(s, 64) }

// cellOf maps world x/z to grid cell indices.
func cellOf(cm float64, x, z float64) (int, int) {
	if cm <= 0 {
		cm = 2.0
	}
	return int(math.Floor(x/cm)) & 0xff, int(math.Floor(z/cm)) & 0xff
}

// Blocked reports whether (x,y,z) is unwalkable.
func (s *Nav) Blocked(x, y, z float64) bool {
	if storeTerr == nil {
		return false
	}
	cx, cz := cellOf(s.CellM, x, z)
	ch := storeTerr.chunk([2]int{cx, cz})
	if ch == nil {
		return false // unknown terrain: assume walkable (behavior-inferred)
	}
	idx := (cz%26)*26 + (cx % 26)
	h := float64(ch.h[idx])
	if math.Abs(h-y) > s.CellM*2 {
		return true
	}
	return false
}

// Occupied reports whether a dynamic entity already sits on cell (x,z).
// behavior-inferred: static grid carries no occupancy; always false.
func (s *Nav) Occupied(x, z float64) bool { return false }
