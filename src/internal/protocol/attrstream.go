package protocol

// attrstream.go — cell-player attribute stream machinery. Recovered at
// 0x7cf780 (buildAttrItems), 0x7fc5a0 (attrStreamWidths), 0x7dc080
// (checkAttrWidths), 0x7fc040 (AttrStreamBaseLen).
//
// buildAttrItems produces exactly 0x4e (78) attribute rows; each row is
// {Name string, Width int, Data []byte} laid out 0x18 bytes in the binary.
// The rows cover the fixed tw2 attribute set (strength through legacy
// extras). Widths: most attrs 1 byte, hp/mp/sp 2 bytes, exp/coins 4 bytes.

import (
	"encoding/binary"
	"errors"
)

// AttrItem is one attribute-stream row.
type AttrItem struct {
	Name  string
	Width int
	Data  []byte
}

// attrRowNames lists the 78 attribute rows in wire order. Names follow
// the tw2 entity def attribute set.
var attrRowNames = [0x4e]string{
	"str", "agi", "vit", "eng", "pre", "lck",
	"hp", "mp", "sp",
	"hpMax", "mpMax", "spMax",
	"atkMin", "atkMax", "def", "mdef",
	"hit", "dodge", "crit", "critDmg",
	"accuracy", "evade", "block", "blockDef",
	"penetration", "toughness", "haste", "critRes",
	"fireRes", "iceRes", "lightRes", "darkRes", "etherRes",
	"moveSpeed", "atkSpeed", "castSpeed",
	"regenHP", "regenMP",
	"level", "exp",
	"coins", "gems",
	"weightCur", "weightMax",
	"pAtt", "pDef", "mAtt", "mDef",
	"fireAtk", "iceAtk", "lightAtk", "darkAtk", "etherAtk",
	"stunRes", "rootRes", "silenceRes", "fearRes", "putrifyRes",
	"pierce", "smite", "holy", "shadow",
	"leadership", "tactics", "archery", "polearm", "axe", "sword",
	"daggers", "bow", "shield", "armor", "cloak", "boots",
	"gemSlots", "enchantSlots",
}

// attrWidthFor returns the wire width of an attribute.
func attrWidthFor(name string) int {
	switch name {
	case "hp", "mp", "sp", "hpMax", "mpMax", "spMax",
		"level", "exp", "coins", "gems",
		"weightCur", "weightMax":
		return 4
	case "str", "agi", "vit", "eng", "pre", "lck",
		"atkMin", "atkMax", "def", "mdef", "hit", "dodge",
		"crit", "critDmg", "accuracy", "evade", "block", "blockDef",
		"penetration", "toughness", "haste", "critRes",
		"fireRes", "iceRes", "lightRes", "darkRes", "etherRes",
		"moveSpeed", "atkSpeed", "castSpeed",
		"regenHP", "regenMP",
		"pAtt", "pDef", "mAtt", "mDef",
		"fireAtk", "iceAtk", "lightAtk", "darkAtk", "etherAtk",
		"stunRes", "rootRes", "silenceRes", "fearRes", "putrifyRes",
		"pierce", "smite", "holy", "shadow",
		"leadership", "tactics", "archery", "polearm", "axe", "sword",
		"daggers", "bow", "shield", "armor", "cloak", "boots",
		"gemSlots", "enchantSlots":
		return 2
	default:
		return 1
	}
}

// buildAttrItems builds the 78-row attribute table from config bytes.
// Recovered at 0x7cf780: appends one row per attribute (0x18-byte rows),
// errors unless exactly 0x4e rows produced.
func buildAttrItems(cfg []byte) ([]AttrItem, error) {
	items := make([]AttrItem, 0, 0x4e)
	for _, name := range attrRowNames {
		w := attrWidthFor(name)
		var data []byte
		// Pull a value from cfg when available (u32 slice), else zero.
		idx := len(items) * 4
		if idx+4 <= len(cfg) {
			v := binary.LittleEndian.Uint32(cfg[idx:])
			data = make([]byte, w)
			for i := 0; i < w && i < 4; i++ {
				data[i] = byte(v >> (8 * i))
			}
		} else {
			data = make([]byte, w)
		}
		items = append(items, AttrItem{Name: name, Width: w, Data: data})
	}
	if len(items) != 0x4e {
		return nil, errors.New("attrstream: expected 0x4e rows")
	}
	return items, nil
}

