// GoldencheckProtocolVectors_test.go — constant-level golden tests for
// (*Report).checkProtocolVectors and its inlined ORIG helpers
// (func1 @0xb68040 minimum-length validator, func3 @0xb68140 LE byte extract).
package selfcheck

import "testing"

// vectorMins mirrors the vec(name, ..., min) rows of checkProtocolVectors:
// the ORIG minimum accepted packet length per builder vector.
var vectorMins = []struct {
	name string
	min  int
}{
	{"loginReply", 8},
	{"loginStatus", 4},
	{"spaceData", 8},
	{"createBasePlayer", 4},
	{"characterDetail", 8},
	{"shapeshiftProperty", 4},
	{"speedPropUpdate", 4},
	{"cellPlayerAttrValues", 4},
	{"cellPlayerAttrStream", 8},
	{"cellPlayerHeaderV", 8},
	{"taggedAvatarProps", 4},
	{"avatarUpdateRel", 8},
	{"detailedPosition", 8},
	{"clientInterfaceFixed", 4},
}

// TestCheckProtocolVectorsVectorMinimums is table-driven over every vec() row:
// a packet of exactly `min` bytes passes, one byte short fails.
func TestCheckProtocolVectorsVectorMinimums(t *testing.T) {
	for _, tc := range vectorMins {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if !minPacketLen(make([]byte, tc.min), tc.min) {
				t.Errorf("minPacketLen(len=%d, min=%d) = false, want true", tc.min, tc.min)
			}
			if minPacketLen(make([]byte, tc.min-1), tc.min) {
				t.Errorf("minPacketLen(len=%d, min=%d) = true, want false", tc.min-1, tc.min)
			}
		})
	}
}

// TestCheckProtocolVectorsFunc1Branches pins the func1 @0xb68040 branch
// constants: len < min -> fail, len >= min -> pass, including the 0xf
// full-header minimum noted in the pseudocode.
func TestCheckProtocolVectorsFunc1Branches(t *testing.T) {
	cases := []struct {
		name string
		len  int
		min  int
		want bool
	}{
		{"empty/8", 0, 8, false},
		{"seven/8", 7, 8, false},
		{"exact/8", 8, 8, true},
		{"over/8", 9, 8, true},
		{"empty/4", 0, 4, false},
		{"three/4", 3, 4, false},
		{"exact/4", 4, 4, true},
		{"over/4", 5, 4, true},
		{"fourteen/0xf", 14, 0xf, false},
		{"exact/0xf", 15, 0xf, true},
		{"over/0xf", 16, 0xf, true},
		{"zero-min", 0, 0, true},
	}
	for _, tc := range cases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if got := minPacketLen(make([]byte, tc.len), tc.min); got != tc.want {
				t.Errorf("minPacketLen(len=%d, min=%d) = %v, want %v", tc.len, tc.min, got, tc.want)
			}
		})
	}
}

// TestCheckProtocolVectorsByteAtGolden pins func3 @0xb68140: little-endian
// byte extraction from the u64 word 0x0807060504030201.
func TestCheckProtocolVectorsByteAtGolden(t *testing.T) {
	const w = uint64(0x0807060504030201)
	cases := []struct {
		i    int
		want byte
	}{
		{0, 0x01},
		{1, 0x02},
		{2, 0x03},
		{3, 0x04},
		{4, 0x05},
		{5, 0x06},
		{6, 0x07},
		{7, 0x08},
	}
	for _, tc := range cases {
		if got := byteAt(w, tc.i); got != tc.want {
			t.Errorf("byteAt(0x0807060504030201, %d) = 0x%02x, want 0x%02x", tc.i, got, tc.want)
		}
	}
}

// TestCheckProtocolVectorsWordBytesAssertion reproduces the exact boolean the
// implementation adds as "protocol/wordBytes".
func TestCheckProtocolVectorsWordBytesAssertion(t *testing.T) {
	w := uint64(0x0807060504030201)
	ok := byteAt(w, 0) == 0x01 && byteAt(w, 3) == 0x04 && byteAt(w, 7) == 0x08
	if !ok {
		t.Fatalf("wordBytes golden = false, want true (b0=0x%02x b3=0x%02x b7=0x%02x)",
			byteAt(w, 0), byteAt(w, 3), byteAt(w, 7))
	}
	if got := byteAt(w, 3); got != 0x04 {
		t.Errorf("reported wordBytes value = 0x%02x, want 0x04", got)
	}
}

// TestCheckProtocolVectorsWordBytesNegative pins that a non-matching index
// flips the golden boolean to false.
func TestCheckProtocolVectorsWordBytesNegative(t *testing.T) {
	w := uint64(0x0807060504030201)
	if byteAt(w, 1) == 0x01 {
		t.Errorf("byteAt(w,1) = 0x%02x, want 0x02", byteAt(w, 1))
	}
	if byteAt(w, 2) == 0x04 {
		t.Errorf("byteAt(w,2) = 0x%02x, want 0x03", byteAt(w, 2))
	}
	if byteAt(w, 6) == 0x08 {
		t.Errorf("byteAt(w,6) = 0x%02x, want 0x07", byteAt(w, 6))
	}
}
