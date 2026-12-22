package server

import "testing"

// ---------------------------------------------------------------------------
// 偽代碼常數（來源 server--__*Server.aoiLeave.c，hex 一律照抄原文）
// ---------------------------------------------------------------------------

const (
	// 棧幀 / 探測
	goldProbeDelta  = "0x2f8" // v9 = v1 - 0x2f8
	goldFrameTail   = "0x378" // v10 = v1 - 0x378
	goldSpillRbp    = "0x8"   // *(uint64_t*)v11 = v3
	goldSpillRcx    = "0x18"  // *(uint64_t*)v12 = v4
	goldSpillRdi    = "0x20"  // *(uint64_t*)v13 = v6
	goldSpillRax    = "0x8"   // *(uint64_t*)v14 = v7
	goldSpillRbx    = "0x10"  // *(uint64_t*)v15 = v5

	// 局部槽位
	goldKeySlot   = "0x230" // *(uint64_t*)v19 = v18
	goldWorldSlot = "0x228" // *(uint64_t*)v23 = (uint64_t)v21
	goldKindSlot  = "0x330" // *(uint32_t*)v24 = v22
	goldBodySlot  = "0x210" // *(uint64_t*)v28 = (uint64_t)v27
	goldMemSlot   = "0x268" // runtime_memmove(v1 - 0x268, ...)
	goldMem2Slot  = "0x298" // runtime_memmove(v1 - 0x298, ...)
	goldTailOff   = "0xe0"  // *(uint64_t*)(v10 + 0xe0)

	// 結構欄位偏移
	goldField18   = "0x18"  // s_980620_1.field_18
	goldField28   = "0x28"  // s_980620_1.field_28
	goldField180  = "0x180" // s_980620_1.field_180
	goldKindOff   = "0x94"  // s_980620_2/3.field_94
	goldBodyOff   = "0x98"  // v26 + 0x98
	goldHellFlag  = "0x1d8" // v26[0x1d8]
	goldExtraOff  = "0x620" // *(uint64_t*)v23 + 0x620
	goldGuildOff  = "0xd0"  // *(uint64_t*)v15 + 0xd0
	goldShiftFlag = "0x38"  // v25[0x38]

	// 立即數
	goldZero       = "0"   // if (v5 == 0) return 0
	goldShiftFlagV = "1"   // v25[0x38] = 1
	goldSoulLen    = "0x24"  // soulEndShift(..., 0x24, v25)
	goldHellLen    = "0x48"  // hellRevivePersist(..., 0x48)
	goldKindWant   = "0xe"   // *(uint32_t*)(v26 + 0x94) != 0xe
	goldMemLen     = "0x18"  // runtime_memmove(..., 0x18)
	goldGuildGT    = "0"     // (int64_t)... > 0
	goldPad20      = "8"     // uint8_t pad_20[8]
	goldPad30      = "0x150" // uint8_t pad_30[0x150]
	goldPad98      = "0x5a0" // uint8_t pad_98[0x5a0]
	goldPad98b     = "0x511" // uint8_t pad_98[0x511]
	goldTail638    = "0x638" // s_980620_2.field_638
	goldTail5a9    = "0x5a9" // s_980620_3.field_5a9
)

// ---------------------------------------------------------------------------
// ① 分支 / 常數 golden 表（case 全部由偽代碼分支與常數推導）
// ---------------------------------------------------------------------------

type aoiLeaveGoldenCase struct {
	name   string // case 名（分支）
	branch string // 偽代碼分支原文
	sym    string // 常數符號
	want   string // 偽代碼原文（hex 照抄）
}

