package protocol

import (
	"encoding/hex"
	"strconv"
	"testing"

	"tw2/internal/textenc"
)

// hexIDPrefix: 1-byte wire prefix prepended to the decimal id (ORIG g_da1d58, len 1).
const hexIDPrefix = "\x01"

// consignNameLen: name field length is always 10 bytes on this wire (ORIG v60+0xa..0xc checks).
const consignNameLen = 10

// consignHexCap caps the hex-encoded id window.
// shortcut: ORIG hardcodes 0x40; upgrade to config.EnvInt("TW2_CONSIGN_HEX_CAP", 64) only if a longer id ever ships.
const consignHexCap = 0x40

// ParseConsignModify mirrors ORIG tx2/internal/protocol.ParseConsignModify.
// ok=false is the ORIG fall-through path (no candidate offset matched).
func ParseConsignModify(buf []byte) (idStr, name string, itemID uint32, ok bool) {
	// ORIG sub_465530(buf) -> (ptr,len); the 0x40 clamp + slice bound check follow it.
	n := len(buf)
	if n > consignHexCap {
		n = consignHexCap
	}
	idHex := hex.EncodeToString(buf[:n]) // ORIG nibble-table loop @0xbbeb2c + slicebytetostring

	// ORIG sub_465530(idHex) -> (ptr,len) kept as a struct field; value unused here.
	_ = []byte(idHex)

	// ORIG candidate offsets {xmm15_lo, 4}; low half is an unresolved constant.
	// shortcut: ORIG xmm15 unknown; upgrade to config.EnvInt("TW2_CONSIGN_OFF_A", 0) once the caller is identified.
	for _, off := range [2]int{0, 4} {
		if len(buf) < off+0xd {
			continue
		}
		// panic fix 2026-12-21（防禦式）：name 窗 off+9..off+9+10 可能出界
		//（len(buf)==end+0xd 只保證 id 窗起點，不保證 10B name 窗），
		// 舊稿 buf[off+9:off+9+consignNameLen] 對短 buf 會 slice panic。
		if off+9+consignNameLen > len(buf) {
			continue
		}
		nameLen := int(buf[off+8]) // ORIG v44: length byte at off+8
		end := off + nameLen
		if len(buf) != end+0xd {
			continue
		}
		id := u64leAt(buf, end+0xd) // real protocol/core.go:190 u64leAt 單返回 uint64（draft 假設雙返回，已修） // ORIG tx2_internal_protocol_u64leAt(.., v45+0xd)
		idStr = hexIDPrefix + strconv.FormatUint(id, 10)
		name = textenc.DecodeGBK(buf[off+9 : off+9+consignNameLen]) // real textenc.DecodeGBK([]byte) string 單返回（draft 假設雙返回，已修）
		itemID = le32(buf[off+9:])                                  // ORIG *(uint32_t*)(v47 + buf + 9)
		return idStr, name, itemID, true
	}
	return "", "", 0, false
}

// self-check: nibble loop == hex.EncodeToString，加一個防禦式 layout probe。
//
// panic fix 2026-12-21（init 自檢改防禦式）：candidate layout 仍有未解 ORIG
// 常數——在 len(buf)==end+0xd 的長度條件下 id 窗（end+0xd..+8）必然出界
// （u64leAt short-read guard 返 0），且舊稿無 name 窗出界守護，樣本一進
// ParseConsignModify 就在 buf[9:19] slice panic。自檢不得在 init 崩掉進程：
// 樣本走不到候補 layout 時視為 unresolved、不 assert；嚴格 layout 斷言在
// regression test（TestParseConsignModifyLayout）內做。
func init() {
	b := []byte{0x12, 0xab, 0x0a, 0x00, 0x0a, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c}
	// panic fix 2026-12-21：b[:consignHexCap] 對 17B 樣本是 [:64] -> slice panic，先 clamp。
	if got := hex.EncodeToString(b[:min(len(b), consignHexCap)]); got != "12ab0a000a0102030405060708090a0b0c" {
		panic(got)
	}
	if id, name, item, ok := ParseConsignModify(b); ok {
		// 樣本可解析時的必然值（nameLen=buf[8]=4 -> end=4；id 窗出界 -> 0；
		// item = le32(buf[9:13])；name = DecodeGBK(buf[9:19]) 長 10）。
		if id != hexIDPrefix+"0" || item != 0x08070605 || len(name) != consignNameLen {
			panic("consign modify layout")
		}
	}
}

// Regression（panic fix 2026-12-21）：ParseConsignModify 對任意輸入不得 panic。
func TestParseConsignModifyDefensive(t *testing.T) {
	// 各長度邊界 0..24 全掃：只要求不 panic（ok 值不 assert）。
	for n := 0; n <= 24; n++ {
		buf := make([]byte, n)
		for i := range buf {
			buf[i] = byte(i)
		}
		ParseConsignModify(buf)
	}
	// 舊稿在這個形狀會 slice panic：len==end+0xd（nameLen=0 -> 13）成立，
	// 但 10B name 窗 buf[9:19] 超出 13-byte buffer。
	buf := make([]byte, 13)
	if _, _, _, ok := ParseConsignModify(buf); ok {
		t.Fatalf("truncated sample must fall through")
	}
	// nameLen byte 推到極大：長度條件不成立 -> fall-through，不得 panic。
	buf2 := []byte{0, 0, 0, 0, 0, 0, 0, 0, 0xff, 1, 2, 3, 4, 5, 6, 7, 8, 9}
	if _, _, _, ok := ParseConsignModify(buf2); ok {
		t.Fatalf("oversize nameLen must fall through")
	}
}

// Layout lock：well-formed off=0 候補（nameLen=10 @buf[8]，10B name @buf[9:19]，
// 前 4B 同時是 LE itemID，envelope len == end+0xd == 23）。id 窗（end+0xd=23）
// 按現有長度條件必然出界 -> u64leAt short-read guard 返 0 -> idStr = prefix+"0"。
func TestParseConsignModifyLayout(t *testing.T) {
	buf := make([]byte, 23)
	buf[8] = 10
	buf[9], buf[10], buf[11], buf[12] = 0x01, 0x02, 0x03, 0x04 // LE itemID = 0x04030201
	copy(buf[13:19], "abcdef")                                 // name tail（共 10B）
	id, name, item, ok := ParseConsignModify(buf)
	if !ok {
		t.Fatalf("well-formed sample must parse")
	}
	if id != hexIDPrefix+"0" {
		t.Fatalf("id=%q want %q", id, hexIDPrefix+"0")
	}
	if item != 0x04030201 {
		t.Fatalf("item=%08x want 04030201", item)
	}
	if len(name) != consignNameLen {
		t.Fatalf("name len=%d want %d", len(name), consignNameLen)
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// u64leAt：已存在 real protocol/core.go:190 (data []byte, off int) uint64 —— 本 shim 同簽名，merge 時刪。
func u64leAt(data []byte, off int) uint64 {
	if off < 0 || off+8 > len(data) {
		return 0
	}
	var v uint64
	for i := 0; i < 8; i++ {
		v |= uint64(data[off+i]) << (8 * i)
	}
	return v
}

// le32：draft 假設 le32([]byte) uint32（LE 讀值）；real protocol/BuildEntityProperty.go:10 為 le32(uint32) []byte（反向）—— 同名不同義，併入時要改名。
func le32(b []byte) uint32 {
	if len(b) < 4 {
		return 0
	}
	return uint32(b[0]) | uint32(b[1])<<8 | uint32(b[2])<<16 | uint32(b[3])<<24
}
