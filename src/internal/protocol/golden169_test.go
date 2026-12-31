// golden169_test.go — T12 golden coverage for the zword protocol Build* family.
//
// Ground truth: zword decompiles of tw2106serverc v1.0.106 (tw2gate.exe),
// extract/decompiled/protocol--Build*.c. Every expected hex below was captured
// from the live Go builders (2026-12-17, wd worktree) and hand-verified
// field-by-field against the decompile body comments in builders_a.go /
// builders_b.go / tagged.go / core.go.
//
// Framing reference (core.go, recovered 0x7dd1a0/0x7dd4f2):
//
//	BuildClientInterface:      [b8 01][a5 u32 LE][msgID u8][len u16 BE][body][a6 u32 LE]
//	BuildClientInterfaceFixed: a5==0 → [00][msgID u8][body]; else [b8 01][a5][msgID][body][a6]
//	BuildEntityClientMethod:   body = [eid u32 LE][payload], framed msgID 0xffffffXX → byte XX
//	BuildEntityClientMethodSub: body = [eid u32 LE][subID u8][payload]
//	BuildAvatarPropUpdate:     msgID = propType-0x40, body = [eid u32][data]
//	BuildEntityProperty:       msgID = (propType&0x3f)|0xc0, body = [eid u32][data]
//
// Old-dial cross-refs (tx2_wire.py / tx2_shop_wire.py / tx2_item_wire.py on
// 235, pytest-verified): stall 0x80-0x85, cash 0x58, npc_dialog 0xA6,
// res_insert 0xAE / res_remove 0xAF goldens live in stall_golden_test.go.
// Framing divergences vs the old dial (mercury 0x1b8 frames vs varlen
// elements, vehicle u16+seat vs u32, createBasePlayer without account
// keyname) are zword-faithful — binary wins.
package protocol

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"strings"
	"testing"

	"tx2/internal/randprop"
)

func goldenHex(t *testing.T, got []byte, want string, what string) {
	t.Helper()
	if hex.EncodeToString(got) != want {
		t.Fatalf("%s mismatch:\n got %s\nwant %s", what, hex.EncodeToString(got), want)
	}
}

// ---------------------------------------------------------------------------
// World entry / entity methods
// ---------------------------------------------------------------------------

func TestGolden169CreateEntity(t *testing.T) {
	// zword 0x7df244: [eid u32][typeID u16][3×f32 pos][3 angle bytes
	// AngleToInt8][payload], mercury frame msgID 0x0a (ciID create_entity).
	// body = 07000000 0400 | 0000c03f(1.5) 00002040(2.5) 00006040(3.5)
	//        | 000000 (yaw/pitch/roll 0 rad → 0) | aabb ; len 0x17=23.
	got := BuildCreateEntity(7, 4, [3]float32{1.5, 2.5, 3.5}, [3]float64{0, 0, 0}, []byte{0xAA, 0xBB}, -1, 0, 0)
	goldenHex(t, got, "b801000000000a00170700000004000000c03f0000204000006040000000aabb00000000", "CreateEntity")
}

func TestGolden169UpdateEntity(t *testing.T) {
	// zword 0x7df46f: [subID u8][eid u32][payload], msgID 0x0b override 0x12.
	got := BuildUpdateEntity(7, []byte{0x01, 0x02}, 0, 0x12, 0, 0)
	goldenHex(t, got, "b801000000001200070007000000010200000000", "UpdateEntity")
}

func TestGolden169EnterAoI(t *testing.T) {
	// ORIG 0x7deaf2: fixed frame a5<=0 → default enterAIDef g_1726118 = 0x0C
	// (matches old dial tx2_wire ENTER_AOI_ID 0x0C). a5==0 must never yield
	// msgID 0 — [0x00][0x00] downlink = C0000005 crash class (pk-df05c962).
	got := BuildEnterAoI(7, 0xff, 0, 0)
	goldenHex(t, got, "000c07000000ff", "EnterAoI")
}

func TestGolden169EnterAoIOnVehicle(t *testing.T) {
	// zword 0x7debd0: [eid u32][vehicleID u16][seat u8], msgID ciID
	// enter_aoi_vehicle default 0x0e. Old dial: vehicle u32+alias u8 (0x0E).
	got := BuildEnterAoIOnVehicle(7, 9, 0xff, 0, 0)
	goldenHex(t, got, "000e070000000900ff", "EnterAoIOnVehicle")
}

func TestGolden169LeaveAoI(t *testing.T) {
	// R87 verdict: wire msgID 0x0F (glob.leaveAoIDef g_1726128). crash-491533
	// fix: ORIG 0x0F varlen stub reads BE16 bodyLen first — golden_shapes.json
	// 0x0f00 class 8..8, sample 000f000402000000 = [00][0f][len=4][eid u32le].
	// The 6B no-len form parse-dislocates the real client (C0000005@0x491533).
	got := BuildLeaveAoI(2, 0, 0)
	goldenHex(t, got, "000f000402000000", "LeaveAoI")
}

func TestGolden169LeaveAoIBatch(t *testing.T) {
	// zword 0x7dd6c4: [count u32][eid u32 ×N], msgID 0x82.
	got := BuildLeaveAoIBatch([]uint32{3, 4, 5}, -1, 0, 0)
	goldenHex(t, got, "b801000000008200100300000003000000040000000500000000000000", "LeaveAoIBatch")
}

func TestGolden169CreateBasePlayer(t *testing.T) {
	// zword 0x7dda88: [playerID u32][race u16], msgID 6.
	// Old dial m1 adds typeid u16 + account keyname (varlen framing) —
	// zword body is the 6-byte pair; binary wins.
	got := BuildCreateBasePlayer(1, 2, 0, 0)
	goldenHex(t, got, "b8010000000006000601000000020000000000", "CreateBasePlayer")
}

func TestGolden169CharacterCount(t *testing.T) {
	// zword 0x7dfe92: [count u32][sex u8][race u8][classIdx u8][nameLen u8]
	// [GBK name], msgID 0x81. GBK(劍俠)=84a68262 (real GBK via textenc).
	got := BuildCharacterCount(1, 1, 3, 4, "劍俠", 0, 0)
	goldenHex(t, got, "b8010000000081000c010000000103040484a6826200000000", "CharacterCount")
}

func TestGolden169CharacterDetail(t *testing.T) {
	// zword 0x7e0174: [charID u32][sex u8][name GBK ≤0x19][face u8]
	// [look 25B][x u16 LE][extra 10B][flag u8], msgID 0x82. len 0x32=50.
	got := BuildCharacterDetail(0x1234, 1, "劍俠", 9, [25]byte{1, 2, 3}, 0x0102, [10]byte{9, 8, 7}, 0xff, 0, 0)
	goldenHex(t, got, "b80100000000820030341200000184a682620901020300000000000000000000000000000000000000000000020109080700000000000000ff00000000", "CharacterDetail")
}

