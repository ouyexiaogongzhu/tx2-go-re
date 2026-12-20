package navgrid

import (
	"encoding/binary"
	"errors"
	"math"
	"os"
	"path/filepath"
	"sort"
	"testing"
)

// navData returns the raw bytes of a shipped .navg file (repo data/nav),
// skipping the test when the terrain pack is not present.
func navData(t *testing.T, name string) []byte {
	t.Helper()
	b, err := os.ReadFile(filepath.Join("..", "..", "..", "data", "nav", name))
	if err != nil {
		t.Skipf("terrain pack not present: %v", err)
	}
	return b
}

// TestParseNavgHeaderGolden locks the .navg header + first-record decode of
// the shipped files (format per pk-1742fd41, refined with Load.c 0x93c320:
// heights are i16 centimetres / 100).
func TestParseNavgHeaderGolden(t *testing.T) {
	// jn.navg: 590 blocks; first block (-1,-1) n=45, first record
	// idx=0x1001 h=0x0a3f (2623 cm) both floors.
	dim, cellM, grids, err := parseNavg(navData(t, "jn.navg"))
	if err != nil {
		t.Fatalf("jn: %v", err)
	}
	if dim != 100 || cellM != 1.0 {
		t.Fatalf("jn header: dim=%d cellM=%v, want 100 / 1.0", dim, cellM)
	}
	if len(grids) != 590 {
		t.Fatalf("jn grids=%d, want 590", len(grids))
	}
	g := grids[[2]int{-1, -1}]
	if g == nil || g.Tris != 45 {
		t.Fatalf("jn block (-1,-1): %+v, want 45 records", g)
	}
	c, err := g.At(0x1001%100, 0x1001/100)
	if err != nil || c != (Cell{MinY: 26.23, MaxY: 26.23}) {
		t.Fatalf("jn cell 0x1001: %+v err=%v, want {26.23 26.23}", c, err)
	}

	// hq.navg: 48 blocks; first block (-5,-2) n=100, first record
	// idx=0x13eb h=0xf9c5 (-1563 cm).
	dim, cellM, grids, err = parseNavg(navData(t, "hq.navg"))
	if err != nil {
		t.Fatalf("hq: %v", err)
	}
	if len(grids) != 48 || dim != 100 {
		t.Fatalf("hq: dim=%d grids=%d, want 100 / 48", dim, len(grids))
	}
	g = grids[[2]int{-5, -2}]
	if g == nil || g.Tris != 100 {
		t.Fatalf("hq block (-5,-2): want 100 records")
	}
	if c, _ := g.At(0x13eb%100, 0x13eb/100); c != (Cell{MinY: -15.95, MaxY: -15.95}) {
		t.Fatalf("hq cell 0x13eb: %+v, want {-15.95 -15.95}", c)
	}

	// tl.navg: header only (0 blocks) — pure header, no error.
	dim, _, grids, err = parseNavg(navData(t, "tl.navg"))
	if err != nil || dim != 100 || len(grids) != 0 {
		t.Fatalf("tl: err=%v dim=%d grids=%d, want nil / 100 / 0", err, dim, len(grids))
	}
}

// TestParseNavg320Sentinel: several maps cap obstacle cells at +32000 (320 m).
func TestParseNavg320Sentinel(t *testing.T) {
	_, _, grids, err := parseNavg(navData(t, "bs.navg"))
	if err != nil {
		t.Fatalf("bs: %v", err)
	}
	found := false
	for _, g := range grids {
		for _, c := range g.Cells {
			if c.MaxY == 320.0 {
				found = true
			}
		}
	}
	if !found {
		t.Fatal("bs: no 32000-cm (320 m) sentinel cell found")
	}
}

