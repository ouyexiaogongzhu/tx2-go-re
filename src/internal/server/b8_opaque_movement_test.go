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

	"tx2/internal/logg"
	"tx2/internal/session"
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
	// fix/b8mv02: the 31B position family — head BYTE 02, inner[1] is a
	// float prefix that varies (only 20% of golden is 02 00); the last
	// frame is live sid=36145 08:03:48.666 n=702, the 02 11 head that
	// slipped through the old pair match into the ghost-IE split.
	{"golden31-0239", "b801ba853d8a023943c544aaa8bcbe7e5d90c3eb00002affdf80004c020000"},
	{"golden31-022c", "b801ba853d8a022c35c544aaa8bcbe258b8dc3fd000029ffe4a1006d040000"},
	{"golden31-0200", "b801ba853d8a0200c0c5440000803f000097c30000002e01d20100cd000000"},
	{"live31-0211-sid36145", "b801ec55ec5b0211a8c244185462bf76df90c3c7000015ffde9400b8020000"},
	// moveop-impl (lanes ⑯+⑨, movecap digest 20261230): the top-level 0x83
	// summon-cast — head 0x83 + verbatim 11B body `00000000b9000004000000`
	// (fields UNKNOWN); b8 envelope key/seq shape-synthetic. Must ride the
	// opaque ack-only ledger: no stall/dak/guide dispatch, no ghost-IE
	// tail (the old lenient split turned byte 0xb9 into onFriendLeadBy).
	{"movecap83-summoncast", "b801ba853d8a8300000000b900000400000003010000"},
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
		// fix/b8mv02: the head byte decides; inner[1] is a float prefix.
		{"31B 0239 golden", "0239", true},
		{"31B 022c golden", "022c", true},
		{"31B 0211 sid=36145", "0211", true},
		{"39B 03xx any", "037f", true},
		{"05xx any", "0509", true},
		{"bd compound", "bd0010", true},
		// moveop-impl: top-level 0x83 summon-cast is opaque (ack-only,
		// no dispatch, no ghost-IE tail).
		{"83 summoncast head+11B body", "8300000000b9000004000000", true},
		{"83 short", "83", false},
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

// TestDropKeyZeroEnvelope — KEY0 GATE truth table (fix/b8mv02). Real
// ghost pushes verbatim: the 14B op=0x05 push (sid=36145 08:03:48.675
// framelog n=1449 — the frame that preceded the client's
// C0000005@0x460CB3 ~2s later) and the 18B op=0x0b push (sid=57190
// n=1449). golden-1222 downlink: 0 of 40,967 frames carry
// key=00000000 — a zero-key envelope is synthesized garbage (ghost-IE
// split artifact) and must never reach the wire. The 15B key0 ack and
// the len/sub-op boundaries are shape-synthetic; the real 9c01 ack and
// the golden 31B position frame are verbatim captures.
func TestDropKeyZeroEnvelope(t *testing.T) {
	cases := []struct {
		name string
		hex  string
		want bool
	}{
		{"14B ghost op05 sid36145", "b801000000000500010000000000", true},
		{"18B ghost op0b sid57190", "b801000000000b0005000300000000000000", true},
		{"15B ack key0 (synthetic shape)", "9c0100000000070000009f02000001", true},
		{"31B position frame golden", "b801ba853d8a023943c544aaa8bcbe7e5d90c3eb00002affdf80004c020000", false},
		{"15B 9c01 ack real", "9c01ba853d8a000000000000000001", false},
		{"4B b801 short", "b8010000", false},
		{"b8 00 sub-op key0", "b8000000000000", false},
	}
	for _, tc := range cases {
		b, err := hex.DecodeString(tc.hex)
		if err != nil {
			t.Fatalf("%s: hex: %v", tc.name, err)
		}
		if got := dropKeyZeroEnvelope(b); got != tc.want {
			t.Fatalf("%s: dropKeyZeroEnvelope=%v, want %v", tc.name, got, tc.want)
		}
	}
}

// TestRawSendKeyZeroGate — the gate sits at rawSend entry, before the
// wire-shape gate and any socket path: the dropped ghost never
// increments AvatarUpdates, the real position frame passes.
func TestRawSendKeyZeroGate(t *testing.T) {
	t.Setenv("TX2_WIRE_GATE", "observe")
	s := &Server{world: map[string]*aoiEntry{}, Log: logg.New("key0-gate", false, "")}
	ghost, _ := hex.DecodeString("b801000000000500010000000000")
	pos, _ := hex.DecodeString("b801ba853d8a023943c544aaa8bcbe7e5d90c3eb00002affdf80004c020000")

	// keyed session (the incident shape: sid=36145 owned 5bec55ec, the
	// ghost push carried 00000000): drop at entry, no send bookkeeping.
	sess := &session.Session{Tag: "key0-gate", ChannelKey: 0x5bec55ec}
	s.rawSend(sess, ghost)
	if sess.AvatarUpdates != 0 {
		t.Fatalf("keyed session: key=0 envelope must drop at rawSend entry, AvatarUpdates=%d", sess.AvatarUpdates)
	}
	s.rawSend(sess, pos)
	if sess.AvatarUpdates != 1 {
		t.Fatalf("keyed session: normal 31B position frame must pass, AvatarUpdates=%d", sess.AvatarUpdates)
	}

	// keyless session (pre-b801, and every direct-dispatch test): the
	// drops-but-counts contract survives — the gate must stay unarmed
	// until a real channel key exists (audit_c3r2_signal_test.go).
	keyless := &session.Session{Tag: "key0-keyless"}
	s.rawSend(keyless, ghost)
	if keyless.AvatarUpdates != 1 {
		t.Fatalf("keyless session: key0 frame must count (gate unarmed), AvatarUpdates=%d", keyless.AvatarUpdates)
	}
}