func TestGolden169CellPlayerHeaderV(t *testing.T) {
	// zword 0x7dfb73/0x800e53: [f1 u32][f2 u32][6×f32][payload] (0x20 hdr),
	// msgID 7. floats 1..6: 0000803f/00000040/00004040/00008040/0000a040/
	// 0000c040. len 0x22=34=0x20+2.
	got := BuildCellPlayerHeaderV(0x11223344, 0x55667788, [6]float32{1, 2, 3, 4, 5, 6}, []byte{0xDE, 0xAD}, 0, 0)
	goldenHex(t, got, "b8010000000007002244332211887766550000803f0000004000004040000080400000a0400000c040dead00000000", "CellPlayerHeaderV")
}

func TestGolden169SpaceData(t *testing.T) {
	// zword 0x7df82a: [spaceID u32][flags u32][w u16][h u16][tod u16]
	// [16×u32 entries][name raw], msgID 8. GBK(江南)=e6b19fe58d97. len 0x54=84.
	entries := [16]uint32{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}
	got := BuildSpaceData(9, 0, 64, 64, 12, entries, "江南", 0, 0)
	goldenHex(t, got, "b801000000000800540900000000000000400040000c000100000002000000030000000400000005000000060000000700000008000000090000000a0000000b0000000c0000000d0000000e0000000f00000010000000e6b19fe58d9700000000", "SpaceData")
}

func TestGolden169SpaceDataTod(t *testing.T) {
	// zword 0x7df980: [spaceID u32][flags u32][x u16][y u16][0 u16]
	// [tod1 f32][tod2 f32] (0x16=22B), msgID 8.
	got := BuildSpaceDataTod(9, 0, 100, 200, 0.5, 1.5, 0, 0)
	goldenHex(t, got, "b8010000000008001609000000000000006400c80000000000003f0000c03f00000000", "SpaceDataTod")
}

func TestGolden169SpaceDataRemoveEntry(t *testing.T) {
	// zword 0x7df8c6: [spaceID u32][entryID u32][0xffff u16] (10B body),
	// msgID 8.
	got := BuildSpaceDataRemoveEntry(9, 42, 0, 0)
	goldenHex(t, got, "b8010000000008000a090000002a000000ffff00000000", "SpaceDataRemoveEntry")
}

func TestGolden169ForcedPosition(t *testing.T) {
	// zword 0x7dd857/0x7feb37: fixed frame, body 36B = [eid u32][x u32]
	// [y u32][z f32][dir 3×f32][dx f32][dy f32]. a5=0 → msgID 0; server
	// passes method=-1 → ciID forcedPosition glob 0x34 (pk-9aade2be).
	// server path: a5<=0 → default forcedPosID 0x34 (a5==0 must never yield
	// msgID 0 — [0x00][0x00] downlink = C0000005 crash class, pk-df05c962);
	// Fixed frame a5=0 → [0x00][msgID][body 36B].
	got := BuildForcedPosition(7, 100, 200, 0.5, 1, 2, 3, 4, 5, 0, 0, 0)
	goldenHex(t, got, "00340700000064000000c80000000000003f0000803f0000004000004040000080400000a040", "ForcedPosition")
	// server path: key slot (ORIG param_7) 0xffffffff → b8 frame with the
	// slot verbatim; methodSel<=0 → default 0x34. Fixed frame a5!=0 →
	// [b8 01][a5 u32][msgID][body 36B][a6 u32], no len.
	got2 := BuildForcedPosition(7, 100, 200, 0.5, 1, 2, 3, 4, 5, 0xffffffffffffffff, 0, 0)
	goldenHex(t, got2, "b801ffffffff340700000064000000c80000000000003f0000803f0000004000004040000080400000a04000000000", "ForcedPosition srv")
	// methodSel=-1 (ORIG param_9) → msgID 0x34; key0 stays the bare frame.
	got3 := BuildForcedPosition(7, 100, 200, 0.5, 1, 2, 3, 4, 5, 0, 0, 0xffffffffffffffff)
	goldenHex(t, got3, "00340700000064000000c80000000000003f0000803f0000004000004040000080400000a040", "ForcedPosition methodSel")
}

func TestGolden169DetailedPosition(t *testing.T) {
	// ORIG BuildDetailedPosition@0x7feb80: body fixed 0x1c=28B
	// [eid u32][pos 3×f32][dir 3×f32] — the 12B target block is DROPPED
	// (decomp hard-bounds the slice at 0x1c; the old 40B frame with target
	// caused C0000005@0x460CB3, pk-df05c962). msgID: a5<=0 → ciID
	// detailed_position 0x33 (a5==0 must never yield msgID 0).
	got := BuildDetailedPosition(7, [3]float32{1, 2, 3}, [3]float32{0, 0, -1}, [3]float32{9, 9, 9}, 0, 0)
	goldenHex(t, got, "0033070000000000803f00000040000040400000000000000000000080bf", "DetailedPosition")
}

// ---------------------------------------------------------------------------
// Chat
// ---------------------------------------------------------------------------

func TestGolden169ChatByID(t *testing.T) {
	// zword 0x7e32d8: kind!=1 → [textLen][text][nameLen][name][chanLen]
	// [chan], channel-routed msgID (pk L4B: world=0xa3, fallback 0xa4),
	// body prefixed [eid u32].
	got := BuildChatByID(2, 7, "hello", "劍俠", "", 0, 0)
	goldenHex(t, got, "b80100000000a40010070000000568656c6c6f0484a682620000000000", "ChatByID kind2")
	got = BuildChatByID(0, 7, "world line", "劍俠", "world", 0, 0)
	goldenHex(t, got, "b80100000000a3001a070000000a776f726c64206c696e650484a6826205776f726c6400000000", "ChatByID kind0")
}

func TestGolden169ChatToView(t *testing.T) {
	// zword 0x7e2fa8: [type u8][targetID u32][textLen][text][nameLen]
	// [name]. channel "space"→type 4; msgID = channel global (pk L4B).
	got := BuildChatToView("space", 7, "hi there", "劍俠", 0, 0)
	goldenHex(t, got, "b80100000000a400170700000004070000000868692074686572650484a6826200000000", "ChatToView space")
}

func TestGolden169ChatDirect(t *testing.T) {
	// zword 0x7e26e5: [targetID u32][textLen u8][text], msgID 0x8c.
	got := BuildChatDirect(7, "pm text", 0, 0)
	goldenHex(t, got, "b801000000008c000c0700000007706d207465787400000000", "ChatDirect")
}

// ---------------------------------------------------------------------------
// Combat
// ---------------------------------------------------------------------------