// TestParseNavgErrors mirrors the Load.c error branches.
func TestParseNavgErrors(t *testing.T) {
	hdr := make([]byte, 0x18)
	copy(hdr, "TW2NAVGRID\000")
	binary.LittleEndian.PutUint32(hdr[0xc:], 1)
	binary.LittleEndian.PutUint32(hdr[0x10:], 0)
	binary.LittleEndian.PutUint32(hdr[0x14:], 100)

	badMagic := append([]byte(nil), hdr...)
	badMagic[0] = 'X'
	badVer := append([]byte(nil), hdr...)
	binary.LittleEndian.PutUint32(badVer[0xc:], 2)
	badBlocks := append([]byte(nil), hdr...)
	binary.LittleEndian.PutUint32(badBlocks[0x10:], maxBlocks+1)
	trunc := append(append([]byte(nil), hdr...), make([]byte, 8)...) // block hdr cut
	binary.LittleEndian.PutUint32(trunc[0x10:], 1)

	cases := []struct {
		name string
		in   []byte
		want error
	}{
		{"short", hdr[:4], errShort()},
		{"magic", badMagic, errMagic()},
		{"version", badVer, errVersion(2)},
		{"blocks", badBlocks, errChunks(maxBlocks + 1)},
		{"truncated", trunc, errChunk(0)},
	}
	for _, tc := range cases {
		if _, _, _, err := parseNavg(tc.in); !errors.Is(err, tc.want) && err != tc.want {
			t.Errorf("%s: err=%v, want %v", tc.name, err, tc.want)
		}
	}

	// bad vertex index: one block with idx >= dim*dim
	badIdx := append(append([]byte(nil), hdr...), 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0x10, 0x27, 0, 0, 0, 0)
	binary.LittleEndian.PutUint32(badIdx[0x10:], 1)
	if _, _, _, err := parseNavg(badIdx); err != errIdx(0x2710) {
		t.Errorf("badIdx: err=%v, want %v", err, errIdx(0x2710))
	}
}

// TestNewGridAt covers the ORIG NewGrid/Grid.At symbol pair.
func TestNewGridAt(t *testing.T) {
	g := NewGrid(3, -1, 100)
	if len(g.Cells) != 10000 {
		t.Fatalf("NewGrid cells=%d, want 10000", len(g.Cells))
	}
	if c, err := g.At(0, 0); err != nil || c != (Cell{}) {
		t.Fatalf("At origin: %+v %v", c, err)
	}
	if _, err := g.At(100, 0); !errors.Is(err, ErrNotTerrainChunk) {
		t.Fatalf("At(100,0) err=%v, want ErrNotTerrainChunk", err)
	}
	var nilGrid *Grid
	if _, err := nilGrid.At(0, 0); !errors.Is(err, ErrNotTerrainChunk) {
		t.Fatalf("nil At err=%v, want ErrNotTerrainChunk", err)
	}
}

// TestOccupiedBlockedSynthetic pins the inferred query semantics.
func TestOccupiedBlockedSynthetic(t *testing.T) {
	g := NewGrid(0, 0, 100)
	g.Cells[7*100+5] = Cell{MinY: 1.0, MaxY: 2.5}
	nav := &Nav{CellM: 1.0, Dim: 100, grids: map[[2]int]*Grid{{0, 0}: g}}

	if h, ok := nav.Occupied(5.5, 7.9); !ok || h != 2.5 {
		t.Fatalf("Occupied(5.5,7.9)=%v,%v, want 2.5,true", h, ok)
	}
	if h, ok := nav.HeightAt(5.5, 7.9); !ok || h != 1.0 {
		t.Fatalf("HeightAt(5.5,7.9)=%v,%v, want 1.0,true", h, ok)
	}
	// negative world coords land in chunk (0,0) only via floor division —
	// here chunk (-1,-1) is absent:
	if _, ok := nav.Occupied(-0.5, -0.5); ok {
		t.Fatal("Occupied(-0.5,-0.5) occupied, want false")
	}
	// inside the slab -> blocked (R597 re-seat)
	if !nav.Blocked(5.2, 1.5, 7.1) {
		t.Fatal("Blocked inside slab = false, want true")
	}
	if nav.Blocked(5.2, 3.0, 7.1) {
		t.Fatal("Blocked above slab top = true, want false")
	}
	if nav.Blocked(5.2, 0.5, 7.1) {
		t.Fatal("Blocked below slab base = true, want false")
	}
	if nav.Blocked(50.2, 1.5, 7.1) {
		t.Fatal("Blocked on unmodelled cell = true, want false")
	}
}

// TestLoadFileGolden: ORIG Load(path) over the shipped jn.navg.
func TestLoadFileGolden(t *testing.T) {
	p := filepath.Join("..", "..", "..", "data", "nav", "jn.navg")
	if _, err := os.Stat(p); err != nil {
		t.Skip("terrain pack not present")
	}
	nav, err := LoadFile(p)
	if err != nil {
		t.Fatalf("LoadFile: %v", err)
	}
	if nav.Dim != 100 || nav.CellM != 1.0 || nav.LoadedN != 1 {
		t.Fatalf("nav header: Dim=%d CellM=%v LoadedN=%d", nav.Dim, nav.CellM, nav.LoadedN)
	}
	if len(nav.grids) != 590 {
		t.Fatalf("grids=%d, want 590", len(nav.grids))
	}
}

