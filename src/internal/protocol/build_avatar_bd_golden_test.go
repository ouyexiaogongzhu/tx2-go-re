package protocol

import (
	"bytes"
	"encoding/hex"
	"testing"
)

// chanWrapB801 replica with fixed key/seq/echo — L3 golden down frames
// (orig-spec-0xbd-20261231 §④ original hex, byte-for-byte).
func wrapBdGolden(t *testing.T, inner []byte, keyHex, footerHex string) []byte {
	t.Helper()
	key, _ := hex.DecodeString(keyHex)
	footer, _ := hex.DecodeString(footerHex)
	out := append([]byte{0x9c, 0x01}, key...)
	out = append(out, inner...)
	out = append(out, footer...)
	return out
}

func mustHexBD(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatal(err)
	}
	return b
}

func TestAvatarIE1DGolden(t *testing.T) {
	// down 0x1d 57B golden (eid=2, ctr=185): 9c01 d43d9423 bd 0027 ...
	golden := mustHexBD(t, "9c01d43d9423bd0027020000001db90001000e80025d7100284b004b004b00652e0e80025d7100284b004b004b00652e0fa60000076c000001")
	frame := wrapBdGolden(t, BuildAvatarIE1D(2, 185), "d43d9423", "0fa60000076c000001")
	if !bytes.Equal(frame, golden) {
		t.Fatalf("0x1d mismatch\n got %x\nwant %x", frame, golden)
	}
}

func TestKillNotify20Golden(t *testing.T) {
	// down 0x20 27B golden: killMonster notify target 0x00500cd1.
	golden := mustHexBD(t, "9c01d43d9423bd00090200000020d10c5000b86400005444000001")
	frame := wrapBdGolden(t, BuildKillNotify20(2, 0x00500cd1), "d43d9423", "b86400005444000001")
	if !bytes.Equal(frame, golden) {
		t.Fatalf("0x20 mismatch\n got %x\nwant %x", frame, golden)
	}
}

func TestEntityDetail0BGolden(t *testing.T) {
	// down 0x0b 150B golden (eid=2, 128B detail stream).
	detail := mustHexBD(t, "180000014603bd0d0000042e0a0000080000803f11ff000000000000000000130454543031140015001e001f00200000000000000000000000000000000000220000000000000000230125fb00000026a80000002a002b002d02000000000000002e0100700030020000000580024b002e0580024b002e49004a004c00000000")
	golden := mustHexBD(t, "9c01d43d94230b008402000000180000014603bd0d0000042e0a0000080000803f11ff000000000000000000130454543031140015001e001f00200000000000000000000000000000000000220000000000000000230125fb00000026a80000002a002b002d02000000000000002e0100700030020000000580024b002e0580024b002e49004a004c00000000aba600008d6c000001")
	frame := wrapBdGolden(t, BuildEntityDetail0B(2, detail), "d43d9423", "aba600008d6c000001")
	if !bytes.Equal(frame, golden) {
		t.Fatalf("0x0b mismatch\n got %x\nwant %x", frame, golden)
	}
}
