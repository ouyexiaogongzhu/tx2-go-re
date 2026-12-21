package server

import (
	"os"
	"strings"
	"testing"
)

// protocolByteEnv: closure glob..func3 — env 字串 TrimSpace 後寬鬆 parse 成一 byte，
// parse 失敗回 0x34。
func protocolByteEnv() byte {
	// shortcut: ORIG 個 env name 長度 0x11(17) 但字串常數 g_ce05bf 未 dump；
	// TW2_PROTOCOL_BYTE 湊啱 17 字元，還原到真名後即刻換。
	v := strings.TrimSpace(os.Getenv("TW2_PROTOCOL_BYTE"))
	b, ok := parseByteLoose(v)
	if !ok {
		return 0x34
	}
	return byte(b) // draft 語義修正：parseByteLoose 回 uint64，本函數回 byte
}

func TestProtocolByteEnv(t *testing.T) {
	t.Setenv("TW2_PROTOCOL_BYTE", " 52 ")
	if got := protocolByteEnv(); got != 0x34 {
		t.Fatalf("valid: got %#x want 0x34", got)
	}
	t.Setenv("TW2_PROTOCOL_BYTE", "not-a-byte")
	if got := protocolByteEnv(); got != 0x34 {
		t.Fatalf("invalid: got %#x want 0x34", got)
	}
	os.Unsetenv("TW2_PROTOCOL_BYTE")
	if got := protocolByteEnv(); got != 0x34 {
		t.Fatalf("unset: got %#x want 0x34", got)
	}
}

// parseByteLoose 兩值版 wrapper stub。TODO-orphan：真體 tx2/internal/protocol/parseByteLoose.go:12
// 係單回傳 uint64 形，同 ORIG 呢度嘅 (u64, ok) 兩回傳形唔同，未能直接 import；合併時統一兩版簽名。
func parseByteLoose(s string) (uint64, bool) {
	s = strings.TrimPrefix(strings.TrimPrefix(s, "0x"), "0X")
	if s == "" {
		return 0, false
	}
	var v uint64
	for _, c := range s {
		d := uint64(c - '0')
		if c < '0' || c > '9' {
			return 0, false
		}
		if v > (1<<64-1-d)/10 {
			return 0, false
		}
		v = v*10 + d
	}
	return v, true
}
