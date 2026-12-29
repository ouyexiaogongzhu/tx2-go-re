package server

// BD16-ABSORBED (lane ㉞, branch proto/bd16-absorbed, 2026-12-30).
//
// The old 0x99-only bdEquipBundleIEs absorbed trailing canonical records
// into the opaque ack-only path. ORIG parity evidence:
//   - protocol.SplitIEsWith (0x7e0fa0, extract/decompiled/
//     protocol--SplitIEsWith.c): the record walk turns EVERY
//     [id][len u16 BE][body] into its own IE — there is no
//     trailing-record absorption anywhere in ORIG.
//   - onBaseAppPacketLocked (0x9502c0, re/decomp/tw2server/
//     server.(_Server).onBaseAppPacketLocked__9502c0.c):855-856 routes
//     IE id 0x95 -> onUseCommonItem 0xb01a60; :1011-1012 routes 0xbd ->
//     onC2SSubSlot 0xa7b3e0; :1039/:1042 (default arm) route unknown ids
//     — incl. 0x07 — through aoiProbeOn0x07Locked 0x945d60 +
//     logUnknownIe 0x9535a0.
// Census (reports/bd16-absorbed-20261230): golden 42 newly-dispatched
// frames (40x [bd][bd][95/6], 2x [bd][bd][07/4]); movecap 1x
// [bd][bd][07/4]. Movement-terminal compounds (03/02/83) stay opaque.
// Every wire hex below is a REAL captured frame, verbatim
// (golden frames.json / movecap frames.tsv).

import (
	"encoding/binary"
	"encoding/hex"
	"testing"
)

var bd16GoldenFrames = []struct {
	name string
	hex  string
	// wantIDs = IE ids bdEquipBundleIEs must return for frame[6:len-4]
	// (identical bd twins collapse once: ORIG onDoEmote 0xa7bec0 dedups).
	wantIDs  []byte
	wantLens []int
}{
	{"gold-bd-bd-95", "b801ba853d8abd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e9500060000000000010302000000000000009e9d3044d9f10a438a8c114521000000c28a1830ff240000",
		[]byte{0xbd, 0x95}, []int{16, 6}},
	{"movecap-bd-bd-07", "b801ae63d760bd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e070004ec0c500003010000000000000040f4b2444f35e83fc96988c3c50500019701efa1f0180000",
		[]byte{0xbd, 0x07}, []int{16, 4}},
	{"gold-equip-99-unchanged", "b801ba853d8abd001000000000830a80024b004b008671012e990007000000000001030301000000000000003cb3c244000080bf131580c3d900000115ffff8b57060000",
		[]byte{0xbd, 0x99}, []int{16, 7}},
}

func TestBdBd16TrailingRecordsUnwrap(t *testing.T) {
	for _, tc := range bd16GoldenFrames {
		t.Run(tc.name, func(t *testing.T) {
			frame, err := hex.DecodeString(tc.hex)
			if err != nil {
				t.Fatalf("hex: %v", err)
			}
			region := frame[6 : len(frame)-4]
			ies := bdEquipBundleIEs(region)
			if ies == nil {
				t.Fatalf("bdEquipBundleIEs=nil, want %d IEs", len(tc.wantIDs))
			}
			if len(ies) != len(tc.wantIDs) {
				t.Fatalf("got %d IEs, want %d", len(ies), len(tc.wantIDs))
			}
			for i, ie := range ies {
				if ie.ID != tc.wantIDs[i] {
					t.Errorf("ie[%d].ID=0x%02x want 0x%02x", i, ie.ID, tc.wantIDs[i])
				}
				if ie.Len != tc.wantLens[i] {
					t.Errorf("ie[%d].Len=%d want %d", i, ie.Len, tc.wantLens[i])
				}
				if len(ie.Body) != tc.wantLens[i] {
					t.Errorf("ie[%d].Body %dB want %d", i, len(ie.Body), tc.wantLens[i])
				}
			}
		})
	}
}

// TestBd16MovementCompoundsStayOpaque — the 03/02 movement-terminal and
// 83 emote-echo compounds must keep returning nil (opaque path, zero
// behavior change beyond the whitelisted terminals). Real golden frames.
func TestBd16MovementCompoundsStayOpaque(t *testing.T) {
	for name, hx := range map[string]string{
		"gold-bd-03-movement":    "b801ba853d8abd001000000000830a80024b004b008671012e0301000000000000008f0bc34429de6cbf320b81c3d9f4000118fffd3804060000",
		"gold-bd-83-echo":        "b801ba853d8abd001000000000830a80024b004b008671012e83000b00000000bd0000020000000302000000000000009e9d3044d9f10a438a8c114581000000c28a187c4b260000",
		"gold-bd-bd-03-movement": "b801ba853d8abd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e0302000000000000009e9d3044d9f10a438a8c114521000000c28a1830ff240000",
	} {
		t.Run(name, func(t *testing.T) {
			frame, err := hex.DecodeString(hx)
			if err != nil {
				t.Fatalf("hex: %v", err)
			}
			region := frame[6 : len(frame)-4]
			if ies := bdEquipBundleIEs(region); ies != nil {
				t.Fatalf("bdEquipBundleIEs returned %d IEs, want nil (opaque)", len(ies))
			}
		})
	}
}

// TestBd16SubIndexModel — the harness reads sub at body[4] (= inner[7]):
// ORIG onC2SSubSlot 0xa7b3e0 reads the sub byte at *(rec+4) AFTER the
// 3-byte [id][len u16 BE] header, i.e. body[4]. The 07/4 record's body
// is a bare LE eid; the 95/6 body is [eid u32][u16 item].
func TestBd16SubIndexModel(t *testing.T) {
	frame, _ := hex.DecodeString(bd16GoldenFrames[0].hex)
	region := frame[6 : len(frame)-4]
	ies := bdEquipBundleIEs(region)
	if len(ies) != 2 || ies[1].ID != 0x95 {
		t.Fatalf("want [bd 95], got %v", ies)
	}
	body := ies[1].Body // 00000000 0001
	if binary.LittleEndian.Uint32(body[0:4]) != 0 {
		t.Fatalf("95 body eid = %x, want 0 (own-eid zero)", body[0:4])
	}
	bd := ies[0].Body // 16B sub-slot: [eid u32][00 83 0a 80 02 4b 00 4b 00 86 71 01 2e]
	if bd[4] != 0x83 {
		t.Fatalf("bd body[4]=0x%02x want 0x83 (sub=onDoEmote)", bd[4])
	}
	if region[3+4] != region[7] || region[7] != 0x83 {
		t.Fatalf("inner[7]=0x%02x want 0x83 (harness sub index)", region[7])
	}
}
