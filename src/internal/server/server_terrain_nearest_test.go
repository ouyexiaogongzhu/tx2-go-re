package server

import (
	"encoding/binary"
	"math"
	"os"
	"path/filepath"
	"testing"

	"tx2/internal/navgrid"
)

// terrainSynthNavg builds a minimal .navg image: one chunk (0,0) dim 100,
// one record — cell idx 507 (lx=7, lz=5) slab 1.0..2.0 m.
func terrainSynthNavg(t *testing.T) *navgrid.Nav {
	t.Helper()
	b := make([]byte, 0x18)
	copy(b, "TW2NAVGRID\000")
	binary.LittleEndian.PutUint32(b[0xc:], 1)  // version
	binary.LittleEndian.PutUint32(b[0x10:], 1) // blocks
	binary.LittleEndian.PutUint32(b[0x14:], 100)
	blk := make([]byte, 12+6)
	binary.LittleEndian.PutUint32(blk[0:], 0) // bx
	binary.LittleEndian.PutUint32(blk[4:], 0) // by
	binary.LittleEndian.PutUint32(blk[8:], 1) // n
	binary.LittleEndian.PutUint16(blk[12:], 507)
	binary.LittleEndian.PutUint16(blk[14:], 100) // 1.0 m
	binary.LittleEndian.PutUint16(blk[16:], 200) // 2.0 m
	b = append(b, blk...)
	dir := t.TempDir()
	if err := os.WriteFile(filepath.Join(dir, "t3.navg"), b, 0o644); err != nil {
		t.Fatal(err)
	}
	nav, err := navgrid.LoadFile(filepath.Join(dir, "t3.navg"))
	if err != nil {
		t.Fatalf("LoadFile: %v", err)
	}
	return nav
}

// TestTerrainNearestNavgrid: task ③ terrain 對接 — terrainYAtSrc falls back
// to the navgrid height field (terrainNearest @ 0xb4f780 semantics: nearest
// standable point + direction, 6 m R597 bound) when no WDF covers the space.
func TestTerrainNearestNavgrid(t *testing.T) {
	nav := terrainSynthNavg(t)
	SetTerrainNav(nav)
	t.Cleanup(func() { SetTerrainNav(nil) })

	const space = 987654 // unregistered: terrainOpenWDF -> nil -> 0 height

	// query inside the modelled cell (7,5) centre: standable at feet y=2.0,
	// returns the cell top.
	if y := terrainYAtSrc(space, 7.5, 5.5); y != 2.0 {
		t.Fatalf("terrainYAtSrc(7.5,5.5)=%v, want 2.0 (navgrid cell top)", y)
	}
	// query on unmodelled open ground within the loaded chunk: height 0
	// cell, still a hit (open ground is walkable).
	if y := terrainYAtSrc(space, 3.5, 3.5); y != 0 {
		t.Fatalf("terrainYAtSrc(3.5,3.5)=%v, want 0 (open cell hit)", y)
	}
	// direction: query offset from the standable cell centre
	hit, ok := terrainNearestAt(7.9, 5.5, 2.0)
	if !ok {
		t.Fatal("terrainNearestAt(7.9,5.5) not found")
	}
	if hit.Dist <= 0 || math.Abs(math.Hypot(hit.DX, hit.DZ)-1) > 1e-9 {
		t.Fatalf("hit %+v: dist/direction wrong", hit)
	}
	if hit.Y != 2.0 || math.Abs(hit.X-7.5) > 1e-9 || math.Abs(hit.Z-5.5) > 1e-9 {
		t.Fatalf("hit %+v: want cell (7,5) centre top 2.0", hit)
	}
	// far outside any loaded chunk: no hit -> falls through to 0
	if y := terrainYAtSrc(space, 5000.5, 5000.5); y != 0 {
		t.Fatalf("terrainYAtSrc(far)=%v, want 0 (outside every chunk)", y)
	}

	// registered points still win when the height field has no hit:
	SetTerrainNav(nil)
	RegisterTerrainPoints(space, []terrainPt{{X: 5020, Y: 9.5, Z: 5020}})
	t.Cleanup(func() { RegisterTerrainPoints(space, nil) })
	if y := terrainYAtSrc(space, 5020.5, 5020.5); y != 9.5 {
		t.Fatalf("terrainYAtSrc registered-points fallback=%v, want 9.5", y)
	}
}
