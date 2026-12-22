package protocol

// crash43e12f_trailer_x_test.go — regression gate for crash-43e12f
// (pk-1fae9de2): every 9c01 channel frame carries the 9B trailer
// [seq u32][X u32 = client uplink tail echo][01] (ORIG chanWrap@0x978500,
// obj+0x60). Baking the constant 00 00 00 01 (= LE 0x01000000) into the X
// slot poisoned the client and AV'd at 0x43E12F (FUN_0043df20 name-registry
// downstream). Golden-session-1222 (72,054 frames, real client): X is the
// session-monotonic echo (203..13550); 0x01000000 occurs 0 times in 44B 0x33.
//
// Golden 鐵律: X is a variable (session-level echo) — tests compare
// structure byte-exact with X == injected echo, never a fixed constant.

import (
	"bytes"
	"encoding/binary"
	"testing"
)

var crashEcho = [4]byte{0xcb, 0x00, 0x00, 0x00} // real-client style echo (203)

// trailerXCheck asserts frame[xOff:xOff+4] == echo and the byte after is 01,
// and that the X slot is not the 0x01000000 garbage unless echo is exactly it.
func trailerXCheck(t *testing.T, name string, frame []byte, xOff int, echo [4]byte) {
	t.Helper()
	if !bytes.Equal(frame[xOff:xOff+4], echo[:]) {
		t.Fatalf("%s: trailer X = %x, want injected echo %x (crash-43e12f gate)",
			name, frame[xOff:xOff+4], echo)
	}
	if frame[xOff+4] != 0x01 {
		t.Fatalf("%s: trailer tail byte = %02x, want 01", name, frame[xOff+4])
	}
	if binary.LittleEndian.Uint32(frame[xOff:xOff+4]) == 0x01000000 && echo != [4]byte{0x00, 0x00, 0x00, 0x01} {
		t.Fatalf("%s: trailer X is the 0x01000000 garbage (crash-43e12f)", name)
	}
}

func TestCrash43e12fTrailerXEcho33(t *testing.T) {
	f := BuildChanDetailedPosition(0x95790965, 2, 4,
		[3]float32{1582.0, 1.0, -302.0}, [3]float32{0, 0, 0}, crashEcho)
	if len(f) != 44 {
		t.Fatalf("0x33 len %d, want 44", len(f))
	}
	trailerXCheck(t, "0x33", f, 39, crashEcho)
}

func TestCrash43e12fTrailerXEchoEd(t *testing.T) {
	f := BuildChanShapeshift(0x95790965, 5, crashEcho)
	if len(f) != 30 {
		t.Fatalf("0xed len %d, want 30", len(f))
	}
	trailerXCheck(t, "0xed", f, 25, crashEcho)
}

func TestCrash43e12fTrailerXEcho0c(t *testing.T) {
	// 0x0c layout = [tag u32][a u8][seq u32][X u32][01]; golden-session-1222
	// 1,164 frames carry full-u32 seq (210..18464) + real echo X.
	f := BuildChanAttrRow(0x95790965, 0x00200001, 0x0a, 0x1024, crashEcho)
	if len(f) != 21 {
		t.Fatalf("0x0c len %d, want 21", len(f))
	}
	if got := binary.LittleEndian.Uint32(f[12:16]); got != 0x1024 {
		t.Fatalf("0x0c seq = %d, want 4132 (full u32 counter)", got)
	}
	trailerXCheck(t, "0x0c", f, 16, crashEcho)
}

func TestCrash43e12fTrailerXEcho0a(t *testing.T) {
	f := BuildChanAvatarUpdate(0x95790965, 0x00200001, 0x0077,
		[3]float32{1011.0, 21.3, -797.0}, 0x02000000,
		ChanAvRunB([]byte{0xd3, 0xc0, 0xc4, 0xfe, 0xd5, 0xf2}), 0x0d6, crashEcho)
	xOff := len(f) - 5
	trailerXCheck(t, "0x0a", f, xOff, crashEcho)
	if got := binary.LittleEndian.Uint32(f[len(f)-9:]); got != 0x0d6 {
		t.Fatalf("0x0a seq = %d, want 214 (full u32)", got)
	}
}
