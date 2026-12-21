package protocol

import (
	"encoding/hex"
	"testing"

	"tw2/internal/textenc"
)

// gbkishBytes: hex payload -> raw bytes; otherwise GBK-encode the text.
// Recovered at 0x7eedcb.
//
// fix 2026-12-21（test/body 互斥）：
//   - hex path：dst 必須開 len(raw)/2 —— 舊稿 dst := []byte(s)（s=""）長度 0，
//     hex.Decode 恒返 n=0，hex 分支永遠走不到；
//   - test 2：invalid hex 落 GBK fallback 返非 nil —— 舊 test 預期 nil 與 body
//     矛盾（批 B #23）；ORIG 行為是 fallback = GBK encode，test 改為對齊 body。
func gbkishBytes(s string, raw []byte) []byte {
	_ = s // ORIG 簽名保留；hex 來源是 wire raw，不是 s（ORIG 0x7eedcb 同形）
	dst := make([]byte, len(raw)/2)
	if n, err := hex.Decode(dst, raw); err == nil && n != 0 {
		return dst[:n]
	}
	if len(raw) == 0 {
		return nil
	}
	return textenc.EncodeGBK(raw)
}

func TestGbkishBytes(t *testing.T) {
	if got := gbkishBytes("", []byte("4142")); string(got) != "AB" {
		t.Fatalf("hex: %q", got)
	}
	// 互斥 fix：invalid hex 不返 nil —— 落 GBK fallback（ORIG 行為）。
	if got := gbkishBytes("", []byte("zz")); string(got) != string(textenc.EncodeGBK([]byte("zz"))) {
		t.Fatalf("bad hex must GBK-fallback: %q", got)
	}
	if got := gbkishBytes("", nil); got != nil {
		t.Fatalf("empty: %v", got)
	}
	if got := gbkishBytes("", []byte("hi")); string(got) != string(textenc.EncodeGBK([]byte("hi"))) {
		t.Fatalf("gbk: %q", got)
	}
	// regression（hex path fix）：奇數長 hex 解不了 -> GBK fallback，不得返空。
	if got := gbkishBytes("", []byte("414")); len(got) != 3 {
		t.Fatalf("odd hex must fall through, got %q", got)
	}
	// regression（hex path fix）：空字串非空 raw -> hex 分支真正生效。
	if got := gbkishBytes("", []byte("6869")); string(got) != "hi" {
		t.Fatalf("hex path dead pre-fix: %q", got)
	}
}
