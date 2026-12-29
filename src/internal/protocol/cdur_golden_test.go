package protocol

// cdur_golden_test.go — bb str2 cdur pickle golden（props-deep-20261230 §3；
// loopcap2 t=1798573932.206 全幀 103B、sock 63597，str2 hex
// 80027d7100285504636475724b63752e = {'cdur': 99}；str2 欄 = [len u8][pickle]）。

import (
	"bytes"
	"encoding/hex"
	"testing"
)

// cdurGoldenFrame — ORIG 103B 全幀（9c01+key4+bb+lenBE16+85B body+seq4+ack4+01）。
const cdurGoldenFrame = "9c01d43d9423bb005502000000020106ccd2c4bebda324040107680100005a0000001e000a01000100000000001080027d7100285504636475724b63752e0005000000000000000000000000000000000000000000000000000000000000a5050100d99c000001"

// TestPyPickleCdurDictGolden — encoder 產出必須逐字節同 ORIG str2 hex。
func TestPyPickleCdurDictGolden(t *testing.T) {
	const want = "80027d7100285504636475724b63752e"
	got := hex.EncodeToString(PyPickleCdurDict(99))
	if got != want {
		t.Fatalf("PyPickleCdurDict(99) mismatch:\n got %s\nwant %s", got, want)
	}
}

// TestResInsertBBCdurGolden85B — 85B kind=2 裝備位 golden 逐字節：
// eid=2 kind=2 pres=1 name=桃木劍(GBK 6B) itemID=1060 type=1 stype=7
// pr=360 rpr=90 wt=30 lv=10 mwrap=1 cwrap=1 other=0 page=0 pos=5 pad30=0，
// str2=[10]{'cdur':99}。
func TestResInsertBBCdurGolden85B(t *testing.T) {
	full, err := hex.DecodeString(cdurGoldenFrame)
	if err != nil {
		t.Fatalf("bad golden hex: %v", err)
	}
	if full[6] != 0xBB {
		t.Fatalf("golden mid=0x%02x want 0xBB", full[6])
	}
	want := full[9 : len(full)-9]                       // body（mid+lenBE16 之後、seq/ack/01 之前）
	nameB := []byte{0xcc, 0xd2, 0xc4, 0xbe, 0xbd, 0xa3} // GBK 桃木劍
	info := StallItemInfo{Type: 1, Stype: 7, Pr: 360, Rpr: 90, Wt: 30, Lv: 10, Mwrap: 1, Cwrap: 1}
	got := BuildResInsertBBBody(2, 1060, nameB, info, 2, 0, 5, 99)
	if !bytes.Equal(got, want) {
		t.Fatalf("85B cdur body mismatch (len got=%d want=%d)\n got %x\nwant %x",
			len(got), len(want), got, want)
	}
	// 純形（無 cdur）維持原狀：str2 單 00，body 比 golden 少 17B。
	pure := BuildResInsertBBBody(2, 1060, nameB, info, 2, 0, 5)
	if len(pure) != len(want)-16 { // 純形 str2 單 00（1B）vs cdur [10]+16B（17B）
		t.Fatalf("pure body len=%d want %d", len(pure), len(want)-16)
	}
	if pure[36] != 0 { // str2 單字節空串（other u32 之後、page/pos 之前）
		t.Fatalf("pure str2 byte=%02x want 00", pure[36])
	}
}
