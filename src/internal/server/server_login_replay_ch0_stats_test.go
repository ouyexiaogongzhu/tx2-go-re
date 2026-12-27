package server

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"testing"

	"tx2/internal/config"
)

// golden1222-entry.json ch=0 self-stat frames (capture char eid=2, lv1
// school0, full hp/sp 92/240): doc #2, #589-#595. The replay must carry
// LIVE char values (obs-30f87b4: live eid=3), not the capture values.
var ch0GoldenSelfFrames = map[byte]string{
	0x06: "00060006020000000400",
	0xc1: "00c100050200000001",
	0xe3: "00e300050200000001",
	0xc3: "00c30008020000005c000000",
	0xc4: "00c4000802000000f0000000",
	0xe5: "00e50008020000005c000000",
	0xe6: "00e6000802000000f0000000",
	0xe4: "00e4001e02000000" + bytes16("0600", 13),
}

// cb/cc/cd: payload layout [n u32][n×u16] is known, but the only in-repo
// live-value formula (DerivedStatsForAttr, sendOrigWorldAttrPush) yields
// PhyMagic=[12 12 9 12 12 6] / HitAvoidCri=[18 24 18] at lv1 while ORIG
// golden carries [3,3,6,4,4,6] / [6,6,0] — formula contradicts ground
// truth, so the frames stay byte-verbatim until the ORIG derivation is
// verified (fix-log 2026-12-27 replay-ch0 未定清單).
var ch0GoldenKeepVerbatim = map[byte]string{
	0xcb: "00cb00140200000006000000030003000600040004000600",
	0xcc: "00cc000e0200000003000000060006000000",
	0xcd: "00cd0018020000000800000006000600000000000000000000000000",
}

func bytes16(s string, n int) string {
	out := ""
	for i := 0; i < n; i++ {
		out += s
	}
	return out
}

func ch0LiveEntry() *aoiEntry {
	return &aoiEntry{WireEID: 3, Level: 9, School: 1, HP: 55, SP: 66,
		AttribAdd: [6]int{2, 0, 1, 0, 3, 0}}
}

func TestReplayCh0SelfFramesUseLiveIdentity(t *testing.T) {
	e := ch0LiveEntry()
	lv := e.Level
	for op, hex := range ch0GoldenSelfFrames {
		doc, _ := hexDecodeString(hex)
		out := replaySelfIdentityRewrite(doc, e)
		if out == nil {
			t.Fatalf("op %#x: self frame left golden-verbatim, want live rewrite", op)
		}
		if got := binary.LittleEndian.Uint32(out[4:8]); got != uint32(e.WireEID) {
			t.Fatalf("op %#x: eid got %d want live %d", op, got, e.WireEID)
		}
		if n := int(out[2])<<8 | int(out[3]); len(out) != 4+n {
			t.Fatalf("op %#x: envelope len %d inconsistent with header %d", op, len(out), n)
		}
		payload := out[8:]
		switch op {
		case 0x06: // createBasePlayer [eid u32le][type u16le]; type stays golden
			if !bytes.Equal(payload, []byte{0x04, 0x00}) {
				t.Fatalf("0006 type bytes changed: %x", payload)
			}
		case 0xc1:
			if payload[0] != byte(lv) {
				t.Fatalf("c1 lv got %d want live %d", payload[0], lv)
			}
		case 0xe3:
			if payload[0] != 1 {
				t.Fatalf("e3 alive got %d want 1", payload[0])
			}
		case 0xc3:
			if got := binary.LittleEndian.Uint32(payload); got != uint32(config.MaxHPForSchool(e.School, lv)) || got == 0x5c {
				t.Fatalf("c3 mhp got %d want live MaxHP(school=%d,lv=%d)", got, e.School, lv)
			}
		case 0xc4:
			if got := binary.LittleEndian.Uint32(payload); got != uint32(config.MaxSPForSchool(e.School, lv)) || got == 0xf0 {
				t.Fatalf("c4 msp got %d want live MaxSP(school=%d,lv=%d)", got, e.School, lv)
			}
		case 0xe5:
			if got := binary.LittleEndian.Uint32(payload); got != uint32(e.HP) || got == 0x5c {
				t.Fatalf("e5 hp got %d want live %d", got, e.HP)
			}
		case 0xe6:
			if got := binary.LittleEndian.Uint32(payload); got != uint32(e.SP) || got == 0xf0 {
				t.Fatalf("e6 sp got %d want live %d", got, e.SP)
			}
		case 0xe4: // 13×u16 base attrs, slots 0-5 + unspent 加点
			base := config.BaseAttributeBuf(lv)
			for i := 0; i < 13; i++ {
				want := base[i%6]
				if i < 6 {
					want += e.AttribAdd[i]
				}
				if got := binary.LittleEndian.Uint16(payload[i*2:]); got != uint16(want) {
					t.Fatalf("e4 slot %d got %d want %d", i, got, want)
				}
			}
		}
	}
}

// 0007 tail[17:26] physique9 仍是擷取角的 0902010000803f0002（sex=02 女）；
// 須與 d7 同一 live 來源改寫（sex=01 男），否則兩幀性別矛盾。
func TestReplay0007TailPhysiqueLive(t *testing.T) {
	doc := entryDoc0007Frame(t)
	e := &aoiEntry{Name: entryLiveName, NameHex: entryLiveNameGBK,
		WireEID: 5, PhysiqueHex: "0901000000803f0000", School: 9}
	out := replaySelfIdentityRewrite(doc, e)
	if out == nil {
		t.Fatal("0007 rewrite returned nil")
	}
	const nameAt = 191
	nl := int(out[nameAt])
	tail := out[nameAt+1+nl:]
	if len(tail) != 421 {
		t.Fatalf("tail len=%d want 421", len(tail))
	}
	want, _ := hex.DecodeString("0901000000803f0000")
	want[0] = byte(e.School) // phys[0]=school 同 d7 慣例
	if !bytes.Equal(tail[17:26], want) {
		t.Fatalf("0007 tail physique=% x want live % x (sex byte must be live=01)", tail[17:26], want)
	}
}

func TestReplayCh0DerivedAndOthersStayVerbatim(t *testing.T) {
	e := ch0LiveEntry()
	for op, hex := range ch0GoldenKeepVerbatim {
		doc, _ := hexDecodeString(hex)
		if out := replaySelfIdentityRewrite(doc, e); out != nil {
			t.Fatalf("op %#x: unverified-semantics frame must stay byte-verbatim, got rewrite %x", op, out)
		}
	}
	// eid != capture(2): never rewritten.
	doc, _ := hexDecodeString(ch0GoldenSelfFrames[0xc3])
	doc[4] = 5
	if out := replaySelfIdentityRewrite(doc, e); out != nil {
		t.Fatalf("eid=5 c3 frame must stay verbatim, got %x", out)
	}
}
