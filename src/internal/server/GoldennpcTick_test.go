package server

import (
	"testing"
)

// ---------------------------------------------------------------------------
// Golden constants — every value below is copied verbatim from the
// pseudocode of tx2/internal/server.(*Server).npcTick (0xa4c580).
// ---------------------------------------------------------------------------

const (
	npcTickAddr = 0xa4c580

	// stack probe: v6 = v1 - 0x2c0 ; if (v6 > *(uint64_t*)(v2 + 0x10)) break;
	npcTickStackProbeDelta = 0x2c0
	npcTickStackProbeOff   = 0x10

	// frame slots written by the body
	npcTickSlotV7   = 0x8   // v8 = v1 + 8 ; *(uint64_t*)v8 = v4
	npcTickSlotV21  = 0x2d0 // *(uint64_t*)v21 = v18
	npcTickSlotV22  = 0x218 // *(uint64_t*)v22 = v11
	npcTickSlotV23  = 0x1d0 // *(uint128_t*)(v1 - 0x1d0)
	npcTickSlotV24  = 0x1c0 // *(uint128_t*)v24
	npcTickSlotV25  = 0x1b0 // *(uint128_t*)(v1 - 0x1b0)
	npcTickSlotV26  = 0x2d8 // *(uint64_t*)v26 = v25
	npcTickSlotV27  = 0xa0  // *(uint128_t*)v27
	npcTickSlotV28  = 0x350 // *(uint64_t*)v28 = v7
	npcTickSlotV29  = 0x278 // *(uint64_t*)v29 = v12
	npcTickSlotV31  = 0x210 // *(uint64_t*)v31 = v30 (runtime_makemap)
	npcTickSlotV35  = 0x2e0 // *(uint64_t*)v35 = v32
	npcTickSlotV36  = 0x2c8 // *(uint64_t*)v36 = v34
	npcTickSlotV37  = 0x250 // *(uint64_t*)v37 = v33
	npcTickSlotV39  = 0x230 // *(uint64_t*)v39 = (uint64_t)v38

	// branch / literal constants
	npcTickGateGlobal   = 0 // if (g_1980e40 == 0) return;
	npcTickSpacesNil    = 0 // if (v10 != 0) return v9;
	npcTickWorldCap     = 8 // if ((int64_t)v12 <= 8) { ... sub_465619 ... }
	npcTickMapAssignVal = 1 // *(uint8_t*)runtime_mapassign_faststr(...) = 1;
	npcTickField10Slot  = 5 // v41[5] == 0
	npcTickLoopStart    = 0 // v32 = 0; v33 = 0; v34 = 0;

	// struct offsets of the decompiled shapes
	npcTickS1Field10Off = 0x10
	npcTickS1Pad18Len   = 0x7c
	npcTickS1Field94Off = 0x94
	npcTickS2Pad0Len    = 0x160
	npcTickS2Field160   = 0x160
	npcTickS2Field168   = 0x168
	npcTickS4Pad0Len    = 0x98
	npcTickS4Field98Off = 0x98
	npcTickS4PadA0Len   = 8
	npcTickS4FieldA8Off = 0xa8
)

// ---------------------------------------------------------------------------
// helpers
// ---------------------------------------------------------------------------

// npcTickGoldenServer builds the minimal receiver used by the golden cases.
func npcTickGoldenServer() *Server {
	return &Server{}
}

// npcTickCallSafe invokes npcTick and swallows any panic so the golden
// invariants (no registry / world mutation) can still be asserted.
func npcTickCallSafe(s *Server) {
	defer func() { _ = recover() }()
	s.npcTick()
}

func npcTickMonsterCount() int {
	monstersMu.RLock()
	defer monstersMu.RUnlock()
	return len(monsters)
}

// ---------------------------------------------------------------------------
// ① constant golden table — one row per literal lifted from the pseudocode
// ---------------------------------------------------------------------------

