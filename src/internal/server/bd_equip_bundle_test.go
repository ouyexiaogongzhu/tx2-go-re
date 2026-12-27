package server

// BD-BUNDLE FIX 2026-12-27 (branch fix/bd-bundle).
//
// Golden-1222 equip uplink (frames.json idx 55248/55304/55361/55427/
// 55485/55542, six 68B frames, t=1073.506-1076.633): the datagram is a
// [id][len u16 BE] two-record bundle — rec1 id=0xbd len=16 (sub-slot,
// body[4]=0x83 -> onDoEmote) + rec2 id=0x99 len=7 (equip exchange,
// ORIG onBaseAppPacketLocked 0x9502c0 routes 0x99 -> onExchangeInvEqu
// 0x9e2560). Evidence: reports/obs-v3.2/equip-uplink-0xbd-evidence.md.
//
// Defect: onB8Channel's isOpaqueMovementBundle bd 00 10 arm acks the
// whole frame with NO IE dispatch, so the 0x99 record never reached
// onExchangeInvEqu — the exchange could never trigger. (The u8-lenient
// SplitIEsWith is never reached for these frames; the fix-log records
// the actual drop, not the mis-split the ticket assumed.)
//
// Every wire hex below is a REAL captured frame, verbatim from
// capture/golden-session-1222/analysis/frames.json.

import (
	"encoding/binary"
	"encoding/hex"
	"strings"
	"testing"
	"time"
)

var bdEquipGoldenFrames = []struct {
	name string
	hex  string
	// rec2 (IE 0x99) 7B body: 00x5, A=src bag slot, B=dst equip slot.
	want99Body string
}{
	{"w1-55248", "b801ba853d8abd001000000000830a80024b004b008671012e990007000000000001030302000000000000006dd73544d4f10a439327114511000000d78a1236052a0000", "00000000000103"},
	{"w2-55304", "b801ba853d8abd001000000000830a80024b004b008671012e990007000000000002000302000000000000006dd73544d4f10a439327114511000000d78a123d0c2a0000", "00000000000200"},
	{"w3-55361", "b801ba853d8abd001000000000830a80024b004b008671012e990007000000000003000302000000000000006dd73544d4f10a439327114511000000d78a1244132a0000", "00000000000300"},
	{"w4-55427", "b801ba853d8abd001000000000830a80024b004b008671012e990007000000000004050302000000000000006dd73544d4f10a439327114511000000d78a124d1c2a0000", "00000000000405"},
	{"w5-55485", "b801ba853d8abd001000000000830a80024b004b008671012e990007000000000005010302000000000000006dd73544d4f10a439327114511000000d78a1254232a0000", "00000000000501"},
	{"w6-55542", "b801ba853d8abd001000000000830a80024b004b008671012e990007000000000003000302000000000000006dd73544d4f10a439327114511000000d78a125b2a2a0000", "00000000000300"},
}

// TestB8BdEquipBundleDispatches — each golden 68B equip uplink must be
// dispatched as the two-record bundle (0xbd 16B -> onC2SSubSlotOp/
// onDoEmote, 0x99 7B -> onExchangeInvEqu) and acked with exactly one
// 15B 9c01 frame; nothing else on the wire (the nil-entry stubs emit no
// pushes). RED before the fix: the opaque path acks only and never
// calls onExchangeInvEqu.
func TestB8BdEquipBundleDispatches(t *testing.T) {
	for _, tc := range bdEquipGoldenFrames {
		t.Run(tc.name, func(t *testing.T) {
			frame, err := hex.DecodeString(tc.hex)
			if err != nil {
				t.Fatalf("hex: %v", err)
			}
			key := binary.LittleEndian.Uint32(frame[2:6])
			wantSeq := binary.LittleEndian.Uint32(frame[len(frame)-4:])
			logs := captureServerLogs(t)
			s, sess, rx := c2c3AckHarness(t, "v", nil, key, 7)

			s.onB8Channel(sess, frame)

			out := logs.String()
			if !strings.Contains(out, "onExchangeInvEqu") ||
				!strings.Contains(out, "len=7") {
				t.Errorf("onExchangeInvEqu not reached with 7B body; logs:\n%s", out)
			}
			if !strings.Contains(out, "onDoEmote") {
				t.Errorf("0xbd record not dispatched to onDoEmote; logs:\n%s", out)
			}
			want := hex.EncodeToString(b8AckFrame(key, 7, wantSeq))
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
			if len(got) != 1 || got[0] != want {
				t.Errorf("wire = %v, want exactly one ack %s", got, want)
			}
		})
	}
}

// TestBdEquipBundleIEsExact — the record walk must yield the exact wire
// bodies: rec1 0xbd 16B identical across all six windows, rec2 0x99 7B
// per window (body[5]=A src bag slot, body[6]=B dst equip slot — B
// matches the same-moment downlink 0xBB kind=2 pos 6/6, evidence §2).
// Non-equip bd compounds (live sid=57190/45890 families) must stay nil.
func TestBdEquipBundleIEsExact(t *testing.T) {
	wantBD := "00000000830a80024b004b008671012e"
	for _, tc := range bdEquipGoldenFrames {
		frame, err := hex.DecodeString(tc.hex)
		if err != nil {
			t.Fatalf("%s: hex: %v", tc.name, err)
		}
		ies := bdEquipBundleIEs(frame[6 : len(frame)-4])
		if len(ies) != 2 {
			t.Fatalf("%s: want 2 IEs, got %d", tc.name, len(ies))
		}
		if ies[0].ID != 0xbd || hex.EncodeToString(ies[0].Body) != wantBD {
			t.Errorf("%s: rec1 = 0x%02x %x, want 0xbd %s", tc.name, ies[0].ID, ies[0].Body, wantBD)
		}
		if ies[1].ID != 0x99 || hex.EncodeToString(ies[1].Body) != tc.want99Body {
			t.Errorf("%s: rec2 = 0x%02x %x, want 0x99 %s", tc.name, ies[1].ID, ies[1].Body, tc.want99Body)
		}
	}
	for _, tc := range []struct{ name, hex string }{
		{"live50-bd-sid57190", "b801ea348d3abd001000000000830a80024b004b008671012e0200c0c54460a519bd000097c30000002effd226005e010000"},
		{"live69-bd-sid57190", "b801ea348d3abd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e02b6bfc544aaa8bcbe3af896c3fa00002dffd2480080010000"},
		{"live77-bd-sid45890", "b80150893e89bd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e0301000000000000008019bf4464e33bbf957f8ec3c5250000f8ffe3f824030000"},
	} {
		frame, err := hex.DecodeString(tc.hex)
		if err != nil {
			t.Fatalf("%s: hex: %v", tc.name, err)
		}
		if ies := bdEquipBundleIEs(frame[6 : len(frame)-4]); ies != nil {
			t.Errorf("%s: must stay opaque (nil), got %d IEs", tc.name, len(ies))
		}
	}
}
