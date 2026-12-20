package navgrid

import (
	"encoding/binary"
	"errors"
	"os"
	"path/filepath"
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
