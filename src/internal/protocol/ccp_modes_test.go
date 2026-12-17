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

// seedCharCCP is the golden #013 character shape: space 1, pos
// (100,0,100,0,0,0), name SeedChar, no live vitals/attrs/skills.
func seedCharCCP() CCPChar {
	return CCPChar{
		SpaceID: 1,
		Pos:     [6]float32{100, 0, 100, 0, 0, 0},
		Name:    "SeedChar",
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