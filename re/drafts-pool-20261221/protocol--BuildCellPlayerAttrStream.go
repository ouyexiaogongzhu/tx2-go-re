package server

import (
	"encoding/binary"
	"testing"
)

// BuildCellPlayerAttrStream 對應 tx2/internal/protocol.BuildCellPlayerAttrStream。
// 回傳組好嘅 attr stream；任何一步失敗就回 nil（ORIG 一律 return 0）。
func BuildCellPlayerAttrStream(c *Cell, p *Player) []byte {
	// ORIG: sub_46576a(recv) 餵畀 BuildCellPlayerAttrValues，err != nil 就 return 0。
	vals, err := BuildCellPlayerAttrValues(c.AttrSnapshot())
	if err != nil {
		return nil
	}
	base := AttrStreamBaseLen(vals) // ORIG: v16/v15，下面做總長對帳用

	// ORIG: makeslice(g_c42ea0, 0, (n<<2)+4)；首 4 byte = [count,0,0,0]，之後每項 uint32 LE。
	out := make([]byte, 0, (len(vals.IDs)<<2)+4)
	out = appendU32LE(out, uint32(len(vals.IDs)))
	for _, id := range vals.IDs {
		out = appendU32LE(out, id)
	}

	// ORIG: 第二組 (v1+0x180/0x188)，格式同上。
	out = appendU32LE(out, uint32(len(vals.IDs2)))
	for _, id := range vals.IDs2 {
		out = appendU32LE(out, id)
	}

	// ORIG: effectStatesBytes 結果直接計入總長，冇再 append（見檔尾 skip 註解）。
	_ = effectStatesBytes(c.AttrSnapshot())

	// ORIG: pyEffectStatesList -> sub_465938 -> skillMemRows，逐列加列寬 (row+8)。
	rows := skillMemRows(pyEffectStatesList(c.PyEffectStates()))
	for _, r := range rows {
		out = appendU32LE(out, r.Width)
	}
	rowsLen := 4
	for range rows {
		rowsLen += 4
	}

	// ORIG: 同一份 rows 行數再行一次（sub_46560b 之後再 skillMemRows），總長扣返一份。
	rows2 := skillMemRows(sub_46560b(rowsLen))
	rows2Len := 4
	for range rows2 {
		rows2Len += 4
	}

	// ORIG: BuildMonsterSoulsValue 計入總長。
	souls := BuildMonsterSoulsValue(c.Souls())

	total := base + len(out) + len(vals.IDs2) + len(rows) + len(effectStatesBytes(c.AttrSnapshot())) +
		len(pyEffectStatesList(c.PyEffectStates())) + rowsLen - rows2Len + len(souls)

	// ORIG: 對帳失敗行 fmt_Errorf(41-byte format, 2 個 int) 後 return 0。
	if base != total-attrStreamOverhead {
		return nil
	}

	// ORIG: checkAttrWidths == 0 先回傳，否則 return 0。
	if !checkAttrWidths(c.AttrSnapshot()) {
		return nil
	}
	return out
}

// shortcut: ORIG 尾部減 0x14 嘅固定 overhead，無符號來源；先寫死，若 TW2 改 packet 版頭先升级为 config.EnvInt("TW2_ATTR_STREAM_OVERHEAD", 20)。
const attrStreamOverhead = 0x14

func appendU32LE(b []byte, v uint32) []byte {
	return append(b, byte(v), byte(v>>8), byte(v>>16), byte(v>>24))
}

func TestBuildCellPlayerAttrStream_Layout(t *testing.T) {
	c := &Cell{AttrSnapshotVal: AttrSnapshot{IDs: []uint32{1, 2}, IDs2: []uint32{7}}}
	got := BuildCellPlayerAttrStream(c, nil)
	if got == nil {
		t.Fatal("nil stream")
	}
	if len(got) < 4 || got[0] != 2 || got[1] != 0 || got[2] != 0 || got[3] != 0 {
		t.Fatalf("bad header: %v", got[:4])
	}
	if v := binary.LittleEndian.Uint32(got[4:8]); v != 1 {
		t.Fatalf("first value = %d, want 1", v)
	}
}

// ---- stub 區（TODO-orphan：合併期對返 tx2/internal/protocol 真符號後刪除）----

// TODO-orphan: ORIG attr snapshot；protocol/ccp.go 以 []byte cfg 傳遞，呢度用 struct
type AttrSnapshot struct {
	IDs  []uint32
	IDs2 []uint32
}

// TODO-orphan: ORIG Player；protocol 現有符號集無同名 struct
type Player struct{}

// TODO-orphan: ORIG Cell；navgrid/types.go:20 Cell{MinY, MaxY} 係地形格子，唔係呢個
type Cell struct {
	AttrSnapshotVal AttrSnapshot
}

// stub: ORIG 方法（反編譯偏移還原）；protocol 無此等方法
func (c *Cell) AttrSnapshot() AttrSnapshot { return c.AttrSnapshotVal }

// stub: ORIG 方法；py effect states 未還原，回傳零值
func (c *Cell) PyEffectStates() AttrSnapshot { return AttrSnapshot{} }

// stub: ORIG 方法；souls 未還原，回傳 nil
func (c *Cell) Souls() []byte { return nil }

// stub: ORIG vals 聚合（IDs/IDs2 兩組 attr id 串流）
type attrVals struct {
	IDs  []uint32
	IDs2 []uint32
}

// stub: protocol core.go:393 BuildCellPlayerAttrValues(attrCfg []byte) []byte；draft 用 snapshot 版
func BuildCellPlayerAttrValues(s AttrSnapshot) (attrVals, error) {
	return attrVals{s.IDs, s.IDs2}, nil
}

// stub: protocol core.go:142 AttrStreamBaseLen(cfg []byte) int；draft 用 attrVals 版
func AttrStreamBaseLen(v attrVals) int { return 0 }

// stub: protocol core.go:179 effectStatesBytes([]EffectState) []byte；draft 用 snapshot 版
func effectStatesBytes(s AttrSnapshot) []byte { return nil }

// stub: protocol core.go:161 pyEffectStatesList([]EffectState) []byte；draft 用 snapshot 版
func pyEffectStatesList(s AttrSnapshot) []byte { return nil }

// stub: protocol core.go:479 skillMemRows(cfg []byte) []SkillMemRow；draft 只取 Width
type skillMemRow struct {
	Width uint32
}

// stub: 同上
func skillMemRows(cfg []byte) []skillMemRow { return nil }

// TODO-orphan: ORIG sub_46560b 無對應符號（未還原）
func sub_46560b(n int) []byte { return nil }

// stub: protocol core.go:271 BuildMonsterSoulsValue([]SoulVal, string) []byte；draft 用 []byte 版
func BuildMonsterSoulsValue(s []byte) []byte { return nil }

// stub: protocol core.go:123 checkAttrWidths(cfg []byte) error；draft 用 bool 斷言版
func checkAttrWidths(s AttrSnapshot) bool { return true }
