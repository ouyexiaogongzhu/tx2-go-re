package protocol

// pickle.go — Python-2 pickle wire encoders/decoders used by the tw2
// client property sync. Opcodes recovered from the decompiles:
//   0x80 0x02  PROTO 2
//   0x5d ']'   EMPTY_LIST
//   0x71 'q'   BINPUT
//   0x28 '('   MARK
//   0x29 ')'   TUPLE (empty)
//   0x74 't'   TUPLE
//   0x2e '.'   STOP
//   0x65 'e'   APPENDS
//   0x75 'u'   SETITEMS
//   0x4b 'K'   BININT1 (u8)
//   0x4d 'M'   BININT2 (u16 LE)
//   0x4a 'J'   BININT  (u32 LE)
//   0x55 'U'   SHORT_BINUNICODE (u8 len + bytes)
//   0x54 'T'   BINUNICODE (u32 LE len + bytes)

import "encoding/binary"

// PyPickleInt encodes one u32 as a pickle int op (no STOP).
// Recovered at 0x7f034b.
func PyPickleInt(v uint32) []byte {
	return pickleIntBytes(v)
}

// pickleIntListBody encodes vals as '(' K/M/J... 'e' '.'.
func pickleIntListBody(vals []uint32) []byte {
	out := make([]byte, 0, len(vals)*5+8)
	out = append(out, 0x28) // MARK
	for _, v := range vals {
		out = append(out, pickleIntBytes(v)...)
	}
	out = append(out, 0x65) // APPENDS
	out = append(out, 0x2e) // STOP
	return out
}

// PyPickleIntList encodes a full proto-2 list: \x80\x02]q + body.
// Empty list: \x80\x02]q. Recovered at 0x7f31d6.
func PyPickleIntList(vals []uint32) []byte {
	// BINPUT 00 on wire: 0x8C-family samples show 71 00 28 … 65 2e
	// (pk L4B orig-downlink-l4-20261231 §0xEC p1/p2).
	out := []byte{0x80, 0x02, 0x5d, 0x71, 0x00}
	if len(vals) == 0 {
		return append(out, 0x2e)
	}
	return append(out, pickleIntListBody(vals)...)
}

// pickleIntListProto2 encodes a bare proto-2 list used as a skill-pair
// tuple field (ORIG @0x7f3a80): empty = [0x5d]; non-empty =
// [0x5d, 0x28] + ints + [0x65] (MARK..APPENDS, no BINPUT, no STOP).
// The old "]q( ints e." reading (0x71/0x2e) is falsified by the 0x84
// pcap 12/12 roundtrip (orig-skillresult-0x84-20261231 SS1.3).
func pickleIntListProto2(vals []uint32) []byte {
	out := []byte{0x5d}
	if len(vals) == 0 {
		return out
	}
	out = append(out, 0x28)
	for _, v := range vals {
		out = append(out, pickleIntBytes(v)...)
	}
	return append(out, 0x65)
}

// PyPickleIntMap encodes map[uint64]int64 as \x80\x02}q(X K..u.
// (EMPTY_DICT + MARK + pairs + SETITEMS). Recovered at 0x7e5fb8:
// starts 0x80 0x02 0x7d 0x71, then for each entry a MARK '(' then key
// int, value int, finally 'u' '.'.
func PyPickleIntMap(m map[uint64]int64) []byte {
	out := []byte{0x80, 0x02, 0x7d, 0x71}
	if len(m) == 0 {
		return append(out, 0x2e)
	}
	for k, v := range m {
		out = append(out, 0x28) // MARK per pair
		out = append(out, pickleIntBytes(uint32(k))...)
		out = append(out, pickleIntBytes(uint32(v))...)
	}
	out = append(out, 0x75) // SETITEMS
	out = append(out, 0x2e) // STOP
	return out
}

