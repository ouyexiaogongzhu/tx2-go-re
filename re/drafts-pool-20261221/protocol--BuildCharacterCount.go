package server

import (
	"encoding/binary"
	"testing"
)

// BuildCharacterCount 對應 tx2/internal/protocol.BuildCharacterCount。
// 參照 ORIG 暫存器映射：rax=uint32 id, rbx/rcx=低位元組 byte, rdi/rsi=string(name),
// r10/r11=原樣轉傳俾 BuildClientInterface 嘅尾部參數。
func BuildCharacterCount(id uint32, a, b byte, name string, tailA, tailB uint64) []byte {
	nb := NameBytes(name) // ORIG: NameBytes(name ptr/len) -> (ptr,len,cap)

	buf := make([]byte, len(nb)+7) // ORIG: makeslice(g_b27a40, n+7, n+7)；g_b27a40 係 []byte 類型指針

	binary.LittleEndian.PutUint32(buf[0:4], id) // ORIG: *(u32*)v29 = v6
	buf[4] = a                                  // ORIG: *(u8*)(v29+4) = rbx 低位
	buf[5] = b                                  // ORIG: *(u8*)(v29+5) = rcx 低位
	buf[6] = byte(len(nb))                      // ORIG: *(u8*)(v29+6) = nameLen

	// ORIG: v32 = v29 + ((0-nameLen)>>63 & 7)，即 nameLen!=0 時 offset=7、==0 時 offset=0；
	// 再 if (namePtr != v32) memmove(v32, namePtr, nameLen)。
	// 呢個 offset 表達式 Ghidra 係 low confidence，copy(buf[7:], nb) 喺 len==0 時
	// 同樣係 no-op，語義等價，所以直接用 copy，唔手寫 memmove/align。
	copy(buf[7:], nb)

	// 0xffffff81 = int32(-127)，ORIG 直接用呢個常數做 opcode。
	// shortcut: 未解 opcode 常數，先寫死；若之後有 protocol 常數表/共享封包定義就換嗰度。
	return BuildClientInterface(uint32(0xffffff81), buf, tailA, tailB)
}

// self-check：header 7 bytes + name，nameLen==0 時 buf[7:] 為 no-op，同 ORIG 對齊分支一致。
func TestBuildCharacterCountLayout(t *testing.T) {
	got := BuildCharacterCount(0x11223344, 0xAA, 0xBB, "abc", 1, 2)
	if len(got) != 7+3 {
		t.Fatalf("len=%d want 10", len(got))
	}
	if binary.LittleEndian.Uint32(got[0:4]) != 0x11223344 || got[4] != 0xAA || got[5] != 0xBB || got[6] != 3 {
		t.Fatalf("header mismatch: % x", got[:7])
	}
	if string(got[7:]) != "abc" {
		t.Fatalf("name mismatch: %q", got[7:])
	}
	if len(BuildCharacterCount(1, 2, 3, "", 0, 0)) != 7 {
		t.Fatal("empty name should still be 7-byte header")
	}
}

// TODO-orphan: tx2/internal/protocol core.go:235 NameBytes(hex string, hexLen int,
// str string, strLen int) 係 4-arg 版；draft 用 1-arg 簡化版，合併時以 protocol 版為準
func NameBytes(name string) []byte { return []byte(name) }

// TODO-orphan: protocol core.go:30 BuildClientInterface(msgID uint32, body []byte,
// bodyLen, strLen int, a5, a6 uint64) 係 6-arg 版；draft 用 4-arg 簡化版，合併時對齊
func BuildClientInterface(msgID uint32, body []byte, tailA, tailB uint64) []byte {
	return body
}
