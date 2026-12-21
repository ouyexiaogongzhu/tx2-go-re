package protocol

import (
	"encoding/hex"
	"strconv"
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

// self-check: nibble loop == hex.EncodeToString, and the off=4 candidate layout.
func init() {
	b := []byte{0x12, 0xab, 0x0a, 0x00, 0x0a, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c}
	if got := hex.EncodeToString(b[:consignHexCap]); got != "12ab0a000a0102030405060708090a0b0c" {
		panic(got)
	}
	id, name, item, ok := ParseConsignModify(b)
	if !ok || id != hexIDPrefix+"12ab0a" || item != 0x04030201 || len(name) != consignNameLen {
		panic("consign modify layout")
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
