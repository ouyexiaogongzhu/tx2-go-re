package protocol

// ccp_modes_test.go — G1 Task 2: TW2_CCP_MODE ∈ {plain32, orig155,
// zword739} golden coverage.
//
//   plain32  — dial2 32B client-verified shape (claim
//     gui-enters-world-20261122): exactly 32B body, field2=vehicleID=0.
//   orig155  — byte-parity with golden #013 (capture/vm-orig/frames.hex,
//     621B frame = mercFrame(0x07) + 617B body) for the SeedChar shape.
//   zword739 — 78-row attr stream + runs embedded + golden tail constants.

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"math"
	"strings"
	"testing"
)

// seedCharCCP is the golden #013 character shape: lv70 school0 SeedChar,
// space 1, pos (100,0,100,0,0,0). Current vitals 98/308 (tail @99..106),
// max vitals 748/2280 (attr RUN2), str/con=10 (Attrs), physique verbatim
// from the capture, and the 31B lv70 progress blob (exp constants) the
// golden tail carries @107..137.
func seedCharCCP() CCPChar {
	var tp [31]byte
	tpb, _ := hex.DecodeString("03009866bf0822010000000000000200000000000000000000000002000000")
	copy(tp[:], tpb)
	return CCPChar{
		SpaceID: 1,
		Pos:     [6]float32{100, 0, 100, 0, 0, 0},
		Level:   70,
		School:  0,
		HP:      98,
		SP:      308,
		MaxHP:   748,
		MaxSP:   2280,
		Attrs:   [8]uint32{10, 10, 10, 10, 10, 10, 0, 200},
		Name:    "SeedChar",
		Physique9: [9]byte{0x00, 0x01, 0x01, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00},
		TailProg:  tp,
	}
}

func f32u32(f float32) uint32 { return math.Float32bits(f) }

func TestCCPPlain32(t *testing.T) {
	body := BuildCellPlayerFrame(CCPPlain32, seedCharCCP())
	if len(body) != 32 {
		t.Fatalf("plain32 body %d bytes, want exactly 32", len(body))
	}
	if got := binary.LittleEndian.Uint32(body[0:4]); got != 1 {
		t.Fatalf("spaceID %d want 1", got)
	}
	if got := CCPField2(body); got != 0 {
		t.Fatalf("field2 (vehicleID) %d want 0", got)
	}
	want := [6]float32{100, 0, 100, 0, 0, 0}
	for i, w := range want {
		got := binary.LittleEndian.Uint32(body[8+4*i : 12+4*i])
		if got != f32u32(w) {
			t.Fatalf("pos[%d] bits %08x want %08x", i, got, f32u32(w))
		}
	}
	if strings.Contains(hex.EncodeToString(body), "5365656443686172") {
		t.Fatal("plain32 must not carry the name")
	}
}

func TestCCPOrig155GoldenParity(t *testing.T) {
	raw, err := hex.DecodeString(goldenCCPHex)
	if err != nil {
		t.Fatalf("golden hex: %v", err)
	}
	if len(raw) != 621 {
		t.Fatalf("golden frame %d bytes, want 621", len(raw))
	}
	body := BuildCellPlayerFrame(CCPOrig155, seedCharCCP())
	frame := append([]byte{0x00, 0x07}, byte(len(body)>>8), byte(len(body)))
	frame = append(frame, body...)
	if len(frame) != len(raw) {
		t.Fatalf("orig155 frame %d bytes, golden %d", len(frame), len(raw))
	}
	for i := range raw {
		if frame[i] != raw[i] {
			lo := i - 8
			if lo < 0 {
				lo = 0
			}
			t.Fatalf("byte %d: got %02x want %02x (ctx got=%x want=%x)",
				i, frame[i], raw[i], frame[lo:i+8], raw[lo:i+8])
		}
	}
	if got := CCPField2(body); got != 0 {
		t.Fatalf("field2 %d want 0", got)
	}
}