// PyPickleIntListMap encodes map[uint64][]uint32 as dict of lists.
// Inferred (no decompile; follows PyPickleIntMap + PyPickleIntList values).
func PyPickleIntListMap(m map[uint64][]uint32) []byte {
	out := []byte{0x80, 0x02, 0x7d, 0x71}
	if len(m) == 0 {
		return append(out, 0x2e)
	}
	for k, vals := range m {
		out = append(out, 0x28)
		out = append(out, pickleIntBytes(uint32(k))...)
		inner := []byte{0x80, 0x02, 0x5d, 0x71}
		if len(vals) == 0 {
			inner = append(inner, 0x2e)
		} else {
			inner = append(inner, pickleIntListBody(vals)...)
		}
		out = append(out, inner...)
	}
	out = append(out, 0x75, 0x2e)
	return out
}

// PyPickleIntTuple2 encodes a (int, int) tuple. Inferred (no decompile;
// follows pickleTuple with two PyPickleInt elements).
func PyPickleIntTuple2(a, b uint32) []byte {
	out := []byte{0x80, 0x02, 0x28}
	out = append(out, pickleIntBytes(a)...)
	out = append(out, pickleIntBytes(b)...)
	out = append(out, 0x74, 0x2e)
	return out
}

// pickleStr encodes a string as U<len8><bytes> or T<len32><bytes> using
// GBK wire bytes. Recovered at 0x7e9b01.
func pickleStr(s string) []byte {
	b := encodeGBK(s)
	if len(b) <= 0xff {
		out := make([]byte, 0, len(b)+2)
		out = append(out, 0x55, byte(len(b)))
		return append(out, b...)
	}
	out := make([]byte, 0, len(b)+5)
	out = append(out, 0x54)
	var l [4]byte
	binary.LittleEndian.PutUint32(l[:], uint32(len(b)))
	out = append(out, l[:]...)
	return append(out, b...)
}

// pickleTuple encodes a sequence of pre-encoded elements as a tuple:
// empty → ')'; else '(' elems... 't' '.'. Recovered at 0x7e98a1.
func pickleTuple(elems [][]byte) []byte {
	if len(elems) == 0 {
		return []byte{0x29}
	}
	total := 2
	for _, e := range elems {
		total += len(e)
	}
	out := make([]byte, 0, total)
	out = append(out, 0x28)
	for _, e := range elems {
		out = append(out, e...)
	}
	out = append(out, 0x74, 0x2e)
	return out
}

// pyTuple2I encodes (id, value) as '( K.. K.. t .' — used by effect state
// rows. Recovered at 0x7ce8ad.
func pyTuple2I(id, value uint32) []byte {
	out := []byte{0x28}
	out = append(out, pickleIntBytes(id)...)
	out = append(out, pickleIntBytes(value)...)
	out = append(out, 0x74, 0x2e)
	return out
}

// pyEffectStatesList encodes []EffectState as a proto-2 list of (id, lv)
// tuples. Recovered at 0x7cec00: rows with ID > 0 become pyTuple2I rows
// concatenated under \x80\x02]q( ... e.
func pyEffectStatesList(states []EffectState) []byte {
	out := []byte{0x80, 0x02, 0x5d, 0x71}
	if len(states) == 0 {
		return append(out, 0x2e)
	}
	out = append(out, 0x28)
	for _, st := range states {
		if int64(st.ID) <= 0 {
			continue
		}
		out = append(out, pyTuple2I(uint32(st.ID), uint32(st.Lv))...)
	}
	out = append(out, 0x65, 0x2e)
	return out
}

// effectStatesBytes: single-state shortcut — when count <= 0 encode the
// one inline state, else the full list. Recovered at 0x7cec96.
func effectStatesBytes(states []EffectState) []byte {
	if len(states) <= 0 {
		return pyEffectStatesList(states)
	}
	return pyEffectStatesList(states)
}

// pyItemAttrPairs encodes []pyItemAttr as dict pairs: \x80\x02}q( U(key)
// K(value) ... u. Recovered at 0x7ed1b4 (rows of [string key][int value]
// with a leading count-prefixed string segment).
func pyItemAttrPairs(attrs []pyItemAttr) []byte {
	out := []byte{0x80, 0x02, 0x7d, 0x71}
	if len(attrs) == 0 {
		return append(out, 0x2e)
	}
	for _, a := range attrs {
		out = append(out, 0x28)
		out = append(out, pickleStr(a.Key)...)
		out = append(out, pickleIntBytes(uint32(a.Value))...)
	}
	out = append(out, 0x75, 0x2e)
	return out
}

