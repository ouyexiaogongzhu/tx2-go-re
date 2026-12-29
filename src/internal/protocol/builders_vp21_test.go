package protocol

// builders_vp21_test.go — lane 57 viewport-0x21-builders (2026-12-30).
//
// Byte-exact pin for BuildSpaceViewport (0x09 spaceViewportInfo, UNWIRED).
// Corpus state: golden (capture/golden session-v-*.json) / movecap.pcap /
// orig-play loopcap{,2}.pcap contain ZERO downlink 0x09 frames (ORIG
// tw2106serverc never sends it — scanned 2026-12-30, lane 57 report §1).
// Byte target is therefore the adjudicated 13B body (pk-dbaf4eac
// [spaceID][playerEID][vehicleID][viewport]; dial2 test_world_bundle.py pins
// the same bit shapes: space@1..5, eid@5..9) in the pk-9aade2be recorded
// envelope [00][09]+13B (15B total).
// 0x21 downlink: no corpus frame either — proposal only, no builder built
// (lane contract: corpus 優先，無幀唔硬編).

import (
	"encoding/binary"
	"encoding/hex"
	"testing"
)

func TestBuildSpaceViewportByteExact(t *testing.T) {
	// dial2 world-bundle capture values (test_world_bundle.py: space=1, eid=0x1a):
	// frame = 00 09 | 01 00 00 00 | 1a 00 00 00 | 00 00 00 00 | 00  (15B)
	f := BuildSpaceViewport(1, 0x1a, 0, 0, 0, 0)
	want := "0009" + "01000000" + "1a000000" + "00000000" + "00"
	if got := hex.EncodeToString(f); got != want {
		t.Fatalf("frame hex %s, want %s", got, want)
	}
	if len(f) != 15 {
		t.Fatalf("frame len %d, want 15 ([00][09]+13B)", len(f))
	}
	// body 13B layout: space@0 eid@4 vehicle@8 viewport-key@12
	// (client func_48dbe0 reads 12B [a][b=entityID][c]; 13th byte -> [esi+0x2a74])
	if binary.LittleEndian.Uint32(f[2:6]) != 1 {
		t.Fatalf("spaceID@body[0]=%d", binary.LittleEndian.Uint32(f[2:6]))
	}
	if binary.LittleEndian.Uint32(f[6:10]) != 0x1a {
		t.Fatalf("playerEID@body[4]=%d", binary.LittleEndian.Uint32(f[6:10]))
	}
	if binary.LittleEndian.Uint32(f[10:14]) != 0 {
		t.Fatalf("vehicleID@body[8]=%d", binary.LittleEndian.Uint32(f[10:14]))
	}
	if f[14] != 0 {
		t.Fatalf("viewport key@body[12]=%d", f[14])
	}
}

func TestBuildSpaceViewportNonZeroViewportKey(t *testing.T) {
	// b!=0 add/update path carries a non-zero viewport key in the 13th byte
	// (client handler: b==0 remove / b!=0 add; key consumed by 0x48ddd0).
	f := BuildSpaceViewport(3, 9, 0, 5, 0, 0)
	if len(f) != 15 || f[0] != 0x00 || f[1] != 0x09 {
		t.Fatalf("envelope % x", f)
	}
	if f[14] != 5 {
		t.Fatalf("viewport key byte %d, want 5", f[14])
	}
	if binary.LittleEndian.Uint32(f[10:14]) != 0 {
		t.Fatalf("vehicleID %d, want 0", binary.LittleEndian.Uint32(f[10:14]))
	}
}
