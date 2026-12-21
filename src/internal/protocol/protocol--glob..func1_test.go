package protocol

import (
	"os"
	"strings"
	"testing"
)

// shortcut: ORIG env name unresolved (g_cdea63); placeholder TW2_PROTOCOL_BYTE — upgrade once the real name is recovered from the binary's string table.
const tw2ProtocolByteEnv = "TW2_PROTOCOL_BYTE"

func tx2ProtocolByte() uint64 {
	const fallback = 12 // ORIG: return 0xc when parse fails
	v := parseByteLoose(strings.TrimSpace(os.Getenv(tw2ProtocolByteEnv))) // master 形：失敗回 0
	if v == 0 {
		return fallback
	}
	return v
}

func TestTx2ProtocolByte(t *testing.T) {
	t.Setenv(tw2ProtocolByteEnv, " 31 ")
	if got := tx2ProtocolByte(); got != 31 {
		t.Fatalf("trim+parse: got %d want 31", got)
	}
	t.Setenv(tw2ProtocolByteEnv, "")
	if got := tx2ProtocolByte(); got != 12 {
		t.Fatalf("empty: got %d want 12", got)
	}
}
