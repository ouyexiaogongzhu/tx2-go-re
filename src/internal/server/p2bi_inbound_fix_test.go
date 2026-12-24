package server

// P2b-inbound fixes ①② (branch fix/p2b-inbound, 2026-12-24).
// Deviation evidence: docs/audit/p2b-inbound-alignment-20261224.md §3;
// fix log: docs/fix-log-20261224-p2b-inbound-fix.md.
//
// 	① a100 keeper gate — ORIG golden answers 46 keeper a100s with exactly
// 	   ONE a4ff; Go's sendLoginStatus had no gate and resent per keeper.
// 	② 0401 6B maintenance ping early-return — mercury.StripTail reads
// 	   data[0]=0x04 as flags and bites a fake ack Acks=[1] out of the
// 	   4-byte payload; onBaseAppPacketLocked then pushed LastAckedClientSeq
// 	   to 1 and bumped BundleSeen on a one-way ping (ORIG: silence, no
// 	   0x104 constant anywhere in the corpus).

import (
	"encoding/binary"
	"net"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// p2biFixUDPPair binds a loopback UDP pair: [0] stands in for the server's
// login socket, [1] plays the client. rawSend writes to the client address
// via s.loginSock (no base channel bound), so every read = one wire frame.
func p2biFixUDPPair(t *testing.T) (*net.UDPConn, *net.UDPConn) {
	t.Helper()
	srv, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.ParseIP("127.0.0.1")})
	if err != nil {
		t.Fatalf("bind server sock: %v", err)
	}
	cli, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.ParseIP("127.0.0.1")})
	if err != nil {
		t.Fatalf("bind client sock: %v", err)
	}
	t.Cleanup(func() { srv.Close(); cli.Close() })
	return srv, cli
}

// p2biFixExpectSilence fails if any frame lands within the deadline.
func p2biFixExpectSilence(t *testing.T, cli *net.UDPConn) {
	t.Helper()
	buf := make([]byte, 2048)
	_ = cli.SetReadDeadline(time.Now().Add(250 * time.Millisecond))
	if n, _, err := cli.ReadFromUDP(buf); err == nil {
		t.Fatalf("expected silence, got %d bytes: %x", n, buf[:n])
	}
}

// p2biFixA1 builds a 163B a1 keeper in the buildLoginRequest (0x875640)
// mirror shape: op u16le 0x00a1, Declared be16 0x0093, requestID u32le @4,
// account width 0x22 @10, GBK account @11, @75 token region, @157 resend
// counter — the golden capture shape (testdata/p2bi_golden_frames.json).
func p2biFixA1(reqID uint32) []byte {
	b := make([]byte, 163)
	b[0] = 0xa1
	b[1] = 0x00
	binary.BigEndian.PutUint16(b[2:4], 0x0093)
	binary.LittleEndian.PutUint32(b[4:8], reqID)
	b[10] = 0x22
	copy(b[11:], "v")
	copy(b[75:], "7AEE64C718ED8B")
	b[157] = 1
	return b
}

// TestP2BIFix1KeeperA1RepliesA4ffOnlyOnce: first a1 -> exactly one a4ff
// (reqID echo @6:10); the same account's keeper a1 resends are then
// absorbed SILENTLY (no frame), while onLoginPacket bookkeeping (RequestID)
// still updates. ORIG golden: 46 keepers -> 1 a4ff.
func TestP2BIFix1KeeperA1RepliesA4ffOnlyOnce(t *testing.T) {
	t.Setenv("TW2_ACTCODE", "off")
	srvSock, cliSock := p2biFixUDPPair(t)
	s := New(nil, nil)
	s.loginSock = srvSock
	sess := session.New(&logg.Logger{}, 0)
	sess.Tag = "p2bi-fix1"
	sess.LoginPeer = cliSock.LocalAddr().(*net.UDPAddr)

	s.onLoginPacket(sess, p2biFixA1(0x11111111))
	buf := make([]byte, 2048)
	_ = cliSock.SetReadDeadline(time.Now().Add(500 * time.Millisecond))
	n, _, err := cliSock.ReadFromUDP(buf)
	if err != nil {
		t.Fatalf("first a1 must get one a4ff reply, read error: %v", err)
	}
	f1 := buf[:n]
	if len(f1) < 0x17 || f1[0] != 0xa4 || f1[1] != 0xff {
		t.Fatalf("first a1 reply: %d bytes head=%x, want a4ff envelope (>=0x17)", n, f1[:min16(n, 16)])
	}
	if got := binary.LittleEndian.Uint32(f1[6:10]); got != 0x11111111 {
		t.Errorf("a4ff reqID echo %08x, want 11111111", got)
	}
	if !sess.SentLoginStatus2 {
		t.Errorf("SentLoginStatus2 false after first a1 reply")
	}
	// a second frame would already violate 46->1; check for it.
	p2biFixExpectSilence(t, cliSock)

	// keeper resend: silent absorb, bookkeeping only.
	s.onLoginPacket(sess, p2biFixA1(0x22222222))
	p2biFixExpectSilence(t, cliSock)
	if !sess.SentLoginStatus2 {
		t.Errorf("SentLoginStatus2 flipped off by keeper absorb")
	}
	if sess.RequestID != 0x22222222 {
		t.Errorf("keeper bookkeeping lost: RequestID %08x, want 22222222", sess.RequestID)
	}
}

// TestP2BIFix2Ping0104NoStateSideEffects: the 6B [04 01 00 00 00 01]
// maintenance ping (op 0x0104) must early-return with ZERO state side
// effects — LastAckedClientSeq untouched, BundleSeen untouched, no frame out.
func TestP2BIFix2Ping0104NoStateSideEffects(t *testing.T) {
	srvSock, cliSock := p2biFixUDPPair(t)
	s := New(nil, nil)
	s.loginSock = srvSock
	sess := session.New(&logg.Logger{}, 0)
	sess.Tag = "p2bi-fix2"
	sess.LoginPeer = cliSock.LocalAddr().(*net.UDPAddr)
	// pretend a real reliable frame with seq 5 was already acked.
	sess.LastAckedClientSeq = 5
	sess.BundleSeen = 3

	s.onBaseAppPacketLocked(sess, []byte{0x04, 0x01, 0x00, 0x00, 0x00, 0x01})
	p2biFixExpectSilence(t, cliSock)
	if sess.LastAckedClientSeq != 5 {
		t.Errorf("LastAckedClientSeq %d, want 5 — 6B maintenance ping must not pollute the reliable-channel bookkeeping via the StripTail fake ack", sess.LastAckedClientSeq)
	}
	if sess.BundleSeen != 3 {
		t.Errorf("BundleSeen %d, want 3 — zero state side effects", sess.BundleSeen)
	}
}
