package server

// C0-token 15B reliable-channel ack (2026-12-25, branch fix/c0-token-ack).
//
// Defect: the D18r2 early-return in onB8Channel case 0xC0 dispatched
// onAccountLogin WITHOUT the 9c01 ack, while every other b8 frame family
// acks first. ORIG onBaseAppPacketLocked (tw2gate 0x9502c0) builds ONE
// unconditional 15B ack [9c01][key][ctr pre-inc][packet+0x14 echo][01]
// before any dispatch — the same rule the C2/C3 arbitration locked (see
// c2c3_nameack_golden_test.go header); the varlen 0xC0 token is no
// exception.
//
// Live receipt (run/cluster-manual-w3.log 22:53:37-45): real tw2.exe
// .183:47940 sends the 48B varlen token b801 479e299e c0 00 23
// " 9e3669d1..." 0000 02000000 (tail seq=2) — NO ack comes back (server
// ack ctr jumps 2 -> 4), the client's reliable b8 pump retries the token
// 99x at ~63ms median (22:53:37.717 -> 45.217), stays at login 0% and
// crashes C0000005@0x460cb3 22.6s after its last send
// (/tmp/crash-20261225-2254.dmp).
//
// Golden receipt (capture/golden-session-1222/analysis/frames.json
// t=341.849): ORIG acks the byte-identical 48B token with
// 9c01ba853d8a 02000000 02000000 01 — 15B, same ms, before the 0082
// charlist burst at t=341.922.
//
// What this locks: token frames draw the SAME 15B plain-echo ack as the
// rest of the 9c01 family — length 15, [9c01][key], echo == the token
// frame's own tail seq u32 (derived from the frame, never pinned), ctr ==
// the session counter read pre-increment (parameterised, not hardcoded),
// on the wire BEFORE any dispatch frame, exactly once.

import (
	"encoding/binary"
	"encoding/hex"
	"testing"
	"time"
)

// c0TokenGolden48 — capture/golden-session-1222/analysis/frames.json
// t=341.849 up 48B: [b8 01][key ba853d8a][c0][len BE16 0023]
// [" "+md5hex("v")][0000][tail seq u32 02000000].
const c0TokenGolden48 = "b801ba853d8ac00023203965333636396431396236373562643537303538666434363634323035643261000002000000"

// c0TokenAckDrain feeds the golden 48B token through onB8Channel and
// returns every frame drained off the session's rx socket in wire order.
func c0TokenAckDrain(t *testing.T, key uint32, ctr uint32) []string {
	t.Helper()
	s, sess, rx := c2c3AckHarness(t, "v", nil, key, ctr)
	frame, err := hex.DecodeString(c0TokenGolden48)
	if err != nil {
		t.Fatalf("golden frame hex: %v", err)
	}
	s.onB8Channel(sess, frame)
	var got []string
	buf := make([]byte, 65535)
	deadline := time.Now().Add(300 * time.Millisecond)
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(60 * time.Millisecond)
		got = append(got, hex.EncodeToString(buf[:n]))
	}
	return got
}

// TestC0TokenAckGolden1222PlainEcho — the golden pin: the 48B varlen
// token (tail seq=2) must draw the SAME 15B plain-echo ack as every other
// b8 frame, FIRST on the wire (ack-before-dispatch), ahead of
// onAccountLogin's charlist burst. golden-1222 t=341.849:
// 9c01ba853d8a 02000000 02000000 01.
func TestC0TokenAckGolden1222PlainEcho(t *testing.T) {
	const seededCtr = 2 // frames.json t=341.849 ack carries ctr=2
	frames := c0TokenAckDrain(t, 0x8a3d85ba, seededCtr)
	if len(frames) == 0 {
		t.Fatal("no wire frames — the 48B C0-token drew no ack at all (the 12-25 crash bug)")
	}
	frame, _ := hex.DecodeString(c0TokenGolden48)
	wantSeq := binary.LittleEndian.Uint32(frame[len(frame)-4:])
	if len(frames[0]) != 30 || frames[0][:4] != "9c01" {
		t.Fatalf("first wire frame must be the 15B 9c01 ack (ack-before-dispatch), got %q", frames[0])
	}
	b, _ := hex.DecodeString(frames[0])
	if binary.LittleEndian.Uint32(b[2:6]) != 0x8a3d85ba {
		t.Fatalf("ack key %08x, want 8a3d85ba", binary.LittleEndian.Uint32(b[2:6]))
	}
	if got := binary.LittleEndian.Uint32(b[6:10]); got != seededCtr {
		t.Fatalf("ack ctr %d, want the pre-increment session ctr %d (chanSeqSend increments AFTER send)", got, seededCtr)
	}
	if got := binary.LittleEndian.Uint32(b[10:14]); got != wantSeq {
		t.Fatalf("ack echo %d, want the token frame's own tail seq %d (frames.json t=341.849: 02000000)", got, wantSeq)
	}
	if b[14] != 0x01 {
		t.Fatalf("ack trailer %02x, want 01", b[14])
	}
	// no duplicate acks: b8AckFrame is the only 15B 9c01 builder on this
	// path; the parse-fail fallback ack (server_login.go :602 region) must
	// NOT also fire for a routed token frame.
	n := 0
	for _, f := range frames {
		if len(f) == 30 && f[:4] == "9c01" {
			n++
		}
	}
	if n != 1 {
		t.Fatalf("expected exactly one 15B 9c01 ack on the wire, got %d", n)
	}
}

// TestC0TokenAckCtrFollowsSessionCounter — echo and ctr are variables, not
// constants: replaying the same golden token at a mid-session counter
// (308, cf. TestC2C3AckCtrNotTruncated) must ack ctr=308 with the echo
// still equal to the frame's own tail seq.
func TestC0TokenAckCtrFollowsSessionCounter(t *testing.T) {
	const seededCtr = 308
	frames := c0TokenAckDrain(t, 0x8a3d85ba, seededCtr)
	if len(frames) == 0 {
		t.Fatal("no wire frames — the 48B C0-token drew no ack at all")
	}
	first := ""
	for _, f := range frames {
		if len(f) == 30 && f[:4] == "9c01" {
			first = f
			break
		}
	}
	if first == "" {
		t.Fatalf("no 15B 9c01 ack among %d drained frames", len(frames))
	}
	b, _ := hex.DecodeString(first)
	if got := binary.LittleEndian.Uint32(b[6:10]); got != seededCtr {
		t.Fatalf("ack ctr %d, want the session counter %d", got, seededCtr)
	}
	frame, _ := hex.DecodeString(c0TokenGolden48)
	wantSeq := binary.LittleEndian.Uint32(frame[len(frame)-4:])
	if got := binary.LittleEndian.Uint32(b[10:14]); got != wantSeq {
		t.Fatalf("ack echo %d, want the token frame's own tail seq %d", got, wantSeq)
	}
}
