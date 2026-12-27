// build_stall.go — G14: SystemTrader stall wire, BW-CKS verified format
// (claim shop-wire-npc-store; reference impl tx2/server-emu/bin/tx2_shop_wire.py,
// pytest 295 passed). Byte-exact port of the Python builders:
//
//	Framing: varlen_msg = [mid u8][len BE16][body]; body starts with the
//	entityID u32 LE (servconn.cpp:1450-1464, wire id = 0x80|exposedIndex).
//
//	SystemTrader def 0304c62b type 119:
//	  c2s  use()=0x80 turnPage(page,stamp)=0x81 detail(page,pos)=0x82
//	       buy(page,pos,count)=0x83 (玩家賣給 NPC) sell(page,pos,count,
//	       destPage,destPos)=0x84 (玩家向 NPC 買) retrieve()=0x85
//	  s2c  stall_open(NPC_NO u16, page u8, RATIO f32, ITEM_INFO)=0x80
//	       stall_send_keep(NPC_NO, page, STAMP u64)=0x81
//	       stall_send_semi(NPC_NO, page, STAMP, PYTHON marshal rows)=0x82
//	       stall_send_full(NPC_NO, page, pos, ITEM_INFO)=0x83
//	       stall_retrieve(ITEM_INFO)=0x84
//	  Avatar: npc_dialog(OBJECT_ID, string, QLAYER, PYTHON)=0xA6;
//	       cash property wire id 24 → 0x40|24 = 0x58 u32.
//	  Role: res_insert=0xAE (kind u8 + ITEM_INFO + page u8 + pos u8),
//	       res_remove=0xAF (kind u8 + page u8 + pos u8).
//
//	ITEM_INFO (ea6b2959 FixedDict, AllowNone): [0x01 presence] then def
//	order: name packed_str(GBK) / id u16 / type u8 / stype u8 / pr u32 /
//	rpr u32 / wt u16 / lv u8 / mwrap u16 / cwrap u16 / ntr u8 / nconsign
//	u8 / ulm u8 / nsv u8 / other packed_str.
//
//	PYTHON = marshal protocol 2: list '[' + u32le count; tuple '(' +
//	u32le count; int 'i' (0x69) + i32le; str 'u' (0x75) + u32le len +
//_UTF-8 bytes.
package protocol

import "encoding/binary"

// StallSemiRow is one stall_send_semi grid row: (pos, item_id, cwrap).
type StallSemiRow struct {
	Pos    int
	ItemID int
	Cwrap  int
}

// StallItemInfo carries the ITEM_INFO fields that vary per item; the rest
// use ITEM_INFO defaults (0/empty), same as tx2_items.ITEM_INFO_DEFAULTS.
type StallItemInfo struct {
	Name   string // GBK wire name
	Type   uint8
	Stype  uint8
	Pr     uint32 // buy price (MONEY u32)
	Rpr    uint32
	Wt     uint16
	Lv     uint8
	Mwrap  uint16
	Cwrap  uint16
	Ntr    uint8
	Nconsg uint8
	Ulm    uint8
	Nsv    uint8
	Other  string // cPickle blob, empty when none
}

// stallPackedInt mirrors tx2_items.packed_int (binary_stream.hpp:231):
// <255 → one byte; >=255 → 0xFF + 3-byte LE.
func stallPackedInt(n int) []byte {
	if n >= 255 {
		out := []byte{0xff, byte(n), byte(n >> 8), byte(n >> 16)}
		return out
	}
	return []byte{byte(n)}
}

// stallPackedStr mirrors tx2_items.packed_str: packed_int(len)+raw bytes.
func stallPackedStr(b []byte) []byte {
	out := stallPackedInt(len(b))
	return append(out, b...)
}

// BuildStallItemInfo encodes one ITEM_INFO element (0x01 presence + 15
// fields in def order). nameB is the GBK wire bytes of the name.
func BuildStallItemInfo(itemID uint16, nameB []byte, it StallItemInfo) []byte {
	out := make([]byte, 0, 64)
	out = append(out, 0x01) // AllowNone presence flag
	out = append(out, stallPackedStr(nameB)...)
	out = append(out, byte(itemID), byte(itemID>>8))
	out = append(out, it.Type, it.Stype)
	out = append(out, byte(it.Pr), byte(it.Pr>>8), byte(it.Pr>>16), byte(it.Pr>>24))
	out = append(out, byte(it.Rpr), byte(it.Rpr>>8), byte(it.Rpr>>16), byte(it.Rpr>>24))
	out = append(out, byte(it.Wt), byte(it.Wt>>8))
	out = append(out, it.Lv)
	out = append(out, byte(it.Mwrap), byte(it.Mwrap>>8))
	out = append(out, byte(it.Cwrap), byte(it.Cwrap>>8))
	out = append(out, it.Ntr, it.Nconsg, it.Ulm, it.Nsv)
	out = append(out, stallPackedStr([]byte(it.Other))...)
	return out
}

