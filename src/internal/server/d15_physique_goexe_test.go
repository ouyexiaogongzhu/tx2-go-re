package server

// PHYSIQUE_INFO 9B layout pin — golden-1222 world-entry byte order
// (capture/golden-session-1222/analysis/frames.json t=361.754 625B 0007
// bytes 221..230 = 09 02 01 00 00 80 3f 00 02; docs/fix-log-20261227-d7.md:10):
//
//	[school][sex][face][scale f32 LE @3:7][hair][hairColor]
//
// The earlier D15 pin (2026-12-20) asserted the d11x go.exe STORED value
// 09010000000000803f ([school][sex][face][hair][hairColor][scale @5:9]).
// That value is go.exe's verbatim copy of the client create tail, NOT the
// shape the client consumes at world entry: with chars stored in d11x order
// the 0007 tail put the 1.0 scale bytes at 227..230 instead of golden
// 225..228 (char13/15 vs golden 625B diff — bytes 226..229 only) and world
// entry stalled at 0%. Supersedes the D15 order; scale stays VERBATIM
// (1.0 = 0000803f, no clamp).
import (
	"encoding/hex"
	"testing"

	"tx2/internal/store"
)

func TestPhysiqueBlobGoldenOrder(t *testing.T) {
	// synthesized path (ParseCreateCharacter): sex 1, face 0, scale 1.0,
	// hair 0, hairColor 0, school 9 -> exactly the golden world-entry shape
	// (same bytes as the working old char id=11 / post-fix db id=13/15).
	_, physHex := buildCharCreateBlob(1, 0, 1.0, 0, 0, 9)
	if physHex != "0901000000803f0000" {
		t.Fatalf("buildCharCreateBlob physique = %s, want golden 0901000000803f0000", physHex)
	}
	b, err := hex.DecodeString(physHex)
	if err != nil || len(b) != 9 {
		t.Fatalf("decode physique: %v len=%d", err, len(b))
	}
	// scale f32 1.0 verbatim at [3:7]
	if b[3] != 0x00 || b[4] != 0x00 || b[5] != 0x80 || b[6] != 0x3f {
		t.Fatalf("scale bytes @3:7 = % x, want 00 00 80 3f", b[3:7])
	}
	if b[7] != 0x00 || b[8] != 0x00 {
		t.Fatalf("hair/hairColor @7:9 = % x, want 00 00", b[7:9])
	}
}

func TestPhysique0007TailGoldenShape(t *testing.T) {
	// The world-entry 0007 createCellPlayer tail carries the STORED physique
	// verbatim; its shared source is livePhysique9 (server_login.go). A
	// buildCharCreateBlob physique fed through it must come out golden-shaped
	// (09 01 00 00 00 80 3f 00 00 for sex=1 face=0 scale=1.0).
	_, physHex := buildCharCreateBlob(1, 0, 1.0, 0, 0, 9)
	e := &aoiEntry{PhysiqueHex: physHex, School: 9}
	got := livePhysique9(e)
	want := [9]byte{9, 1, 0, 0, 0x00, 0x80, 0x3f, 0, 0}
	if got != want {
		t.Fatalf("0007 tail physique9 = % x, want golden % x", got[:], want[:])
	}
}

func TestD15CharlistPhysiqueFallbackGoexe(t *testing.T) {
	// empty storage -> go.exe fresh-char physique (school 9, scale 1.0)
	got := charlistPhysiqueBytes(&store.Character{School: 9})
	want := [9]byte{9, 1, 0, 0, 0, 0x00, 0x00, 0x80, 0x3f}
	if got != want {
		t.Fatalf("charlistPhysiqueBytes fallback = % x, want % x", got, want)
	}
}
