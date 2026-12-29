package protocol

// shopfix golden builder tests — shop-replay-verify.md §1.3/§1.4 (2026-12-27)。

import (
	"bytes"
	"encoding/binary"
	"testing"
)

// TestBuildStallLedger9aShape — [mid 0x9a][lenBE16][playerEID u32 LE][u8 len][GBK]，
// 無 name/channel 尾欄（golden 25 幀 len 恰等 4+1+文本）。
func TestBuildStallLedger9aShape(t *testing.T) {
	// GBK「买下 木弓 ×1，花费 2银50铜。」（golden 135 窗木弓樣本，逐字元編碼）
	txt := []byte{
		0xc2, 0xf2, 0xcf, 0xc2, 0x20, 0xc4, 0xbe, 0xb9, 0xad, 0x20,
		0xa1, 0xc1, 0x31, 0xa3, 0xac, 0xbb, 0xa8, 0xb7, 0xd1, 0x20,
		0x32, 0xd2, 0xf8, 0x35, 0x30, 0xcd, 0xad, 0xa1, 0xa3,
	}
	f := BuildStallLedger(2, txt)
	if f[0] != 0x9a {
		t.Fatalf("mid=0x%02x want 0x9a", f[0])
	}
	if n := int(f[1])<<8 | int(f[2]); n != 4+1+len(txt) {
		t.Fatalf("lenBE16=%d want %d", n, 5+len(txt))
	}
	if !bytes.Equal(f[3:7], []byte{2, 0, 0, 0}) {
		t.Fatalf("playerEID=% x want 02000000", f[3:7])
	}
	if f[7] != byte(len(txt)) {
		t.Fatalf("textLen=%d want %d", f[7], len(txt))
	}
	if !bytes.Equal(f[8:], txt) {
		t.Fatalf("text=% x want % x", f[8:], txt)
	}
	if len(f) != 8+len(txt) {
		t.Fatalf("frame has tail: len=%d want %d (無 name/channel 尾欄)", len(f), 8+len(txt))
	}
	// 空文本邊界：body 恆 [eid u32][len=0]。
	empty := BuildStallLedger(7, nil)
	if len(empty) != 8 || empty[7] != 0 || binary.LittleEndian.Uint32(empty[3:7]) != 7 {
		t.Fatalf("empty ledger=% x", empty)
	}
}

// TestBuildCashSyncD8Body — mid=0xd8、lenBE16=8、body [eid u32 LE][cash u32 LE]。
func TestBuildCashSyncD8Body(t *testing.T) {
	f := BuildCashSyncD8(2, 99999750) // golden 135 窗：100000000−木弓 250
	if f[0] != 0xd8 {
		t.Fatalf("mid=0x%02x want 0xd8", f[0])
	}
	if f[1] != 0 || f[2] != 8 {
		t.Fatalf("lenBE16=%02x%02x want 0008", f[1], f[2])
	}
	want := make([]byte, 8)
	binary.LittleEndian.PutUint32(want[0:4], 2)
	binary.LittleEndian.PutUint32(want[4:8], 99999750)
	if !bytes.Equal(f[3:], want) {
		t.Fatalf("body=% x want % x", f[3:], want)
	}
}
