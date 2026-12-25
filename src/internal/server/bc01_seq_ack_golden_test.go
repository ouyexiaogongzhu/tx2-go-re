package server

// bc01 head-seq ack + strict `02 00` bundle split (2026-12-25, branch
// fix/bc01-seq-ack). Two world-entry defects from the live tw2.exe
// session sid=45535 (run/framelog-c0ack.log, 0.45s post-entry crash
// C0000005@0x460CB3):
//
//  1. bc01 envelopes carry the client's reliable seq at inner[0:4] (the
//     same counter that rides the b801 tail: b801 position frames
//     seq 82..85, then bc01 15B seq=86 / 23B seq=89). The old tail read
//     echoed 0x01000000/0x03000000 — never recognized, 13/11 retries at
//     ~64ms median. Fix: ack with the head seq, ack-only (no IE split,
//     no dispatch); the 0x07 00 04 manifest path keeps its record walk.
//  2. The 31B `02 00` position frames (float coords + tail seq) mis-split
//     as ghost IE 0xC0 (length overrun) -> dispatchIE case 0xc0 ->
//     onSaveShortcut -> 14B `b8 01 00000000 05 00 01 ...` key=0 push.
//     golden-1222 frames.json has ZERO down-b801 — server-never-sends.
//     Fix: dispatch only when the split consumes ieRegion exactly with no
//     Overrun/Truncated IE; otherwise ack-only opaque bundle.
//
// Envelope dictionary: docs/frame-wire-map.md (bc01 row) — index only;
// onB8Channel is the truth.
//
// Frame hexes are the live wire shapes (channel key f0d462d5 wire bytes,
// as captured). The 31B float block uses x=1536.0 (00 00 c0 45 LE) so
// the mis-split reproduces the live ghost IE id 0xC0 exactly; the middle
// bytes approximate the capture (task-cited floats) — the load-bearing
// property is the overrun at ieStart=2.

import (
	"encoding/binary"
	"encoding/hex"
	"net"
	"strings"
	"testing"
	"time"
)

const bc01TestKeyHex = "f0d462d5" // live sid=45535 channel key, wire order

// Live-shape frames (see file comment).
const (
	// 15B [bc 01][key][seq=86 LE][00 00 00 00][01] — retried 13x @~64ms.
	bc01Seq86Hex = "bc01" + bc01TestKeyHex + "56000000" + "00000000" + "01"
	// 23B [bc 01][key][seq=89 LE][00 x12][03] — retried 11x @~64ms.
	bc01Seq89Hex = "bc01" + bc01TestKeyHex + "59000000" + "000000000000000000000000" + "03"
	// 31B [b8 01][key][02 00][1536.0][1.0][-302.0][7B][seq=82 LE] —
	// `02 00` + float coords; split from ieStart=2 yields ghost IE 0xC0
	// (len 0x45 overrun), the live mis-split.
	pos31Seq82Hex = "b801" + bc01TestKeyHex + "0200" + "0000c045" + "0000803f" +
		"008096c3" + "01000000000000" + "52000000"
	// 10B first b801 poll [b8 01][key][seq=0] — the unchanged b8 path:
	// 15B ack (echo=0) + 0006 account entity provision.
	poll10Hex = "b801" + bc01TestKeyHex + "00000000"
)

// ghost14Prefix — the forbidden 14B key=0 op=0x05 down-frame
// [b8 01][00000000][05][00 01 00 00 00 00 00] (onSaveShortcut
// BuildClientInterface(0x05) mis-fire). Golden-1222 down-b801 = 0.
const ghost14Prefix = "b8010000000005"

type seqAckCase struct {
	name      string
	frameHex  string
	wantEcho  uint32 // ack echo field (u32 LE at [10:14])
	wantLen   int    // total drained wire frames
	provision bool   // expect exactly one 0006 account-entity frame
	ghost     bool   // assert no 14B b801 00000000 05 frame
}

func TestBc01SeqAckAndStrictSplit(t *testing.T) {
	const seededCtr = 7 // chanSeqSend carries the PRE-increment counter
	cases := []seqAckCase{
		{
			name:     "bc01_15B_seq86_ack_only",
			frameHex: bc01Seq86Hex,
			wantEcho: 86,
			wantLen:  1,
			ghost:    true,
		},
		{
			name:     "bc01_23B_seq89_ack_only",
			frameHex: bc01Seq89Hex,
			wantEcho: 89,
			wantLen:  1,
			ghost:    true,
		},
		{
			name:     "b801_31B_pos_seq82_ack_only_no_14B",
			frameHex: pos31Seq82Hex,
			wantEcho: 82,
			wantLen:  1,
			ghost:    true,
		},
		{
			name:      "b801_10B_poll_path_unchanged",
			frameHex:  poll10Hex,
			wantEcho:  0,
			wantLen:   2, // 15B ack + 0006 provision
			provision: true,
			ghost:     true,
		},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			s, sess, rx := c2c3AckHarness(t, "v", nil, 0xd562d4f0, seededCtr)
			frame, err := hex.DecodeString(tc.frameHex)
			if err != nil {
				t.Fatalf("frame hex: %v", err)
			}
			s.onB8Channel(sess, frame)
			frames := drainWire(t, rx)
			if len(frames) != tc.wantLen {
				t.Fatalf("drained %d frames, want %d (%v)", len(frames), tc.wantLen, frames)
			}
			ack, _ := hex.DecodeString(frames[0])
			if len(ack) != 15 || ack[0] != 0x9c || ack[1] != 0x01 {
				t.Fatalf("first frame must be the 15B 9c01 ack, got %q", frames[0])
			}
			if got := hex.EncodeToString(ack[2:6]); got != bc01TestKeyHex {
				t.Fatalf("ack key %s, want %s", got, bc01TestKeyHex)
			}
			if got := binary.LittleEndian.Uint32(ack[6:10]); got != seededCtr {
				t.Fatalf("ack ctr %d, want pre-increment session ctr %d", got, seededCtr)
			}
			if got := binary.LittleEndian.Uint32(ack[10:14]); got != tc.wantEcho {
				t.Fatalf("ack echo %d, want %d", got, tc.wantEcho)
			}
			if ack[14] != 0x01 {
				t.Fatalf("ack trailer %02x, want 01", ack[14])
			}
			n := 0
			for _, f := range frames {
				if strings.HasPrefix(f, ghost14Prefix) {
					t.Fatalf("forbidden 14B ghost down-frame on the wire: %q", f)
				}
				if strings.HasPrefix(f, "0006") {
					n++
				}
			}
			if tc.provision && n != 1 {
				t.Fatalf("want exactly one 0006 account-entity frame, got %d", n)
			}
			if !tc.provision && n != 0 {
				t.Fatalf("want no 0006 provision on this path, got %d", n)
			}
		})
	}
}

// drainWire reads every frame off the harness rx socket (short deadlines;
// callers assert exact counts, so anything stray surfaces as a failure).
func drainWire(t *testing.T, rx *net.UDPConn) []string {
	t.Helper()
	var got []string
	buf := make([]byte, 65535)
	deadline := time.Now().Add(200 * time.Millisecond)
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(40 * time.Millisecond)
		got = append(got, hex.EncodeToString(buf[:n]))
	}
	return got
}