func TestGolden169AttackResult(t *testing.T) {
	// zword 0x7e5893: [attackerID u32][result u8][skillID u16][targetID
	// u32][flags u8][packedShort blob][tail u8], entity method 0x83.
	got := BuildAttackResult(7, 8, 1, 0x21, 8, 0, []byte{0x0a, 0x0b}, 0, 0, 0)
	goldenHex(t, got, "b8010000000083001407000000070000000121000800000000020a0b0000000000", "AttackResult")
}

func TestGolden169SkillResult(t *testing.T) {
	// Zero-hits form is a different layout, pinned bit-level by ORIG
	// self-test R276SmokeForTest.c:204-226 (residual q84res-20261231):
	// body = [u32 targetID][u16 arg3][arg4][arg5][06 80 02 5d 71 00 2e]
	// [tail], 16B. No pcap sample (12/12 are hits frames) — body-level
	// check only, no full-frame pin; leading [00] is send-layer (NOT_RUN).
	got := BuildSkillResult(7, 2, 185, 1, 0, 0, 0, 0)
	body := got[13:13+16] // skip b8 01 00000000 84 len u16
	want := "02000000b90001000680025d71002e00"
	if hex.EncodeToString(body) != want {
		t.Fatalf("SkillResult body=%s want %s", hex.EncodeToString(body), want)
	}
}

// Wire-verified 12/12 pcap roundtrip (orig-skillresult-0x84-20261231
// SS1.2/1.3, pk-e980436e): [u32 headID][u16 skillID][f1][f2][N][pairs]
// [tail], eid = caster. Player 52B sample: eid=0x2 headID=0 skill 185
// f1=1 tail=0, single empty-damage pair (2,[],0,False,0,[],False).
func TestSkillResultHitsPlayer52BGolden(t *testing.T) {
	got := BuildSkillResultHits(0x2, 0, 185, 1, 0, []SkillHitPair{
		{TargetEID: 2},
	}, 0, 0, 0)
	// body = 00000000 b900 01 00 14 + pairs20B + 00
	wantBody := "00000000b900010014" +
		"80025d710028" + "284b025d4b00894b005d8974" + "652e" + "00"
	if hex.EncodeToString(got[13:13+30]) != wantBody {
		t.Fatalf("player 52B body=%s want %s", hex.EncodeToString(got[13:13+30]), wantBody)
	}
	if !bytes.HasPrefix(got, []byte{0xb8, 0x01}) ||
		got[6] != 0x84 || binary.BigEndian.Uint16(got[7:9]) != 0x22 ||
		binary.LittleEndian.Uint32(got[9:13]) != 0x2 {
		t.Fatalf("player 52B wrapper=%x", got[:16])
	}
}

// Monster 56B body (skill 1716, dmg=15, tail=1): eid not pinned
// per-frame in the report, so body-level only.
func TestSkillResultHitsMonster56BGolden(t *testing.T) {
	got := BuildSkillResultHits(0x00500cd1, 2, 1716, 0, 0, []SkillHitPair{
		{TargetEID: 2, Direct: []int{15}},
	}, 1, 0, 0)
	wantBody := "02000000b4060000" + "18" +
		"80025d710028" + "284b025d284b0f654b00894b005d8974" + "652e" + "01"
	if hex.EncodeToString(got[13:13+34]) != wantBody {
		t.Fatalf("monster 56B body=%s want %s", hex.EncodeToString(got[13:13+30]), wantBody)
	}
	if binary.BigEndian.Uint16(got[7:9]) != 0x26 {
		t.Fatalf("monster 56B len=%x want 26", got[7:9])
	}
}

// Pairs blob goldens straight from report SS1.3.
func TestPyPickleSkillPairsGoldenHex(t *testing.T) {
	player := PyPickleSkillPairs([]SkillHitPair{{TargetEID: 2}})
	if hex.EncodeToString(player) != "80025d710028284b025d4b00894b005d8974652e" {
		t.Fatalf("player pairs=%x", player)
	}
	monster := PyPickleSkillPairs([]SkillHitPair{{TargetEID: 2, Direct: []int{15}}})
	if hex.EncodeToString(monster) != "80025d710028284b025d284b0f654b00894b005d8974652e" {
		t.Fatalf("monster pairs=%x", monster)
	}
	if empty := PyPickleSkillPairs(nil); hex.EncodeToString(empty) != "80025d71002e" {
		t.Fatalf("empty pairs=%x", empty)
	}
}

func TestGolden169MonsterSay(t *testing.T) {
	// zword 0x7e5262: [sayID u16], entity method 0x6b (mthMonsterSay).
	got := BuildMonsterSay(7, 0x1234, 0, 0)
	goldenHex(t, got, "b801000000006b000607000000341200000000", "MonsterSay")
}

func TestGolden169OnMonsterKill(t *testing.T) {
	// [killerID u32][victimID u32], entity method sub 0x6c (g_1725b28).
	got := BuildOnMonsterKill(7, 1, 2, 0, 0)
	goldenHex(t, got, "b801000000006c000d0700000000010000000200000000000000", "OnMonsterKill")
}

func TestGolden169MonsterShowItem(t *testing.T) {
	// ORIG objdump 2026-12-22: BuildShowItemArgs @0x80f260 =
	// packedShort(@0x7eeda0) over PyPickleLootItemList(@0x80ef40);
	// BuildMonsterShowItem @0x80f2e0 = entClientMethod(config.LootShowItemMsgID
	// = 0x8b, eid, args) — msgID @0x19d6bb5 movzbl @80f315, NOT constant 0x6a.
	// pickle item: 63 "Item\nItem\n" 28 4a(id) 4a(count) 7452 7d U(name)
	// binint(value) 73 62; list: 8002 5d 28 items e 2e (no 0x71).
	items := []LootItemRef{{ID: 1, Count: 2, Props: []randprop.Prop{{Name: "us", Value: 42}}}}
	args := BuildShowItemArgs(items)
	goldenHex(t, args, "2780025d28634974656d0a4974656d0a284a010000004a0200000074527d550275734b2a7362652e", "ShowItemArgs")
	got := BuildMonsterShowItem(7, items, 0, 0)
	goldenHex(t, got, "b801000000008b002c070000002780025d28634974656d0a4974656d0a284a010000004a0200000074527d550275734b2a7362652e00000000", "MonsterShowItem")
}

func TestGolden169PackedShort4B(t *testing.T) {
	// ORIG packedShort @0x7eeda0 (objdump): len < 0xff → 1-byte length;
	// else [0xFF][u32 LE full 4 bytes]. The old bwPackedInt dropped the
	// top length byte (0xFF + 3 bytes) — frames short by 1 byte.
	data := make([]byte, 300)
	for i := range data {
		data[i] = byte(i & 0x7f)
	}
	got := packedShort(data)
	want := append([]byte{0xff, 0x2c, 0x01, 0x00, 0x00}, data...)
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("packedShort 4B form: got %d bytes, want %d", len(got), len(want))
	}
}

