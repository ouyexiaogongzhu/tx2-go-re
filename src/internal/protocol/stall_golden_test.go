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
	// python: 82 002c | 05100000 0100 00 3930000000000000
	//         1c 80025d710028 4b00 4da10f 4b07 87 7101 4b01 4de903 4b01 87 7102 65 2e
	// (cPickle proto2, ORIG form per orig-gap-shop-20261231 D1; loopcap2 #8158)
	got := BuildStallSemi(0x1005, 1, 0, 12345, []StallSemiRow{
		{Pos: 0, ItemID: 4001, Cwrap: 7}, {Pos: 1, ItemID: 1001, Cwrap: 1},
	})
	want := mustHex(t, "82002c0510000001000039300000000000001c80025d7100284b004da10f4b078771014b014de9034b01877102652e")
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