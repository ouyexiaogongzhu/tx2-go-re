package server

// C2/C3 9c01 channel-ack arbitration (2026-12-25, branch fix/c2c3-nameack;
// resolves the pk-6b30a47f two-live-receipts conflict left open in
// docs/fix-log-20261224-p2c-keepalive15.md §5).
//
// Verdict: ORIG has ONE unconditional ack builder — onBaseAppPacketLocked
// (tw2gate 0x9502c0; extract/decompiled/server--__*Server.onBaseAppPacketLocked.c,
// pseudocode lines 333-359):
//
//	if (packet[0x12] != 0) {
//	    echo = *(u32*)(packet + 0x14);            // client uplink tail 4B
//	    ctr  = *(u32*)(sess + 0x58);              // read OLD value...
//	    *(u32*)(sess + 0x58) = ctr + 1;           // ...then ++
//	    buf = makeslice(0xf);
//	    *(u16*)buf        = 0x19c;                // [9c 01]
//	    *(u32*)(buf +  2) = *(u32*)(sess + 0x34); // channel key
//	    *(u32*)(buf +  6) = ctr;                  // pre-inc counter (full u32)
//	    *(u32*)(buf +0xa) = echo;                 // packet+0x14 VERBATIM
//	    buf[0xe] = 1;
//	    rawSend/rawSendQuiet(buf, 0xf);           // 15B, before any dispatch
//	}
//	... opcode dispatch later: 0xc2 -> onCreateCharacter, 0xc3 ->
//	selectCharacter (pseudocode lines 725-727) — NEITHER branch builds an
//	ack, and nothing in the builder reads the name.
//
// So the ack tail is NOT the name tail and NOT name-conditional: it is the
// client frame's own last 4 bytes, echoed verbatim. Both live receipts are
// the same rule:
//   - golden-1222 (real tw2.exe + ORIG): the C2 create frame
//     b801ba853d8ac200160c<b5d8b7bd>...b6000000 (35B) is SEQ-TERMINATED
//     (trailing reliable seq u32 = 182) -> ack tail b6000000
//     (capture/golden-session-1222/sniff.log:1206 and :1208-1209).
//   - 12-18 harness replay: the create/select frames
//     b80184b106b1c209"ProbeChar" (17B) are NAME-TERMINATED (no trailing
//     seq) -> ack tail 43686172 "Char"
//     (capture/orig-live-20261218/orig_fresh_20261218.log:51-52/:55-56).
//
// What this locks: C2/C3 acks must be the 15B plain-echo form
// b8AckFrame(key, sess.B801ChanCtr, seq) — byte-identical to the rest of
// the 9c01 family — with the FULL u32 counter. The old b8NameAckFrame
// form (12/13B name-tail, ctr truncated to 1 byte) and the 11B ctr-only
// blank form emit shapes ORIG never sends; the 12/13B form froze the
// m0v41 client (D13) and the truncated ctr diverges from ctr=256 up
// (b8AckFrame comment).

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

func c2c3AckHarness(t *testing.T, account string, seedNames []string, key uint32, ctr uint32) (*Server, *session.Session, *net.UDPConn) {
	t.Helper()
	st, err := store.New(nil, filepath.Join(t.TempDir(), "c2c3ack.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	t.Cleanup(func() { st.Close() })
	for _, n := range seedNames {
		c := &store.Character{Account: account, Name: n, NameHex: hex.EncodeToString([]byte(n)), Level: 1}
		if err := st.AddCharacter(c); err != nil {
			t.Fatalf("AddCharacter %q: %v", n, err)
		}
	}
	rx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("rx bind: %v", err)
	}
	t.Cleanup(func() { rx.Close() })
	tx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("tx bind: %v", err)
	}
	t.Cleanup(func() { tx.Close() })
	s := New(st, &logg.Logger{})
	s.loginSock = tx
	sess := session.New(&logg.Logger{}, 1)
	sess.Account = account
	sess.LoginPeer = rx.LocalAddr().(*net.UDPAddr)
	sess.ChannelKey = key
	sess.B801ChanCtr = ctr
	return s, sess, rx
}

// c2c3AckFirst9c01 drains the wire and returns the hex of the FIRST 9c01
// channel frame — onB8Channel acks synchronously before any dispatch, so
// frame #1 is the ack under test.
func c2c3AckFirst9c01(t *testing.T, rx *net.UDPConn) string {
	t.Helper()
	var first string
	buf := make([]byte, 65535)
	deadline := time.Now().Add(200 * time.Millisecond)
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(60 * time.Millisecond)
		if first == "" && n >= 2 && buf[0] == 0x9c && buf[1] == 0x01 {
			first = hex.EncodeToString(buf[:n])
		}
	}
	return first
}

