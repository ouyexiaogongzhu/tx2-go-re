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

// Live in-world echo envelopes, verbatim from run/framelog-c0ack.log
// sid=37539 (wire key b279c97e; 7038 retries because none was acked with
// a recognizable seq). The seq rides MID-frame on the same shared counter
// as the b801 tail — 40B: LE(inner[21:25]); 44B/48B: LE(inner[29:33]).
// Continuity from the log: b801 281 → 282 → b801 283; 48B 373 → b801 374
// → 44B 375 → b801 376 → 377.
const bc01InworldKeyHex = "b279c97e"

const (
	bc01Echo40Seq282Hex = "bc01" + bc01InworldKeyHex +
		"0200c05e44335cb3c02c80cc43006a007bfa99e2001a010000000000000000000002"
	bc01Echo44Seq375Hex = "bc01" + bc01InworldKeyHex +
		"03020000000000000000c05e44515493414e80cc43006a00007b12993f770100000000000001"
	bc01Echo44Seq377Hex = "bc01" + bc01InworldKeyHex +
		"03020000000000000000c05e449b3f93414e80cc43006a00007b129941790100000000000001"
	bc01Echo48Seq373Hex = "bc01" + bc01InworldKeyHex +
		"03020000000000000000c05e44d76692414e80cc43006a00017b12993d75010000000000000000000002"
)

// Live sid=57190 (wire key 3a8d34ea), 2026-12-26 01:17 — the 36B echo
// family: x255 dup=254 because the default head-read echoed
// inner[:4]=0xc5795e02 (never recognized). inner[21:25]=97 01 00 00=407,
// the exact missing value in the shared counter: b801 seq=406 (n=412)
// → bc01 36B 407 (n=413) → b801 408 (n=414). The sid=57190 40B sample
// (n=357) rides the same offset: inner[21:25]=5f 01 00 00=351, acked
// dup=0 — 30B and 34B share [21:25].
const bc01Sid57190KeyHex = "ea348d3a"

const (
	bc01Echo36Seq407Hex = "bc01" + bc01Sid57190KeyHex +
		"025e79c544aaa8bcbeda9d93c3f100002bffd85f00970100000000000001"
	bc01Echo40Seq351Hex = "bc01" + bc01Sid57190KeyHex +
		"0200c0c5446c28b4be000097c30000002effd227005f010000000000000000000002"
)

// Live sid=35049 (wire key 82bf0bbc), 2026-12-26 01:34 — the composite
// echo families that force the TAIL-SUFFIX RULE (dup=915/1405 pre-fix):
// none of these lengths hit the old length switch, so the pre-fix default
// head-read echoed garbage. The seq sits just BEFORE the inner tail block:
// 78B/74B end `00 x4 01` (tr9) → inner[len-9:len-5]; 116B ends `00 x8 02`
// (tr13) → inner[len-13:len-9]. Session coverage: bc01 x1400, seq 0..549
// zero-gap (dups were pure retries).
const bc01Sid35049KeyHex = "82bf0bbc"

const (
	bc01Echo78Seq293Hex = "bc01" + bc01Sid35049KeyHex +
		"bd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e0202a0c544a9a8bcbe4fbc95c3ef00002dffd4ffc525010000000000000000000002"
	bc01Echo78Seq434Hex = "bc01" + bc01Sid35049KeyHex +
		"bd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e027140c544a9a8bcbe95148fc31000002affe18c00b2010000000000000000000002"
	bc01Echo74Seq411Hex = "bc01" + bc01Sid35049KeyHex +
		"bd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e022e47c544a9a8bcbe803790c32b00002affdf75049b0100000000000001"
	bc01Echo116Seq419Hex = "bc01" + bc01Sid35049KeyHex +
		"bd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e020271c544a9a8bcbe42ee8fc39900002bffe07d00a3010000000000000000000002"
)

// Live sid=51897 (wire key fee650e7), 2026-12-26 01:47-01:50 — the 52B
// echo family (inner 46B, tail `00 x12 03` = N=3): x508 dup=504 —
// neither old suffix (01/02) matched, so the default head-read echoed
// inner[:4]=0x103 (259) and the shared counter 0..1661 missed exactly
// seq 1405/1407. Forces the generalized N rule (N = inner[len-1],
// 1..3): seq = LE(inner[len-4N-5:len-4N-1]) = inner[29:33] here.
const bc01Sid51897KeyHex = "fee650e7"

