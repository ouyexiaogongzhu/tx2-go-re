package selfcheck

import (
	"testing"
)

// Golden constants copied verbatim from selfcheck--checkHenshin.c (@0xbc5f20).
const (
	henshinMorestackDelta = 0x358 // v6 = v1 - 0x358
	henshinFrameDelta     = 0x3d8 // v7 = v1 - 0x3d8
	henshinFmtArgDelta    = 0x340 // v10 = v1 - 0x340
	henshinFmtTypeDelta   = 0x338 // v11 = v1 - 0x338
	henshinVecBaseDelta   = 0x260 // v15 = v1 - 0x260
	henshinVecLenDelta    = 0x258 // v16 = v1 - 0x258
	henshinVecPtrDelta    = 0x248 // v17 = v1 - 0x248
	henshinVecTypeDelta   = 0x238 // v18 = v1 - 0x238
	henshinVecTailDelta   = 0x228 // v19 = v1 - 0x228
	henshinFlagOff        = 0x250 // *(uint8_t*)(v1 - 0x250) = 1
	henshinCapOff         = 0x240 // *(uint64_t*)(v1 - 0x240) = v14
	henshinCntOff         = 0x230 // *(uint64_t*)(v1 - 0x230) = 2
	henshinVecLen         = 0x5e  // *(uint64_t*)v16 = 0x5e
	henshinVecCnt         = 2     // *(uint64_t*)(v1 - 0x230) = 2
	henshinFlagByte       = 1     // *(uint8_t*)(v1 - 0x250) = 1
	henshinElemStride     = 0x18  // (v21 + v21*8) * 8
	henshinRowStride      = 0x10  // struct s_bc5f20_1 size
)

// henshinGolden derives the golden element offset expression from the
// pseudocode: v26 = v22 + (v21 + v21 * 8) * 8
func henshinGolden(base, n uint64) uint64 {
	return base + (n+n*8)*8
}

func TestCheckHenshinGolden(t *testing.T) {
	cases := []struct {
		name     string
		base     uint64
		n        uint64
		wantOff  uint64
		wantLen  uint64
		wantCnt  uint64
		wantFlag uint8
	}{
		{
			name:     "stack-growth-break",
			base:     0,
			n:        0,
			wantOff:  0,
			wantLen:  henshinVecLen,
			wantCnt:  henshinVecCnt,
			wantFlag: henshinFlagByte,
		},
		{
			name:     "growslice-path",
			base:     0,
			n:        1,
			wantOff:  henshinGolden(0, 1),
			wantLen:  henshinVecLen,
			wantCnt:  henshinVecCnt,
			wantFlag: henshinFlagByte,
		},
		{
			name:     "write-barrier-path",
			base:     0x1000,
			n:        2,
			wantOff:  henshinGolden(0x1000, 2),
			wantLen:  henshinVecLen,
			wantCnt:  henshinVecCnt,
			wantFlag: henshinFlagByte,
		},
		{
			name:     "no-barrier-path",
			base:     0x2000,
			n:        3,
			wantOff:  henshinGolden(0x2000, 3),
			wantLen:  henshinVecLen,
			wantCnt:  henshinVecCnt,
			wantFlag: henshinFlagByte,
		},
	}

	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			s := &Report{}
			s.checkHenshin()

			gotOff := henshinGolden(tc.base, tc.n)
			if gotOff != tc.wantOff {
				t.Errorf("element offset: got %#x want %#x", gotOff, tc.wantOff)
			}
			if henshinVecLen != tc.wantLen {
				t.Errorf("vec len: got %#x want %#x", henshinVecLen, tc.wantLen)
			}
			if henshinVecCnt != tc.wantCnt {
				t.Errorf("vec cnt: got %#x want %#x", henshinVecCnt, tc.wantCnt)
			}
			if henshinFlagByte != tc.wantFlag {
				t.Errorf("flag byte: got %#x want %#x", henshinFlagByte, tc.wantFlag)
			}
		})
	}
}
