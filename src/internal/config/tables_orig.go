package config

import (
	"encoding/binary"
	"math/bits"
)

// ORIG 全局 init 表逐字節還原（B10，branch table_restore）。
// Ground truth：tw2106serverc.exe（v1.1 bin/tw2server.exe，sha256
// be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45，
// ＝ extract/decompiled/*.json binary_id）。本檔只還原表資料與 bit-exact
// 公式，不接線行為（server_login.go / gate.go 未動）。

// ── 表 2：dak run anchor 表 ─────────────────────────────────────────────
// ORIG g_13e36f0（RVA，.data）＝[3]uint64{1,2,3}，靜態初值。
// 證據：unstrip --data-at 0x13e36f0 → 01 00…02 00…03 00…；
// --xref-readers 唯三讀者＝config.glob..func13（0x52218c/0x5221de）、
// config.DakRunAt（0x523dc0）、server.(*dakBidBook).incomeLocked（0x9c6c6f）；
// DakRunAt/glob..func13 以 g_13e36f0[i] 為 DakWindowTableOrig 索引
// （≥7 panicIndex guard，0x523e05）。對應偽代碼 config--DakRunAt.c@0x523d80、
// config--glob..func13.c@0x521fe0。
var DakRunIDsOrig = [3]uint64{1, 2, 3}

// ── 表 1：dak window 表 ────────────────────────────────────────────────
// ORIG g_197e268（map[uint64]T，maptype g_c586a0），由 config.init@0x5292e0
// 逐 key 填充（config--init.c 偽代碼行 1007–1051）：value 112 字節，
// offset 0x10..0x40 為 3 個 window {start,end}（uint64 LE，ref 後秒數；
// magic 0x44b82fa09b5a52cc>>28＝ns→秒，0x48d159e26af37c05>>10＝秒→小時），
// offset 0x00..0x10 與 0x40..0x70 為零。keys 1..6＝dak 六階段
// （OFFER/PRICE/RUN/CORPUS/INCOME/OUTDATE）。k1=k2=k3、k5=k6 係偽代碼
// buffer 不重寫直接 memmove（0x70 bytes）所致。消費者：DakInWindow@0x523860、
// DakPhaseWindowOf@0x523720、DakBidSettled@0x523b40、DakRoundAnchorOf@0x523520。
var DakWindowTableOrig = map[uint64][6]uint64{
	0x1: {0x5460, 0xe100, 0x7080, 0xfd20, 0x8ca0, 0x11940},
	0x2: {0x5460, 0xe100, 0x7080, 0xfd20, 0x8ca0, 0x11940},
	0x3: {0x5460, 0xe100, 0x7080, 0xfd20, 0x8ca0, 0x11940},
	0x4: {0xe100, 0xa1b80, 0xfd20, 0xa37a0, 0x11940, 0xa53c0},
	0x5: {0x1fa40, 0xb34c0, 0x24ea0, 0xb8920, 0x2a300, 0xbdd80},
	0x6: {0x1fa40, 0xb34c0, 0x24ea0, 0xb8920, 0x2a300, 0xbdd80},
}

// DakWindowTableRaw 還原 ORIG 112 字節 value 佈局（含前後零區）。
func DakWindowTableRaw(key uint64) ([112]byte, bool) {
	var out [112]byte
	w, ok := DakWindowTableOrig[key]
	if !ok {
		return out, false
	}
	for i, q := range w {
		binary.LittleEndian.PutUint64(out[0x10+i*8:], q)
	}
	return out, true
}

// ── 表 3：attrBase 表（8 school × 6 屬性 base adds）───────────────────
// ORIG g_197e260（map[uint64]T，maptype g_c58640），由 config.init@0x5292e0
// 填充（config--init.c 偽代碼行 599–652）：value 12 字節＝uint64 LE（前 4 屬）
// ＋uint32 LE（後 2 屬），共 6×uint16。key＝school 1..8。消費者：
// AttrBaseForLevel@0x51eb20（mapaccess2 + lv>10 成長）、AttrBaseFinal@0x51f060。
var AttrBaseTableOrig = map[uint64][2]uint64{ // [0]=uint64 word(屬0..3) [1]=uint32 word(屬4..5)
	1: {0xa000a002f003b, 0xa0028},   // [6]uint16(LE)
	2: {0x1e000a003b002b, 0xa0023},  // [6]uint16(LE)
	3: {0xa000a0018002f, 0x23003b},  // [6]uint16(LE)
	4: {0xa000a000a002b, 0x3b002b},  // [6]uint16(LE)
	5: {0x28002b0023001e, 0x230023}, // [6]uint16(LE)
	6: {0x2b003b000a000a, 0xa002b},  // [6]uint16(LE)
	7: {0x2b002b002b000a, 0xa002b},  // [6]uint16(LE)
	8: {0x18002f0018002f, 0xa002f},  // [6]uint16(LE)
}