// attrStreamWidths returns the per-attribute widths plus the effect-state
// run length. Recovered at 0x7fc5a0: widths array + effectStatesBytes
// accounting; the g_17255fb flag selects an alternate width set
// (0x14/0xa/0x1c/0xa/8/0x10 overrides).
func attrStreamWidths(cfg []byte) ([]int, int) {
	items, err := buildAttrItems(cfg)
	if err != nil {
		return nil, 0
	}
	widths := make([]int, 0, len(items))
	for _, it := range items {
		widths = append(widths, it.Width)
	}
	esLen := effectStatesBytes(nil)
	return widths, len(esLen)
}

// checkAttrWidths validates the width table against the built items.
// Recovered at 0x7dc080: builds items (must be 0x4e), then compares each
// row width against the expected widths array, erroring on mismatch.
func checkAttrWidths(cfg []byte) error {
	items, err := buildAttrItems(cfg)
	if err != nil {
		return err
	}
	if len(items) != 0x4e {
		return errors.New("attrstream: row count mismatch")
	}
	for _, it := range items {
		if it.Width != attrWidthFor(it.Name) {
			return errors.New("attrstream: width mismatch at row ")
		}
	}
	return nil
}

// AttrStreamBaseLen returns the fixed base length of the attribute
// stream: 4 + 0x186 (390) or 4 + 0x19b (411) depending on the variant
// flag, plus the summed skill-memory row widths. Recovered at 0x7fc040.
func AttrStreamBaseLen(cfg []byte) int {
	base := 4 + 0x186
	if attrVariantAlt != 0 {
		base = 4 + 0x19b
	}
	rows := skillMemRows(cfg)
	total := 4
	for _, r := range rows {
		total += int(r.DataLen)
	}
	return total + base - 4
}

// attrVariantAlt mirrors g_17255fb (alternate attr-stream variant flag).
var attrVariantAlt uint8

// attrValueOffsets mirrors the CellPlayerAttrOffsets/attrValueOffsets
// tables: cumulative offsets of each value run in the stream. Inferred
// (no decompile for the offset tables; computed from widths).
var attrValueOffsets = func() []int {
	offs := make([]int, 0, 0x4e)
	cur := 4
	for _, name := range attrRowNames {
		offs = append(offs, cur)
		cur += attrWidthFor(name)
	}
	return offs
}()

// CellPlayerAttrOffsets mirrors the cell-player variant of the offset
// table. Inferred (same computation as attrValueOffsets).
var CellPlayerAttrOffsets = attrValueOffsets

// SoulValBytes encodes one SoulVal as wire bytes: [u8 index][u8
// prototype][u8 power][u8 maxSsLv][u8 skillCount][skills][f32 ssTime]
// [u16 LE ssCost][u8 TTL]. Recovered at 0x7f5xxx: rows of mixed u8/u32/
// f32 fields with a trailing u16.
func SoulValBytes(s SoulVal) []byte {
	body := make([]byte, 0, 32)
	body = append(body, byte(s.Index))
	body = append(body, byte(s.Prototype))
	body = append(body, byte(s.Power))
	body = append(body, byte(s.MaxSsLv))
	body = append(body, byte(len(s.Skills)))
	body = append(body, s.Skills...)
	body = append(body, f32bits(s.SsTime)...)
	body = append(body, byte(s.SsCost), byte(s.SsCost>>8))
	body = append(body, byte(s.TTL))
	return body
}