func TestGolden169MonsterRemoveItem(t *testing.T) {
	// zword 0x7eddb9: [slotCount u8 clamped 0xff], entity method 0x69.
	got := BuildMonsterRemoveItem(7, 3, 0, 0)
	goldenHex(t, got, "b80100000000690005070000000300000000", "MonsterRemoveItem")
}

// ---------------------------------------------------------------------------
// Entity properties / avatar pushes
// ---------------------------------------------------------------------------

func TestGolden169ExpPropUpdate(t *testing.T) {
	// zword 0x7ef920: BuildAvatarPropUpdate(propType 0x28) → msgID
	// 0x28-0x40 = 0xe8 (u8 wrap), body [eid u32][exp u32].
	got := BuildExpPropUpdate(7, 12345, 0, 0)
	goldenHex(t, got, "b80100000000e80008070000003930000000000000", "ExpPropUpdate")
}

func TestGolden169SpeedPropUpdate(t *testing.T) {
	// zword 0x7ef9c2: propType 9 → msgID 0xc9, body [eid][3][speed u16]
	// [maxSpeed u16][regen u16] (10B data).
	got := BuildSpeedPropUpdate(7, 100, 200, 3, 0, 0)
	goldenHex(t, got, "b80100000000c9000b07000000036400c800030000000000", "SpeedPropUpdate")
}

func TestGolden169CashPropUpdate(t *testing.T) {
	// zword 0x7ef722: [amount u32][currencyID u32], msgID 0xd8.
	// Old-dial varlen twin build_cash → 0x58 frame goldened in
	// stall_golden_test.go (TestCashProp24Golden).
	got := BuildCashPropUpdate(4880, 2, 0, 0)
	goldenHex(t, got, "b80100000000d80008101300000200000000000000", "CashPropUpdate")
}

func TestGolden169ShapeshiftProperty(t *testing.T) {
	// zword 0x7e04ee: BuildEntityProperty(0x2d) → msgID 0xed, body
	// [eid][2][formID u16][flags u16].
	got := BuildShapeshiftProperty(7, 0, 0, 0, 0)
	goldenHex(t, got, "b80100000000ed000907000000020000000000000000", "ShapeshiftProperty")
}

func TestGolden169RoleNameProperty(t *testing.T) {
	// zword 0x7e044c: BuildEntityProperty(0x13) → msgID 0xd3, body
	// [eid][nameLen u8][GBK name].
	got := BuildRoleNameProperty(7, "劍俠", 0, 0)
	goldenHex(t, got, "b80100000000d30009070000000484a6826200000000", "RoleNameProperty")
}

func TestGolden169ItemDurUpdate(t *testing.T) {
	// zword 0x7ebd2a + ⑱ bd-dispatch-model 2026-12-30: wire op 0xBD with
	// subID 0x06 (item_dur_update slot), body [slot u8][itemID u16]
	// [durability u16][maxDur u32] (9B). Old per-method op 0x56 retired.
	got := BuildItemDurUpdate(7, 3, 4001, 50, 100, 0, 0)
	goldenHex(t, got, "b80100000000bd000e070000000603a10f32006400000000000000", "ItemDurUpdate")
}

func TestGolden169SkillsUpdate(t *testing.T) {
	// Wire-verified 4/4 (pk L4B orig-downlink-l4-20261231 §0xEC, pkt37432,
	// ilen=41): [u32 count][u8 1][u8 1][u16 3002][u8 pct][u16 0][ps p1]
	// [ps p2][f32 ts][1e][2c][01]; NO subID byte. p1 = int list [1747],
	// p2 = empty list.
	got := BuildSkillsUpdate(2, 100, []uint32{1747}, 0, 0, 0)
	goldenHex(t, got, "b80100000000ec002902000000010000000101ba0b640000"+
		"0b80025d7100284dd306652e0680025d71002e000000001e2c0100000000", "SkillsUpdate pkt37432")
}

func TestGolden169AvatarStateAdd(t *testing.T) {
	// ⑧ real golden bd_2c (golden-session-1222 frames.json, down 9c01,
	// t=1005.052 on-wire segment bd000c 02000000 2c 0c00 00 09000000) —
	// count byte 00, payload 4B, stateID 12: ORIG 0x816960 has NO count
	// guard (rsi guard payloadLen∈{2,4}, rbx guard stateID>0); the old
	// kind/count synthetic pin modelled a call ORIG rejects (payload 1B) —
	// retired ㉙ 2026-12-30.
	got := BuildAvatarStateAdd(2, 12, 0, []byte{0x09, 0x00, 0x00, 0x00}, 0, 0, 0)
	goldenHex(t, got, "b80100000000bd000c020000002c0c00000900000000000000", "AvatarStateAdd golden1222 t=1005.052")
	// t=1255.926 second real shape: stateID 147, count 00, payload u32 600.
	got2 := BuildAvatarStateAdd(2, 147, 0, []byte{0x58, 0x02, 0x00, 0x00}, 0, 0, 0)
	goldenHex(t, got2, "b80100000000bd000c020000002c9300005802000000000000", "AvatarStateAdd golden1222 t=1255.926")
	if BuildAvatarStateAdd(7, 0x100, 1, nil, 2, 0, 0) != nil {
		t.Fatal("payload len 0 must return nil (ORIG rsi guard)")
	}
	if BuildAvatarStateAdd(7, 0x100, 0, []byte{0x09, 0x00, 0x00, 0x00}, 0, 0, 0) == nil {
		t.Fatal("count=0 must still send (golden bd_2c count=00)")
	}
	if BuildAvatarStateAdd(7, 0, 1, []byte{0x09, 0x00, 0x00, 0x00}, 0, 0, 0) != nil {
		t.Fatal("stateID=0 must return nil (ORIG rbx guard)")
	}
}

func TestGolden169AvatarUpdateRel(t *testing.T) {
	// zword 0x805a83: fixed frame method 0x13 (avupBuild call), body 12B
	// [eid u32][packed axis u32][encY>>8][round][encPR pitch][encPR roll].
	// x=1.5 y=2.5 z=3.5 → avupEncAxis/avupEncY encoding.
	got := BuildAvatarUpdateRel(7, 0, 0, -1, 1.5, 2.5, 3.5, 0, 0, 0)
	goldenHex(t, got, "0013070000000120000300000000", "AvatarUpdateRel")
}

func TestGolden169ServerTime(t *testing.T) {
	// Wire-verified (pk L4B orig-downlink-l4-20261231 §0x8C, pkt81944):
	// [eid=3][u32 base=0x6b3404cb][u32 now=0x6b341016], method 0x8C.
	got := BuildServerTime(3, 0x6b3404cb, 0x6b341016, 0, 0)
	goldenHex(t, got, "b801000000008c000c03000000cb04346b1610346b00000000", "ServerTime pkt81944")
}

