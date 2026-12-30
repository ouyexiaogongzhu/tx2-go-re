package protocol

import (
	"bytes"
	"testing"
)

// TestLowsampleBuildersGolden — lane #75 lowsample-builders: byte-exact
// replay of every #70 B-grade REAL op corpus sample (golden-session-1222
// frames.json unique data frames) against builders_lowsample.go.
func TestLowsampleBuildersGolden(t *testing.T) {
	const session = 0x8a3d85ba // corpus session key ba853d8a (LE)
	upCases := []struct {
		op     byte
		tail   [3]byte
		golden string
	}{
		{0x10, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a10000000"},
		{0x11, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a11000000"},
		{0x12, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a12000000"},
		{0x14, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a14000000"},
		{0x15, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a15000000"},
		{0x16, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a16000000"},
		{0x17, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a17000000"},
		{0x18, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a18000000"},
		{0x19, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a19000000"},
		{0x1a, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a1a000000"},
		{0x1b, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a1b000000"},
		{0x1c, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a1c000000"},
		{0x1d, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a1d000000"},
		{0x1e, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a1e000000"},
		{0x1f, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a1f000000"},
		{0x20, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a20000000"},
		{0x21, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a21000000"},
		{0x22, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a22000000"},
		{0x23, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a23000000"},
		{0x24, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a24000000"},
		{0x25, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a25000000"},
		{0x26, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a26000000"},
		{0x28, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a28000000"},
		{0x29, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a29000000"},
		{0x2a, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a2a000000"},
		{0x2b, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a2b000000"},
		{0x2c, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a2c000000"},
		{0x2d, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a2d000000"},
		{0x2e, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a2e000000"},
		{0x2f, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a2f000000"},
		{0x30, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a30000000"},
		{0x32, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a32000000"},
		{0x35, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a35000000"},
		{0x35, [3]byte{0x1d, 0x00, 0x00}, "b801ba853d8a351d0000"},
		{0x3a, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a3a000000"},
		{0x3b, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a3b000000"},
		{0x3c, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a3c000000"},
		{0x3d, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a3d000000"},
		{0x3f, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a3f000000"},
		{0x40, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a40000000"},
		{0x68, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a68000000"},
		{0x6d, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a6d000000"},
		{0x9c, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8a9c000000"},
		{0xa1, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8aa1000000"},
		{0xa4, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8aa4000000"},
		{0xa5, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8aa5000000"},
		{0xa8, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8aa8000000"},
		{0xa9, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8aa9000000"},
		{0xac, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8aac000000"},
		{0xad, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8aad000000"},
		{0xb0, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8ab0000000"},
		{0xc2, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8ac2000000"},
		{0xc3, [3]byte{0x00, 0x00, 0x00}, "b801ba853d8ac3000000"},
	}
	for _, c := range upCases {
		got := BuildLowsampleUplinkB8(session, c.op, c.tail)
		want := hexBytes(c.golden)
		if !bytes.Equal(got, want) {
			t.Fatalf("up op 0x%02x: got %x want %s", c.op, got, c.golden)
		}
	}
	// op 0xc2 35B: BuildClientInterface frame [b8 01][a5][c2][0016][22B body][a6=b6000000]
	if got := BuildClientInterface(0xc2, hexBytes("0cb6a5b6a5b6a5b6a5b5d8b7bd02010000803f000201"), 22, 22, session, 0xb6); !bytes.Equal(got, hexBytes("b801ba853d8ac200160cb6a5b6a5b6a5b6a5b5d8b7bd02010000803f000201b6000000")) {
		t.Fatalf("up op 0xc2 35B mismatch: %x", got)
	}

	// keyed 9c01 op 0xc3: inner b8 via chanWrap replica (checkChanGolden)
	chanCases := []struct {
		a, b   uint32
		golden string
	}{
		{0x00000002, 0x0000005c, "9c01ba853d8ac30008020000005c0000007a030000ef00000001"},
		{0x00000002, 0x0000005c, "9c01ba853d8ac30008020000005c000000c00300001e01000001"},
		{0x00000002, 0x0000005c, "9c01ba853d8ac30008020000005c0000002b0400007c01000001"},
		{0x00000002, 0x0000005c, "9c01ba853d8ac30008020000005c00000090040000cf01000001"},
		{0x00000002, 0x000000b5, "9c01ba853d8ac3000802000000b5000000250700003004000001"},
		{0x00000002, 0x000000b5, "9c01ba853d8ac3000802000000b50000006e0900005706000001"},
		{0x00000002, 0x000000b5, "9c01ba853d8ac3000802000000b5000000b42c0000471d000001"},
		{0x00000002, 0x000000b5, "9c01ba853d8ac3000802000000b5000000c73200006c21000001"},
		{0x00000002, 0x00000dbd, "9c01ba853d8ac3000802000000bd0d0000cb3300005f22000001"},
		{0x00700001, 0x00000c80, "9c01ba853d8ac3000801007000800c00000c390000aa26000001"},
		{0x00700001, 0x00000c80, "9c01ba853d8ac3000801007000800c00001e390000b026000001"},
		{0x00000002, 0x00000dbd, "9c01ba853d8ac3000802000000bd0d00005c3e0000052a000001"},
		{0x00000002, 0x00000dbd, "9c01ba853d8ac3000802000000bd0d0000713e00000c2a000001"},
		{0x00000002, 0x00000dbd, "9c01ba853d8ac3000802000000bd0d0000843e0000132a000001"},
		{0x00000002, 0x00000dbd, "9c01ba853d8ac3000802000000bd0d00009d3e00001c2a000001"},
		{0x00000002, 0x00000dbd, "9c01ba853d8ac3000802000000bd0d0000b23e0000232a000001"},
		{0x00000002, 0x00000dbd, "9c01ba853d8ac3000802000000bd0d0000c53e00002a2a000001"},
		{0x00700002, 0x00000c80, "9c01ba853d8ac3000802007000800c0000234800004c32000001"},
		{0x00700002, 0x00000c80, "9c01ba853d8ac3000802007000800c00003a4800005132000001"},
	}
	for _, c := range chanCases {
		checkChanGolden(t, "op0xc3", c.golden, BuildLowsampleChanC3Inner(c.a, c.b))
	}

	// sub 0x80 (op 0x8000): ORIG 0x80 BuildAttackResult.c:108
	if got := BuildDown00Sub(0x80, BuildDown80Body(0x02, nil)); !bytes.Equal(got, hexBytes("00800006010000000200")) {
		t.Fatalf("sub0x80/2/- mismatch: %x", got)
	}
	if got := BuildDown00Sub(0x80, BuildDown80Body(0x02, hexBytes("bdc7c9abb4b4bda8b3c9b9a6"))); !bytes.Equal(got, hexBytes("0080001201000000020cbdc7c9abb4b4bda8b3c9b9a6")) {
		t.Fatalf("sub0x80/2/name mismatch: %x", got)
	}
	if got := BuildDown00Sub(0x80, BuildDown80Body(0x06, nil)); !bytes.Equal(got, hexBytes("00800006010000000600")) {
		t.Fatalf("sub0x80/6/- mismatch: %x", got)
	}
	// sub 0x81 (op 0x8100): ORIG 0x81 BuildAttackResult.c:71
	if got := BuildDown00Sub(0x81, BuildDown81Body(0x04, 0x02, hexBytes("b0a2cbb9b6d9b7a2cbb9b5d9b7d2"))); !bytes.Equal(got, hexBytes("008100150100000004020eb0a2cbb9b6d9b7a2cbb9b5d9b7d2")) {
		t.Fatalf("sub0x81/4/2 mismatch: %x", got)
	}
	if got := BuildDown00Sub(0x81, BuildDown81Body(0x05, 0x01, hexBytes("b6a5b6a5b6a5b6a5b5d8b7bd"))); !bytes.Equal(got, hexBytes("008100130100000005010cb6a5b6a5b6a5b6a5b5d8b7bd")) {
		t.Fatalf("sub0x81/5/1 mismatch: %x", got)
	}
	// sub 0x82 (op 0x8200): body 未逐欄解（ORIG 僅常數級 0x82 BuildAttackResult.c:114）— envelope + corpus body, 唔硬補欄位
	if got := BuildDown00Sub(0x82, hexBytes("01000000035431300a0000000000000000000000000000000802030000803f000301")); !bytes.Equal(got, hexBytes("0082002201000000035431300a0000000000000000000000000000000802030000803f000301")) {
		t.Fatalf("sub0x82/0 mismatch: %x", got)
	}
	if got := BuildDown00Sub(0x82, hexBytes("0100000003543131420000000000000000000000000000000502010000803f010001")); !bytes.Equal(got, hexBytes("008200220100000003543131420000000000000000000000000000000502010000803f010001")) {
		t.Fatalf("sub0x82/1 mismatch: %x", got)
	}
	if got := BuildDown00Sub(0x82, hexBytes("01000000025831469d089e089f080000440400000000000602030000803f020101")); !bytes.Equal(got, hexBytes("0082002101000000025831469d089e089f080000440400000000000602030000803f020101")) {
		t.Fatalf("sub0x82/2 mismatch: %x", got)
	}
	if got := BuildDown00Sub(0x82, hexBytes("010000000eb0a2cbb9b6d9b7a2cbb9b5d9b7d20a00000000000000004e0400000000000902020000803f020103")); !bytes.Equal(got, hexBytes("0082002d010000000eb0a2cbb9b6d9b7a2cbb9b5d9b7d20a00000000000000004e0400000000000902020000803f020103")) {
		t.Fatalf("sub0x82/3 mismatch: %x", got)
	}
	if got := BuildDown00Sub(0x82, hexBytes("010000000cb6a5b6a5b6a5b6a5b5d8b7bd010000000000000000000000000000000902010000803f000201")); !bytes.Equal(got, hexBytes("0082002b010000000cb6a5b6a5b6a5b6a5b5d8b7bd010000000000000000000000000000000902010000803f000201")) {
		t.Fatalf("sub0x82/4 mismatch: %x", got)
	}
	// sub 0xc3 (op 0xc300): ORIG 0xc3 ParseBaseAppPacketWith.c:227
	if got := BuildDown00Sub(0xc3, BuildDownC3Body(2, 0x5c)); !bytes.Equal(got, hexBytes("00c30008020000005c000000")) {
		t.Fatalf("sub0xc3 mismatch: %x", got)
	}
	// sub 0xcc (op 0xcc00): ORIG 0xcc mercury/BuildPacket.c:176
	if got := BuildDown00Sub(0xcc, BuildDownCCBody(2, 3, 6, 6, 0)); !bytes.Equal(got, hexBytes("00cc000e0200000003000000060006000000")) {
		t.Fatalf("sub0xcc mismatch: %x", got)
	}
}
