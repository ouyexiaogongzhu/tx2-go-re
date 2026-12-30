package server

// tailprog_exp_test.go — lane #37 tailprog-exp-fix (pk-90e244f5 #35):
// ORIG 0007 tail @109..112 = LE32 cumulative exp（3/3 capture exact-hit）。
// 鎖三件事：
//  1. tailProgWithExp blob shape：exp 落 @109..112（TailProg[2:6]）、
//     fallback 常數 u32 2 @121..124/@134..137、其餘 zero；
//  2. orig155 0007 幀 @109..112 跟累計 exp 走（中途 exp=80 fixture，
//     非 threshold、非 local-exp——#35 驗收建議）；
//  3. exp=0 時 blob 與 zero-TailProg fallback shape 逐位元組相同
//     （golden parity 不受影響）。

import (
	"bytes"
	"encoding/binary"
	"testing"

	"tx2/internal/protocol"
)

func TestTailProgWithExpShape(t *testing.T) {
	tp := tailProgWithExp(80)
	wantExp := []byte{0x50, 0x00, 0x00, 0x00} // LE32(80)
	if !bytes.Equal(tp[2:6], wantExp) {
		t.Fatalf("TailProg[2:6] = % x want % x (LE32 cumulative exp 80)", tp[2:6], wantExp)
	}
	if got := binary.LittleEndian.Uint32(tp[14:18]); got != 2 {
		t.Fatalf("TailProg[14:18] (@121..124) = %d want 2 (fallback constant)", got)
	}
	if got := binary.LittleEndian.Uint32(tp[27:31]); got != 2 {
		t.Fatalf("TailProg[27:31] (@134..137) = %d want 2 (fallback constant)", got)
	}
	for i, b := range tp {
		if (i < 2 || (i >= 6 && i < 14) || i >= 31-9 && i < 27) && b != 0 {
			t.Fatalf("TailProg[%d] = %#x want 0 (UNKNOWN fields stay zero, #35)", i, b)
		}
	}
	// golden SeedChar lv70 capture @109..112 = 98 66 bf 08 (exp 146,761,368)
	golden := tailProgWithExp(146761368)
	if !bytes.Equal(golden[2:6], []byte{0x98, 0x66, 0xbf, 0x08}) {
		t.Fatalf("TailProg[2:6] golden lv70 = % x want 9866bf08", golden[2:6])
	}
}

func build0007BodyWithExp(t *testing.T, exp int) []byte {
	t.Helper()
	ch := protocol.CCPChar{
		SpaceID: 1, Pos: [6]float32{1577.45, -0.37, -289, 0, 0, 0},
		Level: 20, School: 9, HP: 500, SP: 800,
		Name:     mustGBK(t, "d0a1c2b7"), // 小鹽 2-char GBK
		TailProg: tailProgWithExp(exp),
	}
	return protocol.BuildCellPlayerFrame(protocol.CCPOrig155, ch)
}

func Test0007TailExpFollowsLiveExp(t *testing.T) {
	body := build0007BodyWithExp(t, 80)
	// tail 起：32B header＋155B attr blob＋1B name 長＋name
	nl := int(body[32+155])
	ts := 32 + 155 + 1 + nl
	if len(body)-ts != 421 {
		t.Fatalf("tail width = %d want 421", len(body)-ts)
	}
	tail := body[ts:]
	if got := binary.LittleEndian.Uint32(tail[109:113]); got != 80 {
		t.Fatalf("tail @109..112 exp = %d want 80 (cumulative, not local)", got)
	}
	if !bytes.Equal(tail[109:113], []byte{0x50, 0x00, 0x00, 0x00}) {
		t.Fatalf("tail @109..112 bytes = % x want 50 00 00 00", tail[109:113])
	}
	// fallback 常數不動
	if got := binary.LittleEndian.Uint32(tail[121:125]); got != 2 {
		t.Fatalf("tail @121..124 = %d want 2", got)
	}
	if got := binary.LittleEndian.Uint32(tail[134:138]); got != 2 {
		t.Fatalf("tail @134..137 = %d want 2", got)
	}
	// UNKNOWN 欄照 #35 發 0
	if !bytes.Equal(tail[107:109], []byte{0, 0}) || !bytes.Equal(tail[113:117], []byte{0, 0, 0, 0}) {
		t.Fatalf("tail @107..108/@113..116 = % x / % x want zeros", tail[107:109], tail[113:117])
	}
}

func Test0007TailZeroExpMatchesFallbackShape(t *testing.T) {
	ch := protocol.CCPChar{
		SpaceID: 1, Pos: [6]float32{1577.45, -0.37, -289, 0, 0, 0},
		Level: 20, School: 9, HP: 500, SP: 800,
		Name: mustGBK(t, "d0a1c2b7"),
	}
	fallback := protocol.BuildCellPlayerFrame(protocol.CCPOrig155, ch)
	withZero := build0007BodyWithExp(t, 0)
	if !bytes.Equal(fallback, withZero) {
		for i := range fallback {
			if fallback[i] != withZero[i] {
				t.Fatalf("exp=0 blob diverges from fallback @%d: % x vs % x", i, fallback[i:i+4], withZero[i:i+4])
			}
		}
	}
}
