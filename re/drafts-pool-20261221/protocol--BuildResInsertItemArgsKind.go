package protocol

import (
	"bytes"
	"testing"
)

// BuildResInsertItemArgsKind: [itemID 低 byte][itemInfo payload][kind][subKind]
func BuildResInsertItemArgsKind(itemID uint64, kind, subKind uint8) []byte {
	buf := make([]byte, 0, 1+itemInfoPayloadCap+2) // shortcut: ORIG cap 由兩個棧槽+6 計出，未還原來源；payload 編碼格式改動先拆 config
	buf = append(buf, byte(itemID))
	buf = append(buf, EncodeItemInfoPayload(itemID)...)
	buf = append(buf, kind, subKind)
	return buf
}

const itemInfoPayloadCap = 64 // shortcut: 未解常數，暫用上限值；EncodeItemInfoPayload 加欄位時要一併上调

func TestBuildResInsertItemArgsKind(t *testing.T) {
	got := BuildResInsertItemArgsKind(0x1122334455667788, 0x02, 0x03)
	want := append([]byte{0x88}, append(EncodeItemInfoPayload(0x1122334455667788), 0x02, 0x03)...)
	if !bytes.Equal(got, want) {
		t.Fatalf("got %x want %x", got, want)
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// EncodeItemInfoPayload：draft 假設 1 參 (uint64)；real protocol/iteminfo.go:14 為 5 參
// (itemID uint32, star uint8, name string, value uint32, extras []byte) —— 簽名不符，併入時要擇一。
func EncodeItemInfoPayload(itemID uint64) []byte {
	out := make([]byte, 8)
	for i := 0; i < 8; i++ {
		out[i] = byte(itemID >> (8 * i))
	}
	return out
}
