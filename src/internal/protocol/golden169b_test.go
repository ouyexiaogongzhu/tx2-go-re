// golden169b_test.go — T12 batch 2: the remaining zword protocol Build*
// symbols (framing primitives + tagged/value helpers). Hex captured from the
// live Go builders 2026-12-17 and field-verified against the decompile
// comments in core.go / builders_a.go / builders_b.go / tagged.go / login.go.
package protocol

import (
	"encoding/hex"
	"testing"
)

func TestGolden169BFramingPrimitives(t *testing.T) {
	// BuildClientInterface zword 0x7dd1a0: [b8 01][a5 u32 LE][msgID u8]
	// [len u16 BE][body][a6 u32 LE].
	got := BuildClientInterface(0x42, []byte{1, 2, 3}, 3, 3, 0xaabbccdd, 0x11223344)
	goldenHex(t, got, "b801ddccbbaa42000301020344332211", "ClientInterface")
	// BuildClientInterfaceFixed zword 0x7dd4f2: a5==0 → [00][msgID][body];
	// a5!=0 → [b8 01][a5][msgID][body][a6] (no len field).
	got = BuildClientInterfaceFixed(0x42, []byte{1, 2, 3}, 3, 3, 0, 0)
	goldenHex(t, got, "0042010203", "ClientInterfaceFixed a5=0")
	got = BuildClientInterfaceFixed(0x42, []byte{1, 2, 3}, 3, 3, 0xaabbccdd, 0x11223344)
	goldenHex(t, got, "b801ddccbbaa4201020344332211", "ClientInterfaceFixed a5!=0")
	// BuildEntityClientMethod zword 0x7e2850: body [eid u32][payload],
	// frame slots (a6, a5) swapped vs BuildClientInterface.
	got = BuildEntityClientMethod(0x93, 7, []byte{1, 2}, 0, 0, 0)
	goldenHex(t, got, "b8010000000093000607000000010200000000", "EntityClientMethod")
	// BuildEntityClientMethodSub zword 0x7e2a07: body [eid u32][subID u8]
	// [payload].
	got = BuildEntityClientMethodSub(0x56, 7, 3, []byte{1, 2}, 0, 0, 0)
	goldenHex(t, got, "b801000000005600070700000003010200000000", "EntityClientMethodSub")
	// BuildEntityProperty zword 0x7e02c1: msgID (propType&0x3f)|0xc0,
	// body [eid u32][data]. propType 0x1b → 0xdb.
	got = BuildEntityProperty(7, 0x1b, []byte{0xff}, 0, 0, 0)
	goldenHex(t, got, "b80100000000db000507000000ff00000000", "EntityProperty")
}

func TestGolden169BLoginStatus(t *testing.T) {
	// login.go: [status u32 LE][flag u8][totalLen u8 = strlen+6][string],
	// BuildClientInterface(0xffffff80) → msgID byte 0x80.
	got := BuildLoginStatus(1, 2, "10.0.0.1", 0, 0)
	goldenHex(t, got, "b8010000000080000e01000000020e31302e302e302e3100000000", "LoginStatus")
}

func TestGolden169BAvatarTeamDBID(t *testing.T) {
	// BuildEntityProperty(0x22) → msgID 0xe2, body [eid][teamDBID u64 LE]
	// (ORIG protocol--BuildAvatarTeamDBID.c:33; the old 0x1c/0xdc guess is
	// retired by batch7-minfixes).
	got := BuildAvatarTeamDBID(7, 0xAABBCCDDEEFF0011, 0, 0)
	goldenHex(t, got, "b80100000000e2000c070000001100ffeeddccbbaa00000000", "AvatarTeamDBID")
}

func TestGolden169BAvatarStoneBind(t *testing.T) {
	// zword 0x7f6f16/0x7f718e + ⑱: wire op 0xBD, subID 0x0f (stone_bind
	// slot), body [eid u32][ns flag 01][stone bytes][nsPos u32][3×f32 pos].
	// Old per-method op 0x5f (no subID byte) retired.
	got := BuildAvatarStoneBind(7, []byte{0xAA, 0xBB}, 0x1234, 0, 0)
	goldenHex(t, got, "b80100000000bd0018070000000f01aabb3412000000000000000000000000000000000000", "AvatarStoneBind")
}

