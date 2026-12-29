package protocol

// resinsert_bb_golden_test.go — 0xBB res_insert 逐 byte golden 對質
//（shop-bag-insert-verify.md §1.2/§1.3 + orig-resinsert-bb-evidence.md §1.2；
// frames.json sha d8c16d73…47ad，25 幀 25/25 已證）。本測試抽 3 幀樣本
//（#8589 木弓、#47505 玄龟真言、#52227 伏魔履）逐 byte 驗證；
// 幀格式 9c01+sess4+[mid][lenBE16][body]+seq4+ack4+01，
// builder 輸出對應 golden[6:]（mid 起含 lenBE16）。

import (
	"bytes"
	"encoding/hex"
	"testing"
)

// TestResInsertBBGoldenFrames — golden #8589/#47505/#52227 逐 byte。
func TestResInsertBBGoldenFrames(t *testing.T) {
	cases := []struct {
		name   string
		golden string // frames.json 全幀 hex
		eid    uint32
		itemID uint16
		nameB  []byte
		info   StallItemInfo
		page   uint8
		pos    uint8
	}{
		{
			name:   "golden#8589 木弓 1104 窗135王得力 pos0",
			golden: "9c01ba853d8abb004302000000000104c4beb9ad5004010afa0000003e00000032000501000100000000000000000000000000000000000000000000000000000000000000000000000000003a0900002e06000001",
			eid:    2, itemID: 1104, nameB: []byte{0xc4, 0xbe, 0xb9, 0xad}, // GBK 木弓
			info: StallItemInfo{Type: 1, Stype: 0x0a, Pr: 250, Rpr: 62, Wt: 50, Lv: 5, Mwrap: 1, Cwrap: 1},
			page: 0, pos: 0,
		},
		{
			name:   "golden#47505 玄龟真言 4791 窗170方玄 pos1",
			golden: "9c01ba853d8abb004702000000000108d0feb9ead5e6d1d4b7120407ee020000bb00000005000a1e000100000000000000010000000000000000000000000000000000000000000000000000000000008d3500000824000001",
			eid:    2, itemID: 4791, nameB: []byte{0xd0, 0xfe, 0xb9, 0xea, 0xd5, 0xe6, 0xd1, 0xd4}, // GBK 玄龟真言
			info: StallItemInfo{Type: 4, Stype: 7, Pr: 750, Rpr: 187, Wt: 5, Lv: 10, Mwrap: 30, Cwrap: 1},
			page: 0, pos: 1,
		},
		{
			name:   "golden#52227 伏魔履 2144 窗180胡洞 pos1",
			golden: "9c01ba853d8abb004502000000000106b7fcc4a7c2c4600802042c1000000b0400000f00460100010000000000000001000000000000000000000000000000000000000000000000000000000000c33a0000d227000001",
			eid:    2, itemID: 2144, nameB: []byte{0xb7, 0xfc, 0xc4, 0xa7, 0xc2, 0xc4}, // GBK 伏魔履
			info: StallItemInfo{Type: 2, Stype: 4, Pr: 4140, Rpr: 1035, Wt: 15, Lv: 70, Mwrap: 1, Cwrap: 1},
			page: 0, pos: 1,
		},
	}
	for _, c := range cases {
		full, err := hex.DecodeString(c.golden)
		if err != nil {
			t.Fatalf("%s: bad golden hex: %v", c.name, err)
		}
		if full[6] != 0xBB {
			t.Fatalf("%s: golden mid=0x%02x want 0xBB", c.name, full[6])
		}
		want := full[6 : 9+int(full[7])<<8+int(full[8])] // [mid][lenBE16][body]，不含 9c01/sess 與 seq/ack 尾
		got := BuildResInsertBB(c.eid, c.itemID, c.nameB, c.info, c.page, c.pos)
		if !bytes.Equal(got, want) {
			t.Fatalf("%s: 0xBB frame mismatch (len got=%d want=%d)\n got %x\nwant %s",
				c.name, len(got), len(want), got, hex.EncodeToString(want))
		}
	}
}

// TestResInsertBBBodyLenFormula — body 總長 = 63 + len(name)（證據 §1.2）。
func TestResInsertBBBodyLenFormula(t *testing.T) {
	for _, nl := range []int{0, 4, 8, 255} {
		nameB := make([]byte, nl)
		for i := range nameB {
			nameB[i] = byte(i)
		}
		got := BuildResInsertBB(2, 1104, nameB, StallItemInfo{Cwrap: 1}, 0, 0)
		wantLen := 3 + 63 + min(nl, 255) // [mid][lenBE16] + body
		if len(got) != wantLen {
			t.Fatalf("namelen=%d: frame len=%d want %d", nl, len(got), wantLen)
		}
		if n := int(got[1])<<8 | int(got[2]); n != wantLen-3 {
			t.Fatalf("namelen=%d: lenBE16=%d want %d", nl, n, wantLen-3)
		}
	}
}
