// navgrid loads .navg terrain height grids for walkability checks.
// Ported from zword navgrid--Load.c (0x93c320), Nav.Blocked (0x93ce00),
// Nav.Occupied (0x93cb80), init (0x93cee0).
//
// Binary .navg format (Load @0x93c320):
//   header 0x18: magic u64 "TW2NAVGR"+"ID" (0x524756414e325754 / 0x4449),
//   version u32 ==1 @0xc, chunkCount u32 @0x10 (<= 0x186a0), cellM f32bits u32 @0x14.
//   per chunk @0x18 + i*stride: u32 x, u32 y, u32 nVerts (>=0),
//   then nVerts * 6 bytes: u16 vertIdx (<10000), i16 hx, i16 hy.
//   heights stored as float32(h)/cellScale where cellScale = cellM field (f32 bits / 1.0);
//   Grid.Cells[vertIdx] = {MinY: float(hx), MaxY: float(hy)}; default fill = 0.
//   Nav.CellM = float32bits(header.cellM) (g_100f430 = 1.0 divisor).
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
	navMu     sync.Mutex
)

// chunk lazily loads and caches a terrain chunk (legacy 26x26 f32 store).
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

func init() {
	loadOnce.Do(func() { storeTerr = loadTerrain("") })
}

func loadTerrain(dir string) *Terrain {
	terr := &Terrain{files: map[[2]int]string{}, cache: map[[2]int]*terrainChunk{}}
	if dir == "" {
		dir = os.Getenv("TW2_NAV_DIR")
	}
	if dir == "" {
		dir = filepath.Join(dataRoot(), "data", "nav")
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

// parseNavg parses one .navg file per navgrid--Load.c: header + chunk table.
// Returns grids keyed by (chunkX, chunkY); each Grid holds a 100x100 cell
// height field (Cells[10000]) decoded from the triangle-vertex records.
func parseNavg(b []byte) (cellM float64, grids map[[2]int]*Grid, err error) {
	if len(b) < 0x18 {
		return 0, nil, errShort()
	}
	if binary.LittleEndian.Uint64(b[0:8]) != 0x524756414e325754 {
		return 0, nil, errMagic()
	}
	if binary.LittleEndian.Uint16(b[8:10]) != 0x4449 {
		return 0, nil, errMagic()
	}
	if binary.LittleEndian.Uint32(b[0xc:0x10]) != 1 {
		return 0, nil, errVersion(binary.LittleEndian.Uint32(b[0xc:0x10]))
	}
	nChunks := int(binary.LittleEndian.Uint32(b[0x10:0x14]))
	if nChunks > 0x186a0 {
		return 0, nil, errChunks(nChunks)
	}
	cellM = float64(math.Float32frombits(binary.LittleEndian.Uint32(b[0x14:0x18])))
	if cellM <= 0 {
		cellM = 1.0
	}
	grids = map[[2]int]*Grid{}
	off := 0x18
	for i := 0; i < nChunks; i++ {
		if off+0xc > len(b) {
			return cellM, grids, errChunk(i)
		}
		cx := int(int32(binary.LittleEndian.Uint32(b[off : off+4])))
		cy := int(int32(binary.LittleEndian.Uint32(b[off+4 : off+8])))
		nVerts := int(int32(binary.LittleEndian.Uint32(b[off+8 : off+0xc])))
		off += 0xc
		if nVerts < 0 {
			return cellM, grids, errVerts(nVerts)
		}
		g := &Grid{A: cx, B: cy}
		// default fill: binary initialises every cell to the terrain default
		// (g_100fb98 float const; 0.0 in the recovered data).
		for j := range g.Cells {
			g.Cells[j] = Cell{MinY: 0, MaxY: 0}
		}
		for v := 0; v < nVerts; v++ {
			if off+6 > len(b) {
				return cellM, grids, errChunk(i)
			}
			idx := int(binary.LittleEndian.Uint16(b[off : off+2]))
			hx := float64(int16(binary.LittleEndian.Uint16(b[off+2 : off+4])))
			hy := float64(int16(binary.LittleEndian.Uint16(b[off+4 : off+6])))
			off += 6
			if idx >= 0x2710 {
				return cellM, grids, errIdx(idx)
			}
			g.Cells[idx] = Cell{MinY: hx, MaxY: hy}
			g.Tris = v + 1
		}
		grids[[2]int{cx, cy}] = g
	}
	return cellM, grids, nil
}

type navErr string

func (e navErr) Error() string { return string(e) }

func errShort() error          { return navErr("navg: short header") }
func errMagic() error          { return navErr("navg: bad magic (want TW2NAVGRID)") }
func errVersion(v uint32) error { return navErr("navg: unsupported version " + strconv.Itoa(int(v))) }
func errChunks(n int) error    { return navErr("navg: chunk count " + strconv.Itoa(n) + " too large") }
func errChunk(i int) error     { return navErr("navg: truncated chunk " + strconv.Itoa(i)) }
func errVerts(n int) error     { return navErr("navg: negative vertex count " + strconv.Itoa(n)) }
func errIdx(i int) error       { return navErr("navg: vertex index " + strconv.Itoa(i) + " >= 10000") }

// Load builds a Nav over the terrain store, parsing every .navg file found
// under dir (env TW2_NAV_DIR, else <root>/nav). Mirrors navgrid.Load: the
// Nav carries CellM (metres per cell) and the per-chunk height grids.
func Load(dir string) *Nav {
	if storeTerr == nil {
		storeTerr = loadTerrain(dir)
	}
	nav := &Nav{CellM: 1.0, grids: map[[2]int]*Grid{}, LoadedN: len(storeTerr.files)}
	for _, f := range storeTerr.files {
		b, err := os.ReadFile(f)
		if err != nil {
			continue
		}
		cellM, grids, err := parseNavg(b)
		if err != nil {
			continue
		}
		nav.CellM = cellM
		for k, g := range grids {
			nav.grids[k] = g
		}
	}
	return nav
}

func parseFloat(s string) (float64, error) { return strconv.ParseFloat(s, 64) }

// chunkKey maps world x/z to the 100m chunk grid key (floor division).
func chunkKey(cm float64, x, z float64) [2]int {
	if cm <= 0 {
		cm = 1.0
	}
	return [2]int{int(math.Floor(x / (cm * 100))), int(math.Floor(z / (cm * 100)))}
}

// cellOf maps world x/z to the 100x100 cell indices inside a chunk.
func cellOf(cm float64, x, z float64) (int, int) {
	if cm <= 0 {
		cm = 1.0
	}
	lx := int(math.Floor(x/cm)) - chunkKey(cm, x, z)[0]*100
	lz := int(math.Floor(z/cm)) - chunkKey(cm, x, z)[1]*100
	if lx < 0 {
		lx += 100
	}
	if lz < 0 {
		lz += 100
	}
	return lx, lz
}

// HeightAt returns the terrain height at world (x,z): the chunk grid cell
// MinY (binary Nav.Occupied returns the cell's height pair; walkers use MinY).
// ok=false when no grid covers the position.
func (s *Nav) HeightAt(x, z float64) (float64, bool) {
	if s == nil || storeTerr == nil {
		return 0, false
	}
	navMu.Lock()
	g, ok := s.grids[chunkKey(s.CellM, x, z)]
	navMu.Unlock()
	if !ok {
		lx, lz := cellOf(s.CellM, x, z)
		idx := lz*100 + lx
		if idx >= 0x2710 {
			return 0, false
		}
		return 0, false
	}
	lx, lz := cellOf(s.CellM, x, z)
	idx := lz*100 + lx
	if idx >= 0x2710 {
		return 0, false
	}
	return g.Cells[idx].MinY, true
}

// Occupied reports whether (x,z) has terrain data and returns its height,
// mirroring navgrid.Nav.Occupied (0x93cb80): floor the coords, look up the
// chunk grid, index cell = lz*100+lx, reject idx >= 10000.
func (s *Nav) Occupied(x, z float64) (float64, bool) {
	return s.HeightAt(x, z)
}

// Blocked reports whether (x,y,z) is unwalkable, mirroring navgrid.Nav.Blocked
// (0x93ce00): not occupied -> walkable; terrain more than stepUp (g_100f010,
// recovered 0.5m) below the walker -> walkable (falling); walker more than
// groundSkip (g_100fc48) above the cell top -> walkable; else blocked when
// the cell surface is above the walker's feet.
func (s *Nav) Blocked(x, y, z float64) bool {
	h, ok := s.Occupied(x, z)
	if !ok {
		return false
	}
	const stepUp = 0.5   // g_100f010
	const groundSkip = 2 // g_100fc48 (recovered estimate)
	if h-y > stepUp {
		return false
	}
	if y >= h+groundSkip {
		return false
	}
	return y < h
}