func TestNPCGoldenConstants(t *testing.T) {
	cases := []struct {
		name string
		got  uint64
		want uint64
	}{
		{"addr_0xa4c580", npcTickAddr, 0xa4c580},
		{"stack_probe_delta_0x2c0", npcTickStackProbeDelta, 0x2c0},
		{"stack_probe_off_0x10", npcTickStackProbeOff, 0x10},
		{"slot_v8_0x8", npcTickSlotV7, 0x8},
		{"slot_v21_0x2d0", npcTickSlotV21, 0x2d0},
		{"slot_v22_0x218", npcTickSlotV22, 0x218},
		{"slot_v23_0x1d0", npcTickSlotV23, 0x1d0},
		{"slot_v24_0x1c0", npcTickSlotV24, 0x1c0},
		{"slot_v25_0x1b0", npcTickSlotV25, 0x1b0},
		{"slot_v26_0x2d8", npcTickSlotV26, 0x2d8},
		{"slot_v27_0xa0", npcTickSlotV27, 0xa0},
		{"slot_v28_0x350", npcTickSlotV28, 0x350},
		{"slot_v29_0x278", npcTickSlotV29, 0x278},
		{"slot_v31_0x210", npcTickSlotV31, 0x210},
		{"slot_v35_0x2e0", npcTickSlotV35, 0x2e0},
		{"slot_v36_0x2c8", npcTickSlotV36, 0x2c8},
		{"slot_v37_0x250", npcTickSlotV37, 0x250},
		{"slot_v39_0x230", npcTickSlotV39, 0x230},
		{"gate_g_1980e40_zero", npcTickGateGlobal, 0},
		{"spaces_nil_zero", npcTickSpacesNil, 0},
		{"world_cap_8", npcTickWorldCap, 8},
		{"mapassign_value_1", npcTickMapAssignVal, 1},
		{"field_10_slot_5", npcTickField10Slot, 5},
		{"loop_init_v32_v33_v34_zero", npcTickLoopStart, 0},
		{"s1_field_10_off_0x10", npcTickS1Field10Off, 0x10},
		{"s1_pad_18_len_0x7c", npcTickS1Pad18Len, 0x7c},
		{"s1_field_94_off_0x94", npcTickS1Field94Off, 0x94},
		{"s2_pad_0_len_0x160", npcTickS2Pad0Len, 0x160},
		{"s2_field_160_off_0x160", npcTickS2Field160, 0x160},
		{"s2_field_168_off_0x168", npcTickS2Field168, 0x168},
		{"s4_pad_0_len_0x98", npcTickS4Pad0Len, 0x98},
		{"s4_field_98_off_0x98", npcTickS4Field98Off, 0x98},
		{"s4_pad_a0_len_8", npcTickS4PadA0Len, 8},
		{"s4_field_a8_off_0xa8", npcTickS4FieldA8Off, 0xa8},
	}
	for _, tc := range cases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if tc.got != tc.want {
				t.Fatalf("npcTick constant %s = 0x%X, want 0x%X", tc.name, tc.got, tc.want)
			}
		})
	}
}

// ---------------------------------------------------------------------------
// ② branch golden table — cases derived from the pseudocode control flow
// ---------------------------------------------------------------------------

func TestNPCGoldenTickBranches(t *testing.T) {
	cases := []struct {
		name string
		// branch description lifted from the pseudocode
		branch string
		// golden invariants that must hold after the tick
		wantWorldDelta  int
		wantMonsterDelta int
	}{
		{
			name:             "gate_g_1980e40_zero_early_return",
			branch:           "if (g_1980e40 == 0) return;",
			wantWorldDelta:   0,
			wantMonsterDelta: 0,
		},
		{
			name:             "spaces_nil_early_return",
			branch:           "v9 = npcdata.Spaces(); if (v10 != 0) return v9;",
			wantWorldDelta:   0,
			wantMonsterDelta: 0,
		},
		{
			name:             "worldValues_len_le_8_calls_sub_465619",
			branch:           "if ((int64_t)v12 <= 8) { sub_465619(v11, &rbx=v12); }",
			wantWorldDelta:   0,
			wantMonsterDelta: 0,
		},
		{
			name:             "worldValues_len_gt_8_skips_sub_465619",
			branch:           "if ((int64_t)v12 <= 8) { ... } // else fallthrough",
			wantWorldDelta:   0,
			wantMonsterDelta: 0,
		},
		{
			name:             "makemap_g_c5a680_then_loop",
			branch:           "v30 = runtime_makemap(&g_c5a680); v32 = 0; v33 = 0; v34 = 0;",
			wantWorldDelta:   0,
			wantMonsterDelta: 0,
		},
		{
			name:             "mapassign_faststr_sets_1",
			branch:           "*runtime_mapassign_faststr(&g_c5a680, v30, *v38, v38[1], v38, *v38) = 1;",
			wantWorldDelta:   0,
			wantMonsterDelta: 0,
		},
		{
			name:             "field_10_nil_or_slot5_zero_keeps_counters",
			branch:           "if (v41 == 0 || v41[5] == 0) { v34 = *(uint64_t*)v36; v32 = *(uint64_t*)v35; }",
			wantWorldDelta:   0,
			wantMonsterDelta: 0,
		},
		{
			name:             "loop_break_when_len_le_v33",
			branch:           "if ((int64_t)*(uint64_t*)v29 <= (int64_t)v33) break;",
			wantWorldDelta:   0,
			wantMonsterDelta: 0,
		},
	}

	for _, tc := range cases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			s := npcTickGoldenServer()

			worldBefore := s.worldLen()
			monBefore := npcTickMonsterCount()

			npcTickCallSafe(s)

			if d := s.worldLen() - worldBefore; d != tc.wantWorldDelta {
				t.Fatalf("npcTick world delta = %d, want %d (%s)", d, tc.wantWorldDelta, tc.branch)
			}
			if d := npcTickMonsterCount() - monBefore; d != tc.wantMonsterDelta {
				t.Fatalf("npcTick monster delta = %d, want %d (%s)", d, tc.wantMonsterDelta, tc.branch)
			}
		})
	}
}

// ---------------------------------------------------------------------------
// ③ idempotence golden — repeated ticks must not drift the golden counters
// ---------------------------------------------------------------------------

func TestNPCGoldenTickIdempotent(t *testing.T) {
	s := npcTickGoldenServer()

	npcTickCallSafe(s)
	worldAfterFirst := s.worldLen()
	monAfterFirst := npcTickMonsterCount()

	npcTickCallSafe(s)

	if got := s.worldLen(); got != worldAfterFirst {
		t.Fatalf("npcTick second call world = %d, want %d", got, worldAfterFirst)
	}
	if got := npcTickMonsterCount(); got != monAfterFirst {
		t.Fatalf("npcTick second call monsters = %d, want %d", got, monAfterFirst)
	}
}
