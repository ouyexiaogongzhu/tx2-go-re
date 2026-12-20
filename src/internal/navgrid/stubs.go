// navgrid reads .navg terrain chunks and answers Blocked/Occupied queries.
// Ported from the decompiled Go-binary tx2/internal/navgrid.Load
// (0x93c320); Blocked (0x93ce00) / Occupied (0x93cb80) pseudocode was not
// recovered, so their semantics are behavior-inferred from the go.exe
// R597 avoidance log (183 /tmp/goexe-map1.log: monsters stuck inside a
// model are re-seated onto the nearest standable cell within 6 m).
//
// Load/unload rules follow Load.c exactly: version must be 1, blocks
// capped at 0x186a0, vertex index capped at dim*dim (0x2710 shipped),
// record stride = 12 + 6*n per chunk, heights i16/scale (scale = 100.0).
package navgrid

import (
	"encoding/binary"
	"errors"
	"math"
	"os"
	"path/filepath"
	"strconv"
	"sync"
)

// heightScale (g_100f430) divides the header dim (metres per cell) and the
// i16 record heights (centimetres). Recovered as 100.0: with dim=100 it
// yields CellM=1.0 m, matching the 100 m chunk pitch and map spans.
const heightScale = 100.0

// maxBlocks is the Load.c chunk-count cap (0x186a0).
const maxBlocks = 0x186a0

// ErrNotTerrainChunk is reported when a lookup falls outside every loaded
// chunk (ORIG symbol navgrid.ErrNotTerrainChunk).
var ErrNotTerrainChunk = errors.New("navgrid: not a terrain chunk")

var (
	loadMu  sync.Mutex
	storeMu sync.Mutex
)

// --- format errors (mirror the fmt.Errorf branches in Load.c) ---

type navErr string

func (e navErr) Error() string { return string(e) }

func errShort() error          { return navErr("navg: short header") }
func errMagic() error          { return navErr("navg: bad magic (want TW2NAVGRID)") }
func errVersion(v uint32) error { return navErr("navg: unsupported version " + strconv.Itoa(int(v))) }
func errChunks(n int) error    { return navErr("navg: chunk count " + strconv.Itoa(n) + " too large") }
func errChunk(i int) error     { return navErr("navg: truncated chunk " + strconv.Itoa(i)) }
func errVerts(n int) error     { return navErr("navg: negative vertex count " + strconv.Itoa(n)) }
func errIdx(i int) error       { return navErr("navg: vertex index " + strconv.Itoa(i) + " >= dim*dim") }

// parseNavg decodes one .navg image per Load.c. It returns the header dim,
// CellM and the chunk grids keyed by (bx, by).
func parseNavg(b []byte) (dim int, cellM float64, grids map[[2]int]*Grid, err error) {
	if len(b) < 0x18 {
		return 0, 0, nil, errShort()
	}
	if binary.LittleEndian.Uint64(b[0:8]) != 0x524756414e325754 {
		return 0, 0, nil, errMagic()
	}
	if binary.LittleEndian.Uint32(b[8:12]) != 0x4449 {
		return 0, 0, nil, errMagic()
	}
	if v := binary.LittleEndian.Uint32(b[0xc:0x10]); v != 1 {
		return 0, 0, nil, errVersion(v)
	}
	nChunks := int(int32(binary.LittleEndian.Uint32(b[0x10:0x14])))
	if nChunks < 0 || nChunks > maxBlocks {
		return 0, 0, nil, errChunks(nChunks)
	}
	dim = int(int32(binary.LittleEndian.Uint32(b[0x14:0x18])))
	if dim <= 0 {
		return 0, 0, nil, errShort()
	}
	cellM = float64(dim) / heightScale
	grids = make(map[[2]int]*Grid, nChunks)
	off := 0x18
	for i := 0; i < nChunks; i++ {
		if off+0xc > len(b) {
			return dim, cellM, grids, errChunk(i)
		}
		bx := int(int32(binary.LittleEndian.Uint32(b[off : off+4])))
		by := int(int32(binary.LittleEndian.Uint32(b[off+4 : off+8])))
		n := int(int32(binary.LittleEndian.Uint32(b[off+8 : off+0xc])))
		off += 0xc
		if n < 0 {
			return dim, cellM, grids, errVerts(n)
		}
		end := off + (n+n*2)*2
		if end > len(b) {
			return dim, cellM, grids, errChunk(i)
		}
		g := NewGrid(bx, by, dim)
		for v := 0; v < n; v++ {
			idx := int(binary.LittleEndian.Uint16(b[off : off+2]))
			hMin := float64(int16(binary.LittleEndian.Uint16(b[off+2 : off+4]))) / heightScale
			hMax := float64(int16(binary.LittleEndian.Uint16(b[off+4 : off+6]))) / heightScale
			off += 6
			if idx >= dim*dim {
				return dim, cellM, grids, errIdx(idx)
			}
			g.Cells[idx] = Cell{MinY: hMin, MaxY: hMax}
			g.Tris = v + 1
		}
		off = end
		grids[[2]int{bx, by}] = g
	}
	return dim, cellM, grids, nil
}

