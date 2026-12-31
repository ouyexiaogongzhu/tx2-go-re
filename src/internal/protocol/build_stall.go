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
//	       stall_send_semi(NPC_NO, page, STAMP, cPickle proto2 rows)=0x82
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

// pyPickleInt encodes a cPickle proto2 non-negative int:
// BININT1 (<256), BININT2 (<65536), BININT (i32le). Negative never occurs in rows.
func pyPickleInt(v int) []byte {
	switch {
	case v >= 0 && v < 256:
		return []byte{0x4b, byte(v)} // 'K' BININT1
	case v < 65536:
		return []byte{0x4d, byte(v), byte(v >> 8)} // 'M' BININT2
	default:
		out := []byte{0x4a} // 'J' BININT
		var s [4]byte
		binary.LittleEndian.PutUint32(s[:], uint32(int32(v)))
		return append(out, s[:]...)
	}
}

// MarshalCPickleSemiRows encodes [(pos,item_id,cwrap),...] as a cPickle
// protocol-2 stream (stall_send_semi PYTHON payload). Byte-form matched to
// ORIG sample #8158: PROTO2, EMPTY_LIST, BINPUT 0, single MARK, per row
// <3 ints> TUPLE3 BINPUT n (memo idx from 1), APPENDS, STOP.
func MarshalCPickleSemiRows(rows []StallSemiRow) []byte {
	out := []byte{0x80, 0x02, 0x5d, 0x71, 0x00, 0x28} // PROTO 2, EMPTY_LIST, BINPUT 0, MARK
	for i, r := range rows {
		out = append(out, pyPickleInt(r.Pos)...)
		out = append(out, pyPickleInt(r.ItemID)...)
		out = append(out, pyPickleInt(r.Cwrap)...)
		out = append(out, 0x87, 0x71, byte(i+1)) // TUPLE3, BINPUT memo idx
	}
	out = append(out, 0x65, 0x2e) // APPENDS, STOP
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
	pickle := MarshalCPickleSemiRows(rows)
	// ORIG prepends a u8 pickle length (max observed 0xbc=188); a >255-byte
	// pickle would truncate the prefix, so rows are capped at what fits.
	if len(pickle) > 255 {
		return nil
	}
	body = append(body, byte(len(pickle)))
	body = append(body, pickle...)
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
func BuildResInsertBB(eid uint32, itemID uint16, nameB []byte, it StallItemInfo, page, pos uint8) []byte {
	return stallVarlen(0xBB, BuildResInsertBBBody(eid, itemID, nameB, it, 0, page, pos))
}

// BuildResInsertBBBody — 0xBB body（eid+ITEM_INFO+page/pos+pad30）不含
// [mid][lenBE16] wrapper，供 channel-frame 發送端（換裝 burst 0xBB 行）重用。
// kind: 0=背包格 / 2=裝備位（equip-state-0x99-evidence §1.5；
// equip-resinsert-bb-verify §1.2：kind=2 與 kind=0 同形、page=0、pos=裝備槽）。
func BuildResInsertBBBody(eid uint32, itemID uint16, nameB []byte, it StallItemInfo, kind, page, pos uint8, cdur ...uint16) []byte {
	body := make([]byte, 0, 63+len(nameB))
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, kind, 1) // kind 參數（0 背包格 / 2 裝備位）、presence 常量 1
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
	// str2 packed_str：空串單 len 字節；cdur>0 → [len]{cdur:N} pickle
	//（golden 85B kind=2 str2 = 10 80027d7100285504636475724b63752e，
	// props-deep-20261230 §3；ORIG 50 純形 + 背包格 kind=0 全無 cdur）。
	// TODO(data): cdur 唯一實接源是 EquipSlot.Dur（sendExchangeItemRows
	// kind=2）；背包格（InvSlot）不接，與 ORIG 捕獲一致。
	if len(cdur) > 0 && cdur[0] > 0 {
		p := PyPickleCdurDict(uint32(cdur[0]))
		body = append(body, byte(len(p)))
		body = append(body, p...)
	} else {
		body = append(body, 0)
	}
	body = append(body, page, pos)
	for i := 0; i < 30; i++ { // BuildResInsert pad 迴圈（g_1725b70=30）
		body = append(body, 0)
	}
	return body
}

// BuildResRemoveAF encodes Role res_remove 0xAF:
// [eid u32][kind u8][page u8][pos u8].
func BuildResRemoveAF(eid uint32, kind uint8, page, pos uint8) []byte {
	body := make([]byte, 0, 12)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, kind, page, pos)
	return stallVarlen(0xAF, body)
}

// BuildResRemoveBC encodes Role res_remove 0xBC — ORIG BuildResRemove__810200.c
// → func_803a60(0xffffffbc, eid, body3B)：body 7B [eid u32][kind][page][pos]
// 與 golden 0xBC×23 帶體逐字節同構（shop-sell-evidence.md §1.3/§1.4）。
// 賣出路徑（stallBuyFromPlayer）用 0xBC；0xAF 為舊 dial 形（生產碼 0 callers，僅 stall_golden_test.go python-parity 保留）。
func BuildResRemoveBC(eid uint32, kind uint8, page, pos uint8) []byte {
	body := make([]byte, 0, 12)
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, kind, page, pos)
	return stallVarlen(0xBC, body)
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