// stall_golden_test.go — G14 golden: byte-parity vs tx2_shop_wire.py
// (pytest 295 reference, item=4001 红花散 price=120). Golden hex captured
// from the Python builders on 235 (2026-12-17):
//
//	build_stall_open(0x1005, 1, page_count=2, discount=1.0)
//	build_stall_keep(0x1005, 1, 0, 12345)
//	build_stall_semi(0x1005, 1, 0, 12345, [(0,4001,7),(1,1001,1)])
//	build_stall_full(0x1005, 1, 0, 3, 4001, price=120)  [item_attr fields]
//	build_stall_retrieve(0x1005, 4001)
//	build_cash(2, 4880)
//	build_npc_dialog(0x1005, "客官，看看有什么合用的？", 2)
//	build_npc_dialog(0x1005, "hello", 2, options=[(11,"接受任務:爱护花林",0,""),(12,"完成任務:X",1,"")])
//	tx2_item_wire.build_res_insert(4001, 1, 0, 0, 2, info=...)
//	tx2_item_wire.build_res_remove(0, 0, 2)
package protocol

import (
	"encoding/hex"
	"testing"
)

func mustHex(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatalf("bad golden hex: %v", err)
	}
	return b
}

// item_attr.json 4001: name=红花散 type=4 stype=1 pr=120 rpr=30 wt=20
// lv=10 mwrap=30. GBK(红花散)=babc bba8 c9a2.
func goldenItemInfo4001(cwrap int) []byte {
	return BuildStallItemInfo(4001, []byte{0xba, 0xec, 0xbb, 0xa8, 0xc9, 0xa2}, StallItemInfo{
		Type: 4, Stype: 1, Pr: 120, Rpr: 30, Wt: 20, Lv: 10, Mwrap: 30, Cwrap: uint16(cwrap),
	})
}

