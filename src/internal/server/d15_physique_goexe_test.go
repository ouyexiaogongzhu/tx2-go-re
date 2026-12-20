package server

// D15 (2026-12-20): go.exe physique byte-parity pins.
//
// Ground truth (183 /tmp/goexe-map1.log, go.exe live session d11x
// 18:27:50-18:28:00, client PLAYS a full world entry on these bytes):
//   - real client 0xC2 tail after name: 01 00 00 00 00 00 80 3f 00 ...
//   - go.exe tw2.db characters.physique(d11x) = '09010000000000803f'
//     = [school=09] + client tail[0:8] VERBATIM (scale 1.0 NOT clamped)
//   - go.exe world-entry 0007 体格 = 09010000000000803f verbatim
//
// The old 1.0→0.0 clamp (physique 090100000000000080) produced the only
// 2-byte delta in the clean 0007 diff vs go.exe (tail[24]/[25]: 80 3f vs
// 00 80). This test pins the corrected layout so it cannot regress.
import (
	"encoding/hex"
	"testing"

	"tx2/internal/store"
)

func TestD15BuildCharCreateBlobGoexeParity(t *testing.T) {
	// synthesized path (ParseCreateCharacter): school 9, sex 1, face 0,
	// hair 0, hairColor 0, scale 1.0 -> exactly the d11x stored bytes.
	_, physHex := buildCharCreateBlob(1, 0, 1.0, 0, 0, 9)
	if physHex != "09010000000000803f" {
		t.Fatalf("buildCharCreateBlob physique = %s, want go.exe d11x 09010000000000803f", physHex)
	}
	b, err := hex.DecodeString(physHex)
	if err != nil || len(b) != 9 {
		t.Fatalf("decode physique: %v len=%d", err, len(b))
	}
	// scale f32 1.0 verbatim at [5:9]
	if b[5] != 0x00 || b[6] != 0x00 || b[7] != 0x80 || b[8] != 0x3f {
		t.Fatalf("scale bytes @5:9 = % x, want 00 00 80 3f", b[5:9])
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