func TestGolden169DispatchClient(t *testing.T) {
	// Wire op 0x8D (g_19d6b43, pk L4B orig-downlink-l4-20261231 §0x8D):
	// [u16 funcID][ps payload]; empty payload omits ps entirely.
	got := BuildDispatchClient(7, 0x77, []byte{1, 2, 3}, 0, 0)
	goldenHex(t, got, "b801000000008d000a0700000077000301020300000000", "DispatchClient")
	if empty := BuildDispatchClient(7, 0x77, nil, 0, 0); binary.BigEndian.Uint16(empty[7:9]) != 6 ||
		binary.LittleEndian.Uint32(empty[9:13]) != 7 || empty[13] != 0x77 || empty[14] != 0 {
		t.Fatalf("DispatchClient empty payload=%x", empty)
	}
}

func TestGolden169ChatChannelMsgID(t *testing.T) {
	// Wire op 0xA4 (pk L4B orig-downlink-l4-20261231 §0xA4): kind=2
	// fallback channel g_19d6b7c=0xA4; sysme=0x99; world=0xA3.
	for _, tc := range []struct {
		ch string
		id   byte
	}{
		{"", 0xa4}, {"world", 0xa3}, {"sysme", 0x99},
	} {
		got := BuildChatByID(2, 7, "hi", "gm", tc.ch, 0, 0)
		if got[6] != tc.id {
			t.Fatalf("chat chan=%q msgID=0x%02x want 0x%02x", tc.ch, got[6], tc.id)
		}
	}
}

func TestGolden169IntonateStart(t *testing.T) {
	// zword 0x7f37c1: entity method 0x80, body [skillID u32][castBar u8]
	// [unknown u8][duration u32] (11B).
	got := BuildIntonateStart(7, 0x21, 1, 0, 3000, 0, 0)
	goldenHex(t, got, "b8010000000080000e07000000210000000100b80b000000000000", "IntonateStart")
}

func TestGolden169ResInsertRemove(t *testing.T) {
	// zword 0x7ecb54/0x7ecce3 + R86 verdict: res_insert entity method
	// 0xbb body [resID u32][args]; res_remove 0xbc body [resID u32].
	// Old-dial varlen twins 0xAE/0xAF goldened in stall_golden_test.go.
	got := BuildResInsert(7, 4001, []byte{0x01}, 0, 0)
	goldenHex(t, got, "b80100000000bb000907000000a10f00000100000000", "ResInsert")
	got = BuildResRemove(7, 4001, 0, 0)
	goldenHex(t, got, "b80100000000bc000807000000a10f000000000000", "ResRemove")
}

func TestGolden169QuestFamily(t *testing.T) {
	// AcceptQuest zword 0x7eef10: entity method sub wire 0xbd (g_17255fc
	// runtime, golden-1222 idx 4687) subID 0x5d (g_1725ac0); FinishQuest
	// 0x7ef050 + ⑱ bd-dispatch-model: wire 0xBD, subID 0x5e (golden-1222
	// bd_5e t=402.259), body [questID u16][30 zeros] (32B).
	got := BuildAcceptQuest(7, 0x100, 0, 0)
	goldenHex(t, got, "b80100000000bd0025070000005d000100000000000000000000000000000000000000000000000000000000000000000000", "AcceptQuest")
	got = BuildFinishQuest(7, 0x101, 0, 0)
	goldenHex(t, got, "b80100000000bd0025070000005e010100000000000000000000000000000000000000000000000000000000000000000000", "FinishQuest")
	// ReliveQuest zword 0x7f3680 + ⑱: wire 0xBD, subID 0x30
	// (pushQiXingReliveQuest slot), body [questID u32][flag u16] (6B).
	got = BuildReliveQuest(7, 0x100, 1, 0, 0)
	goldenHex(t, got, "b80100000000bd000b070000003000010000010000000000", "ReliveQuest")
	// QuestDataUpdate zword 0x7e5472 + ⑱: wire 0xBD, subID 0x23
	// (quest_data_update slot), body [questID u16][state u16][segLen u32]
	// [packedShort PyPickleIntMap].
	got = BuildQuestDataUpdate(7, 0x100, 1, map[uint64]int64{1: 2}, 0, 0)
	goldenHex(t, got, "b80100000000bd00190700000023000101000c0000000b80027d71284b014b02752e00000000", "QuestDataUpdate")
	// AcceptQuestProbe zword 0x7ef1b3: [kind u8][questID u32][sub u16]
	// [30 zeros], method = kind.
	got = BuildAcceptQuestProbe(1, 0x100, 2, 0, 0)
	goldenHex(t, got, "b8010000000001002a00010000020100010000020000000000000000000000000000000000000000000000000000000000000000000000", "AcceptQuestProbe")
}

func TestGolden169SightAlterPos(t *testing.T) {
	// zword 0x7f2ca0: entity method sub 0x5c, body [eid u32][pos 3×f32]
	// [target 3×f32] (28B).
	got := BuildSightAlterPos(7, 1, 2, 3, 4, 5, 6, 0, 0)
	goldenHex(t, got, "b801000000005c00210700000000070000000000803f0000004000004040000080400000a0400000c04000000000", "SightAlterPos")
}

func TestGolden169ProgressBegin(t *testing.T) {
	// zword 0x7efaa0 + ⑱: wire op 0xBD, subID 0x2a (progress_begin slot),
	// body [progress f32][stage u16][total u32] (10B). Old per-method op
	// 0x6f retired; golden-1222 bd_2a t=1242.98 byte-verified below.
	got := BuildProgressBegin(7, 0.5, 1, 10, 0, 0)
	goldenHex(t, got, "b80100000000bd000f070000002a0000003f01000a00000000000000", "ProgressBegin")
}

func TestGolden169EmoteProperty(t *testing.T) {
	// zword 0x7f056e: BuildEntityProperty(0x2f) → msgID 0xef, body
	// [seg1Len u32][packedShort pickleInt(emoteID)][seg2Len u32]
	// [packedShort pickleInt(param)].
	got := BuildEmoteProperty(7, 5, 0, 0, 0)
	goldenHex(t, got, "b80100000000ef00120700000003000000024b0503000000024b0000000000", "EmoteProperty")
}

func TestGolden169MonsterProtect(t *testing.T) {
	// BuildEntityProperty 0x1b → msgID 0xdb [protectID u32];
	// 0x1c → msgID 0xdc [teamDBID u64].
	got := BuildMonsterProtectID(7, 5, 0, 0)
	goldenHex(t, got, "b80100000000db0008070000000500000000000000", "MonsterProtectID")
	got = BuildMonsterProtectTeam(7, 0xAABBCCDDEEFF0011, 0, 0)
	goldenHex(t, got, "b80100000000dc000c070000001100ffeeddccbbaa00000000", "MonsterProtectTeam")
}

