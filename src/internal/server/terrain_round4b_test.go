package server

import (
	"math"
	"os"
	"testing"
)

// round-4B cross-check: Go terrainWDF decoder vs the real jl.wdf .cdata
// blobs (pk-7d546d43: Terrain1 ver 0x101, 28x28 poles, spacing 4.0).
// Skips when the client res tree is absent.
func TestTerrainWDFRealJLWDF(t *testing.T) {
	candidates := []string{
		os.Getenv("TW2_JL_WDF"),
		"/home/vincent/rea-work/tx2/client/res/universes/eg/jl.wdf",
		"/home/vincent/rea-work/tx2-go-re/data/res/universes/eg/jl.wdf",
	}
	var path string
	for _, c := range candidates {
		if c != "" {
			if _, err := os.Stat(c); err == nil {
				path = c
				break
			}
		}
	}
	if path == "" {
		t.Skip("jl.wdf not present")
	}
	w := openTerrainWDF(path)
	if w == nil {
		t.Fatalf("openTerrainWDF(%s) = nil", path)
	}
	if len(w.coord) == 0 {
		t.Fatal("empty coord table")
	}
	t.Logf("coord cells: %d", len(w.coord))

	// decode a spread of chunks and verify structure + interpolation sanity
	checked, decoded := 0, 0
	for key, ent := range w.coord {
		if checked >= 40 {
			break
		}
		checked++
		c, err := w.readChunk(key)
		if err != nil {
			t.Fatalf("readChunk(%v): %v", key, err)
		}
		if c == nil {
			continue
		}
		decoded++
		if ent.size < terrainMinEntrySize {
			t.Errorf("chunk %v size %d < min", key, ent.size)
		}
		nonzero := false
		for _, v := range c.h {
			if v != 0 {
				nonzero = true
				break
			}
		}
		if !nonzero {
			t.Errorf("chunk %v all-zero but returned", key)
		}
		// heightAt at chunk center must equal the bilinear of grid center
		cx, cz := key[0], key[1]
		wx, wz := float64(cx)*100+50, float64(cz)*100+50
		y := w.heightAt(wx, wz)
		// center of 26x26 sample grid: u=v=12.5 -> i0=12,i1=13,tx=tz=0.5
		h00, h10 := float64(c.h[12*26+12]), float64(c.h[12*26+13])
		h01, h11 := float64(c.h[13*26+12]), float64(c.h[13*26+13])
		want := (h00*0.5 + h10*0.5)*0.5 + (h01*0.5 + h11*0.5)*0.5
		if math.Abs(y-want) > 1e-3 {
			t.Errorf("heightAt(%v) = %v want %v", key, y, want)
		}
		// heightAt must stay within grid min/max (bilinear + clamp property)
		gmin, gmax := math.MaxFloat64, -math.MaxFloat64
		for _, v := range c.h {
			f := float64(v)
			if f < gmin {
				gmin = f
			}
			if f > gmax {
				gmax = f
			}
		}
		for _, pt := range [][2]float64{{float64(cx) * 100, float64(cz) * 100}, {float64(cx)*100 + 99.99, float64(cz)*100 + 99.99}} {
			yv := w.heightAt(pt[0], pt[1])
			if yv < gmin-1e-6 || yv > gmax+1e-6 {
				t.Errorf("heightAt%v = %v outside [%v,%v]", pt, yv, gmin, gmax)
			}
		}
	}
	if decoded == 0 {
		t.Fatal("no chunks decoded")
	}
	t.Logf("decoded %d/%d chunks", decoded, checked)

	// NaN/inf guards
	if y := w.heightAt(math.NaN(), 0); y != 0 {
		t.Errorf("NaN x -> %v want 0", y)
	}
	if y := w.heightAt(math.Inf(1), 0); y != 0 {
		t.Errorf("inf x -> %v want 0", y)
	}
}

// TestTerrainString2IDPort pins the hash against the independent python port
// (validated by 2,459 jl.wdf PFDW index hits, round-4B).
func TestTerrainString2IDPort(t *testing.T) {
	cases := []struct {
		in   string
		want uint32
	}{
		{"00000000o.cdata", 0xbde724ef},
		{"00000001o.cdata", 0xf842bc3e},
		{"00000002o.cdata", 0xd1f3cf12},
		{"", 0x514ff88f},
		// exports/chunk_key_map.json samples (jl): negative-grid uint16 wrap
		// and the %03xx%03xx\sep\ level-3 form with literal 'x'.
		{"0001fff5o.cdata", 0x43ec9b24}, // gz=-11 -> fff5
		{"001xfffx\\sep\\0014fff5o.cdata", 0xcbaf407f},
		{"ffexffex\\sep\\ffe1ffe7o.cdata", 0xcd61a747}, // (-31,-25)
		{"001x001x\\sep\\001c0010o.cdata", 0xbad63382}, // (28,16)
		{"00000000o.chunk", 0x846f79d1},
	}
	for _, c := range cases {
		if got := terrainString2ID(c.in); got != c.want {
			t.Errorf("terrainString2ID(%q) = %#x want %#x", c.in, got, c.want)
		}
	}
}

// TestTerrainChunkNamesChunkKeyMap pins terrainChunkNames against the
// independent chunk_key_map.json samples (jl): level-4 "%04x%04xo.cdata"
// and level-3 "%03xx%03xx\sep\%s" with the uint16 negative-grid wrap,
// matching ORIG terrainChunkNames @ 0xb50180 (unconditional two-candidate
// Sprintf pair, convT16 + (v>>4)&0xfff).
func TestTerrainChunkNamesChunkKeyMap(t *testing.T) {
	cases := []struct {
		gx, gz int
		n0, n1 string
	}{
		{0, 0, "00000000o.cdata", "000x000x\\sep\\00000000o.cdata"},
		{1, -11, "0001fff5o.cdata", "000xfffx\\sep\\0001fff5o.cdata"},
		{20, -11, "0014fff5o.cdata", "001xfffx\\sep\\0014fff5o.cdata"},
		{-31, -25, "ffe1ffe7o.cdata", "ffexffex\\sep\\ffe1ffe7o.cdata"},
		{28, 16, "001c0010o.cdata", "001x001x\\sep\\001c0010o.cdata"},
	}
	for _, c := range cases {
		names := terrainChunkNames(c.gx, c.gz)
		if names[0] != c.n0 || names[1] != c.n1 {
			t.Errorf("terrainChunkNames(%d,%d) = %q,%q want %q,%q",
				c.gx, c.gz, names[0], names[1], c.n0, c.n1)
		}
	}
}