// stallVarlen frames body as [mid][len BE16][body] (tx2_wire.varlen_msg).
func stallVarlen(mid byte, body []byte) []byte {
	out := make([]byte, 0, len(body)+3)
	out = append(out, mid, byte(len(body)>>8), byte(len(body)))
	return append(out, body...)
}

// MarshalPyV2Int encodes a Python marshal protocol-2 int ('i' + i32le).
func MarshalPyV2Int(v int) []byte {
	out := []byte{0x69}
	var s [4]byte
	binary.LittleEndian.PutUint32(s[:], uint32(int32(v)))
	return append(out, s[:]...)
}

// MarshalPyV2Str encodes a Python marshal protocol-2 short unicode string
// ('u' + u32le len + UTF-8 bytes).
func MarshalPyV2Str(s string) []byte {
	out := []byte{0x75}
	var l [4]byte
	binary.LittleEndian.PutUint32(l[:], uint32(len(s)))
	out = append(out, l[:]...)
	return append(out, s...)
}

// MarshalPyV2SemiRows encodes [(pos,item_id,cwrap),...] as a marshal v2
// list of 3-int tuples (stall_send_semi PYTHON payload).
func MarshalPyV2SemiRows(rows []StallSemiRow) []byte {
	out := []byte{'[', 0, 0, 0, 0}
	var l [4]byte
	binary.LittleEndian.PutUint32(l[:], uint32(len(rows)))
	out[1] = l[0]
	out[2] = l[1]
	out[3] = l[2]
	for _, r := range rows {
		out = append(out, '(')
		binary.LittleEndian.PutUint32(l[:], 3)
		out = append(out, l[0], l[1], l[2], l[3])
		out = append(out, MarshalPyV2Int(r.Pos)...)
		out = append(out, MarshalPyV2Int(r.ItemID)...)
		out = append(out, MarshalPyV2Int(r.Cwrap)...)
	}
	return out
}

// MarshalPyV2NpcOptions encodes [(id,text,flag,confirm),...] as a marshal
// v2 list of 4-element tuples (npc_dialog PYTHON payload; strings UTF-8).
func MarshalPyV2NpcOptions(opts []NpcOption) []byte {
	out := []byte{'[', 0, 0, 0, 0}
	var l [4]byte
	binary.LittleEndian.PutUint32(l[:], uint32(len(opts)))
	out[1] = l[0]
	out[2] = l[1]
	out[3] = l[2]
	for _, o := range opts {
		out = append(out, '(')
		binary.LittleEndian.PutUint32(l[:], 4)
		out = append(out, l[0], l[1], l[2], l[3])
		out = append(out, MarshalPyV2Int(o.Value)...)
		out = append(out, MarshalPyV2Str(o.Text)...)
		out = append(out, MarshalPyV2Int(o.Flag)...)
		out = append(out, MarshalPyV2Str(o.Confirm)...)
	}
	return out
}

// BuildStallOpen encodes s2c stall_open 0x80:
// [eid u32][NPC_NO u16][page_count u8][RATIO f32][ITEM_INFO or \x00 none].
func BuildStallOpen(eid uint32, npcNo uint16, pageCount uint8, ratio float32, itemInfo []byte) []byte {
	body := make([]byte, 0, 32)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, byte(npcNo), byte(npcNo>>8))
	body = append(body, pageCount)
	b := f32bits(ratio)
	body = append(body, b...)
	if len(itemInfo) == 0 {
		itemInfo = []byte{0x00} // AllowNone empty ITEM_INFO (last_solded none)
	}
	body = append(body, itemInfo...)
	return stallVarlen(0x80, body)
}

