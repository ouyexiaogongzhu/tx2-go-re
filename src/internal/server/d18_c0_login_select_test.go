package server

import (
	"encoding/hex"
	"path/filepath"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

// D18r2 (live tw2.exe 2026-12-21 07:59:30, gate.log, acct v, peer .183:48419):
// after the charlist burst (0082x3 + 0081 number=3 create=3 last=B86A748768,
// status=2) the real client sends a 48B VARLEN 0xC0 over the b801 channel:
//
//	b8 01 cd 67 d3 64 | c0 00 23 | 20 "9e3669d19b675bd57058fd4664205d2a"
//	| 00 00 | 02 00 00 00
//
// token = " "+md5hex("v")+NULs (pwd digest, ShapeOfPwdSlot 32-hex form), the
// BE16 length 0x23 covers exactly the 35B payload, the trailing u32 sits
// outside it (reliable seq, same convention as the D16 varlen C3).
// ORIG decompile (tw2106serverc-v1.1 tw2gate.exe Ghidra 2026-12-21):
// dispatcher 0x9469e0 routes varlen 0xC0 -> onAccountLogin (0x954820)
// UNCONDITIONALLY; onAccountLogin = login state machine (account entity
// 0006, ActCodeOK/PwdOK=1, BuildLoginStatus + sendCharacterList). The old
// routing sent it to onBaseLoginWrapped -> only a 15B ack: no login flow,
// client poll ~62ms 10B frames -> load 0% + C0000005 crash. The D18r1
// "select by trailing u32 index" port is REVOKED (ORIG never reads the
// tail as an index).
func d18Inner() []byte {
	inner := []byte{0xc0, 0x00, 0x23, 0x20}
	inner = append(inner, []byte("9e3669d19b675bd57058fd4664205d2a")...)
	inner = append(inner, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00)
	return inner // 42B inner; + b8 01 + key(4) = 48B frame
}

func TestD18ParseWrappedLoginToken(t *testing.T) {
	tok, ok := parseWrappedLoginToken(d18Inner())
	if !ok {
		t.Fatalf("48B varlen C0 not detected as token frame")
	}
	if tok != "9e3669d19b675bd57058fd4664205d2a" {
		t.Fatalf("token=%q, want bare md5(v)", tok)
	}
	// sfB11 (ORIG live tw2.db 2026-12-21): ORIG stores the credential over
	// the BARE md5hex body — pbkdf2 recomputation matches md5hex(acct) and
	// does NOT match " md5hex(acct)" — so the leading blank is a client
	// frame marker and parseWrappedLoginToken strips it.
	// Bare legacy 0xC0 base.login re-check (md5,ekey,key) must NOT match.
	if _, ok := parseWrappedLoginToken([]byte{0xc0, 0x20, 0x41, 0x42, 0x43, 0x44, 0x01, 0x00, 0x00, 0x00}); ok {
		t.Fatalf("bare C0 misdetected as varlen token frame")
	}
	// Truncated varlen (length overrun) must NOT match.
	if _, ok := parseWrappedLoginToken([]byte{0xc0, 0x00, 0x30, 0x20, 0x41}); ok {
		t.Fatalf("overlong varlen C0 accepted")
	}
}

func TestD18WrappedLoginSelectEntersWorld(t *testing.T) {
	st, err := store.New(nil, filepath.Join(t.TempDir(), "d18.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	// Same charlist shape as the live session: 3 chars, last = B86A748768.
	for _, n := range []string{"B86A748766", "B86A748767", "B86A748768"} {
		c := &store.Character{Account: "v", Name: n, NameHex: hex.EncodeToString([]byte(n)), Level: 1}
		if err := st.AddCharacter(c); err != nil {
			t.Fatalf("AddCharacter %q: %v", n, err)
		}
	}
	s := New(st, &logg.Logger{})
	sess := session.New(&logg.Logger{}, 1)
	sess.Account = "v"
	body := append([]byte{0xb8, 0x01, 0xcd, 0x67, 0xd3, 0x64}, d18Inner()...)
	s.onB8Channel(sess, body)
	// ORIG parity: the 48B token frame must run the login machine —
	// ActCodeOK/PwdOK set (ORIG baseapp.go:3460 u16 0x0101 at sess+0xda),
	// account entity + charlist path executed (SentCharList via the gated
	// sendCharacterList). NOT a select: sess.Selected stays empty.
	if !sess.ActCodeOK || !sess.PwdOK {
		t.Fatalf("0xC0 token did not run onAccountLogin (ActCodeOK=%v PwdOK=%v)", sess.ActCodeOK, sess.PwdOK)
	}
	if !sess.SentCharList {
		t.Fatalf("0xC0 token did not push the charlist")
	}
	if sess.Selected != "" {
		t.Fatalf("0xC0 token must NOT select (Selected=%q) — select rides 0xC3", sess.Selected)
	}
	// A second 0xC0 token (client re-send) rides the same gated path.
	sess.SentCharList = true
	body2 := append([]byte{0xb8, 0x01, 0xcd, 0x67, 0xd3, 0x64}, d18Inner()...)
	s.onB8Channel(sess, body2)
	if !sess.ActCodeOK || sess.Selected != "" {
		t.Fatalf("repeat 0xC0 token changed session state unexpectedly")
	}
}