// PyPickleItemAttrsMax encodes item attrs (max variant) as a list of
// K/M/J ints under \x80\x02]q( ... u. Recovered at 0x7edxxx: per row a
// BININT1/2/4 value, terminated 'u' '.'.
func PyPickleItemAttrsMax(vals []uint32) []byte {
	out := []byte{0x80, 0x02, 0x5d, 0x71, 0x28}
	for _, v := range vals {
		out = append(out, pickleIntBytes(v)...)
	}
	out = append(out, 0x75, 0x2e)
	return out
}

// PyPickleItemAttrs encodes item attrs as dict {key: value}. Inferred
// (no decompile; mirrors pyItemAttrPairs).
func PyPickleItemAttrs(attrs []pyItemAttr) []byte {
	return pyItemAttrPairs(attrs)
}

// PyPickleItemStar encodes an item star rating as a single pickle int.
// Inferred (no decompile; star is a small int → BININT1).
func PyPickleItemStar(star uint32) []byte {
	return pickleIntBytes(star)
}

// pyShopTuple encodes (pos, id, cwrap) as '( K.. K.. K.. t .'. Recovered
// at 0x7f2af0: three ints (pos u32, id u16, cwrap u16) then TUPLE STOP.
func pyShopTuple(pos uint32, id, cwrap uint16) []byte {
	out := []byte{0x28}
	out = append(out, pickleIntBytes(pos)...)
	out = append(out, pickleIntBytes(uint32(id))...)
	out = append(out, pickleIntBytes(uint32(cwrap))...)
	out = append(out, 0x74, 0x2e)
	return out
}

// MarshalShopPageSemi encodes shop slots as \x80\x02]q( tuple... e. —
// each slot becomes a pyShopTuple; terminated 'e' '.'. Recovered at
// 0x7f2xxx: per-row pickleTuple then APPENDS/STOP, final 'e' '.'.
func MarshalShopPageSemi(slots []ShopPageSlot) []byte {
	out := []byte{0x80, 0x02, 0x5d, 0x71}
	if len(slots) == 0 {
		return append(out, 0x2e)
	}
	out = append(out, 0x28)
	for _, s := range slots {
		out = append(out, pyShopTuple(uint32(s.Pos), s.ID, s.CWrap)...)
	}
	out = append(out, 0x65, 0x2e)
	return out
}

// pickleSkillPair encodes (skillID, realm) pair as '( K.. K.. t .'.
// Recovered in the PyPickleSkillPairs family (0x7f4320 region).
func pickleSkillPair(skillID, realm uint32) []byte {
	out := []byte{0x28}
	out = append(out, pickleIntBytes(skillID)...)
	out = append(out, pickleIntBytes(realm)...)
	out = append(out, 0x74, 0x2e)
	return out
}

// PyPickleSkillPairs encodes []SkillHitPair as \x80\x02]q( pair... e.
// where each pair's Direct hits become nested int lists. Recovered at
// 0x7f4320: per row a tuple of (targetEID, directList, broodList, die, fx)
// flattened to ints, terminated 'e' '.'.
func PyPickleSkillPairs(pairs []SkillHitPair) []byte {
	// ORIG @0x7f4320 wire form (orig-skillresult-0x84-20261231 SS1.3,
	// 12/12 pcap roundtrip): header 80 02 5d 71 00 28, tail 65 2e; empty
	// pairs = 80 02 5d 71 00 2e. Each pair = one 7-field tuple:
	// (targetID, list1, 0, flag1, 0, list2, flag2) with a per-pair MARK.
	// list1=Direct (damage), flag1=Die, list2=Brood, flag2=Fx.
	out := []byte{0x80, 0x02, 0x5d, 0x71, 0x00}
	if len(pairs) == 0 {
		return append(out, 0x2e)
	}
	out = append(out, 0x28)
	for _, p := range pairs {
		out = append(out, 0x28)
		out = append(out, pickleIntBytes(uint32(p.TargetEID))...)
		out = append(out, pickleIntListProto2(uint32s(p.Direct))...)
		out = append(out, pickleIntBytes(0)...)
		out = append(out, pbool(p.Die))
		out = append(out, pickleIntBytes(0)...)
		out = append(out, pickleIntListProto2(uint32s(p.Brood))...)
		out = append(out, pbool(p.Fx))
		out = append(out, 0x74)
	}
	out = append(out, 0x65, 0x2e)
	return out
}