// TestC2C3AckGolden1222CreatePlainEcho — sniff.log:1206/:1208-1209: the
// 35B seq-terminated C2 create (name 顶顶顶顶地方 GBK, tail u32 = 182) is
// acked [9c01][key][ctr=186][182][01]. The char is seeded so create takes
// the duplicate early-out and the ONLY 9c01 on the wire is the ack.
func TestC2C3AckGolden1222CreatePlainEcho(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "gold", []string{"顶顶顶顶地方"}, 0x8a3d85ba, 186)
	frame, _ := hex.DecodeString("b801ba853d8ac200160cb6a5b6a5b6a5b6a5b5d8b7bd02010000803f000201b6000000")
	s.onB8Channel(sess, frame)
	if got, want := c2c3AckFirst9c01(t, rx), "9c01ba853d8aba000000b600000001"; got != want {
		t.Fatalf("golden-1222 C2 create ack:\n got  %s\n want %s", got, want)
	}
}

// TestC2C3AckGolden1222PollSeq190 — sniff.log:1249-1250 (window [+361.043s]):
// the plain 10B poll b801…be000000 (seq=190) is acked ctr=194 tail=190.
// Control case: C2/C3 acks must be byte-identical in form to this main-family
// ack (same builder, no special casing).
func TestC2C3AckGolden1222PollSeq190(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "gold", nil, 0x8a3d85ba, 194)
	frame, _ := hex.DecodeString("b801ba853d8abe000000")
	s.onB8Channel(sess, frame)
	if got, want := c2c3AckFirst9c01(t, rx), "9c01ba853d8ac2000000be00000001"; got != want {
		t.Fatalf("golden-1222 plain poll ack:\n got  %s\n want %s", got, want)
	}
}

// TestC2C3AckLive1218CreateNameTerminated — orig_fresh_20261218.log:51-52:
// the 17B name-terminated create b80184b106b1c209"ProbeChar" is acked
// ctr=16 tail=43686172 "Char" — the name-tail receipt that used to justify
// b8NameAckFrame. Under the echo rule this is the frame's own tail, not a
// name lookup.
func TestC2C3AckLive1218CreateNameTerminated(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", []string{"ProbeChar"}, 0xb106b184, 16)
	frame, _ := hex.DecodeString("b80184b106b1c20950726f626543686172")
	s.onB8Channel(sess, frame)
	if got, want := c2c3AckFirst9c01(t, rx), "9c0184b106b1100000004368617201"; got != want {
		t.Fatalf("12-18 create ack:\n got  %s\n want %s", got, want)
	}
}

// TestC2C3AckLive1218SelectNameTerminated — orig_fresh_20261218.log:55-56:
// the 17B name-terminated select b80184b106b1c309"ProbeChar" is acked
// ctr=18 tail="Char".
func TestC2C3AckLive1218SelectNameTerminated(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", []string{"ProbeChar"}, 0xb106b184, 18)
	frame, _ := hex.DecodeString("b80184b106b1c30950726f626543686172")
	s.onB8Channel(sess, frame)
	if got, want := c2c3AckFirst9c01(t, rx), "9c0184b106b1120000004368617201"; got != want {
		t.Fatalf("12-18 select ack:\n got  %s\n want %s", got, want)
	}
}

// TestC2C3AckBlankNulNameC3PlainEcho — D13 (m0v41 live): the auto-opened
// CreateCharDialog polls C3 with the 10B [b8 01][key][c3 00 00 00]. The
// frame's own tail 4B is c3000000, so ORIG's unconditional builder echoes
// c3000000 in a 15B ack. The old blank branch emitted an 11B ctr-only form
// ORIG never sends; this locks the blank case onto the same 15B builder.
func TestC2C3AckBlankNulNameC3PlainEcho(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", nil, 0xb106b184, 5)
	frame, _ := hex.DecodeString("b80184b106b1c3000000")
	s.onB8Channel(sess, frame)
	if got, want := c2c3AckFirst9c01(t, rx), "9c0184b106b105000000c300000001"; got != want {
		t.Fatalf("blank NUL-name C3 poll ack:\n got  %s\n want %s", got, want)
	}
}

// TestC2C3AckCtrNotTruncated — the ack ctr field is the FULL u32 counter
// (builder writes *(u32*)(buf+6) = sess+0x58). The old name-ack form
// truncated it to one byte and zeroed the upper 3 bytes, diverging from
// ORIG from ctr=256 up (b8AckFrame comment; keepalive15 golden ctr runs
// 0..20442 untruncated). Golden create frame replayed at ctr=308 (0x134).
func TestC2C3AckCtrNotTruncated(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "gold", []string{"顶顶顶顶地方"}, 0x8a3d85ba, 308)
	frame, _ := hex.DecodeString("b801ba853d8ac200160cb6a5b6a5b6a5b6a5b5d8b7bd02010000803f000201b6000000")
	s.onB8Channel(sess, frame)
	if got, want := c2c3AckFirst9c01(t, rx), "9c01ba853d8a34010000b600000001"; got != want {
		t.Fatalf("ctr=308 create ack (must not truncate to 0x34):\n got  %s\n want %s", got, want)
	}
}