func TestGolden169SummonedBeastPropUpdate(t *testing.T) {
	// propType 0x2e → msgID 0xee, body [eid][value u32].
	got := BuildSummonedBeastPropUpdate(7, 42, 0, 0)
	goldenHex(t, got, "b80100000000ee0008070000002a00000000000000", "SummonedBeastPropUpdate")
}

func TestGolden169TargetIDProp(t *testing.T) {
	// BuildEntityProperty(0x10) → msgID 0xd0, body [eid][data].
	got := BuildTargetIDProp(7, []byte{0x01}, 0, 0, 0)
	goldenHex(t, got, "b80100000000d00005070000000100000000", "TargetIDProp")
}

func TestGolden169MonsterSoulsProperty(t *testing.T) {
	// zword 0x7f64a0: BuildEntityProperty(0x2c) → msgID 0xec, body
	// [eid][souls blob].
	got := BuildMonsterSoulsProperty(7, []byte{0x01, 0x02}, 0, 0)
	goldenHex(t, got, "b80100000000ec000607000000010200000000", "MonsterSoulsProperty")
}

func TestGolden169CountersValue(t *testing.T) {
	// zword 0x7dbbe0: raw blob [u32 4][4×(u16 counter, u16 2)] — no frame.
	got := BuildCountersValue(1, 2, 3, 4)
	goldenHex(t, got, "0400000001000200020002000300020004000200", "CountersValue")
}

func TestGolden169QuestsPropUpdate(t *testing.T) {
	// msgID 0xf1; body [eid u32][u8 count][3 zero pad][u32 LE ids] -
	// golden-1222 idx 4685/4976/46995 (bodyLen = 8+4*count, eid prefixed).
	got := BuildQuestsPropUpdate(7, []uint64{1, 2}, 0, 0)
	goldenHex(t, got, "b80100000000f100100700000002000000010000000200000000000000", "QuestsPropUpdate")
}

// ---------------------------------------------------------------------------
// NPC dialog / dak auction (T13 live-proven frames)
// ---------------------------------------------------------------------------

func TestGolden169NpcDialog(t *testing.T) {
	// ORIG 0x80b4e0, wire 0xb3. golden-1222 idx 44574 (t=930.572 拜入太虛觀)
	// 逐 byte：frame [b801][key][b3][00c7][eid=2][param=0x00210060][96]
	// [GBK 150B 問題文本][flag=2][26][pickle 38B][a6slot]。flag=2 語義
	// inferred；param [u16 96][u16 33] 拆讀 inferred（decompile 寫 u32）。
	opts := []NpcOption{{Value: 1, Text: "拜师入门", Flag: 2}, {Value: 2, Text: "离开", Flag: 3}}
	question := "$P，你想拜入#cFFD700太虚观#n门下吗？#r#cEE1122需要注意的是：#n加入门派后，你将不再受到仙法保护，每次被击败都会一定损失，并且有可能受到其它玩家的攻击。"
	got := BuildNpcDialog(2, 0x00210060, question, 2, opts, 0, 0)
	goldenHex(t, got, "b80100000000b300c70200000060002100962450a3acc4e3cfebb0ddc8eb2363464644373030ccabd0e9b9db236ec3c5cfc2c2f0a3bf23722363454531313232d0e8d2aad7a2d2e2b5c4cac7a3ba236ebcd3c8ebc3c5c5c9baf3a3acc4e3bdabb2bbd4d9cadcb5bdcfc9b7a8b1a3bba4a3acc3bfb4ceb1bbbbf7b0dcb6bcbbe1d2bbb6a8cbf0caa7a3acb2a2c7d2d3d0bfc9c4dccadcb5bdc6e4cbfccde6bcd2b5c4b9a5bbf7a1a3022680025d28284b015508b0ddcaa6c8ebc3c54b02550074284b025504c0ebbfaa4b03550074652e00000000", "NpcDialog golden-1222 idx44574")
}

func TestGolden169NpcDialogShort(t *testing.T) {
	// golden-1222 idx 44692 (t=931.98「你已经是太虚观的弟子了」)：b3 短文本形，
	// blob 20B = [(2,"离开",3,"")]。
	got := BuildNpcDialog(2, 0x00210060, "你已经是太虚观的弟子了", 2,
		[]NpcOption{{Value: 2, Text: "离开", Flag: 3}}, 0, 0)
	goldenHex(t, got, "b80100000000b30035020000006000210016c4e3d2d1beadcac7ccabd0e9b9dbb5c4b5dcd7d3c1cb021480025d28284b025504c0ebbfaa4b03550074652e00000000", "NpcDialog golden-1222 idx44692")
}

func TestGolden169NpcDialog2(t *testing.T) {
	// ORIG 0x80b820, wire 0xb4. golden-1222 idx 37801 (t=859.701 傳送確認)
	// 逐 byte：body [eid=2][p1=0x0090006c][p2=22][flag=3][b0][pickle 176B
	// 5 選項]。p1/p2/flag 語義 inferred（位置/值已證）。ORIG 呼叫
	// PyPickleNpcOptions（decompile 已證），非 loot list。
	opts := []NpcOption{
		{Value: 5, Text: "太虚观", Flag: 2, Confirm: "确定要前往太虚观吗？"},
		{Value: 6, Text: "云麓仙居", Flag: 2, Confirm: "确定要前往云麓仙居吗？"},
		{Value: 7, Text: "冰心堂", Flag: 2, Confirm: "确定要前往冰心堂吗？"},
		{Value: 8, Text: "弈剑听雨阁", Flag: 2, Confirm: "确定要前往弈剑听雨阁吗？"},
		{Value: 0, Text: "离开", Flag: 3},
	}
	got := BuildNpcDialog2(2, 0x0090006c, 22, 3, opts, 0, 0)
	goldenHex(t, got, "b80100000000b400be020000006c0090001600000003b080025d28284b055506ccabd0e9b9db4b025514c8b7b6a8d2aac7b0cdf9ccabd0e9b9dbc2f0a3bf74284b065508d4c6c2b4cfc9bed34b025516c8b7b6a8d2aac7b0cdf9d4c6c2b4cfc9bed3c2f0a3bf74284b075506b1f9d0c4ccc34b025514c8b7b6a8d2aac7b0cdf9b1f9d0c4ccc3c2f0a3bf74284b08550adec4bda3ccfdd3eab8f34b025518c8b7b6a8d2aac7b0cdf9dec4bda3ccfdd3eab8f3c2f0a3bf74284b005504c0ebbfaa4b03550074652e00000000", "NpcDialog2 golden-1222 idx37801")
}