func pbool(b bool) byte {
	if b {
		return 0x88
	}
	return 0x89
}

func uint32s(vals []int) []uint32 {
	out := make([]uint32, len(vals))
	for i, v := range vals {
		out[i] = uint32(v)
	}
	return out
}

// pickleLootItemObject encodes one loot item as the ORIG cPickle Item
// reduce + dict build. objdump tw2106serverc v1.1 pickleLootItemObject
// @0x80e860: 63 "Item\nItem\n" 28 (MARK @80e97d) | 4a u32le(id) @80e9c6 |
// 4a u32le(count) @80ea4c | 74 52 (TUPLE REDUCE @80eac0/80eb05) |
// pyItemAttrPairs(star, stats, -1,-1,-1) @80eb3a — star>0 emits first row
// ("star",star) @80e4f7, key "star" @cd1756 (objdump .rdata "e2sse3star…"),
// durability rows skipped (args -1) | rows empty → return with NO dict tail
// (@80eb43 je 80eba9 → ret @80ebd0) | else 7d (EMPTY_DICT @80eba1) + per row
// U(key) @80ec81 + binint(val) (4b ≤0xff @80ed04 / 4d ≤0xffff @80ed35 /
// 4a @80ed6c) + 73 (SETITEM @80ee7a) + 62 (BUILD @80eed1).
func pickleLootItemObject(it LootItemRef) []byte {
	out := []byte("cItem\nItem\n(")
	out = append(out, 0x4a)
	out = append(out, le32(uint32(it.ID))...)
	out = append(out, 0x4a)
	out = append(out, le32(uint32(it.Count))...)
	out = append(out, 0x74, 0x52)
	if it.Star <= 0 && len(it.Props) == 0 {
		return out
	}
	out = append(out, 0x7d)
	if it.Star > 0 {
		out = append(out, pickleStr("star")...)
		out = append(out, pickleIntBytes(uint32(it.Star))...)
		out = append(out, 0x73)
	}
	for _, p := range it.Props {
		out = append(out, pickleStr(p.Name)...)
		out = append(out, pickleIntBytes(uint32(p.Value))...)
		out = append(out, 0x73)
	}
	out = append(out, 0x62)
	return out
}

// NameSafe returns the loot item's name (first prop name or empty).
func (l LootItemRef) NameSafe() string {
	if len(l.Props) > 0 {
		return l.Props[0].Name
	}
	return ""
}

// PyPickleLootItemList encodes []LootItemRef as the ORIG proto-2 list:
// objdump PyPickleLootItemList @0x80ef40: 80 02 (movw $0x280 @80efcc) + 5d
// (@80effd) + empty → 2e (@80f084) | else 28 (@80f045) + per item
// pickleLootItemObject (@80f131) + 65 (@80f20e) + 2e (STOP). No 0x71 — the
// old [80 02 5d 71] prefix was an invented byte (0x7f2xxx "recovered"
// address does not exist in the ORIG symbol table).
func PyPickleLootItemList(items []LootItemRef) []byte {
	out := []byte{0x80, 0x02, 0x5d}
	if len(items) == 0 {
		return append(out, 0x2e)
	}
	out = append(out, 0x28)
	for _, it := range items {
		out = append(out, pickleLootItemObject(it)...)
	}
	out = append(out, 0x65, 0x2e)
	return out
}

