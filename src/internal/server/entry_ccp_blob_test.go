package server

// entry_ccp_blob_test.go — replay 0007 寫死 golden 角值紅測試（fix/replay-0007,
// base 5d5045a）。docHasHead 回放的 0007 整幀來自 golden1222-entry.json，
// fix/replay-ch0 後只換 name＋tail@17..25 physique9；155B attr blob
// （lv/MaxHP/MaxSP/str/skills）與 tail 數值區（load@32..33、str×13@73..98、
// 現 hp/sp@99..106）仍是擷取角（lv1 school9 92/240）的寫死值。本檔鎖：
//  1. builder（buildCCPOrig155，與 synth 路徑同源）對 golden 角值的逐位元組
//     parity——對齊欄位不動的最小安全斷言；
//  2. live 角值（lv20 school9、hp/sp≠golden）輸出必須跟 live 走。

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"math"
	"testing"

	"tx2/internal/config"
	"tx2/internal/protocol"
)

func mustGBK(t *testing.T, hexStr string) string {
	t.Helper()
	b, err := hex.DecodeString(hexStr)
	if err != nil {
		t.Fatal(err)
	}
	return string(b)
}

func TestReplay0007BuilderParityForGoldenChar(t *testing.T) {
	doc := entryDoc0007Frame(t)
	var pos [6]float32
	for i := range pos {
		pos[i] = math.Float32frombits(binary.LittleEndian.Uint32(doc[12+4*i:]))
	}
	var phys [9]byte
	copy(phys[:], doc[221:230]) // tail@17..25（tail 自 doc[204] 起）
	a := config.AttrBaseForLevelSchool(1, 9)
	ch := protocol.CCPChar{
		SpaceID: binary.LittleEndian.Uint32(doc[4:8]),
		Pos:     pos,
		Level:   1, School: 9, HP: 92, SP: 240,
		Attrs: [8]uint32{uint32(a[0]), uint32(a[1]), uint32(a[2]), uint32(a[3]),
			uint32(a[4]), uint32(a[5])},
		Name:      mustGBK(t, entryCaptureNameGBK),
		Physique9: phys,
	}
	body := protocol.BuildCellPlayerFrame(protocol.CCPOrig155, ch)
	if !bytes.Equal(body, doc[4:]) {
		i := 0
		for i < len(body) && i < len(doc)-4 && body[i] == doc[4+i] {
			i++
		}
		n := min(i+8, len(doc)-4)
		t.Fatalf("buildCCPOrig155(golden char) != doc body: len %d vs %d, first diff @%d (doc % x got % x)",
			len(body), len(doc)-4, i, doc[4+i:n], body[i:min(i+8, len(body))])
	}
}

func TestReplay0007AttrBlobLiveValues(t *testing.T) {
	doc := entryDoc0007Frame(t)
	e := &aoiEntry{Name: entryLiveName, NameHex: entryLiveNameGBK,
		WireEID: 5, Level: 20, School: 9, HP: 500, SP: 800,
		Pos: [3]float64{1577.45166015625, -0.368474304676056, -288.998107910156}}
	out := replaySelfIdentityRewrite(doc, e)
	if out == nil {
		t.Fatal("replaySelfIdentityRewrite returned nil for the asset 0007 — golden blob would replay verbatim")
	}
	// relogin-state-restore (2026-12-30): header pos x/y/z must follow the
	// live e.Pos (probe1: doc birthplace pos anchored a relogged char at
	// spawn); pitch/yaw/roll stay capture.
	for i := 0; i < 3; i++ {
		if got := math.Float32frombits(binary.LittleEndian.Uint32(out[12+4*i : 16+4*i])); got != float32(e.Pos[i]) {
			t.Fatalf("0007 header pos[%d] = %f want %f (live e.Pos)", i, got, float32(e.Pos[i]))
		}
	}
	// 155B attr blob @out[36:191]
	if out[36] != 0x00 || out[37] != 20 {
		t.Fatalf("blob level = % x want 0014 (lv20 live)", out[36:38])
	}
	// RUN2 vitals：(0,hp)/(0,sp) high-u16，與 golden 同形、數值跟 live
	if got := binary.LittleEndian.Uint32(out[42:46]); got != 500<<16 {
		t.Fatalf("blob RUN2 maxHP = %#08x want %#08x (hp 500 high-u16)", got, 500<<16)
	}
	if got := binary.LittleEndian.Uint32(out[46:50]); got != 800<<16 {
		t.Fatalf("blob RUN2 maxSP = %#08x want %#08x (sp 800 high-u16)", got, 800<<16)
	}
	str := config.AttrBaseForLevelSchool(20, 9)[0]
	if out[119] != byte(str) { // blob FIX4B @81..84 = 00 00 <str> 00
		t.Fatalf("blob FIX4B str byte = %d want %d (AttrBaseForLevelSchool(20,9))", out[119], str)
	}
	// tail 數值區（nameAt 191 不變：32B header＋155B blob 形長固定）
	nl := int(out[191])
	ts := 191 + 1 + nl
	load := uint16(str * 20) // ORIG MaxLoadFinal = str*20
	if got := binary.LittleEndian.Uint16(out[ts+32 : ts+34]); got != load {
		t.Fatalf("tail load = %d want %d (str %d ×20)", got, load, str)
	}
	if got := binary.LittleEndian.Uint32(out[ts+99 : ts+103]); got != 500 {
		t.Fatalf("tail cur hp = %d want 500 (live)", got)
	}
	if got := binary.LittleEndian.Uint32(out[ts+103 : ts+107]); got != 800 {
		t.Fatalf("tail cur sp = %d want 800 (live)", got)
	}
	if len(out)-ts != 421 {
		t.Fatalf("tail width = %d want 421 (envelope shape unchanged)", len(out)-ts)
	}
	if n := int(out[2])<<8 | int(out[3]); n != len(out)-4 {
		t.Fatalf("envelope len=%d want %d", n, len(out)-4)
	}
}
