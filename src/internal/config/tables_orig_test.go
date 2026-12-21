package config

import (
	"bytes"
	"encoding/hex"
	"testing"
)

// B10 逐字節 diff 驗收：golden hex 由 ORIG 偽代碼常數機械產生
//（config--init.c@0x5292e0 / config--glob..func13.c@0x521fe0 /
// config--DakRunAt.c@0x523d80 / unstrip --data-at 0x13e36f0），
// 與 Go 表序列化比對，要求 diff=0。

// ── 表 2：run anchor g_13e36f0＝[3]uint64{1,2,3} ──
var goldenDakRunIDs = "010000000000000002000000000000000300000000000000"

func TestDakRunIDsOrigBytes(t *testing.T) {
	var b [24]byte
	for i, v := range DakRunIDsOrig {
		b[i*8] = byte(v)
		b[i*8+1] = byte(v >> 8)
		b[i*8+2] = byte(v >> 16)
		b[i*8+3] = byte(v >> 24)
		b[i*8+4] = byte(v >> 32)
		b[i*8+5] = byte(v >> 40)
		b[i*8+6] = byte(v >> 48)
		b[i*8+7] = byte(v >> 56)
	}
	got := hex.EncodeToString(b[:])
	if got != goldenDakRunIDs {
		t.Fatalf("DakRunIDsOrig byte diff:\n got %s\nwant %s", got, goldenDakRunIDs)
	}
}

// ── 表 1：dak window 表（112B/key，0x10..0x40 為 3 window）──
var goldenDakWindows = map[uint64]string{
	1: "00000000000000000000000000000000605400000000000000e1000000000000807000000000000020fd000000000000a08c0000000000004019010000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",
	2: "00000000000000000000000000000000605400000000000000e1000000000000807000000000000020fd000000000000a08c0000000000004019010000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",
	3: "00000000000000000000000000000000605400000000000000e1000000000000807000000000000020fd000000000000a08c0000000000004019010000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",
	4: "0000000000000000000000000000000000e1000000000000801b0a000000000020fd000000000000a0370a00000000004019010000000000c0530a0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",
	5: "0000000000000000000000000000000040fa010000000000c0340b0000000000a04e02000000000020890b000000000000a302000000000080dd0b0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",
	6: "0000000000000000000000000000000040fa010000000000c0340b0000000000a04e02000000000020890b000000000000a302000000000080dd0b0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",
}

func TestDakWindowTableRawBytes(t *testing.T) {
	for key, want := range goldenDakWindows {
		got, ok := DakWindowTableRaw(key)
		if !ok {
			t.Fatalf("key %d missing", key)
		}
		if hex.EncodeToString(got[:]) != want {
			t.Fatalf("dak window key %d byte diff:\n got %x\nwant %s", key, got, want)
		}
	}
	if _, ok := DakWindowTableRaw(7); ok {
		t.Fatalf("key 7 should not exist (ORIG init 只填 1..6)")
	}
}

// ── 表 3：attrBase 表（12B/school＝6×uint16 LE）──
var goldenAttrBase = map[uint64]string{
	1: "3b002f000a000a0028000a00",
	2: "2b003b000a001e0023000a00",
	3: "2f0018000a000a003b002300",
	4: "2b000a000a000a002b003b00",
	5: "1e0023002b00280023002300",
	6: "0a000a003b002b002b000a00",
	7: "0a002b002b002b002b000a00",
	8: "2f0018002f0018002f000a00",
}

func TestAttrBaseTableRawBytes(t *testing.T) {
	for key, want := range goldenAttrBase {
		got, ok := AttrBaseTableRaw(key)
		if !ok {
			t.Fatalf("school %d missing", key)
		}
		if hex.EncodeToString(got[:]) != want {
			t.Fatalf("attrBase school %d byte diff:\n got %x\nwant %s", key, got, want)
		}
		adds, ok := AttrBaseAddsOrig(key)
		if !ok {
			t.Fatalf("AttrBaseAddsOrig(%d) missing", key)
		}
		var raw [12]byte
		for i, v := range adds {
			raw[i*2] = byte(v)
			raw[i*2+1] = byte(v >> 8)
		}
		if !bytes.Equal(raw[:], got[:]) {
			t.Fatalf("AttrBaseAddsOrig(%d) decode != raw", key)
		}
	}
}

// ── 表 4：attrPointCost bit-exact（偽代碼 magic 位元式逐值模擬）──
// cost(n)=⌊41(n+1)/1600⌋+⌊9(n+1)/40⌋+1；sanity cost(9)=3。
func TestAttrPointCostOrigGolden(t *testing.T) {
	if got := AttrPointCostOrig(9); got != 3 {
		t.Fatalf("AttrPointCostOrig(9)=%d want 3 (sanity)", got)
	}
	want := []int{1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 7, 7, 8, 8, 8, 8, 9, 9, 9, 9, 11, 11, 11, 11, 11, 12, 12, 12, 12, 13, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 15, 16, 16}
	for n, w := range want {
		if got := AttrPointCostOrig(n); got != w {
			t.Fatalf("AttrPointCostOrig(%d)=%d want %d", n, got, w)
		}
		if got := AttrPointCostOrig(-n - 1); got != AttrPointCostOrig(0) {
			t.Fatalf("AttrPointCostOrig(%d) should clamp to cost(0)", -n-1)
		}
	}
}

func TestAttrPointCostForOrigGolden(t *testing.T) {
	cases := [][3]int{{0, 10, 18}, {5, 7, 18}, {30, 20, 204}, {100, 3, 76}}
	for _, c := range cases {
		if got := AttrPointCostForOrig(c[0], c[1]); got != c[2] {
			t.Fatalf("AttrPointCostForOrig(%d,%d)=%d want %d", c[0], c[1], got, c[2])
		}
	}
}

func TestAttrAddCostOrigGolden(t *testing.T) {
	type ac struct {
		base   [6]uint16
		target [6]int
		want   int
	}
	cases := []ac{{[6]uint16{59, 47, 10, 10, 40, 10}, [6]int{1, 1, 1, 1, 1, 1}, 47}, {[6]uint16{10, 10, 10, 10, 10, 10}, [6]int{60, 60, 60, 60, 60, 60}, 3648}, {[6]uint16{43, 59, 10, 30, 35, 10}, [6]int{37, 0, 0, 33, 0, 0}, 964}}
	for _, c := range cases {
		if got := AttrAddCostOrig(c.base, c.target); got != c.want {
			t.Fatalf("AttrAddCostOrig(%v,%v)=%d want %d", c.base, c.target, got, c.want)
		}
	}
}

// 與既有近似 impl 的分歧留證（ORIG cost(4)=2 vs config.AttrPointCost(4)=1）。
func TestAttrPointCostOrigDivergesFromApprox(t *testing.T) {
	if AttrPointCostOrig(4) == AttrPointCost(4) {
		t.Fatalf("ORIG cost(4)=%d 應與近似 %d 分歧", AttrPointCostOrig(4), AttrPointCost(4))
	}
	if AttrPointCostOrig(4) != 2 {
		t.Fatalf("ORIG cost(4)=%d want 2", AttrPointCostOrig(4))
	}
}