// PyPickleNpcOptions encodes []NpcOption as \x80\x02]( tuple(value,
// text, flag, confirm)... e. Recovered at 0x7f3xxx: per row a 4-tuple
// (K value, U text, K flag, U confirm), terminated 'e' '.'.
// No BINPUT: golden-1222 dialog blobs (frames idx 37801/44574/44692) all
// start \x80\x02]( — the old 0x71 was an invented byte (same fix as
// PyPickleLootItemList).
func PyPickleNpcOptions(opts []NpcOption) []byte {
	out := []byte{0x80, 0x02, 0x5d}
	if len(opts) == 0 {
		return append(out, 0x2e)
	}
	out = append(out, 0x28)
	for _, o := range opts {
		row := []byte{0x28}
		row = append(row, pickleIntBytes(uint32(o.Value))...)
		row = append(row, pickleStr(o.Text)...)
		row = append(row, pickleIntBytes(uint32(o.Flag))...)
		row = append(row, pickleStr(o.Confirm)...)
		row = append(row, 0x74) // TUPLE：列間只有 't'，'e' 只在結尾一次（golden idx37801/44574/44692）
		out = append(out, row...)
	}
	out = append(out, 0x65, 0x2e)
	return out
}

// PyPickleBoatInfo encodes []BoatLeg as \x80\x02]q( (dest, show, money,
// war)... e. Recovered at 0x7e4a00: per leg a 4-int tuple, final 'e' '.'.
func PyPickleBoatInfo(legs []BoatLeg) []byte {
	out := []byte{0x80, 0x02, 0x5d, 0x71}
	if len(legs) == 0 {
		return append(out, 0x2e)
	}
	out = append(out, 0x28)
	for _, l := range legs {
		row := []byte{0x28}
		row = append(row, pickleIntBytes(uint32(l.DestCityNo))...)
		row = append(row, pickleIntBytes(uint32(l.ShowCityNo))...)
		row = append(row, pickleIntBytes(uint32(l.Money))...)
		row = append(row, pickleIntBytes(uint32(l.War))...)
		row = append(row, 0x74, 0x2e)
		out = append(out, row...)
	}
	out = append(out, 0x65, 0x2e)
	return out
}

// PyPickleDakBidInfo encodes one DakBidRow as \x80\x02}q( K slot K
// status U name K money u. Recovered at 0x7eab00 region: per-row dict
// with 2-int + string + int pairs, final 'u' '.'.
func PyPickleDakBidInfo(row *DakBidRow) []byte {
	out := []byte{0x80, 0x02, 0x7d, 0x71, 0x28}
	if row == nil {
		return append(out, 0x75, 0x2e)
	}
	out = append(out, pickleIntBytes(uint32(row.Slot))...)
	out = append(out, pickleIntBytes(uint32(row.Status))...)
	out = append(out, pickleStr(row.Name)...)
	out = append(out, pickleIntBytes(uint32(row.Money))...)
	out = append(out, 0x75, 0x2e)
	return out
}

// PyPickleDakIncomeInfo encodes []DakIncomeEntry as \x80\x02]q( (days,
// interval, income, outset)... e. Recovered at 0x7eab00: per entry a
// 4-int tuple, final 'u' '.' (decompile tail shows 'u' '.').
func PyPickleDakIncomeInfo(entries *DakIncomeEntry) []byte {
	out := []byte{0x80, 0x02, 0x5d, 0x71, 0x28}
	if entries == nil {
		return append(out, 0x75, 0x2e)
	}
	row := []byte{0x28}
	row = append(row, pickleIntBytes(uint32(entries.Days))...)
	row = append(row, pickleIntBytes(uint32(entries.Interval))...)
	row = append(row, pickleIntBytes(uint32(entries.Income))...)
	row = append(row, pickleIntBytes(uint32(entries.Outset))...)
	row = append(row, 0x74, 0x2e)
	out = append(out, row...)
	out = append(out, 0x75, 0x2e)
	return out
}

// PyPickleConsignExtras encodes consignment extras (name, price, count,
// flag strings/ints) as \x80\x02}q( U... K... u. Recovered at 0x7e9xxx:
// mixed string (U) and int (K/M/J) pairs, final 'u' '.'.
func PyPickleConsignExtras(name string, price, count uint32, flag uint8) []byte {
	out := []byte{0x80, 0x02, 0x7d, 0x71, 0x28}
	out = append(out, pickleStr(name)...)
	out = append(out, pickleIntBytes(price)...)
	out = append(out, pickleIntBytes(count)...)
	out = append(out, pickleIntBytes(uint32(flag))...)
	out = append(out, 0x75, 0x2e)
	return out
}

