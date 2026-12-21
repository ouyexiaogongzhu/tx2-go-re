package protocol

import "encoding/binary"
import "testing"

// BuildEntityClientMethod 對應 tx2/internal/protocol.BuildEntityClientMethod：
// 4-byte methodID 前綴 + payload，再包一層 BuildClientInterface。
func BuildEntityClientMethod(kind byte, methodID uint32, payload []byte, tailA, tailB uint64) []byte {
	buf := make([]byte, len(payload)+4)
	binary.LittleEndian.PutUint32(buf[:4], methodID)
	copy(buf[4:], payload)
	return BuildClientInterface(kind, buf, tailA, tailB)
}

func TestBuildEntityClientMethodLayout(t *testing.T) {
	got := BuildEntityClientMethod(0x2A, 0x01020304, []byte{0xAA, 0xBB}, 7, 9)
	if len(got) != 6 {
		t.Fatalf("len = %d, want 6", len(got))
	}
	if binary.LittleEndian.Uint32(got[:4]) != 0x01020304 {
		t.Fatalf("prefix = %x", got[:4])
	}
	if got[4] != 0xAA || got[5] != 0xBB {
		t.Fatalf("payload = %x", got[4:])
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// BuildClientInterface：draft 假設 4 參 (kind byte, body, a5, a6)；real protocol/core.go:30 為 6 參
// (msgID uint32, body []byte, bodyLen, strLen int, a5, a6 uint64) —— 簽名不符。
func BuildClientInterface(kind byte, body []byte, a5, a6 uint64) []byte {
	out := make([]byte, 6)
	out[4] = kind
	copy(out[5:], body[:1])
	return out
}