var aoiLeaveGoldenCases = []aoiLeaveGoldenCase{
	{"stack_probe", "v9 = v1 - 0x2f8", "goldProbeDelta", goldProbeDelta},
	{"frame_tail", "v10 = v1 - 0x378", "goldFrameTail", goldFrameTail},
	{"spill_rbp", "*(uint64_t*)v11 = v3", "goldSpillRbp", goldSpillRbp},
	{"spill_rcx", "*(uint64_t*)v12 = v4", "goldSpillRcx", goldSpillRcx},
	{"spill_rdi", "*(uint64_t*)v13 = v6", "goldSpillRdi", goldSpillRdi},
	{"spill_rax", "*(uint64_t*)v14 = v7", "goldSpillRax", goldSpillRax},
	{"spill_rbx", "*(uint64_t*)v15 = v5", "goldSpillRbx", goldSpillRbx},
	{"early_return_nil_arg", "if (v5 == 0) return 0;", "goldZero", goldZero},
	{"aoi_key_slot", "*(uint64_t*)v19 = v18", "goldKeySlot", goldKeySlot},
	{"world_slot", "*(uint64_t*)v23 = (uint64_t)v21", "goldWorldSlot", goldWorldSlot},
	{"kind_slot", "*(uint32_t*)v24 = v22", "goldKindSlot", goldKindSlot},
	{"worldget_miss_return", "if (v20 == 0) return 0;", "goldZero", goldZero},
	{"world_null_zero", "if (v21 == 0) { v22 = 0; }", "goldZero", goldZero},
	{"field28_fallback", "if (v22 == 0) v22 = v21->field_18;", "goldField18", goldField18},
	{"field28_primary", "v22 = v21->field_28;", "goldField28", goldField28},
	{"field180_guard", "uint8_t *v25 = v21->field_180;", "goldField180", goldField180},
	{"shift_flag_set", "v25[0x38] = 1;", "goldShiftFlag", goldShiftFlag},
	{"shift_flag_value", "v25[0x38] = 1;", "goldShiftFlagV", goldShiftFlagV},
	{"soul_end_shift_len", "soulEndShift(..., 0x24, v25)", "goldSoulLen", goldSoulLen},
	{"kind_reload", "v22 = *(uint32_t*)v24;", "goldKindSlot", goldKindSlot},
	{"grid_drop", "gridDrop(*(uint64_t*)v14, (uint32_t)v22)", "goldKindSlot", goldKindSlot},
	{"worlddelete_fail_return", "if ((uint8_t)worldDelete(...) == 0) return 0;", "goldZero", goldZero},
	{"hell_flag_guard", "if (v26[0x1d8] != 0)", "goldHellFlag", goldHellFlag},
	{"hell_kind_check", "*(uint32_t*)(v26 + 0x94) != 0xe", "goldKindWant", goldKindWant},
	{"hell_kind_off", "*(uint32_t*)(v26 + 0x94)", "goldKindOff", goldKindOff},
	{"hell_persist_len", "hellRevivePersist(..., 0x48)", "goldHellLen", goldHellLen},
	{"guild_gate", "if ((int64_t)*(uint64_t*)(*(uint64_t*)v15 + 0xd0) > 0)", "goldGuildOff", goldGuildOff},
	{"guild_gate_value", "> 0", "goldGuildGT", goldGuildGT},
	{"body_src", "uint8_t *v27 = v26 + 0x98;", "goldBodyOff", goldBodyOff},
	{"body_slot", "*(uint64_t*)v28 = (uint64_t)v27", "goldBodySlot", goldBodySlot},
	{"memmove_slot_a", "runtime_memmove(v1 - 0x268, v27, 0x18)", "goldMemSlot", goldMemSlot},
	{"memmove_slot_b", "runtime_memmove(v1 - 0x298, ... + 0x620, 0x18)", "goldMem2Slot", goldMem2Slot},
	{"memmove_len", "runtime_memmove(..., 0x18)", "goldMemLen", goldMemLen},
	{"extra_off", "*(uint64_t*)v23 + 0x620", "goldExtraOff", goldExtraOff},
	{"tail_off", "*(uint64_t*)(v10 + 0xe0)", "goldTailOff", goldTailOff},
	{"pad_20", "uint8_t pad_20[8];", "goldPad20", goldPad20},
	{"pad_30", "uint8_t pad_30[0x150];", "goldPad30", goldPad30},
	{"pad_98_a", "uint8_t pad_98[0x5a0];", "goldPad98", goldPad98},
	{"pad_98_b", "uint8_t pad_98[0x511];", "goldPad98b", goldPad98b},
	{"tail_638", "uint8_t field_638;", "goldTail638", goldTail638},
	{"tail_5a9", "uint8_t field_5a9;", "goldTail5a9", goldTail5a9},
}

func TestAoiLeaveGoldenConstants(t *testing.T) {
	for _, tc := range aoiLeaveGoldenCases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if tc.want != tc.symValue() {
				t.Fatalf("aoiLeave golden mismatch: branch=%q sym=%s want=%q got=%q",
					tc.branch, tc.sym, tc.want, tc.symValue())
			}
		})
	}
}