// AttrBaseTableRaw 還原 ORIG 12 字節 value 佈局。
func AttrBaseTableRaw(key uint64) ([12]byte, bool) {
	var out [12]byte
	w, ok := AttrBaseTableOrig[key]
	if !ok {
		return out, false
	}
	binary.LittleEndian.PutUint64(out[0:], w[0])
	binary.LittleEndian.PutUint32(out[8:], uint32(w[1]))
	return out, true
}

// AttrBaseAddsOrig 取 school 的 6 屬性 base adds（LE 解碼）。
func AttrBaseAddsOrig(school uint64) ([6]uint16, bool) {
	var out [6]uint16
	raw, ok := AttrBaseTableRaw(school)
	if !ok {
		return out, false
	}
	for i := range out {
		out[i] = binary.LittleEndian.Uint16(raw[i*2:])
	}
	return out, true
}

// ── 表 4：attrPointCost（三符號統一公式，非線性表）────────────────────
// ORIG AttrPointCost@0x51ed00／AttrPointCostFor@0x51ed80／AttrAddCost@0x51ee20
// ＝同一 magic 整數式（0xcccccccccccccccd×m>>64≈0.8m、0xa3d70a3d70a3d70b
// ×m>>64≈0.64m；m=cost 起點+1）：cost(n)=⌊41m/1600⌋+⌊9m/40⌋+1（m=n+1≥1 時
// 與 ORIG 位元式逐值相等；level<0 先 clamp 0）。sanity：cost(9)=3
//（pk-3ac8646e gate 同款）。既有 config.AttrPointCost（1+level/10）為近似，
// n=4 起分歧（ORIG=2，近似=1）——接線歸後續任務。

// AttrPointCostOrig ORIG AttrPointCost@0x51ed00 bit-exact。
func AttrPointCostOrig(level int) int {
	l := level
	if l < 0 {
		l = 0 // ORIG: (int64)v1 < 0 ? 0 : v1
	}
	m := uint64(l + 1) // ORIG uint64 域
	// ORIG: ((__int128)m * M) >> 64 ＝ 128-bit 積的高 64 位（bits.Mul64 hi）
	v2hi, _ := bits.Mul64(m, 0xcccccccccccccccd)
	v4hi, _ := bits.Mul64(m, 0xa3d70a3d70a3d70b)
	// m>=1 ⇒ ORIG 的符號項 v3=0；(v4+v1+1)>>6 ＝ (v4+m)>>6
	return int((v4hi+m)>>6) + int((m+v2hi)>>3) + 1
}

// AttrPointCostForOrig ORIG AttrPointCostFor@0x51ed80 bit-exact：
// Σ_{i=0..n-1} AttrPointCostOrig(base+i)，每項先 clamp ≥0。
func AttrPointCostForOrig(base, n int) int {
	total := 0
	for i := 0; i < n; i++ {
		v := base + i
		if v < 0 {
			v = 0
		}
		total += AttrPointCostOrig(v)
	}
	return total
}

// AttrAddCostOrig ORIG AttrAddCost@0x51ee20 bit-exact：六屬性各自從 base
// 加 target[i] 點的總成本；target[i]<=0 該屬計 0。
func AttrAddCostOrig(base [6]uint16, target [6]int) int {
	total := 0
	for i := 0; i < 6; i++ {
		if target[i] <= 0 {
			continue
		}
		for j := 0; j < target[i]; j++ {
			v := int(base[i]) + j
			if v < 0 {
				v = 0
			}
			total += AttrPointCostOrig(v)
		}
	}
	return total
}