func TestStallOpenGolden(t *testing.T) {
	// python: 80 000c | 05100000 0100 02 0000803f 00
	got := BuildStallOpen(0x1005, 1, 2, 1.0, nil)
	want := mustHex(t, "80000c051000000100020000803f00")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("stall_open mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestStallKeepGolden(t *testing.T) {
	// python: 81 000f | 05100000 0100 00 3930000000000000
	got := BuildStallKeep(0x1005, 1, 0, 12345)
	want := mustHex(t, "81000f051000000100003930000000000000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("stall_keep mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestStallSemiGolden(t *testing.T) {
	// python: 82 003c | 05100000 0100 00 3930000000000000
	//         5b02000000 2803000000 6900000000 69a10f0000 6907000000
	//         2803000000 6901000000 69e9030000 6901000000
	got := BuildStallSemi(0x1005, 1, 0, 12345, []StallSemiRow{
		{Pos: 0, ItemID: 4001, Cwrap: 7}, {Pos: 1, ItemID: 1001, Cwrap: 1},
	})
	want := mustHex(t, "82003c0510000001000039300000000000005b020000002803000000690000000069a10f000069070000002803000000690100000069e90300006901000000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("stall_semi mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestStallFullGolden(t *testing.T) {
	// python: 83 0028 | 05100000 0100 00 03 | 01 06 baecbba8c9a2 a10f
	//         04 01 78000000 1e000000 1400 0a 1e00 0000 0000 0000 00 00 00
	got := BuildStallFull(0x1005, 1, 0, 3, goldenItemInfo4001(0))
	want := mustHex(t, "83002805100000010000030106baecbba8c9a2a10f0401780000001e00000014000a1e0000000000000000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("stall_full mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestStallRetrieveGolden(t *testing.T) {
	// python: 84 0024 | 05100000 | 01 06 baecbba8c9a2 a10f 04 01 78000000 ...
	got := BuildStallRetrieve(0x1005, goldenItemInfo4001(0))
	want := mustHex(t, "840024051000000106baecbba8c9a2a10f0401780000001e00000014000a1e0000000000000000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("stall_retrieve mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestCashProp24Golden(t *testing.T) {
	// python build_cash(2, 4880): 58 0008 | 02000000 10130000
	got := BuildCashProp24(2, 4880)
	want := mustHex(t, "5800080200000010130000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("cash mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestNpcDialogTextGolden(t *testing.T) {
	// python build_npc_dialog(0x1005, "客官，看看有什么合用的？", 2):
	// a6 0027 | 02000000 05100000 18 <24B GBK> 00 5b00000000
	// GBK(客官，看看有什么合用的？) = bfcdb9d9a3acbfb4bfb4d3d0cab2c3b4bacfd3c3b5c4a3bf
	qGBK := []byte{0xbf, 0xcd, 0xb9, 0xd9, 0xa3, 0xac, 0xbf, 0xb4, 0xbf, 0xb4, 0xd3, 0xd0, 0xca, 0xb2, 0xc3, 0xb4, 0xba, 0xcf, 0xd3, 0xc3, 0xb5, 0xc4, 0xa3, 0xbf}
	got := BuildNpcDialog2Text(2, 0x1005, qGBK, 0, nil)
	want := mustHex(t, "a60027020000000510000018bfcdb9d9a3acbfb4bfb4d3d0cab2c3b4bacfd3c3b5c4a3bf005b00000000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("npc_dialog golden mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestNpcDialogTextOptionsGolden(t *testing.T) {
	// python build_npc_dialog(0x1005, "hello", 2,
	//   options=[(11,"接受任務:爱护花林",0,""),(12,"完成任務:X",1,"")]):
	// a6 006d | 02000000 05100000 05 68656c6c6f 00
	// 5b02000000 2804000000 690b000000 7519000000 <25B utf8> 6900000000 7500000000
	//            2804000000 690c000000 750e000000 <14B utf8> 6901000000 7500000000
	got := BuildNpcDialog2Text(2, 0x1005, []byte("hello"), 0, []NpcOption{
		{Value: 11, Text: "接受任務:爱护花林", Flag: 0},
		{Value: 12, Text: "完成任務:X", Flag: 1},
	})
	want := mustHex(t, "a6006d02000000051000000568656c6c6f005b020000002804000000690b0000007519000000e68ea5e58f97e4bbbbe58b993ae788b1e68aa4e88ab1e69e97690000000075000000002804000000690c000000750e000000e5ae8ce68890e4bbbbe58b993a5869010000007500000000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("npc_dialog options mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestResInsertRemoveGolden(t *testing.T) {
	// python tx2_item_wire.build_res_insert(4001,1,0,0,2,info):
	// ae 0027 | 02000000 00 | 01 06 baecbba8c9a2 a10f 04 01 78000000 1e000000
	//          1400 0a 1e00 0100 0000 0000 0000 00 | 00 00
	got := BuildResInsertAE(2, 0, goldenItemInfo4001(1), 0, 0)
	want := mustHex(t, "ae002702000000000106baecbba8c9a2a10f0401780000001e00000014000a1e00010000000000000000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("res_insert mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
	// python build_res_remove(0,0,2): af 0007 | 02000000 00 00 00
	got = BuildResRemoveAF(2, 0, 0, 0)
	want = mustHex(t, "af000702000000000000")
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("res_remove mismatch:\n got %s\nwant %s", hex.EncodeToString(got), hex.EncodeToString(want))
	}
}

func TestParseStallC2SShapes(t *testing.T) {
	// [mid][00][lenBE16][eid u32][args] (old-dial gap2 shape):
	// len=12 → eid(4)+args(8)
	d := []byte{0x84, 0x00, 0x00, 0x0c, 0x05, 0x10, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x00, 0x00, 0x00, 0x00}
	eid, args, ok := ParseStallC2S(0x84, d)
	if !ok || eid != 0x1005 || len(args) != 8 {
		t.Fatalf("gap2 parse: ok=%v eid=%#x args=%v", ok, eid, args)
	}
	// bare [mid][eid u32][args]
	d2 := []byte{0x80, 0x05, 0x10, 0x00, 0x00, 0xff}
	eid, args, ok = ParseStallC2S(0x80, d2)
	if !ok || eid != 0x1005 || len(args) != 1 || args[0] != 0xff {
		t.Fatalf("bare parse: ok=%v eid=%#x args=%v", ok, eid, args)
	}
}