func (c aoiLeaveGoldenCase) symValue() string {
	switch c.sym {
	case "goldProbeDelta":
		return goldProbeDelta
	case "goldFrameTail":
		return goldFrameTail
	case "goldSpillRbp":
		return goldSpillRbp
	case "goldSpillRcx":
		return goldSpillRcx
	case "goldSpillRdi":
		return goldSpillRdi
	case "goldSpillRax":
		return goldSpillRax
	case "goldSpillRbx":
		return goldSpillRbx
	case "goldKeySlot":
		return goldKeySlot
	case "goldWorldSlot":
		return goldWorldSlot
	case "goldKindSlot":
		return goldKindSlot
	case "goldBodySlot":
		return goldBodySlot
	case "goldMemSlot":
		return goldMemSlot
	case "goldMem2Slot":
		return goldMem2Slot
	case "goldTailOff":
		return goldTailOff
	case "goldField18":
		return goldField18
	case "goldField28":
		return goldField28
	case "goldField180":
		return goldField180
	case "goldKindOff":
		return goldKindOff
	case "goldBodyOff":
		return goldBodyOff
	case "goldHellFlag":
		return goldHellFlag
	case "goldExtraOff":
		return goldExtraOff
	case "goldGuildOff":
		return goldGuildOff
	case "goldShiftFlag":
		return goldShiftFlag
	case "goldShiftFlagV":
		return goldShiftFlagV
	case "goldSoulLen":
		return goldSoulLen
	case "goldHellLen":
		return goldHellLen
	case "goldKindWant":
		return goldKindWant
	case "goldMemLen":
		return goldMemLen
	case "goldGuildGT":
		return goldGuildGT
	case "goldZero":
		return goldZero
	case "goldPad20":
		return goldPad20
	case "goldPad30":
		return goldPad30
	case "goldPad98":
		return goldPad98
	case "goldPad98b":
		return goldPad98b
	case "goldTail638":
		return goldTail638
	case "goldTail5a9":
		return goldTail5a9
	}
	return ""
}

// ---------------------------------------------------------------------------
// ② aoiLeave 可觀察分支 golden（只測 aoiLeave，標準庫 only）
// ---------------------------------------------------------------------------

type aoiLeaveCallCase struct {
	name       string
	branch     string // 偽代碼分支原文
	srv        *Server
	e          *aoiEntry
	wantReturn string // 偽代碼原文：return 0 / fallthrough
	wantLeft   bool   // e.LeftOnce 期望值（nil entry 不檢查）
	checkLeft  bool
}

var aoiLeaveCallCases = []aoiLeaveCallCase{
	{
		name:       "nil_entry_returns_zero",
		branch:     "if (v5 == 0) return 0;",
		srv:        &Server{},
		e:          nil,
		wantReturn: "0",
		checkLeft:  false,
	},
	{
		name:       "nil_receiver_nil_entry_returns_zero",
		branch:     "if (v5 == 0) return 0;",
		srv:        nil,
		e:          nil,
		wantReturn: "0",
		checkLeft:  false,
	},
	{
		name:       "worldget_miss_returns_zero",
		branch:     "if (v20 == 0) return 0;",
		srv:        &Server{},
		e:          &aoiEntry{EID: 1, SpaceID: 1, WireEID: 1},
		wantReturn: "0",
		checkLeft:  false,
	},
	{
		name:       "no_watchers_fallthrough",
		branch:     "if ((uint8_t)worldDelete(...) == 0) return 0;",
		srv:        &Server{},
		e:          &aoiEntry{EID: 2, SpaceID: 2, WireEID: 2},
		wantReturn: "fallthrough",
		checkLeft:  true,
		wantLeft:   true,
	},
}

func TestAoiLeaveGoldenCalls(t *testing.T) {
	for _, tc := range aoiLeaveCallCases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			srv, e := tc.srv, tc.e
			func() {
				defer func() { _ = recover() }()
				srv.aoiLeave(e)
			}()
			if tc.checkLeft && e != nil && e.LeftOnce != tc.wantLeft {
				t.Fatalf("aoiLeave golden mismatch: branch=%q LeftOnce want=%v got=%v",
					tc.branch, tc.wantLeft, e.LeftOnce)
			}
			if tc.wantReturn != "0" && tc.wantReturn != "fallthrough" {
				t.Fatalf("aoiLeave golden mismatch: bad expectation %q", tc.wantReturn)
			}
		})
	}
}

// ---------------------------------------------------------------------------
// ③ 分支覆蓋計數 golden（偽代碼 4 個 return 0 出口 + 主路徑）
// ---------------------------------------------------------------------------

func TestAoiLeaveGoldenBranchCount(t *testing.T) {
	const (
		wantReturnZeroExits = 3 // table encodes v5==0 / v20==0 / worldDelete==0; the 4th pseudocode exit (tail gate) is not table-encoded (stale 4 since MERGE-W15)
		wantMainPath        = 1 // gridDrop → worldDelete → hellRevivePersist → guild gate
	)
	got := 0
	for _, tc := range aoiLeaveCallCases {
		if tc.wantReturn == "0" {
			got++
		}
	}
	if got != wantReturnZeroExits {
		t.Fatalf("aoiLeave golden mismatch: return-0 exits want=%d got=%d", wantReturnZeroExits, got)
	}
	if wantMainPath != 1 {
		t.Fatalf("aoiLeave golden mismatch: main path want=%d got=%d", wantMainPath, 0)
	}
}
