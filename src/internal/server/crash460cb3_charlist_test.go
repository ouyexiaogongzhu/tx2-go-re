package server

import (
	"encoding/hex"
	"net"
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

// CRASH-460CB3 (2026-12-21): live tw2.exe C0000005@0x460cb3 right after the
// b801 charlist — the client's b8 pump re-sends the same 48B varlen 0xC0 and
// the old onAccountLogin burst re-emitted 0006 + 0082 + 0005(RESET) + 0081 on
// EVERY resend. ORIG live captures (capture/orig-live-20261218/
// orig_fresh_20261218.log + orig_replay.log) pin the true charlist shape:
// 0082xN -> 0081 -> 0080, exactly once, NO 0005 at charlist stage (000500
// only after the C3 select). Wrong-stage RESET is the pk-635211cc crash
// family; the crash EIP landed mid-instruction inside the client's STL
// vector realloc helper (tw2_cur 0x460930, crash addr 0x460cb3).
//
// This test pins the wire: one 0006, one charlist (0082xN -> 0081 -> 0080),
// zero 0005, and a repeated 0xC0 resend must add nothing (ORIG 0x101 parity).
func crashBody() []byte {
	inner := []byte{0xc0, 0x00, 0x23, 0x20}
	inner = append(inner, []byte("9e3669d19b675bd57058fd4664205d2a")...)
	inner = append(inner, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00)
	return append([]byte{0xb8, 0x01, 0x2a, 0x44, 0xf2, 0x45}, inner...)
}

func crashDrainMercury(t *testing.T, rx *net.UDPConn) []byte {
	t.Helper()
	var ids []byte
	buf := make([]byte, 65535)
	deadline := time.Now().Add(120 * time.Millisecond)
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(30 * time.Millisecond)
		// mercury frame [00][id][len BE16][body]; clientInterface envelopes
		// (9c01/98/a4ff) start with other bytes — ignore them.
		if n >= 4 && buf[0] == 0x00 {
			ids = append(ids, buf[1])
		}
	}
	return ids
}

func crashCount(ids []byte, id byte) int {
	n := 0
	for _, b := range ids {
		if b == id {
			n++
		}
	}
	return n
}

func TestCrash460cb3CharlistNoResetSinglePass(t *testing.T) {
	st, err := store.New(nil, filepath.Join(t.TempDir(), "crash460cb3.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	for _, n := range []string{"CrashA", "CrashB"} {
		c := &store.Character{Account: "v", Name: n, NameHex: hex.EncodeToString([]byte(n)), Level: 1}
		if err := st.AddCharacter(c); err != nil {
			t.Fatalf("AddCharacter %q: %v", n, err)
		}
	}
	s := New(st, &logg.Logger{})

	// Wire capture: replies go out via loginSock -> sess.LoginPeer.
	rx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("rx bind: %v", err)
	}
	defer rx.Close()
	tx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("tx bind: %v", err)
	}
	defer tx.Close()
	s.loginSock = tx

	sess := session.New(&logg.Logger{}, 1)
	sess.Account = "v"
	sess.LoginPeer = rx.LocalAddr().(*net.UDPAddr)

	// First 0xC0 (this is also the session's first b801 frame): account
	// entity + exactly one gated charlist, NO 0005 anywhere.
	s.onB8Channel(sess, crashBody())
	ids := crashDrainMercury(t, rx)
	if crashCount(ids, 0x06) != 1 {
		t.Fatalf("want exactly one 0006 account entity, got %d (ids=%v)", crashCount(ids, 0x06), ids)
	}
	if crashCount(ids, 0x82) != 2 {
		t.Fatalf("want 2 characterDetail rows, got %d (ids=%v)", crashCount(ids, 0x82), ids)
	}
	if crashCount(ids, 0x81) != 1 {
		t.Fatalf("want 1 characterCount, got %d (ids=%v)", crashCount(ids, 0x81), ids)
	}
	if crashCount(ids, 0x80) != 1 {
		t.Fatalf("want 1 loginReply, got %d (ids=%v)", crashCount(ids, 0x80), ids)
	}
	if crashCount(ids, 0x05) != 0 {
		t.Fatalf("0005 RESET must NOT ride the charlist (crash-460cb3) (ids=%v)", ids)
	}
	// ORIG live order: 0082xN ... 0081 ... 0080, no 0005 interleaved.
	last82, last81, last80 := -1, -1, -1
	for i, b := range ids {
		switch b {
		case 0x82:
			last82 = i
		case 0x81:
			last81 = i
		case 0x80:
			last80 = i
		}
	}
	if !(last82 < last81 && last81 < last80) {
		t.Fatalf("charlist order must be 0082xN -> 0081 -> 0080, got %v", ids)
	}
	if !sess.SentCharList {
		t.Fatalf("charlist flag not set")
	}

	// Client b8 pump resend of the SAME 0xC0 (crash log: ctr 02->03):
	// ORIG 0x101 parity — nothing further goes out.
	s.onB8Channel(sess, crashBody())
	ids2 := crashDrainMercury(t, rx)
	for _, id := range []byte{0x05, 0x06, 0x82, 0x81, 0x80} {
		if crashCount(ids2, id) != 0 {
			t.Fatalf("resent 0xC0 must be a no-op for mercury frames; got id=%02x again (ids=%v)", id, ids2)
		}
	}
}