func TestGolden169NpcDialogEdges(t *testing.T) {
	// Edge 1：空文本 → [00]；empty opts → blob \x80\x02]\x2e（golden 無空
	// opts 對白樣本，此形沿 loot-list 的 EMPTY_LIST 前例）。
	got := BuildNpcDialog(7, 1, "", 2, nil, 0, 0)
	// body = [eid=7][param=1][len 00][flag 02][bloblen 04][80025d2e] = 15B
	goldenHex(t, got, "b80100000000b3000f070000000100000000020480025d2e00000000", "NpcDialog empty-text")
	// Edge 2：超長文本 cap 0xff — 300 個 'a'（GBK 1B/字）→ len byte = ff。
	long := strings.Repeat("a", 300)
	got = BuildNpcDialog(7, 1, long, 2, nil, 0, 0)
	// out = 9(header) + body[4 eid + 4 param + 1 len + 0xff text + 1 flag
	// + 1 bloblen + 5 blob] + 4(trailing) = 283
	if len(got) != 283 {
		t.Fatalf("cap 0xff: out len=%d, want 283", len(got))
	}
	if got[17] != 0xff {
		t.Fatalf("cap 0xff: text len byte=%02x, want ff", got[17])
	}
}

func TestGolden169DakStationOffer(t *testing.T) {
	// T13 live-proven 0x65 frame (probe_dak 19/19). entClientMethod 0x65,
	// body [income f32][packedShort PyPickleDakBidInfo].
	// pickle: 8002 7d71 28 4b00(slot) 4b01(status) 5504 84a68262(name GBK)
	//         4b78(money 120) 752e
	got := BuildDakStationOffer(3, 120.0, &DakBidRow{Slot: 0, Status: 1, Name: "劍俠", Money: 120}, 2, 0)
	goldenHex(t, got, "b8010000000065001d00000000030000f0421380027d71284b004b01550484a682624b78752e00000000", "DakStationOffer")
}

func TestGolden169DakStationMap(t *testing.T) {
	// entClientMethod sub 0x64 (methodID≥0), body [packedShort mapData];
	// nil map → seg [00].
	got := BuildDakStationMap(7, nil, 0x64, 2, 0)
	goldenHex(t, got, "b8010000000064000607000000000000000000", "DakStationMap")
}

func TestGolden169DakStationPrice(t *testing.T) {
	// zword 0x7eb6d8: entClientMethod 0x66, body [price f32][a u8][b u8]
	// [packedShort PyPickleIntMap].
	got := BuildDakStationPrice(3, 120.0, 0, 0, map[uint64]int64{0: 120}, 2, 0)
	goldenHex(t, got, "b8010000000066001700000000030000f04200000b80027d71284b004b78752e00000000", "DakStationPrice")
}

func TestGolden169DakStationCorpus(t *testing.T) {
	// zword 0x7ebb28: entClientMethod 0x62, body [a u8][b u8]
	// [packedShort PyPickleIntMap].
	got := BuildDakStationCorpus(3, 0, 0, map[uint64]int64{0: 120}, 2, 0)
	goldenHex(t, got, "b80100000000620013000000000300000b80027d71284b004b78752e00000000", "DakStationCorpus")
}

func TestGolden169DakStationIncome(t *testing.T) {
	// entClientMethod 0x63, body [income f32][packedShort
	// PyPickleDakIncomeInfo]. pickle: 8002 5d71 28 28 4b01(days) 4b02
	// (interval) 4b78(income) 4b00(outset) 742e 752e
	got := BuildDakStationIncome(3, 120.0, &DakIncomeEntry{Days: 1, Interval: 2, Income: 120, Outset: 0}, 2, 0)
	goldenHex(t, got, "b8010000000063001c00000000030000f0421280025d7128284b014b024b784b00742e752e00000000", "DakStationIncome")
}

// ---------------------------------------------------------------------------
// Stone / boat / tagged props / avatar misc
// ---------------------------------------------------------------------------

func TestGolden169StoneQuery(t *testing.T) {
	// zword 0x7f6ba4: methodID=-1 → BuildEntityClientMethod(0x68&0xff=0x68?
	// no: uint32(methodID&0xff) with methodID=-1 → 0xff), body [flag u8]
	// [stoneID u32][3×f32 pos] (16B).
	got := BuildStoneQuery(7, 1, 4001, [3]float32{1, 2, 3}, -1, 0, 0)
	goldenHex(t, got, "b80100000000ff00150700000001a10f00000000803f000000400000404000000000", "StoneQuery")
	// methodID≥0 → sub variant with that method: body [eid u32][subID u8]
	// [flag][stoneID][3×f32] = 22B → len 0x16.
	got = BuildStoneQuery(7, 1, 4001, [3]float32{1, 2, 3}, 0x68, 0, 0)
	goldenHex(t, got, "b80100000000680016070000000001a10f00000000803f000000400000404000000000", "StoneQuery sub")
}

func TestGolden169StoneBound(t *testing.T) {
	// entity method 0x67, body [stoneID u32].
	got := BuildStoneBound(7, 4001, 0, 0)
	goldenHex(t, got, "b8010000000067000807000000a10f000000000000", "StoneBound")
}

func TestGolden169TaggedAvatarProps(t *testing.T) {
	// BuildAvatarPropUpdate(0x40) → msgID 0x00, body [eid][tlv16(0,level)]
	// [tlvBlob(1,props)]: 0002 1e00 | 0102 0102.
	got := BuildTaggedAvatarProps(7, 30, []byte{0x01, 0x02}, 0, 0)
	goldenHex(t, got, "b8010000000000000c0700000000021e000102010200000000", "TaggedAvatarProps")
}

func TestGolden169BoatStationMap(t *testing.T) {
	// zword 0x7e51cb: methodID=-1 → entity method 0xff, body [flag u8]
	// [packedShort stations].
	got := BuildBoatStationMap(7, 1, []byte{0xAA}, -1, 0, 0)
	goldenHex(t, got, "b80100000000ff0007070000000101aa00000000", "BoatStationMap")
}