// TestLoadDirSynthetic: Load("") honours TW2_NAV_DIR and merges files.
func TestLoadDirSynthetic(t *testing.T) {
	dir := t.TempDir()
	b := make([]byte, 0x18)
	copy(b, "TW2NAVGRID\000")
	binary.LittleEndian.PutUint32(b[0xc:], 1)
	binary.LittleEndian.PutUint32(b[0x10:], 1)
	binary.LittleEndian.PutUint32(b[0x14:], 100)
	blk := make([]byte, 12+6)
	binary.LittleEndian.PutUint32(blk[0:], 2)  // bx
	binary.LittleEndian.PutUint32(blk[4:], 3)  // by
	binary.LittleEndian.PutUint32(blk[8:], 1)  // n
	binary.LittleEndian.PutUint16(blk[12:], 105)
	binary.LittleEndian.PutUint16(blk[14:], 250)  // 2.5 m
	binary.LittleEndian.PutUint16(blk[16:], 300)  // 3.0 m
	b = append(b, blk...)
	if err := os.WriteFile(filepath.Join(dir, "xx.navg"), b, 0o644); err != nil {
		t.Fatal(err)
	}
	t.Setenv("TW2_NAV_DIR", dir)
	nav := Load("")
	if nav.LoadedN != 1 || nav.Dim != 100 {
		t.Fatalf("LoadedN=%d Dim=%d, want 1 / 100", nav.LoadedN, nav.Dim)
	}
	if h, ok := nav.Occupied(205.5, 301.9); !ok || h != 3.0 {
		t.Fatalf("Occupied(205.5,301.9)=%v,%v, want 3.0,true (chunk (2,3) idx 105 = lz=1,lx=5)", h, ok)
	}
	if !nav.Blocked(205.5, 2.7, 301.9) {
		t.Fatal("Blocked(205.5,2.7,301.9)=false, want true")
	}
}

// nearestBrute is the independent oracle for Nearest: exhaustive window scan
// around the query in the same deterministic order (z-outer, x-inner,
// strict <), standable = cell exists via Grid.At and feet y not swallowed.
func nearestBrute(nav *Nav, x, z, y, maxR float64) (NearHit, bool) {
	maxCells := int(math.Ceil(maxR / nav.CellM))
	best := NearHit{}
	bestD2 := math.MaxFloat64
	found := false
	for dz := -maxCells; dz <= maxCells; dz++ {
		for dx := -maxCells; dx <= maxCells; dx++ {
			cx := (math.Floor(x/nav.CellM) + float64(dx) + 0.5) * nav.CellM
			cz := (math.Floor(z/nav.CellM) + float64(dz) + 0.5) * nav.CellM
			d2 := (cx-x)*(cx-x) + (cz-z)*(cz-z)
			if d2 > maxR*maxR || d2 >= bestD2 {
				continue
			}
			g := nav.gridAt(cx, cz)
			if g == nil {
				continue
			}
			c, err := g.At(int(math.Floor(cx/nav.CellM))-g.A*g.Dim,
				int(math.Floor(cz/nav.CellM))-g.B*g.Dim)
			if err != nil || nav.Blocked(cx, y, cz) {
				continue
			}
			bestD2 = d2
			best = NearHit{X: cx, Y: c.MaxY, Z: cz, Dist: math.Sqrt(d2)}
			if best.Dist > 0 {
				best.DX = (cx - x) / best.Dist
				best.DZ = (cz - z) / best.Dist
			}
			found = true
		}
	}
	return best, found
}

