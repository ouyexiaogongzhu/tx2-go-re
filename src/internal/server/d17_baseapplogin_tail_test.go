package server

import (
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// D17 (live tw2.exe 2026-12-21 07:30:41, gate.log acct v): the 20B
// baseAppLogin echo tail must NOT be re-parsed as IEs. With echoed rid
// 0x38ef the tail split into a ghost IE 0x01 -> premature onAccountLogin ->
// double charlist burst -> client stuck at login resending Login at 1Hz.
// rid 0xd13b0100 (07:17, works) failed the flags check, so the bug only
// fired on byte-luck. After the D17 fix, onBaseAppLogin must leave the
// session untouched: no accountLogin side effects, no charlist.
func TestD17BaseAppLoginTailNoGhostAccountLogin(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 0x38ef)
	// onBaseAppLogin receives body[4:] of the 20B frame (rid onward) —
	// exactly the 07:30 stuck-session bytes.
	body := []byte{0xef, 0x38, 0x00, 0x00, 0x00, 0x00, 0x01, 0x51, 0xe5,
		0x51, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00}
	s.onBaseAppLogin(sess, body)
	if sess.ActCodeOK || sess.PwdOK {
		t.Fatalf("ghost IE 0x01 dispatched from baseAppLogin tail: ActCodeOK/PwdOK set")
	}
	if sess.SentCharList {
		t.Fatalf("charlist pushed from baseAppLogin tail re-parse")
	}
}
