package protocol

import (
	"encoding/binary"
	"encoding/hex"
	"math"
	"strings"
	"testing"
)

// G1: golden CCP 0007 frame from the original server (vm-orig capture,
// frames.hex #013, len=621). Field decode verified 2026-12-16:
//
//	body = [u32 spaceID=1][u32 0][6×f32 pos/vals (100,0,100,0,0,0)]
//	       [attr blob 155B][u8 namelen=8]["SeedChar"][tail 421B]
//
// attr blob (155B) layout — compact original-cellapp format, runs are
// [u8 cnt][00 00 00][u32 LE × cnt]:
//
//	@0   FIX 2B  00 46            (u16 0x4600 marker)
//	@2   RUN 2   [0x02ec0000, 0x08e80000]  (u16: 0,748,0,2280 — vitals)
//	@14  FIX 2B  00 00
//	@16  RUN 2   [0,0]
//	@28  FIX 5B  00 00 00 80 3f   (f32 1.0)
//	@33  RUN 3   [0x320153, 0x30000, 0]    (u16: 339,50,0,3,0,0)
//	@49  RUN 0   (empty)
//	@53  RUN 6   u16 pairs (5,5)(10,7)(7,10)(3,0)(15,11)(2,8) — skill rows
//	@81  FIX 4B  00 00 0a 00
//	@85  RUN 10  mostly zero, 3@u16[5], 24@u16[10]
//	@129 RUN 0 ×3
//	@141 FIX 1B  ff
//	@142 RUN 0 ×3
//	@154 FIX 1B  00
//
// tail 421B: zeros + 01 01 00 803f + c8 00 01 + 0a×13 + 62 00000034
// 01000003 009866bf08 2201 + python-marshalled skill/effect blobs
// (5d71 284b004b00 2e patterns = pickle list-of-tuples).
//
// The Go builder (zword tw2106serverc layout) differs: 78-row base padded
// to the invariant target (baseLen 4+0x19b + Σruns − 0x14) with runs
// appended after the row table. G1 fix: runs were computed but never
// embedded (567B all-zero blob); now embedded in zword order
// r1,r2,es,pyEs,skill,soul.

const goldenCCPHex = "0007026901000000000000000000c842000000000000c8420000000000000000000000000046020000000000ec020000e8080000020000000000000000000000000000803f030000005301320000000300000000000000000006000000050005000a00070007000a00030000000f000b000200080000000a000a00000000000000000000000000030000000000000000001800000000000000000000000000000000000000000000000000000000000000ff00000000000000000000000000085365656443686172000000000000000000000000000000000000010100803f000000000000000000c8000100000000000000000000000000000000000000000000000000000000000000000000000000010a000a000a000a000a000a000a000a000a000a000a000a000a00620000003401000003009866bf08220100000000000002000000000000000000000000020000000580024b002e0580024b002e00000000000000000680027d71002e000000000000000000000680027d71002e0000000000000000000000000680027d71002e00000000000000000000000000000000060000001a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e0680027d71002e04000000000000000000000000000000000000000000000000000000000000"

