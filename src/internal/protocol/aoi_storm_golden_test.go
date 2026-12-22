package protocol

// aoi_storm_golden_test.go — Task E golden tests: the four ORIG 9c01 AoI
// storm frame builders reproduce the captured ORIG wire bytes EXACTLY
// (state-independent: same inputs → same bytes).
//
// Ground truth: capture/t10/t10_origF.txt — ORIG tw2106serverc v1.0.106
// live VM capture (account t10origF, gate 32200 on VM), session channel
// key 0x95790965 (wire LE 65097995). Frames 022/023/024/027/029/030/031/
// 406/588 span all four ie classes and all three appearance-run shapes.

import (
	"encoding/hex"
	"testing"
)

func stormHex(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatalf("bad hex: %v", err)
	}
	return b
}

func assertStormFrame(t *testing.T, got, want []byte) {
	t.Helper()
	if len(got) != len(want) {
		t.Fatalf("len got=%d want=%d\n got  %x\n want %x", len(got), len(want), got, want)
	}
	for i := range want {
		if got[i] != want[i] {
			t.Fatalf("byte %d: got %02x want %02x\n got  %x\n want %x", i, got[i], want[i], got, want)
		}
	}
}

func TestChanDetailedPositionGolden(t *testing.T) {
	// origF fr022: player 0x33 detailedPosition (44B frame).
	// crash-43e12f: trailer X = client uplink tail echo; the t10 harness
	// client tail was literally 00 00 00 01, so the golden bytes reproduce
	// with echo = 00000001.
	got := BuildChanDetailedPosition(0x95790965, 2, 4,
		[3]float32{1582.0, 1.0, -302.0}, [3]float32{0.0, 0.0, 0.0}, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c0165097995330200000000c0c5440000803f000097c3000000000000000000000000040000000000000101")
	assertStormFrame(t, got, want)
}

func TestChanShapeshiftGolden(t *testing.T) {
	// origF fr023: player 0xed shapeshift (30B frame). The seq u32 at
	// body[14:18] is the frame's own channel index; fr023 carries seq=5
	// (5 channel frames precede it: 3x 9801 auth + 1x 9c01 create-ack + player 0x33).
	got := BuildChanShapeshift(0x95790965, 5, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c0165097995ed000c020000000200000000000000050000000000000101")
	assertStormFrame(t, got, want)
}

func TestChanAttrRowGoldenNPC(t *testing.T) {
	// origF fr24: 0x0c attr row NPC row a=0x0a tag=0x00200001 a=0x0a seq=6 (21B frame).
	got := BuildChanAttrRow(0x95790965, 0x00200001, 0x0a, 6, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c01650979950c010020000a060000000000000101")
	assertStormFrame(t, got, want)
}

func TestChanAttrRowGoldenMonster(t *testing.T) {
	// origF fr27: 0x0c attr row monster row a=0 tag=0x00113d51 a=0x00 seq=9 (21B frame).
	got := BuildChanAttrRow(0x95790965, 0x00113d51, 0x00, 9, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c01650979950c513d110000090000000000000101")
	assertStormFrame(t, got, want)
}

func TestChanAttrRowGoldenLateSeq(t *testing.T) {
	// origF fr588: 0x0c attr row late row seq>255 tag=0x00210001 a=0x00 seq=565 (21B frame).
	got := BuildChanAttrRow(0x95790965, 0x00210001, 0x00, 565, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c01650979950c0100210000350200000000000101")
	assertStormFrame(t, got, want)
}

func TestChanAvatarUpdateGoldenA16Monster(t *testing.T) {
	// origF fr30: 0x0a avatarUpdate (51B frame).
	got := BuildChanAvatarUpdate(0x95790965, 0x00113d51, 0x0061,
		[3]float32{1576.6400146484375, -0.3700000047683716, -286.1099853515625}, 0x03f60000, ChanAvRunA(0x0259, []byte{0xcc, 0xc0, 0xb9, 0xf3}), 12, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c01650979950a0021513d110061007b14c544a470bdbe140e8fc30000f6030059020104ccc0b9f302000c0000000000000101")
	assertStormFrame(t, got, want)
}

func TestChanAvatarUpdateGoldenA16Player(t *testing.T) {
	// origF fr29: 0x0a avatarUpdate (51B frame).
	got := BuildChanAvatarUpdate(0x95790965, 0x00300fa2, 0x0013,
		[3]float32{-336.6000061035156, 19.700000762939453, 2090.10009765625}, 0x03400000, ChanAvRunA(0x0fa2, []byte{0xd4, 0xc6, 0xd0, 0xf9}), 11, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c01650979950a0021a20f30001300cd4ca8c39a999d419aa102450000400300a20f0104d4c6d0f902000b0000000000000101")
	assertStormFrame(t, got, want)
}

func TestChanAvatarUpdateGoldenB8(t *testing.T) {
	// origF fr31: 0x0a avatarUpdate (50B frame).
	got := BuildChanAvatarUpdate(0x95790965, 0x00200001, 0x0077,
		[3]float32{1011.0, 21.299999237060547, -797.0}, 0x02000000, ChanAvRunB([]byte{0xd3, 0xc0, 0xc4, 0xfe, 0xd5, 0xf2}), 13, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c01650979950a002001002000770000c07c446666aa41004047c4000000020006d3c0c4fed5f201000d0000000000000101")
	assertStormFrame(t, got, want)
}

func TestChanAvatarUpdateGoldenC(t *testing.T) {
	// origF fr406: 0x0a avatarUpdate (61B frame).
	got := BuildChanAvatarUpdate(0x95790965, 0x00210089, 0x007a,
		[3]float32{1545.72998046875, -0.9900000095367432, -316.32000732421875}, 0x03180000, ChanAvRunC(6, []byte{0xd7, 0xaf, 0xc7, 0xef, 0xc4, 0xef}, 8, []byte{0xd0, 0xac, 0xc3, 0xb1, 0xc9, 0xcc, 0xc8, 0xcb}, 3), 388, [4]byte{0x00, 0x00, 0x00, 0x01})
	want := stormHex(t, "9c01650979950a002b890021007a005c37c144a4707dbff6289ec3000018030006d7afc7efc4ef0108d0acc3b1c9ccc8cb020300840100000000000101")
	assertStormFrame(t, got, want)
}
