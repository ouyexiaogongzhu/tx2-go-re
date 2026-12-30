package protocol

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"math"
	"testing"
)

// hexBytes decodes a golden hex literal (test-only helper).
func hexBytes(s string) []byte {
	b, err := hex.DecodeString(s)
	if err != nil {
		panic(err)
	}
	return b
}

// checkChanGolden parses a golden keyed 9c01 channel frame, rebuilds it from
// the builder's b8 frame through a chanWrapB801 replica (server_core.go:481
// = ORIG chanWrap@0x978500), and requires byte-exact equality.
func checkChanGolden(t *testing.T, name, golden string, b8 []byte) {
	t.Helper()
	g, err := hex.DecodeString(golden)
	if err != nil {
		t.Fatalf("%s: bad golden hex: %v", name, err)
	}
	if len(g) < 19 || g[0] != 0x9c || g[1] != 0x01 || g[len(g)-1] != 0x01 {
		t.Fatalf("%s: not a keyed 9c01 data frame: len=%d", name, len(g))
	}
	op := g[6]
	bodyLen := int(binary.BigEndian.Uint16(g[7:9]))
	if 18+bodyLen != len(g) {
		t.Fatalf("%s: BE16 bodyLen %d + 18 != %d", name, bodyLen, len(g))
	}
	if len(b8) < 13 || b8[0] != 0xb8 || b8[1] != 0x01 || b8[6] != op ||
		int(binary.BigEndian.Uint16(b8[7:9])) != bodyLen {
		t.Fatalf("%s: builder b8 frame head mismatch (op=0x%02x bodyLen=%d)", name, op, bodyLen)
	}
	seq := binary.LittleEndian.Uint32(g[len(g)-9 : len(g)-5])
	var echo [4]byte
	copy(echo[:], g[len(g)-5:len(g)-1])
	// chanWrapB801 replica: [9c01][key][pkt[6:len-4]][seq][echo][01]
	got := make([]byte, 0, len(b8)+2)
	got = append(got, 0x9c, 0x01)
	got = append(got, le32(binary.LittleEndian.Uint32(g[2:6]))...)
	got = append(got, b8[6:len(b8)-4]...)
	got = append(got, le32(seq)...)
	got = append(got, echo[:]...)
	got = append(got, 0x01)
	if !bytes.Equal(got, g) {
		t.Fatalf("%s: parity mismatch\n got %x\nwant %x", name, got, g)
	}
}