func TestGolden169AvatarCoolDownSummon(t *testing.T) {
	// AvatarItemCoolDown + ⑱ CORRECTION-2: wire op 0xBD, subID 0x07, body
	// 4B [u16 LE itemID][u16 LE 0] — pcap bd_07 values 4015-4053 are the
	// item-id band; the old [slot u8][u32 ms] 5B form is retired.
	got := BuildAvatarItemCoolDown(7, 4020, 0, 0)
	goldenHex(t, got, "b80100000000bd00090700000007b40f000000000000", "AvatarItemCoolDown")
	// KoboldSummon/MammonSummon + ⑱: 0xBD/sub 0x14 / 0x15 with ZERO payload
	// (config.init g_19d7050/g_19d7060); old 0x57/0x58 [u32 summonID] forms
	// retired.
	got = BuildAvatarKoboldSummon(7, 0, 0)
	goldenHex(t, got, "b80100000000bd0005070000001400000000", "AvatarKoboldSummon")
	got = BuildAvatarMammonSummon(7, 0, 0)
	goldenHex(t, got, "b80100000000bd0005070000001500000000", "AvatarMammonSummon")
	// OrderCoolDown/OrderWarmUp + ⑱: 0xBD/sub 0x2e / 0x2f (old 0x6d/0x6e
	// per-method ops retired; bodies unchanged).
	got = BuildAvatarOrderCoolDown(7, 5, 5000, 0, 0)
	goldenHex(t, got, "b80100000000bd000d070000002e050000008813000000000000", "AvatarOrderCoolDown")
	got = BuildAvatarOrderWarmUp(7, 5, 1, 2, 0, 0)
	goldenHex(t, got, "b80100000000bd000b070000002f05000000010200000000", "AvatarOrderWarmUp")
	// StoneWhere + ⑱: 0xBD/sub 0x0e (old 0x60 retired), body = where blob.
	got = BuildAvatarStoneWhere(7, []byte{0xAB}, 0, 0)
	goldenHex(t, got, "b80100000000bd0006070000000eab00000000", "AvatarStoneWhere")
}

func TestGolden169TaggedPropsFamily(t *testing.T) {
	// DakTaggedPropsN: BuildEntityProperty(0x33) → msgID 0xf3, body
	// [tag][price u16][0][extra u16][1][tlvBlob(1,blob)][2][0] (records≥3).
	got := BuildDakTaggedPropsN(7, 1, 120, 0, []byte{0xAA}, 3, 0, 0)
	goldenHex(t, got, "b80100000000f3001007000000017800000000010101aa020000000000", "DakTaggedPropsN")
	// SkillMasterTaggedProps: msgID 0xf4, body [0][skillID u16][1]
	// [tlvBlob(1,blob)][2][kind].
	got = BuildSkillMasterTaggedProps(7, 0x21, []byte{0xBB}, 2, 0, 0)
	goldenHex(t, got, "b80100000000f4000d07000000002100010101bb020200000000", "SkillMasterTaggedProps")
	// SystemTraderTaggedProps: msgID 0xf6, body [0][price u16][1]
	// [tlvBlob(1,blob)].
	got = BuildSystemTraderTaggedProps(7, 120, []byte{0xCC}, 0, 0)
	goldenHex(t, got, "b80100000000f6000b07000000000278000101cc00000000", "SystemTraderTaggedProps")
	// StallSemiArgs: msgID 0xfa, body [kind][price u16][1][tlvBlob(1,blob)].
	got = BuildStallSemiArgs(7, 1, 120, []byte{0xDD}, 0, 0)
	goldenHex(t, got, "b80100000000fa000a070000000178000101dd00000000", "StallSemiArgs")
	// QuestNpcTaggedPropsEx: msgID 0xf7, body [rowLen u8 per row blob].
	got = BuildQuestNpcTaggedPropsEx(7, [][]byte{{1}, {2}}, 0, 0)
	goldenHex(t, got, "b80100000000f7000a0700000001010102010200000000", "QuestNpcTaggedPropsEx")
	// MonsterTaggedPropsFull: msgID 0xf8, body = the ORIG golden 蜜蜂屍 TLV
	// (ChanAvRunMonsterTaggedFull 蜜蜂 golden), entityID 7 envelope.
	got = BuildMonsterTaggedPropsFull(7, 2, 140, 0, 120, 10021, 3178, "蜜蜂", "")
	goldenHex(t, got, "b80100000000f8002607000000090102038c000000132527146a0c1501168c00000017780000001804c3dbb7e4190000000000", "MonsterTaggedPropsFull")
}

// golden1222Wire compares a builder frame against the captured 9c01 wire
// frame: chanWrapB801 maps builder[6:len-4] to wire[6:len-9] (msgID byte,
// u16 BE bodyLen, body - head key/trailer are transport).
func golden1222Wire(t *testing.T, got []byte, wireHex, name string) {
	t.Helper()
	wire, err := hex.DecodeString(wireHex)
	if err != nil {
		t.Fatalf("%s: golden hex: %v", name, err)
	}
	g := hex.EncodeToString(got[6 : len(got)-4])
	w := hex.EncodeToString(wire[6 : len(wire)-9])
	if g != w {
		t.Fatalf("%s: builder[6:] = %s, want wire[6:] = %s", name, g, w)
	}
}

func TestGolden1222QuestAcceptDownlink(t *testing.T) {
	// golden-1222 quest-1301 accept downlink, t=397.885 (frames.json):
	// idx 4685 0xf1 30B quest-list push, then idx 4687 0xbd 55B accept ack.
	// Byte-level: builder frames must reproduce the wire payload fields.
	const key = uint64(0x8a3dba85) // wire key slot ba853d8a LE
	golden1222Wire(t, BuildQuestsPropUpdate(2, []uint64{1301}, key, key),
		"9c01ba853d8af1000c0200000001000000150500006c0500009602000001",
		"QuestsPropUpdate idx4685")
	golden1222Wire(t, BuildAcceptQuest(2, 1301, key, key),
		"9c01ba853d8abd0025020000005d15050000000000000000000000000000000000000000000000000000000000006d0500009602000001",
		"AcceptQuest idx4687")
}

// TestGolden1222AvatarFamilyByteLevel — ⑱ bd-dispatch-model 2026-12-30:
// real golden-1222 downlink 0xBD frames (frames.json, eid=2, key
// ba853d8a) byte-verify the corrected (0xBD, subID) builders:
//   - bd_06 item_dur_update  t=466.041  [slot 05][82 00][82 00][3e 00 00 00]
//   - bd_2a progress_begin   t=1242.98  [f32 3.0][stage 1][total 0]
//   - bd_5e finish_quest     t=402.259  [qid 1301][30×00]
func TestGolden1222AvatarFamilyByteLevel(t *testing.T) {
	const key = uint64(0x8a3dba85)
	golden1222Wire(t, BuildItemDurUpdate(2, 5, 130, 130, 62, key, key),
		"9c01ba853d8abd000e020000000605820082003e0000006c0900005706000001",
		"ItemDurUpdate golden bd_06")
	golden1222Wire(t, BuildProgressBegin(2, 3.0, 1, 0, key, key),
		"9c01ba853d8abd000f020000002a00004040010000000000604b00006934000001",
		"ProgressBegin golden bd_2a")
	golden1222Wire(t, BuildFinishQuest(2, 1301, key, key),
		"9c01ba853d8abd0025020000005e1505000000000000000000000000000000000000000000000000000000000000ba050000da02000001",
		"FinishQuest golden bd_5e")
}