// BuildStallKeep encodes s2c stall_send_keep 0x81:
// [eid u32][NPC_NO u16][page u8][STAMP u64 LE].
func BuildStallKeep(eid uint32, npcNo uint16, page uint8, stamp uint64) []byte {
	body := make([]byte, 0, 23)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, byte(npcNo), byte(npcNo>>8))
	body = append(body, page)
	var s [8]byte
	binary.LittleEndian.PutUint64(s[:], stamp)
	body = append(body, s[:]...)
	return stallVarlen(0x81, body)
}

// BuildStallSemi encodes s2c stall_send_semi 0x82:
// [eid u32][NPC_NO u16][page u8][STAMP u64][PYTHON marshal rows].
func BuildStallSemi(eid uint32, npcNo uint16, page uint8, stamp uint64, rows []StallSemiRow) []byte {
	body := make([]byte, 0, 64)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, byte(npcNo), byte(npcNo>>8))
	body = append(body, page)
	var s [8]byte
	binary.LittleEndian.PutUint64(s[:], stamp)
	body = append(body, s[:]...)
	body = append(body, MarshalPyV2SemiRows(rows)...)
	return stallVarlen(0x82, body)
}

// BuildStallFull encodes s2c stall_send_full 0x83:
// [eid u32][NPC_NO u16][page u8][pos u8][ITEM_INFO].
func BuildStallFull(eid uint32, npcNo uint16, page, pos uint8, itemInfo []byte) []byte {
	body := make([]byte, 0, 48)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, byte(npcNo), byte(npcNo>>8))
	body = append(body, page, pos)
	body = append(body, itemInfo...)
	return stallVarlen(0x83, body)
}

// BuildStallRetrieve encodes s2c stall_retrieve 0x84: [eid u32][ITEM_INFO].
func BuildStallRetrieve(eid uint32, itemInfo []byte) []byte {
	body := make([]byte, 0, 40)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, itemInfo...)
	return stallVarlen(0x84, body)
}

// BuildCashProp24 encodes the Avatar cash property push 0x58 (0x40|24):
// [eid u32][cash u32 LE] (tx2_wire.build_prop_msg PROP_CASH=24).
func BuildCashProp24(eid uint32, cash uint32) []byte {
	body := make([]byte, 0, 8)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, byte(cash), byte(cash>>8), byte(cash>>16), byte(cash>>24))
	return stallVarlen(0x58, body)
}

// BuildCashSyncD8 encodes the stall cash sync varlen 0xd8; body is the same
// 8B [eid u32 LE][cash u32 LE] as BuildCashProp24 — golden 26 幀 mid=0xd8
// (shop-replay-verify.md §1.4). BuildCashProp24 (0x58) stays for other paths.
func BuildCashSyncD8(eid uint32, cash uint32) []byte {
	body := make([]byte, 8)
	binary.LittleEndian.PutUint32(body[0:4], eid)
	binary.LittleEndian.PutUint32(body[4:8], cash)
	return stallVarlen(0xd8, body)
}

// BuildStallLedger encodes the chat_to_combat 0x9a purchase ledger:
// [playerEID u32 LE][u8 len][GBK text] — no name/channel tail
// (golden 25 幀 len 恰等 4+1+文本, shop-replay-verify.md §1.3).
func BuildStallLedger(playerEID uint32, text []byte) []byte {
	body := make([]byte, 0, 5+len(text))
	body = append(body, byte(playerEID), byte(playerEID>>8), byte(playerEID>>16),
		byte(playerEID>>24), byte(len(text)))
	return stallVarlen(0x9a, append(body, text...))
}

// BuildResInsertAE encodes Role res_insert 0xAE:
// [eid u32][kind u8][ITEM_INFO][page u8][pos u8].
func BuildResInsertAE(eid uint32, kind uint8, itemInfo []byte, page, pos uint8) []byte {
	body := make([]byte, 0, 48)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, kind)
	body = append(body, itemInfo...)
	body = append(body, page, pos)
	return stallVarlen(0xAE, body)
}

// bbPackedStr mirrors EncodeItemInfoPayload's name tail: [len u8 clamped
// 0xff][bytes] — no stallPackedInt 0xFF escape form
// (orig-resinsert-bb-evidence.md §1.2 #4/#15).
func bbPackedStr(b []byte) []byte {
	if len(b) > 0xff {
		b = b[:0xff]
	}
	return append([]byte{byte(len(b))}, b...)
}

