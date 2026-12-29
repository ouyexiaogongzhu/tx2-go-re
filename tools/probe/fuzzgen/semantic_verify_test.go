// Package fuzzgen: semantic verification of the family decoders against
// frozen golden frames (reports/decoder-verify-20261230). Confirmed cases
// assert envelope/body fields; fixed cases (0006/0007/0008) assert the
// big-endian body length the kaitai skeletons previously dropped.
package fuzzgen

import (
	"bytes"
	"encoding/hex"
	"testing"

	kaitai "github.com/kaitai-io/kaitai_struct_go_runtime/kaitai"
)

func mustHex(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatalf("bad hex: %v", err)
	}
	return b
}

// Frozen golden frame (census 0006 sample, session-1222) — ORIG
// BuildCreateBasePlayer.c:25-30 body = [u32 id][u16 typeID], declared len 6.
func TestMsg0006CreateBasePlayerSemantic(t *testing.T) {
	m := NewMsg0006CreateBasePlayer()
	if err := m.Read(kaitai.NewStream(bytes.NewReader(mustHex(t, "00060006010000000200"))), nil, nil); err != nil {
		t.Fatal(err)
	}
	if m.Length.Value != 6 {
		t.Fatalf("Length=%d want 6", m.Length.Value)
	}
	if m.Id != 1 {
		t.Fatalf("Id=%d want 1", m.Id)
	}
	if m.TypeId != 2 {
		t.Fatalf("TypeId=%d want 2", m.TypeId)
	}
}

// Frozen golden frame (census 0007 sample, 625B) — ORIG BuildCellPlayerHeaderV.c
// body = [u32 id][u32 spaceID][6xf4]@8, declared len 0x026d=621.
func TestMsg0007CreateCellPlayerSemantic(t *testing.T) {
	m := NewMsg0007CreateCellPlayer()
	if err := m.Read(kaitai.NewStream(bytes.NewReader(mustHex(t, "0007026d010000000000000000c0c5440000803f000097c300000000000000000000000000010200000000005c000000f0000000020000000000000000000000000000803f030000004a01300000000300000000000000000006000000030003000600040004000600030000000600060000000800000006000600000000000000000000000000030000000000000000001800000000000000000000000000000000000000000000000000000000000000ff000000000000000000000000000cb6a5b6a5b6a5b6a5b5d8b7bd00000000000000000000000000000000000902010000803f0002000000000000780001000000000000000000000000000000000000000000000000000000000000000000000000000106000600060006000600060006000600060006000600060006005c000000f0000000000000000000000000000000000002000000000000000000000000020000000580024b002e0580024b002e00000000000000000680027d71002e000000000000000000000680027d71002e0000000000000000000000000680027d71002e00000000000000000000000000000000060000001a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e0680027d71002e04000000000000000000000000000000000000000000000000000000000000"))), nil, nil); err != nil {
		t.Fatal(err)
	}
	if m.Length.Value != 621 {
		t.Fatalf("Length=%d want 621", m.Length.Value)
	}
	if m.Id != 1 {
		t.Fatalf("Id=%d want 1", m.Id)
	}
	if m.SpaceId != 0 {
		t.Fatalf("SpaceId=%d want 0", m.SpaceId)
	}
	if m.PosX != 1582.0 || m.PosY != 1.0 || m.PosZ != -302.0 {
		t.Fatalf("pos=(%v,%v,%v) want (1582.0,1.0,-302.0)", m.PosX, m.PosY, m.PosZ)
	}
	if m.DirX != 0 || m.DirY != 0 || m.DirZ != 0 {
		t.Fatalf("dir non-zero: (%v,%v,%v)", m.DirX, m.DirY, m.DirZ)
	}
}

// Frozen golden frame (census 0008 sample, 97B) — ORIG BuildSpaceData.c:73-109,
// declared len 0x5d=93; spaceID=1, entryID=0, key=1, value = floats + string.
func TestMsg0008SpaceDataSemantic(t *testing.T) {
	m := NewMsg0008SpaceData()
	if err := m.Read(kaitai.NewStream(bytes.NewReader(mustHex(t, "0008005d01000000000000000000000001000000803f000000000000000000000000000000000000803f000000000000000000000000000000000000803f000000000000000000000000000000000000803f756e697665727365732f65672f6a6e"))), nil, nil); err != nil {
		t.Fatal(err)
	}
	if m.Length.Value != 93 {
		t.Fatalf("Length=%d want 93", m.Length.Value)
	}
	if m.SpaceId != 1 {
		t.Fatalf("SpaceId=%d want 1", m.SpaceId)
	}
	if m.EntryId != 0 {
		t.Fatalf("EntryId=%d want 0", m.EntryId)
	}
	if m.Key != 1 {
		t.Fatalf("Key=%d want 1", m.Key)
	}
}

// Confirmed envelope claims on frozen samples.
func TestConfirmedEnvelopes(t *testing.T) {
	// 0005: all 213 frozen frames are 3B [00 05][u8]
	m5 := NewMsg0005ResetEntities()
	if err := m5.Read(kaitai.NewStream(bytes.NewReader(mustHex(t, "000500"))), nil, nil); err != nil {
		t.Fatal(err)
	}
	if m5.KeepPlayerOnBase != 0 {
		t.Fatalf("KeepPlayerOnBase=%d want 0", m5.KeepPlayerOnBase)
	}
	// 000a: census 9c01|0a|48 dispatch:createEntity
	ma := NewMsg000aCreateEntity()
	if err := ma.Read(kaitai.NewStream(bytes.NewReader(mustHex(t, "9c01ba853d8a0a001e0b0020007700000014c40000a0410080ca44000000020004cfc4d4b7010014010000cb00000001"))), nil, nil); err != nil {
		t.Fatal(err)
	}
	if ma.SessionKey != 0x8a3d85ba || ma.Op != 0x0a {
		t.Fatalf("000a key=%#x op=%#x", ma.SessionKey, ma.Op)
	}
	// 000c: census 9c01|0c|21 dispatch:enterAoI
	mc := NewMsg000cEnterAoi()
	if err := mc.Read(kaitai.NewStream(bytes.NewReader(mustHex(t, "9c01ba853d8a0c010040000ad2000000cb00000001"))), nil, nil); err != nil {
		t.Fatal(err)
	}
	if mc.SessionKey != 0x8a3d85ba || mc.Op != 0x0c {
		t.Fatalf("000c key=%#x op=%#x", mc.SessionKey, mc.Op)
	}
	// b801: census b801|48 dispatch:onAccountLogin [b8 01][key u4le][ies...]
	mb := NewMsgB801Uplink()
	if err := mb.Read(kaitai.NewStream(bytes.NewReader(mustHex(t, "b801ba853d8ac00023203965333636396431396236373562643537303538666434363634323035643261000002000000"))), nil, nil); err != nil {
		t.Fatal(err)
	}
	if mb.Key != 0x8a3d85ba {
		t.Fatalf("b801 key=%#x want 0x8a3d85ba", mb.Key)
	}
}