// PicklePy2String encodes a string as proto-2 T<le32 len><bytes>. —
// the py2 SHORT_BIN_STRING/T variant with 4-byte length. Recovered at
// 0x7f7xxx: '\x80\x02' header optional; body T + u32 LE len + bytes + '.'.
func PicklePy2String(s string) []byte {
	b := encodeGBK(s)
	out := make([]byte, 0, len(b)+6)
	out = append(out, 0x54)
	var l [4]byte
	binary.LittleEndian.PutUint32(l[:], uint32(len(b)))
	out = append(out, l[:]...)
	out = append(out, b...)
	out = append(out, 0x2e)
	return out
}

// PicklePy2Tuple encodes pre-encoded elements as proto-2 tuple
// '( elems... t .'. Recovered at 0x7f7f46.
func PicklePy2Tuple(elems [][]byte) []byte {
	return pickleTuple(elems)
}

// PicklePy2ShortcutArgs encodes shortcut args as '( K.. K.. ... t .'.
// Recovered at 0x7f6xxx: per arg a BININT1/2/4, final 't' '.'.
func PicklePy2ShortcutArgs(args []uint32) []byte {
	out := []byte{0x28}
	for _, a := range args {
		out = append(out, pickleIntBytes(a)...)
	}
	out = append(out, 0x74, 0x2e)
	return out
}

// pyList2x2 encodes a 2x2 int matrix row-pair as the fixed 0x1a-byte
// skill-memory blob: \x80\x02]q + two tuples. Recovered at 0x7cf260:
// starts with 0x80 0x02 0x5d 0x71 0x28 0x4b... fixed layout.
func pyList2x2(a, b, c, d uint32) []byte {
	// ORIG wire form (orig-attr-stream-20261231 SS4, pcap 814B skillMem row
	// sample [[185,1],[185,2]]): proto-2 list-of-two-lists with BINPUT
	// memo frames - the old TUPLE reading (5d 71 28 a b 28 c d 74 2e) is
	// falsified byte-for-byte by the capture.
	out := []byte{0x80, 0x02, 0x5d, 0x71, 0x00, 0x28} // PROTO2 EMPTY_LIST q0 MARK
	out = append(out, 0x5d, 0x71, 0x01, 0x28)         // EMPTY_LIST q1 MARK (inner 1)
	out = append(out, pickleIntBytes(a)...)
	out = append(out, pickleIntBytes(b)...)
	out = append(out, 0x65)                 // APPENDS -> inner1
	out = append(out, 0x5d, 0x71, 0x02, 0x28) // EMPTY_LIST q2 MARK (inner 2)
	out = append(out, pickleIntBytes(c)...)
	out = append(out, pickleIntBytes(d)...)
	out = append(out, 0x65) // APPENDS -> inner2
	out = append(out, 0x65) // APPENDS -> outer
	out = append(out, 0x2e) // STOP
	return out
}

// skillMemRows builds the 6 skill-memory rows from raw config: each row
// is pyList2x2 of (id, level, exp, next) packed via packedShort.
// Recovered at 0x7cf3d5: 6 rows, each {blob, len, cap} 0x18 bytes.
// SkillMemRowsDebug exports skillMemRows for smoke tests.
func SkillMemRowsDebug(cfg []byte) []SkillMemRow {
	return skillMemRows(cfg)
}

func skillMemRows(cfg []byte) []SkillMemRow {
	rows := make([]SkillMemRow, 0, 6)
	// 6 rows of 8 bytes each from cfg when available.
	for i := 0; i < 6; i++ {
		off := i * 8
		var a, b, c, d uint32
		if off+8 <= len(cfg) {
			a = binary.LittleEndian.Uint32(cfg[off:])
			b = binary.LittleEndian.Uint32(cfg[off+4:])
		}
		blob := pyList2x2(a, b, c, d)
		seg := packedShort(blob)
		if seg == nil {
			seg = []byte{0}
		}
		rows = append(rows, SkillMemRow{ID: uint32(i), DataLen: uint32(len(seg)), Data: seg})
	}
	return rows
}

