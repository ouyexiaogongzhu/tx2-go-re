package protocol

import (
	"bytes"
	"encoding/hex"
	"testing"
)

// Regression b801 (2026-12-21): the a4ff login-reply header[10] is the ORIG
// login STATUS byte, not the name length.
//
//   - ORIG sendLoginFail passes config.EnvInt("TW2_LOGIN_FAIL_STATUS", 254)
//     (config--init.c: g_19d7330 = EnvInt(<str@0xce846e>, 21, 0xfe); the
//     21-char .rdata string at 0xce846e is "TW2_LOGIN_FAIL_STATUS").
//   - The client (miniclient onLoginReply 0x875ea0) reads [0xa]: ==1 ->
//     success block, !=1 -> its login-fail message table entry [#].
//   - The old port wrote nameLen there, so "bad password" (12 chars) put
//     0x0c in the status slot and the real tw2.exe rendered table[12]
//     (「服務器未開放」) — cluster-restart-123651.log 12:42:40, 33B frame.

func TestLoginReplyRejectStatusByte(t *testing.T) {
	// ORIG wire form: 11B header + [len][GBK name] + 9B tail, status=0xfe.
	got := BuildLoginReply(0x99f8, 254, "192.168.100.235", 0, 0, 12, "bad password")
	want, _ := hex.DecodeString(
		"a4ff00000012" + "f8990000" + // hdr: a4 ff | BE len 0x12 | reqID u32 LE 39416
			"fe" + // header[10] STATUS = 254 (0xfe), NOT 0x0c nameLen
			"0c" + "6261642070617373776f7264" + // [12]"bad password"
			"01000000" + "01000000" + "01") // tail
	if !bytes.Equal(got, want) {
		t.Fatalf("reject frame\n got %x\nwant %x", got, want)
	}
	if len(got) != 33 {
		t.Fatalf("reject frame len=%d want 33", len(got))
	}
	// 26B probe form: 5-byte reason -> 11+6+9 (same structure, not a
	// different payload layout).
	got26 := BuildLoginReply(1, 254, "", 0, 0, 5, "probe")
	if len(got26) != 26 || got26[10] != 0xfe {
		t.Fatalf("probe frame len=%d [10]=%02x want 26/fe", len(got26), got26[10])
	}
}

func TestLoginReplySuccessBlock(t *testing.T) {
	// Success (golden #000 form): status 0 clamps to 1 -> [10]=01 and the
	// 20B fixed IP:port block -> 40B total.
	got := BuildLoginReply(1, 0, "127.0.0.1", 13000, 0, 1, "e2euser")
	if got[10] != 0x01 {
		t.Fatalf("success [10]=%02x want 01", got[10])
	}
	if len(got) != 40 {
		t.Fatalf("success len=%d want 40", len(got))
	}
	if !bytes.Contains(got, []byte{127, 0, 0, 1}) {
		t.Fatalf("success block missing baseApp IP bytes: %x", got)
	}
}