// TestNearestJnSampling: task ③ terrain 對接 — height-field nearest point +
// direction (terrainNearest @ 0xb4f780 semantics) sampled against the real
// jn.navg and cross-checked with the brute-force oracle. Skips when the
// terrain pack is absent.
func TestNearestJnSampling(t *testing.T) {
	p := filepath.Join("..", "..", "..", "data", "nav", "jn.navg")
	if _, err := os.Stat(p); err != nil {
		t.Skip("terrain pack not present")
	}
	nav, err := LoadFile(p)
	if err != nil {
		t.Fatalf("LoadFile(jn): %v", err)
	}
	const maxR = 6.0
	// deterministic sample: sorted chunk keys, first 4 chunks, first 10
	// recorded (non-default) cells each, query at the cell centre.
	keys := make([][2]int, 0, len(nav.grids))
	for k := range nav.grids {
		keys = append(keys, k)
	}
	sort.Slice(keys, func(i, j int) bool {
		if keys[i][0] != keys[j][0] {
			return keys[i][0] < keys[j][0]
		}
		return keys[i][1] < keys[j][1]
	})
	sampled := 0
	for _, k := range keys {
		if sampled >= 40 {
			break
		}
		g := nav.grids[k]
		n := 0
		for idx := 0; idx < len(g.Cells) && n < 10; idx++ {
			if g.Cells[idx] == (Cell{}) {
				continue
			}
			wx := (float64(g.A*g.Dim + idx%g.Dim) + 0.5) * nav.CellM
			wz := (float64(g.B*g.Dim + idx/g.Dim) + 0.5) * nav.CellM
			got, ok := nav.Nearest(wx, wz, 0, maxR)
			want, wok := nearestBrute(nav, wx, wz, 0, maxR)
			if ok != wok {
				t.Fatalf("jn (%v) cell idx %d @(%v,%v): ok=%v, want %v", k, idx, wx, wz, ok, wok)
			}
			if wok {
				if math.Abs(got.X-want.X) > 1e-9 || math.Abs(got.Z-want.Z) > 1e-9 ||
					math.Abs(got.Y-want.Y) > 1e-9 || math.Abs(got.Dist-want.Dist) > 1e-9 {
					t.Fatalf("jn (%v) cell idx %d @(%v,%v): got %+v, want %+v", k, idx, wx, wz, got, want)
				}
				if got.Dist > 1e-9 && math.Abs(math.Hypot(got.DX, got.DZ)-1) > 1e-9 {
					t.Fatalf("jn (%v) cell idx %d: direction not unit: %+v", k, idx, got)
				}
			}
			n++
			sampled++
		}
	}
	if sampled < 20 {
		t.Fatalf("jn sampling too thin: %d samples", sampled)
	}
	t.Logf("jn.navg nearest sampling: %d cells cross-checked vs brute force", sampled)
}

// TestNearestSyntheticBlocked: a feet-y straddled cell is blocked, so the
// nearest standable point is a neighbouring cell (R597 re-seat) and the
// returned direction points at it; shrinking the radius below the hop
// distance must find nothing. Uses the 105/2.5/3.0 synthetic layout.
func TestNearestSyntheticBlocked(t *testing.T) {
	g := NewGrid(2, 3, 100)
	g.Cells[105] = Cell{MinY: 2.5, MaxY: 3.0} // world (205,301) cell
	nav := &Nav{CellM: 1.0, Dim: 100, grids: map[[2]int]*Grid{{2, 3}: g}}

	// query at a straddled height inside the model: the cell is blocked
	if !nav.Blocked(205.5, 2.7, 301.5) {
		t.Fatal("precondition: cell should be blocked at y=2.7")
	}
	hit, ok := nav.Nearest(205.5, 301.5, 2.7, 2.0)
	if !ok {
		t.Fatal("Nearest blocked centre: no hit within 2 m, want a neighbour")
	}
	if hit.Dist <= 0 || hit.Dist > 2.0+1e-9 {
		t.Fatalf("hit dist=%v, want (0,2]", hit.Dist)
	}
	if math.Abs(math.Hypot(hit.DX, hit.DZ)-1) > 1e-9 {
		t.Fatalf("direction not unit: %+v", hit)
	}
	if hit.Y != 3.0 && hit.Y != 0 {
		t.Fatalf("hit Y=%v, want cell top 3.0 or open 0", hit.Y)
	}
	// radius smaller than the hop: nothing standable reachable
	if _, ok := nav.Nearest(205.5, 301.5, 2.7, 0.4); ok {
		t.Fatal("Nearest with maxR=0.4 found a hit, want none (cell itself blocked)")
	}
	// query standing on top: the cell itself is standable at distance 0
	if hit, ok := nav.Nearest(205.5, 301.5, 3.0, 1.0); !ok || hit.Dist != 0 || hit.Y != 3.0 {
		t.Fatalf("Nearest on top: %+v ok=%v, want dist 0 Y 3.0", hit, ok)
	}
}