func TestCCPZword739(t *testing.T) {
	ch := seedCharCCP()
	ch.Level = 1
	ch.HP = 100
	ch.SP = 100
	ch.Attrs = [8]uint32{12, 12, 11, 9, 9, 9, 0, 100}
	body := BuildCellPlayerFrame(CCPZword739, ch)
	if len(body) <= 0x40 {
		t.Fatalf("zword739 body %d bytes, want > 0x40", len(body))
	}
	if got := CCPField2(body); got != 0 {
		t.Fatalf("field2 %d want 0", got)
	}
	hx := hex.EncodeToString(body)
	// vals1 run {3}[lv=1, hp=100, sp=100] LE
	if !strings.Contains(hx, "03000000010000006400000064000000") {
		t.Fatal("zword739 missing vals1 run {3}[1,100,100]")
	}
	// vals2 run {8}[12,...]
	if !strings.Contains(hx, "080000000c000000") {
		t.Fatal("zword739 missing vals2 run {8}")
	}
	if !strings.Contains(hx, "5365656443686172") {
		t.Fatal("zword739 missing name SeedChar")
	}
	// golden tail constants after name (28B, same literals as
	// buildCCPZword739 — compared as bytes to avoid hex miscounts)
	wantTail := []byte{0x00, 0x00, 0x00, 0x46,
		0x02, 0x00, 0x00, 0x00,
		0x00, 0x00, 0xec, 0x02,
		0x00, 0x00, 0xe8, 0x08,
		0x00, 0x00, 0x02, 0x00,
		0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00}
	if !bytes.HasSuffix(body, wantTail) {
		t.Fatalf("zword739 missing golden tail constants; got tail=%x", body[len(body)-28:])
	}
}

func TestCCPModeFromEnv(t *testing.T) {
	mode := ""
	env := func(k string) string {
		if k == "TW2_CCP_MODE" {
			return mode
		}
		return ""
	}
	cases := []struct {
		in   string
		want CCPMode
	}{
		{"", CCPPlain32},
		{"plain32", CCPPlain32},
		{"orig155", CCPOrig155},
		{"zword739", CCPZword739},
		{"garbage", CCPPlain32},
	}
	for _, c := range cases {
		mode = c.in
		if got := CCPModeFromEnv(env); got != c.want {
			t.Fatalf("env %q → mode %d, want %d", c.in, got, c.want)
		}
	}
}
// lv1School9CCP is the ORIG live lv1 school9 capture (VM tw2106serverc,
// capture/attr-golden/gU.out, char UX1, 616B frame). str/con=6, max==current
// vitals 92/240, physique verbatim 090100000000000080, lv1 progress shape
// (TailProg unset -> builder emits 14 zeros + u32 2 + 9 zeros + u32 2).
func lv1School9CCP() CCPChar {
	return CCPChar{
		SpaceID: 1,
		Pos:     [6]float32{1582, 1, -302, 0, 0, 0},
		Level:   1,
		School:  9,
		HP:      92,
		SP:      240,
		MaxHP:   92,
		MaxSP:   240,
		Attrs:   [8]uint32{6, 6, 6, 6, 6, 6, 0, 120},
		Name:    "UX1",
		Physique9: [9]byte{0x09, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80},
	}
}

const lv1School9GoldenHex = "00070264010000000000000000c0c5440000803f000097c300000000000000000000000000010200000000005c000000f0000000020000000000000000000000000000803f030000004a01300000000300000000000000000006000000030003000600040004000600030000000600060000000800000006000600000000000000000000000000030000000000000000001800000000000000000000000000000000000000000000000000000000000000ff00000000000000000000000000035558310000000000000000000000000000000000090100000000000080000000000000780001000000000000000000000000000000000000000000000000000000000000000000000000000106000600060006000600060006000600060006000600060006005c000000f0000000000000000000000000000000000002000000000000000000000000020000000580024b002e0580024b002e00000000000000000680027d71002e000000000000000000000680027d71002e0000000000000000000000000680027d71002e00000000000000000000000000000000060000001a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e0680027d71002e04000000000000000000000000000000000000000000000000000000000000"

// TestCCPOrig155Lv1School9Parity: byte-parity with the ORIG live lv1
// school9 0007 capture (616B frame). Task G golden anchor #1.
func TestCCPOrig155Lv1School9Parity(t *testing.T) {
	raw, err := hex.DecodeString(lv1School9GoldenHex)
	if err != nil {
		t.Fatalf("golden hex: %v", err)
	}
	if len(raw) != 616 {
		t.Fatalf("golden frame %d bytes, want 616", len(raw))
	}
	body := BuildCellPlayerFrame(CCPOrig155, lv1School9CCP())
	frame := append([]byte{0x00, 0x07}, byte(len(body)>>8), byte(len(body)))
	frame = append(frame, body...)
	if len(frame) != len(raw) {
		t.Fatalf("orig155 frame %d bytes, golden %d", len(frame), len(raw))
	}
	for i := range raw {
		if frame[i] != raw[i] {
			lo := i - 8
			if lo < 0 {
				lo = 0
			}
			t.Fatalf("byte %d: got %02x want %02x (ctx got=%x want=%x)",
				i, frame[i], raw[i], frame[lo:i+8], raw[lo:i+8])
		}
	}
	if got := CCPField2(body); got != 0 {
		t.Fatalf("field2 %d want 0", got)
	}
}
