package protocol

// ORIG down 0x83 wire spec: orig-spec-0x83-20261231 (pcap 113 down frames,
// byte-strict segmentation passed 80 AttackResult / 33 MonsterShowItem).
// Envelope is the plain varlen form [op 0x83][len BE16][payload] — NOT the
// 0xb8 mercury envelope the sig-inferred BuildAttackResult emits.

// BuildAttackResult83 encodes ORIG BuildAttackResult @0x7e5520 (plen=27):
// payload = [u32 atk LE][u32 def LE][u8 flag 1=hit/0=miss][u16 0]
//           [u32 dmg LE][04 80 02 29 2e kill][04 80 02 29 2e 00].
// Kill frames are sent by killMonsterBy.func3 with constant dmg=100
// (pseudo killMonsterBy.c: BuildAttackResult(x, monID, 1, 0, 0x64, 1, 0, 0)).
func BuildAttackResult83(atkEID, defEID uint32, flag bool, dmg uint32, kill bool) []byte {
	if !flag {
		dmg = 0
	}
	kb := byte(0)
	if kill {
		kb = 1
	}
	fb := byte(0)
	if flag {
		fb = 1
	}
	p := make([]byte, 0, 27)
	p = append(p, le32(atkEID)...)
	p = append(p, le32(defEID)...)
	p = append(p, fb, 0, 0)
	p = append(p, le32(dmg)...)
	p = append(p, 4, 0x80, 0x02, 0x29, 0x2e, kb, 4, 0x80, 0x02, 0x29, 0x2e, 0)
	return stallVarlen(0x83, p)
}

// BuildMonsterShowItem83 encodes ORIG BuildMonsterShowItem @0x7edc80
// (onCorpseUse loot popup, plen=10+nameLen+24):
// payload = [u32 LE slot|0x21<<16][u16 LE slot][u8 page=0][u8 subslot]
//           + BuildStallItemInfo(...)  (same ITEM_INFO layout as stall).
// shortcut: slot allocation rule (which window id when) is unresolved in
// the spec (0x87/0x88/0xaa/0xb3 observed); caller must pass the slot.
func BuildMonsterShowItem83(slot uint16, sub uint8, itemID uint16, nameB []byte, it StallItemInfo) []byte {
	p := make([]byte, 0, 40)
	win := uint32(slot) | 0x21<<16
	p = append(p, le32(win)...)
	p = append(p, le16(slot)...)
	p = append(p, 0, sub)
	p = append(p, BuildStallItemInfo(itemID, nameB, it)...)
	return stallVarlen(0x83, p)
}