func TestGoldenCCPDecode(t *testing.T) {
	raw, err := hex.DecodeString(goldenCCPHex)
	if err != nil {
		t.Fatal(err)
	}
	if len(raw) != 621 {
		t.Fatalf("golden len %d want 621", len(raw))
	}
	body := raw[4:]
	if body[0] != 1 || body[1] != 0 || body[2] != 0 || body[3] != 0 {
		t.Fatalf("spaceID/zero mismatch: %x", body[:4])
	}
	// 6×f32 pos
	pos := [6]float32{}
	for i := range pos {
		pos[i] = math.Float32frombits(binary.LittleEndian.Uint32(body[8+4*i:]))
	}
	if pos[0] != 100 || pos[2] != 100 || pos[1] != 0 {
		t.Fatalf("pos mismatch: %v", pos)
	}
	si := strings.Index(string(body), "SeedChar")
	if si != 188 {
		t.Fatalf("SeedChar at %d want 188", si)
	}
	if body[si-1] != 8 {
		t.Fatalf("namelen %d want 8", body[si-1])
	}
	attr := body[32 : si-1]
	if len(attr) != 155 {
		t.Fatalf("attr blob %d want 155", len(attr))
	}
	// fixed marker u16 0x4600 LE = 00 46
	if attr[0] != 0x00 || attr[1] != 0x46 {
		t.Fatalf("attr marker %x want 0046", attr[:2])
	}
	// run @2 cnt=2: u32s 0x02ec0000, 0x08e80000
	if attr[2] != 2 || attr[3] != 0 || attr[4] != 0 || attr[5] != 0 {
		t.Fatalf("run A header %x", attr[2:6])
	}
	v1 := binary.LittleEndian.Uint32(attr[6:10])
	v2 := binary.LittleEndian.Uint32(attr[10:14])
	if v1 != 0x02ec0000 || v2 != 0x08e80000 {
		t.Fatalf("run A vals %x %x", v1, v2)
	}
	// f32 1.0 @28..33 (00 00 00 80 3f → bytes 28=00,29=00,30=00,31=80,32=3f)
	if attr[28] != 0x00 || attr[31] != 0x80 || attr[32] != 0x3f {
		t.Fatalf("f32 1.0 marker %x", attr[28:33])
	}
	// run @33 cnt=3
	if attr[33] != 3 {
		t.Fatalf("run C cnt %d want 3", attr[33])
	}
	// run @53 cnt=6 skill rows: u16 pairs (5,5)(10,7)(7,10)(3,0)(15,11)(2,8)
	if attr[53] != 6 {
		t.Fatalf("run F cnt %d want 6", attr[53])
	}
	sk := attr[57:57+12]
	wantSK := []byte{5, 0, 5, 0, 10, 0, 7, 0, 7, 0, 10, 0}
	for i := range wantSK {
		if sk[i] != wantSK[i] {
			t.Fatalf("skill row byte %d: %x want %x", i, sk, wantSK)
		}
	}
	// run @85 cnt=10
	if attr[85] != 10 {
		t.Fatalf("run G cnt %d want 10", attr[85])
	}
	// ff marker @141
	if attr[141] != 0xff {
		t.Fatalf("ff marker @141: %x", attr[141])
	}
	// tail: python pickle list markers present
	tail := body[si+8:]
	if len(tail) != 421 {
		t.Fatalf("tail %d want 421", len(tail))
	}
	if !strings.Contains(hex.EncodeToString(tail), "5d7101284b004b0065") {
		t.Fatal("tail missing pickle skill tuples")
	}
}

// TestBuildCellPlayerAttrStreamRunsEmbedded: G1 fix — runs must be present
// in the output (previously the blob was all zeros).
func TestBuildCellPlayerAttrStreamRunsEmbedded(t *testing.T) {
	vals1 := []uint32{1, 100, 100}
	vals2 := []uint32{12, 12, 11, 9, 9, 9, 0, 100}
	out := BuildCellPlayerAttrStream(nil, vals1, vals2)
	// r1 run header [3][0][0][0] + lv=1
	found := false
	for i := 0; i+8 <= len(out); i++ {
		if out[i] == 3 && out[i+1] == 0 && out[i+2] == 0 && out[i+3] == 0 &&
			binary.LittleEndian.Uint32(out[i+4:]) == 1 &&
			binary.LittleEndian.Uint32(out[i+8:]) == 100 {
			found = true
			break
		}
	}
	if !found {
		t.Fatal("vals1 run {3}[1,100,100] not embedded")
	}
	// r2 run header [8]
	found2 := false
	for i := 0; i+4 <= len(out); i++ {
		if out[i] == 8 && out[i+1] == 0 && out[i+2] == 0 && out[i+3] == 0 &&
			binary.LittleEndian.Uint32(out[i+4:]) == 12 {
			found2 = true
			break
		}
	}
	if !found2 {
		t.Fatal("vals2 run {8}[12,...] not embedded")
	}
	// es/pyEs pickle empty lists 80 02 5d 71 2e
	if !strings.Contains(hex.EncodeToString(out), "80025d712e") {
		t.Fatal("es/pyEs pickle runs missing")
	}
	// soul run u32 0
	tail := out[len(out)-4:]
	if binary.LittleEndian.Uint32(tail) != 0 {
		t.Fatal("soul run missing at tail")
	}
}