// LoadFile parses a single .navg file, mirroring ORIG navgrid.Load(path).
func LoadFile(path string) (*Nav, error) {
	b, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	dim, cellM, grids, err := parseNavg(b)
	if err != nil {
		return nil, err
	}
	return &Nav{CellM: cellM, Dim: dim, grids: grids, LoadedN: 1}, nil
}

// navKeyFor maps a .navg file stem to its terrain key. The shipped stems are
// map short names; Load keys the Nav by file so lookups only need the grids.
func navKeyFor(name string) bool { return filepath.Ext(name) == ".navg" }

// loadTerrain scans dir (env TW2_NAV_DIR, else <TW2_ROOT|.>/data/nav) for
// .navg files and parses each, merging grids into one Nav. Bad files are
// skipped (the server must still boot with a partial terrain set).
func loadTerrain(dir string) *Nav {
	if dir == "" {
		dir = os.Getenv("TW2_NAV_DIR")
	}
	if dir == "" {
		dir = filepath.Join(dataRoot(), "data", "nav")
	}
	nav := &Nav{CellM: 1.0, grids: map[[2]int]*Grid{}}
	ents, err := os.ReadDir(dir)
	if err != nil {
		return nav
	}
	for _, e := range ents {
		if e.IsDir() || !navKeyFor(e.Name()) {
			continue
		}
		b, err := os.ReadFile(filepath.Join(dir, e.Name()))
		if err != nil {
			continue
		}
		dim, cellM, grids, err := parseNavg(b)
		if err != nil {
			continue
		}
		nav.Dim = dim
		nav.CellM = cellM
		nav.LoadedN++
		for k, g := range grids {
			nav.grids[k] = g
		}
	}
	return nav
}

// Load builds a Nav over every .navg under dir ("" -> env/default path).
func Load(dir string) *Nav {
	loadMu.Lock()
	defer loadMu.Unlock()
	return loadTerrain(dir)
}

func dataRoot() string {
	if r := os.Getenv("TW2_ROOT"); r != "" {
		return r
	}
	return "."
}

// chunkKey maps world x/z to the chunk key (floor division by chunk size).
func (s *Nav) chunkKey(x, z float64) [2]int {
	size := s.CellM * float64(s.Dim)
	if size <= 0 {
		size = 100
	}
	return [2]int{int(math.Floor(x / size)), int(math.Floor(z / size))}
}

// gridAt returns the grid covering world (x, z), or nil.
func (s *Nav) gridAt(x, z float64) *Grid {
	if s == nil {
		return nil
	}
	storeMu.Lock()
	g := s.grids[s.chunkKey(x, z)]
	storeMu.Unlock()
	return g
}
