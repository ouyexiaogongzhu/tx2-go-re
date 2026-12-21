package protocol

import (
	"bytes"
	"testing"
)

// BuildDakTaggedPropsN packs n (clamped 1..3) tagged props:
// [n][0x00][tag:2 LE] + when n>=2 [0x01][nameLen][name] + when n>=3 [0x02][0x00].
func BuildDakTaggedPropsN(n int, tag uint16, name string) []byte {
	if n <= 0 {
		return nil
	}
	if n > 3 {
		n = 3
	}
	nameBytes := NameBytes(name)
	buf := make([]byte, 0, len(nameBytes)+7)
	buf = append(buf, byte(n), 0x00, byte(tag), byte(tag>>8))
	if n >= 2 {
		buf = append(buf, 0x01, byte(len(nameBytes)))
		buf = append(buf, nameBytes...)
	}
	if n >= 3 {
		buf = append(buf, 0x02, 0x00)
	}
	return buf
}

func TestBuildDakTaggedPropsN(t *testing.T) {
	if got := BuildDakTaggedPropsN(0, 0x0102, "ab"); got != nil {
		t.Fatalf("n<=0: %v", got)
	}
	if got, want := BuildDakTaggedPropsN(1, 0x0102, "ab"), []byte{1, 0, 0x02, 0x01}; !bytes.Equal(got, want) {
		t.Fatalf("n=1: %v", got)
	}
	if got, want := BuildDakTaggedPropsN(2, 0x0102, "ab"), []byte{2, 0, 0x02, 0x01, 1, 2, 'a', 'b'}; !bytes.Equal(got, want) {
		t.Fatalf("n=2: %v", got)
	}
	if got, want := BuildDakTaggedPropsN(9, 0x0102, "ab"), []byte{3, 0, 0x02, 0x01, 1, 2, 'a', 'b', 2, 0}; !bytes.Equal(got, want) {
		t.Fatalf("n>=3: %v", got)
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// NameBytes：draft 假設 1 參 (s string)；real protocol/core.go:235 為 4 參 (hex, hexLen, str, strLen) —— 簽名不符，併入時要擇一。
func NameBytes(s string) []byte { return []byte(s) }