const (
	bc01Echo52Seq1405Hex = "bc01" + bc01Sid51897KeyHex +
		"0301000000000000008883bd44636b99bfc98f8dc3c4de0001ecfee4577d05000000000000000000000000000003"
	bc01Echo52Seq1407Hex = "bc01" + bc01Sid51897KeyHex +
		"030100000000000000506fbd44ca3297bf31888dc3c4030001ebfee4597f05000000000000000000000000000003"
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
	wantKey   string // ack key wire bytes; "" = bc01TestKeyHex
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
		{
			name:     "bc01_40B_inworld_echo_seq282",
			frameHex: bc01Echo40Seq282Hex,
			wantEcho: 282,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01InworldKeyHex,
		},
		{
			name:     "bc01_44B_inworld_echo_seq375",
			frameHex: bc01Echo44Seq375Hex,
			wantEcho: 375,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01InworldKeyHex,
		},
		{
			name:     "bc01_44B_inworld_echo_seq377",
			frameHex: bc01Echo44Seq377Hex,
			wantEcho: 377,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01InworldKeyHex,
		},
		{
			name:     "bc01_48B_inworld_echo_seq373",
			frameHex: bc01Echo48Seq373Hex,
			wantEcho: 373,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01InworldKeyHex,
		},
		{
			name:     "bc01_36B_inworld_echo_seq407_sid57190",
			frameHex: bc01Echo36Seq407Hex,
			wantEcho: 407,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01Sid57190KeyHex,
		},
		{
			name:     "bc01_40B_inworld_echo_seq351_sid57190",
			frameHex: bc01Echo40Seq351Hex,
			wantEcho: 351,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01Sid57190KeyHex,
		},
		{
			name:     "bc01_78B_inworld_echo_seq293_sid35049",
			frameHex: bc01Echo78Seq293Hex,
			wantEcho: 293,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01Sid35049KeyHex,
		},
		{
			name:     "bc01_78B_inworld_echo_seq434_sid35049",
			frameHex: bc01Echo78Seq434Hex,
			wantEcho: 434,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01Sid35049KeyHex,
		},
		{
			name:     "bc01_74B_inworld_echo_seq411_sid35049",
			frameHex: bc01Echo74Seq411Hex,
			wantEcho: 411,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01Sid35049KeyHex,
		},
		{
			name:     "bc01_116B_inworld_echo_seq419_sid35049",
			frameHex: bc01Echo116Seq419Hex,
			wantEcho: 419,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01Sid35049KeyHex,
		},
		{
			name:     "bc01_52B_inworld_echo_seq1405_sid51897",
			frameHex: bc01Echo52Seq1405Hex,
			wantEcho: 1405,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01Sid51897KeyHex,
		},
		{
			name:     "bc01_52B_inworld_echo_seq1407_sid51897",
			frameHex: bc01Echo52Seq1407Hex,
			wantEcho: 1407,
			wantLen:  1,
			ghost:    true,
			wantKey:  bc01Sid51897KeyHex,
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
			wantKey := tc.wantKey
			if wantKey == "" {
				wantKey = bc01TestKeyHex
			}
			if got := hex.EncodeToString(ack[2:6]); got != wantKey {
				t.Fatalf("ack key %s, want %s", got, wantKey)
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

// TestBc01InworldHeadReadIsNotTheSeq — offset regression guard: on the
// real in-world frames the blanket head-read (pre-2026-12-26 rule) yields
// garbage, never the true seq; a wrong-offset fix therefore turns the
// wantEcho assertions above red.
func TestBc01InworldHeadReadIsNotTheSeq(t *testing.T) {
	cases := []struct {
		frameHex string
		wantSeq  uint32
	}{
		{bc01Echo40Seq282Hex, 282},
		{bc01Echo44Seq375Hex, 375},
		{bc01Echo44Seq377Hex, 377},
		{bc01Echo48Seq373Hex, 373},
		{bc01Echo36Seq407Hex, 407},
		{bc01Echo40Seq351Hex, 351},
		{bc01Echo78Seq293Hex, 293},
		{bc01Echo78Seq434Hex, 434},
		{bc01Echo74Seq411Hex, 411},
		{bc01Echo116Seq419Hex, 419},
		{bc01Echo52Seq1405Hex, 1405},
		{bc01Echo52Seq1407Hex, 1407},
	}
	for i, tc := range cases {
		frame, err := hex.DecodeString(tc.frameHex)
		if err != nil {
			t.Fatalf("frame %d hex: %v", i, err)
		}
		if got := binary.LittleEndian.Uint32(frame[6:10]); got == tc.wantSeq {
			t.Fatalf("frame %d: head-read equals the true seq %d — the offset guard is vacuous", i, got)
		}
	}
}

// TestBc01NewFamiliesOldSwitchOffsetsAreNotTheSeq — the sid=35049 composite
// families (inner 72/68/110B) miss the old length switch entirely; the
// plausible wrong fix is extending that switch instead of the tail-suffix
// rule. Pin that the old switch offsets read garbage ≠ the true seq on
// every new frame, so either regression goes red. The sid=51897 52B
// family (inner 46B) pins only [21:25] — [29:33] is the N=3 rule's own
// offset there, so it cannot be a negative for that family.
func TestBc01NewFamiliesOldSwitchOffsetsAreNotTheSeq(t *testing.T) {
	cases := []struct {
		frameHex string
		wantSeq  uint32
		offsets  []int
	}{
		{bc01Echo78Seq293Hex, 293, []int{21, 29}},
		{bc01Echo78Seq434Hex, 434, []int{21, 29}},
		{bc01Echo74Seq411Hex, 411, []int{21, 29}},
		{bc01Echo116Seq419Hex, 419, []int{21, 29}},
		{bc01Echo52Seq1405Hex, 1405, []int{21}},
		{bc01Echo52Seq1407Hex, 1407, []int{21}},
	}
	for i, tc := range cases {
		frame, err := hex.DecodeString(tc.frameHex)
		if err != nil {
			t.Fatalf("frame %d hex: %v", i, err)
		}
		inner := frame[6:]
		for _, off := range tc.offsets {
			if got := binary.LittleEndian.Uint32(inner[off : off+4]); got == tc.wantSeq {
				t.Fatalf("frame %d: old switch offset [%d:%d] equals the true seq %d — not a discriminating negative", i, off, off+4, got)
			}
		}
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