// BuildResInsertBB encodes Role res_insert 0xBB, kind=0 背包格插入
// (ORIG BuildResInsert@0x7ECA20 硬編 kind=0；golden 購入 25 幀 25/25，
// orig-resinsert-bb-evidence.md §1.2/shop-bag-insert-verify.md §1.2):
//
//	[eid u32][kind u8=0][presence u8=1][name packed_str][id u16][type u8]
//	[stype u8][pr u32][rpr u32][wt u16][lv u8][mwrap u16][cwrap u16]
//	[other u32][str2 packed_str][page u8][pos u8][pad 30×00]
//
// body = 63 + len(name)；other/str2 買入路徑 golden 恆 0/空。
func BuildResInsertBB(eid uint32, itemID uint16, nameB []byte, it StallItemInfo, page, pos uint8) []byte {
	body := make([]byte, 0, 63+len(nameB))
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, 0, 1) // kind=0（BuildResInsert 硬編）、presence 常量 1
	body = append(body, bbPackedStr(nameB)...)
	body = append(body, byte(itemID), byte(itemID>>8))
	body = append(body, it.Type, it.Stype)
	body = append(body, byte(it.Pr), byte(it.Pr>>8), byte(it.Pr>>16), byte(it.Pr>>24))
	body = append(body, byte(it.Rpr), byte(it.Rpr>>8), byte(it.Rpr>>16), byte(it.Rpr>>24))
	body = append(body, byte(it.Wt), byte(it.Wt>>8))
	body = append(body, it.Lv)
	body = append(body, byte(it.Mwrap), byte(it.Mwrap>>8))
	body = append(body, byte(it.Cwrap), byte(it.Cwrap>>8))
	body = append(body, 0, 0, 0, 0) // other u32：golden 全 0
	body = append(body, 0)          // str2 packed_str：空串單 len 字節
	body = append(body, page, pos)
	for i := 0; i < 30; i++ { // BuildResInsert pad 迴圈（g_1725b70=30）
		body = append(body, 0)
	}
	return stallVarlen(0xBB, body)
}

// BuildResRemoveAF encodes Role res_remove 0xAF:
// [eid u32][kind u8][page u8][pos u8].
func BuildResRemoveAF(eid uint32, kind uint8, page, pos uint8) []byte {
	body := make([]byte, 0, 12)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, kind, page, pos)
	return stallVarlen(0xAF, body)
}

// BuildNpcDialogText encodes the Avatar npc_dialog 0xA6 text channel
// (BW-CKS dialog-data-pipeline verified; tx2_shop_wire.build_npc_dialog):
// [player_eid u32][OBJECT_ID npc_eid u32][string packed GBK][QLAYER u8]
// [PYTHON marshal v2 options list].
func BuildNpcDialogText(playerEID, npcEID uint32, questionGBK []byte, layer uint8, opts []NpcOption) []byte {
	body := make([]byte, 0, 64)
	body = append(body, byte(playerEID), byte(playerEID>>8), byte(playerEID>>16), byte(playerEID>>24))
	body = append(body, byte(npcEID), byte(npcEID>>8), byte(npcEID>>16), byte(npcEID>>24))
	body = append(body, stallPackedStr(questionGBK)...)
	body = append(body, layer)
	body = append(body, MarshalPyV2NpcOptions(opts)...)
	return stallVarlen(0xA6, body)
}

// ParseStallC2S decodes a client stall cell-method frame. Accepts the
// three tx2 client dialect shapes observed by the old dial
// (tx2_shop_wire._body_candidates): [mid][00][lenBE16][body],
// [mid][lenBE16][body] and bare [mid][body]; body = [eid u32 LE][args].
// Returns the entity id and the argument bytes after the eid.
func ParseStallC2S(mid byte, d []byte) (eid uint32, args []byte, ok bool) {
	n := len(d)
	if n < 5 {
		return 0, nil, false
	}
	for _, gap := range []int{2, 1, 0} {
		j := 1 + gap
		if j+2 > n {
			continue
		}
		ln := int(binary.BigEndian.Uint16(d[j : j+2]))
		k := j + 2
		if ln < 4 || k+ln > n {
			continue
		}
		if n-(k+ln) > 16 { // tail may only be an ack/seq footer
			continue
		}
		body := d[k : k+ln]
		e := binary.LittleEndian.Uint32(body[0:4])
		return e, body[4:], true
	}
	// bare shape: [mid][eid u32][args]
	if n >= 5 {
		e := binary.LittleEndian.Uint32(d[1:5])
		return e, d[5:], true
	}
	return 0, nil, false
}