func TestGolden169BTaggedRawBodies(t *testing.T) {
	// BuildBoatTaggedPropsN (decompile-verified tw2server 0x7e49c0):
	// legs=2 → n=2: [n u8][0][nameLen u8][GBK name][1][flag u16 LE].
	// GBK(船)=b4ac (real GBK via textenc).
	got := BuildBoatTaggedPropsN(2, 0x1234, "", "船")
	goldenHex(t, got, "020002b4ac013412", "BoatTaggedPropsN")
	// legs=1 → n=1: no flag tail.
	got = BuildBoatTaggedPropsN(1, 0x1234, "", "船")
	goldenHex(t, got, "010002b4ac", "BoatTaggedPropsN legs1")
	// BuildStoneTaggedPropsN (decompile-verified tw2server 0x7f6a3a):
	// count=2 → n=2: [n][0][nameLen][name][1][0]. GBK(石)=caaf (real GBK).
	got = BuildStoneTaggedPropsN(2, "", "石")
	goldenHex(t, got, "020002caaf0100", "StoneTaggedPropsN")
	// count=0 → nil.
	if BuildStoneTaggedPropsN(0, "", "石") != nil {
		t.Fatal("count=0 must return nil")
	}
}

func TestGolden169BSoulsValue(t *testing.T) {
	// zword 0x7f63a0: raw blob [count u32][per row: index u32, prototype
	// u32, power u32, maxSsLv u8, skillCount u8, skills...].
	got := BuildMonsterSoulsValue([]SoulVal{{Index: 1, Prototype: 2, Power: 3, MaxSsLv: 4, Skills: []uint8{5, 6}}}, "raw")
	goldenHex(t, got, "0100000001000000020000000300000004020506", "MonsterSoulsValue")
}

func TestGolden169BSkillMemoryOwnValue(t *testing.T) {
	// zword 0x7cf5a6: raw blob [rowCount u32][per row u64 LE = DataLen<<32|ID]
	// (Data bytes are NOT inlined — the row record is 8 bytes).
	got := BuildSkillMemoryOwnValue([]SkillMemRow{{ID: 1, DataLen: 2, Data: []byte{9, 8}}, {ID: 3, DataLen: 0}})
	goldenHex(t, got, "0200000001000000020000000300000000000000", "SkillMemoryOwnValue")
}

func TestGolden169BQuestFlagPropUpdate(t *testing.T) {
	// zword 0x7ef460: msgID 0xf2, body [eid u32][count u8][00 00 00 pad]
	// [u32 LE flags]. CORRECTION 2026-12-30 lane ㉓: the old golden froze
	// the pre-fix Go builder that dropped the eid prefix; ORIG prepends it
	// (protocol--BuildQuestFlagPropUpdate.c + families.csv real frames).
	got := BuildQuestFlagPropUpdate(7, []uint32{1, 2}, 0, 0)
	goldenHex(t, got, "b80100000000f200100700000002000000010000000200000000000000", "QuestFlagPropUpdate")
}

func TestGolden169BResInsertHelpers(t *testing.T) {
	// BuildResInsertItemArgsKind: raw [kind u8][payload].
	got := BuildResInsertItemArgsKind(2, []byte{0xAA})
	goldenHex(t, got, "02aa", "ResInsertItemArgsKind")
	// BuildResInsertItemArgs: raw [itemDBID u32][count u8][args].
	got = BuildResInsertItemArgs(0x1234, 2, []byte{0xAA})
	goldenHex(t, got, "3412000002aa", "ResInsertItemArgs")
	// BuildResInsertKind zword 0x7ecce3: entity method 0xbb, body
	// [eid u32][resID u32][kindArgs].
	got = BuildResInsertKind(7, 4001, []byte{0x01, 0x02}, 0, 0)
	goldenHex(t, got, "b80100000000bb000a07000000a10f0000010200000000", "ResInsertKind")
}

func TestGolden169BSecondSkillMaster(t *testing.T) {
	// tagged.go: msgID 0xf5, body [0][skillID u16][1][tlvBlob(1,blob)]
	// [2][kind][tail].
	got := BuildSecondSkillMasterTaggedProps(7, 0x21, []byte{0xBB}, 2, 3, 0, 0)
	goldenHex(t, got, "b80100000000f5000f07000000002100010101bb0202030300000000", "SecondSkillMasterTaggedProps")
}

func TestGolden169BSummonedBeastTaggedProps(t *testing.T) {
	// tagged.go: BuildAvatarPropUpdate(0x40) → msgID 0x00, body [eid]
	// [value u32][tlv records b1/blob1/b2/blob2].
	got := BuildSummonedBeastTaggedProps(7, 42, []byte{1}, []byte{2}, []byte{3}, []byte{4}, 0, 0)
	goldenHex(t, got, "b8010000000001000e070000002a0000001901021a010400000000", "SummonedBeastTaggedProps")
}

// compile-time sanity: hex import used by goldenHex lives in golden169_test.go
var _ = hex.EncodeToString