// TestCorpusOpBuildersGolden — lane #14 corpus-op-builders: every new
// 0x019c-channel builder rebuilt byte-exact against golden-session-1222
// frames (corpus sample counts + tiering in the lane report).
func TestCorpusOpBuildersGolden(t *testing.T) {
	cases := []struct {
		name   string
		golden string
		call   func(key uint32) []byte
	}{
		{
			name:   "op0x99/43B/0",
			golden: "9c01ba853d8a99002b0200000026c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8d0feb9ead5e6d1d4a1b9a3a8bcbcc4dc20313837a3a9f5360000ff24000001",
			call: func(key uint32) []byte {
				return BuildChan99GbkNotice(2, hexBytes("c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8d0feb9ead5e6d1d4a1b9a3a8bcbcc4dc20313837a3a9"), uint64(key), 0)
			},
		},
		{
			name:   "op0x99/43B/1",
			golden: "9c01ba853d8a99002b0200000026c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8d0dec9edd5e6bef7a1b9a3a8bcbcc4dc20313932a3a9003700000525000001",
			call: func(key uint32) []byte {
				return BuildChan99GbkNotice(2, hexBytes("c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8d0dec9edd5e6bef7a1b9a3a8bcbcc4dc20313932a3a9"), uint64(key), 0)
			},
		},
		{
			name:   "op0x99/43B/2",
			golden: "9c01ba853d8a99002b0200000026c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8bfb2cbaed5e6bef7a1b9a3a8bcbcc4dc20313931a3a90b3700000b25000001",
			call: func(key uint32) []byte {
				return BuildChan99GbkNotice(2, hexBytes("c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8bfb2cbaed5e6bef7a1b9a3a8bcbcc4dc20313931a3a9"), uint64(key), 0)
			},
		},
		{
			name:   "op0x99/45B/0",
			golden: "9c01ba853d8a99002d0200000028c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8ccabd1f4cec2bbf0b7fba1b9a3a8bcbcc4dc20313935a3a9623700003f25000001",
			call: func(key uint32) []byte {
				return BuildChan99GbkNotice(2, hexBytes("c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8ccabd1f4cec2bbf0b7fba1b9a3a8bcbcc4dc20313935a3a9"), uint64(key), 0)
			},
		},
		{
			name:   "op0x99/45B/1",
			golden: "9c01ba853d8a99002d0200000028c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8ccabd0e9b6a8bbeab7fba1b9a3a8bcbcc4dc20313937a3a96e3700004525000001",
			call: func(key uint32) []byte {
				return BuildChan99GbkNotice(2, hexBytes("c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8ccabd0e9b6a8bbeab7fba1b9a3a8bcbcc4dc20313937a3a9"), uint64(key), 0)
			},
		},
		{
			name:   "op0x99/45B/2",
			golden: "9c01ba853d8a99002d0200000028c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8ccabd2f5d4aad5e6b7fba1b9a3a8bcbcc4dc20313936a3a9793700004b25000001",
			call: func(key uint32) []byte {
				return BuildChan99GbkNotice(2, hexBytes("c4e3d1a7bbe1c1cbd0c2bcbcc4dca1b8ccabd2f5d4aad5e6b7fba1b9a3a8bcbcc4dc20313936a3a9"), uint64(key), 0)
			},
		},
		{
			name:   "op0x99/61B/0",
			golden: "9c01ba853d8a99003d0200000038c4e3d2d1b0ddc8ebccabd0e9b9dba3acb4d3cfd6d4dabfaacabca3acc4e3cbe3d5fdcabdcca4c8ebc1cbd5e2b8f6b7d7d5f9c2d2cac0a1a3cf3200006c21000001",
			call: func(key uint32) []byte {
				return BuildChan99GbkNotice(2, hexBytes("c4e3d2d1b0ddc8ebccabd0e9b9dba3acb4d3cfd6d4dabfaacabca3acc4e3cbe3d5fdcabdcca4c8ebc1cbd5e2b8f6b7d7d5f9c2d2cac0a1a3"), uint64(key), 0)
			},
		},
		{
			name:   "op0xc0/5B/0",
			golden: "9c01ba853d8ac00005b70c500001bd0e0000fa09000001",
			call:   func(key uint32) []byte { return BuildChanC0EidU8(5246135, 0x01, uint64(key), 0) },
		},
		{
			name:   "op0xc0/5B/1",
			golden: "9c01ba853d8ac000050200000001be0e0000fa09000001",
			call:   func(key uint32) []byte { return BuildChanC0EidU8(2, 0x01, uint64(key), 0) },
		},
		{
			name:   "op0xc0/5B/2",
			golden: "9c01ba853d8ac00005b70c500000c2100000940a000001",
			call:   func(key uint32) []byte { return BuildChanC0EidU8(5246135, 0x00, uint64(key), 0) },
		},
		{
			name:   "op0xc1/5B/0",
			golden: "9c01ba853d8ac10005020000000a230700003004000001",
			call:   func(key uint32) []byte { return BuildChanC1EidU8(2, 0x0a, uint64(key), 0) },
		},
		{
			name:   "op0xc1/5B/1",
			golden: "9c01ba853d8ac10005b70c500002aa0b00007e08000001",
			call:   func(key uint32) []byte { return BuildChanC1EidU8(5246135, 0x02, uint64(key), 0) },
		},
		{
			name:   "op0xc1/5B/2",
			golden: "9c01ba853d8ac10005b80c500002150c0000dc08000001",
			call:   func(key uint32) []byte { return BuildChanC1EidU8(5246136, 0x02, uint64(key), 0) },
		},
		{
			name:   "op0xc3/8B/0",
			golden: "9c01ba853d8ac30008020000005c0000007a030000ef00000001",
			call:   func(key uint32) []byte { return BuildChanC3EidU32(2, 0x0000005c, uint64(key), 0) },
		},
		{
			name:   "op0xc3/8B/1",
			golden: "9c01ba853d8ac30008020000005c000000c00300001e01000001",
			call:   func(key uint32) []byte { return BuildChanC3EidU32(2, 0x0000005c, uint64(key), 0) },
		},
		{
			name:   "op0xc3/8B/2",
			golden: "9c01ba853d8ac30008020000005c0000002b0400007c01000001",
			call:   func(key uint32) []byte { return BuildChanC3EidU32(2, 0x0000005c, uint64(key), 0) },
		},
		{
			name:   "op0xc4/8B/0",
			golden: "9c01ba853d8ac4000802000000f00000007b030000ef00000001",
			call:   func(key uint32) []byte { return BuildChanC4EidU32(2, 0x000000f0, uint64(key), 0) },
		},
		{
			name:   "op0xc4/8B/1",
			golden: "9c01ba853d8ac4000802000000f0000000c10300001e01000001",
			call:   func(key uint32) []byte { return BuildChanC4EidU32(2, 0x000000f0, uint64(key), 0) },
		},
		{
			name:   "op0xc4/8B/2",
			golden: "9c01ba853d8ac4000802000000f00000002c0400007c01000001",
			call:   func(key uint32) []byte { return BuildChanC4EidU32(2, 0x000000f0, uint64(key), 0) },
		},
		{
			name:   "op0xc7/8B/0",
			golden: "9c01ba853d8ac70008020000000000000083030000ef00000001",
			call:   func(key uint32) []byte { return BuildChanC7EidF32(2, math.Float32frombits(0x00000000), uint64(key), 0) },
		},
		{
			name:   "op0xc7/8B/1",
			golden: "9c01ba853d8ac700080200000000000000c90300001e01000001",
			call:   func(key uint32) []byte { return BuildChanC7EidF32(2, math.Float32frombits(0x00000000), uint64(key), 0) },
		},
		{
			name:   "op0xc7/8B/2",
			golden: "9c01ba853d8ac700080200000000000000340400007c01000001",
			call:   func(key uint32) []byte { return BuildChanC7EidF32(2, math.Float32frombits(0x00000000), uint64(key), 0) },
		},
		{
			name:   "op0xc9/14B/0",
			golden: "9c01ba853d8ac9000e02000000030000004a0130000000ba0300001a01000001",
			call: func(key uint32) []byte {
				return BuildChanC9EidU16s(2, []uint16{0x014a, 0x0030, 0x0000}, uint64(key), 0)
			},
		},
		{
			name:   "op0xc9/14B/1",
			golden: "9c01ba853d8ac9000e0200000003000000530132000000720700007204000001",
			call: func(key uint32) []byte {
				return BuildChanC9EidU16s(2, []uint16{0x0153, 0x0032, 0x0000}, uint64(key), 0)
			},
		},
		{
			name:   "op0xc9/14B/2",
			golden: "9c01ba853d8ac9000e0200000003000000530132000000c82e0000851d000001",
			call: func(key uint32) []byte {
				return BuildChanC9EidU16s(2, []uint16{0x0153, 0x0032, 0x0000}, uint64(key), 0)
			},
		},
		{
			name:   "op0xcb/20B/0",
			golden: "9c01ba853d8acb001402000000060000000300030006000400040006007f030000ef00000001",
			call: func(key uint32) []byte {
				return BuildChanCbEidU16s(2, []uint16{0x0003, 0x0003, 0x0006, 0x0004, 0x0004, 0x0006}, uint64(key), 0)
			},
		},
		{
			name:   "op0xcb/20B/1",
			golden: "9c01ba853d8acb00140200000006000000030003000600040004000600c50300001e01000001",
			call: func(key uint32) []byte {
				return BuildChanCbEidU16s(2, []uint16{0x0003, 0x0003, 0x0006, 0x0004, 0x0004, 0x0006}, uint64(key), 0)
			},
		},
		{
			name:   "op0xcb/20B/2",
			golden: "9c01ba853d8acb00140200000006000000030003000600040004000600300400007c01000001",
			call: func(key uint32) []byte {
				return BuildChanCbEidU16s(2, []uint16{0x0003, 0x0003, 0x0006, 0x0004, 0x0004, 0x0006}, uint64(key), 0)
			},
		},
		{
			name:   "op0xcc/14B/0",
			golden: "9c01ba853d8acc000e020000000300000006000600000080030000ef00000001",
			call: func(key uint32) []byte {
				return BuildChanCcEidU16s(2, []uint16{0x0006, 0x0006, 0x0000}, uint64(key), 0)
			},
		},
		{
			name:   "op0xcc/14B/1",
			golden: "9c01ba853d8acc000e0200000003000000060006000000c60300001e01000001",
			call: func(key uint32) []byte {
				return BuildChanCcEidU16s(2, []uint16{0x0006, 0x0006, 0x0000}, uint64(key), 0)
			},
		},
		{
			name:   "op0xcc/14B/2",
			golden: "9c01ba853d8acc000e0200000003000000060006000000310400007c01000001",
			call: func(key uint32) []byte {
				return BuildChanCcEidU16s(2, []uint16{0x0006, 0x0006, 0x0000}, uint64(key), 0)
			},
		},
		{
			name:   "op0xd0/8B/0",
			golden: "9c01ba853d8ad0000802000000b70c5000bf0e0000fa09000001",
			call:   func(key uint32) []byte { return BuildChanD0EidTarget(2, 0x00500cb7, uint64(key), 0) },
		},
		{
			name:   "op0xd0/8B/1",
			golden: "9c01ba853d8ad000080200000000000000c4100000940a000001",
			call:   func(key uint32) []byte { return BuildChanD0EidTarget(2, 0x00000000, uint64(key), 0) },
		},
		{
			name:   "op0xd3/6B/0",
			golden: "9c01ba853d8ad300060100700011090d390000aa26000001",
			call:   func(key uint32) []byte { return BuildChanD3EidU16(7340033, 0x0911, uint64(key), 0) },
		},
		{
			name:   "op0xd3/6B/1",
			golden: "9c01ba853d8ad300060100700011091f390000b026000001",
			call:   func(key uint32) []byte { return BuildChanD3EidU16(7340033, 0x0911, uint64(key), 0) },
		},
		{
			name:   "op0xd3/6B/2",
			golden: "9c01ba853d8ad3000602007000fe08244800004c32000001",
			call:   func(key uint32) []byte { return BuildChanD3EidU16(7340034, 0x08fe, uint64(key), 0) },
		},
		{
			name:   "op0xd4/6B/0",
			golden: "9c01ba853d8ad400060100700011090e390000aa26000001",
			call:   func(key uint32) []byte { return BuildChanD4EidU16(7340033, 0x0911, uint64(key), 0) },
		},
		{
			name:   "op0xd4/6B/1",
			golden: "9c01ba853d8ad4000601007000110920390000b026000001",
			call:   func(key uint32) []byte { return BuildChanD4EidU16(7340033, 0x0911, uint64(key), 0) },
		},
		{
			name:   "op0xd4/6B/2",
			golden: "9c01ba853d8ad4000602007000fe08254800004c32000001",
			call:   func(key uint32) []byte { return BuildChanD4EidU16(7340034, 0x08fe, uint64(key), 0) },
		},
		{
			name:   "op0xd5/5B/0",
			golden: "9c01ba853d8ad50005b70c500000cb100000940a000001",
			call:   func(key uint32) []byte { return BuildChanD5EidU8(5246135, 0x00, uint64(key), 0) },
		},
		{
			name:   "op0xd5/5B/1",
			golden: "9c01ba853d8ad5000501007000010f390000aa26000001",
			call:   func(key uint32) []byte { return BuildChanD5EidU8(7340033, 0x01, uint64(key), 0) },
		},
		{
			name:   "op0xd5/5B/2",
			golden: "9c01ba853d8ad50005010070000121390000b026000001",
			call:   func(key uint32) []byte { return BuildChanD5EidU8(7340033, 0x01, uint64(key), 0) },
		},
		{
			name:   "op0xd7/8B/0",
			golden: "9c01ba853d8ad70008b70c500064000000470f00001b0a000001",
			call:   func(key uint32) []byte { return BuildChanD7EidU32(5246135, 0x00000064, uint64(key), 0) },
		},
		{
			name:   "op0xd7/8B/1",
			golden: "9c01ba853d8ad7000801007000c201000011390000aa26000001",
			call:   func(key uint32) []byte { return BuildChanD7EidU32(7340033, 0x000001c2, uint64(key), 0) },
		},
		{
			name:   "op0xd7/8B/2",
			golden: "9c01ba853d8ad7000801007000c201000023390000b026000001",
			call:   func(key uint32) []byte { return BuildChanD7EidU32(7340033, 0x000001c2, uint64(key), 0) },
		},
		{
			name:   "op0xd9/6B/0",
			golden: "9c01ba853d8ad90006020000000000b80300001a01000001",
			call:   func(key uint32) []byte { return BuildChanD9EidU16(2, 0x0000, uint64(key), 0) },
		},
		{
			name:   "op0xd9/6B/1",
			golden: "9c01ba853d8ad90006020000000000700700007204000001",
			call:   func(key uint32) []byte { return BuildChanD9EidU16(2, 0x0000, uint64(key), 0) },
		},
		{
			name:   "op0xd9/6B/2",
			golden: "9c01ba853d8ad900060200000032003f0900003006000001",
			call:   func(key uint32) []byte { return BuildChanD9EidU16(2, 0x0032, uint64(key), 0) },
		},
		{
			name:   "op0xe4/30B/0",
			golden: "9c01ba853d8ae4001e0200000006000600060006000600060006000600060006000600060006007e030000ef00000001",
			call: func(key uint32) []byte {
				return BuildChanE4EidU16s(2, []uint16{0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006}, uint64(key), 0)
			},
		},
		{
			name:   "op0xe4/30B/1",
			golden: "9c01ba853d8ae4001e020000000600060006000600060006000600060006000600060006000600c40300001e01000001",
			call: func(key uint32) []byte {
				return BuildChanE4EidU16s(2, []uint16{0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006}, uint64(key), 0)
			},
		},
		{
			name:   "op0xe4/30B/2",
			golden: "9c01ba853d8ae4001e0200000006000600060006000600060006000600060006000600060006002f0400007c01000001",
			call: func(key uint32) []byte {
				return BuildChanE4EidU16s(2, []uint16{0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006}, uint64(key), 0)
			},
		},
		{
			name:   "op0xe5/8B/0",
			golden: "9c01ba853d8ae50008020000000100000075030000ec00000001",
			call:   func(key uint32) []byte { return BuildChanE5EidU32(2, 0x00000001, uint64(key), 0) },
		},
		{
			name:   "op0xe5/8B/1",
			golden: "9c01ba853d8ae5000802000000010000007c030000ef00000001",
			call:   func(key uint32) []byte { return BuildChanE5EidU32(2, 0x00000001, uint64(key), 0) },
		},
		{
			name:   "op0xe5/8B/2",
			golden: "9c01ba853d8ae500080200000001000000c20300001e01000001",
			call:   func(key uint32) []byte { return BuildChanE5EidU32(2, 0x00000001, uint64(key), 0) },
		},
		{
			name:   "op0xe6/8B/0",
			golden: "9c01ba853d8ae60008020000000200000076030000ec00000001",
			call:   func(key uint32) []byte { return BuildChanE6EidU32(2, 0x00000002, uint64(key), 0) },
		},
		{
			name:   "op0xe6/8B/1",
			golden: "9c01ba853d8ae6000802000000020000007d030000ef00000001",
			call:   func(key uint32) []byte { return BuildChanE6EidU32(2, 0x00000002, uint64(key), 0) },
		},
		{
			name:   "op0xe6/8B/2",
			golden: "9c01ba853d8ae600080200000002000000c30300001e01000001",
			call:   func(key uint32) []byte { return BuildChanE6EidU32(2, 0x00000002, uint64(key), 0) },
		},
		{
			name:   "op0xe7/6B/0",
			golden: "9c01ba853d8ae70006020000000100450400008a01000001",
			call:   func(key uint32) []byte { return BuildChanE7EidU16(2, 0x0001, uint64(key), 0) },
		},
		{
			name:   "op0xe7/6B/1",
			golden: "9c01ba853d8ae70006020000000200dc050000f902000001",
			call:   func(key uint32) []byte { return BuildChanE7EidU16(2, 0x0002, uint64(key), 0) },
		},
		{
			name:   "op0xe7/6B/2",
			golden: "9c01ba853d8ae70006020000000300b7070000b504000001",
			call:   func(key uint32) []byte { return BuildChanE7EidU16(2, 0x0003, uint64(key), 0) },
		},
		{
			name:   "op0xe8/8B/0",
			golden: "9c01ba853d8ae800080200000014000000b9050000da02000001",
			call:   func(key uint32) []byte { return BuildChanE8EidU32(2, 0x00000014, uint64(key), 0) },
		},
		{
			name:   "op0xe8/8B/1",
			golden: "9c01ba853d8ae800080200000016230000220700003004000001",
			call:   func(key uint32) []byte { return BuildChanE8EidU32(2, 0x00002316, uint64(key), 0) },
		},
		{
			name:   "op0xe8/8B/2",
			golden: "9c01ba853d8ae80008020000009866bf08c83300005f22000001",
			call:   func(key uint32) []byte { return BuildChanE8EidU32(2, 0x08bf6698, uint64(key), 0) },
		},
		{
			name:   "op0xe9/6B/0",
			golden: "9c01ba853d8ae9000602000000000082030000ef00000001",
			call:   func(key uint32) []byte { return BuildChanE9EidU16(2, 0x0000, uint64(key), 0) },
		},
		{
			name:   "op0xe9/6B/1",
			golden: "9c01ba853d8ae90006020000000000c80300001e01000001",
			call:   func(key uint32) []byte { return BuildChanE9EidU16(2, 0x0000, uint64(key), 0) },
		},
		{
			name:   "op0xe9/6B/2",
			golden: "9c01ba853d8ae90006020000000000330400007c01000001",
			call:   func(key uint32) []byte { return BuildChanE9EidU16(2, 0x0000, uint64(key), 0) },
		},
		{
			name:   "op0xee/8B/0",
			golden: "9c01ba853d8aee0008020000000100700013390000aa26000001",
			call:   func(key uint32) []byte { return BuildChanEeEidU32(2, 0x00700001, uint64(key), 0) },
		},
		{
			name:   "op0xee/8B/1",
			golden: "9c01ba853d8aee000802000000000000001e4800004c32000001",
			call:   func(key uint32) []byte { return BuildChanEeEidU32(2, 0x00000000, uint64(key), 0) },
		},
		{
			name:   "op0xee/8B/2",
			golden: "9c01ba853d8aee000802000000020070002a4800004c32000001",
			call:   func(key uint32) []byte { return BuildChanEeEidU32(2, 0x00700002, uint64(key), 0) },
		},
		{
			name:   "op0xda/6B/0",
			golden: "9c01ba853d8ada0006020000007800b90300001a01000001",
			call:   func(key uint32) []byte { return BuildChanDaEidU16(2, 0x0078, uint64(key), 0) },
		},
		{
			name:   "op0xda/6B/1",
			golden: "9c01ba853d8ada000602000000c800710700007204000001",
			call:   func(key uint32) []byte { return BuildChanDaEidU16(2, 0x00c8, uint64(key), 0) },
		},
		{
			name:   "op0xda/8B/0",
			golden: "9c01ba853d8ada0008020000007800000081030000ef00000001",
			call:   func(key uint32) []byte { return BuildChanDaEidU32(2, 0x00000078, uint64(key), 0) },
		},
		{
			name:   "op0xda/8B/1",
			golden: "9c01ba853d8ada00080200000078000000c70300001e01000001",
			call:   func(key uint32) []byte { return BuildChanDaEidU32(2, 0x00000078, uint64(key), 0) },
		},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			g, err := hex.DecodeString(tc.golden)
			if err != nil {
				t.Fatalf("bad hex: %v", err)
			}
			checkChanGolden(t, tc.name, tc.golden, tc.call(binary.LittleEndian.Uint32(g[2:6])))
		})
	}
}
