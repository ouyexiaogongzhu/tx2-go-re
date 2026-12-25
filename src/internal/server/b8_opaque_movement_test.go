package server

// OPAQUE MOVEMENT FIX 2026-12-26 (branch fix/b8opaque).
//
// Defect: onB8Channel's legacy lenient split treated the 39B movement
// frames (03 01/03 02, and the stuck-loop 05 02) plus the bd 00 10
// compound bundles as IE lists — their float/path bytes mis-split into
// ghost IEs and dispatched onAccountLogin (cluster-manual-c0ack.log
// 02:10:41.383 "account entity sent for \"v\"") and selectCharacter
// (02:10:41.450), drawing sendLoginFail "select: no char" (02:10:43.071),
// session drop and a 3,173-frame 39B 05 02 resend loop — the client saw
// no character, all-green, no input.
//
// Fix: isOpaqueMovementBundle routes the whole family into the same
// opaque ack-only path as the 31B 02 00 fallback. golden-1222 receipt:
// uplink 03 02 x13356 / 03 01 x11516 / 31B 02 00 x2620, 14,464 plain
// echoes, zero IE dispatch.
//
// Every wire hex below is a REAL captured frame, verbatim: the two
// golden-1222 39B frames (capture/golden-session-1222/analysis/
// frames.json), live sid=45890 n=743, live sid=51897 n=9, and the bd
// compound family sid=57190 n=356/n=390 and sid=45890 n=810
// (run/framelog-c0ack.log 收包原文 dumps — the frames whose old-path wake
// emitted the spurious key=0 18B op=0x0b pushes, framelog n=1598 dup=12).

import (
	"encoding/binary"
	"encoding/hex"
	"testing"
	"time"
)

// b8OpaqueMovementFrames — real uplink movement/compound captures.
var b8OpaqueMovementFrames = []struct {
	name string
	hex  string
}{
	{"golden39-0301", "b801ba853d8a030100000000000000a603c344ae727fbf25f580c3d9ea000118fffe3905060000"},
	{"golden39-0302", "b801ba853d8a03020000000000000033a3304400800743295c0b4500000000c287b569381d0000"},
	{"live39-0301-sid45890", "b80150893e89030100000000000000e97bc144a57267bf1fda8dc3bdf800010bffe4b5e1020000"},
	{"live39-0502-sid51897", "b801fee650e705020000000100000000000000469ebc44339577bfb7398dc3c4f3000094050000"},
	{"live50-bd-sid57190", "b801ea348d3abd001000000000830a80024b004b008671012e0200c0c54460a519bd000097c30000002effd226005e010000"},
	{"live69-bd-sid57190", "b801ea348d3abd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e02b6bfc544aaa8bcbe3af896c3fa00002dffd2480080010000"},
	{"live77-bd-sid45890", "b80150893e89bd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e0301000000000000008019bf4464e33bbf957f8ec3c5250000f8ffe3f824030000"},
}

// TestB8OpaqueMovementAckOnly — each movement-family frame must draw
// EXACTLY ONE 15B 9c01 ack (echo = the frame's own tail seq) and nothing
// else on the wire: no ghost-IE dispatch frames (the 18B key=0 op=0x0b
// pushes the old path emitted), no charlist, no account entity, no
// sendLoginFail.
func TestB8OpaqueMovementAckOnly(t *testing.T) {
	for _, tc := range b8OpaqueMovementFrames {
		frame, err := hex.DecodeString(tc.hex)
		if err != nil {
			t.Fatalf("%s: hex: %v", tc.name, err)
		}
		key := binary.LittleEndian.Uint32(frame[2:6])
		wantSeq := binary.LittleEndian.Uint32(frame[len(frame)-4:])
		const seededCtr = 7
		s, sess, rx := c2c3AckHarness(t, "v", nil, key, seededCtr)
		s.onB8Channel(sess, frame)
		var got []string
		buf := make([]byte, 65535)
		rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
		for {
			n, _, err := rx.ReadFromUDP(buf)
			if err != nil {
				break
			}
			got = append(got, hex.EncodeToString(buf[:n]))
			rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
		}
		if len(got) != 1 {
			t.Fatalf("%s: want exactly 1 wire frame (the ack), got %d: %v", tc.name, len(got), got)
		}
		b, _ := hex.DecodeString(got[0])
		if len(b) != 15 || b[0] != 0x9c || b[1] != 0x01 {
			t.Fatalf("%s: ack must be the 15B 9c01 form, got %dB %x", tc.name, len(b), b)
		}
		if binary.LittleEndian.Uint32(b[2:6]) != key {
			t.Fatalf("%s: ack key %08x, want %08x", tc.name, binary.LittleEndian.Uint32(b[2:6]), key)
		}
		if got := binary.LittleEndian.Uint32(b[6:10]); got != seededCtr {
			t.Fatalf("%s: ack ctr %d, want the pre-increment session ctr %d", tc.name, got, seededCtr)
		}
		if got := binary.LittleEndian.Uint32(b[10:14]); got != wantSeq {
			t.Fatalf("%s: ack echo %d, want the frame's own tail seq %d", tc.name, got, wantSeq)
		}
		if b[14] != 0x01 {
			t.Fatalf("%s: ack trailer %02x, want 01", tc.name, b[14])
		}
		if sess.SentCharList {
			t.Fatalf("%s: ghost dispatch leaked into the charlist path", tc.name)
		}
	}
}

// TestIsOpaqueMovementBundle — the helper's exact family boundaries:
// movement heads are opaque, dispatch heads (C0 token / 07 manifest / 08
// enableEntities / C2 select / non-movement bd) are NOT.
func TestIsOpaqueMovementBundle(t *testing.T) {
	cases := []struct {
		name string
		in   string
		want bool
	}{
		{"31B position head", "0200", true},
		{"39B 0301", "0301", true},
		{"39B 0302", "0302", true},
		{"39B 0502", "0502", true},
		{"bd compound", "bd0010", true},
		{"C0 token", "c00023", false},
		{"07 manifest", "070004", false},
		{"08 enableEntities", "08", false},
		{"C2 select", "c200", false},
		{"raw bd non-10", "bd01", false},
		{"short", "02", false},
		{"empty", "", false},
	}
	for _, tc := range cases {
		b, _ := hex.DecodeString(tc.in)
		if got := isOpaqueMovementBundle(b); got != tc.want {
			t.Fatalf("%s: isOpaqueMovementBundle=%v, want %v", tc.name, got, tc.want)
		}
	}
}