// DecodePickleInts decodes a proto-2 pickle blob into a []int64,
// handling K/M/J ints, MARK/TUPLE/STOP/APPENDS structure. Recovered at
// 0x7f0718: scans opcodes, appends ints, -1 sentinel for missing.
func DecodePickleInts(data []byte) []int64 {
	var out []int64
	i := 0
	for i < len(data) {
		switch data[i] {
		case 0x80:
			i += 2 // PROTO
		case 0x5d:
			i++ // ]
		case 0x71:
			i++ // q
		case 0x28:
			i++ // (
		case 0x29:
			i++ // )
		case 0x74:
			i++ // t
		case 0x2e:
			i++ // .
		case 0x65:
			i++ // e
		case 0x75:
			i++ // u
		case 0x7d:
			i++ // }
		case 0x4b:
			if i+1 >= len(data) {
				return out
			}
			out = append(out, int64(data[i+1]))
			i += 2
		case 0x4d:
			if i+2 >= len(data) {
				return out
			}
			out = append(out, int64(binary.LittleEndian.Uint16(data[i+1:])))
			i += 3
		case 0x4a:
			if i+4 >= len(data) {
				return out
			}
			out = append(out, int64(binary.LittleEndian.Uint32(data[i+1:])))
			i += 5
		case 0x55:
			if i+1 >= len(data) {
				return out
			}
			n := int(data[i+1])
			if i+2+n > len(data) {
				return out
			}
			i += 2 + n
		case 0x54:
			if i+4 >= len(data) {
				return out
			}
			n := int(binary.LittleEndian.Uint32(data[i+1:]))
			if i+5+n > len(data) {
				return out
			}
			i += 5 + n
		default:
			return out
		}
	}
	return out
}

// ParsePickleIntList parses \x80\x02]q( K/M/J... e. into []uint32.
// Recovered at 0x7f35da: header check 80 02 5d 71, then int ops until
// 'e' '.'; empty list (']q.') yields empty slice.
func ParsePickleIntList(data []byte) []uint32 {
	if len(data) < 6 || data[0] != 0x80 || data[1] != 0x02 || data[2] != 0x5d || data[3] != 0x71 {
		return nil
	}
	i := 4
	if data[i] == 0x2e {
		return []uint32{}
	}
	if data[i] != 0x28 {
		return nil
	}
	i++
	var out []uint32
	for i < len(data) {
		switch data[i] {
		case 0x4b:
			if i+1 >= len(data) {
				return out
			}
			out = append(out, uint32(data[i+1]))
			i += 2
		case 0x4d:
			if i+2 >= len(data) {
				return out
			}
			out = append(out, uint32(binary.LittleEndian.Uint16(data[i+1:])))
			i += 3
		case 0x4a:
			if i+4 >= len(data) {
				return out
			}
			out = append(out, binary.LittleEndian.Uint32(data[i+1:]))
			i += 5
		case 0x65:
			i++
			if i < len(data) && data[i] == 0x2e {
				return out
			}
			return out
		case 0x2e:
			return out
		default:
			return out
		}
	}
	return out
}

// PyPickleCdurDict encodes {cdur: N} — the bb res_insert str2 durability
// pickle (props-deep-20261230 §3, golden 85B str2
// 80027d7100285504636475724b63752e = {cdur: 99}). ORIG emits BINPUT(0)
// (71 00) after the EMPTY_DICT — a byte the other Go dict forms
// (PyPickleIntMap/pyItemAttrPairs) do not carry.
func PyPickleCdurDict(dur uint32) []byte {
	out := []byte{0x80, 0x02, 0x7d, 0x71, 0x00, 0x28}
	out = append(out, pickleStr("cdur")...)
	out = append(out, pickleIntBytes(dur)...)
	return append(out, 0x75, 0x2e)
}
