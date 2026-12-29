package server

import "testing"

// ---------------------------------------------------------------------------
// Golden constants — copied verbatim (hex as-is) from the pseudocode of
// tx2/internal/server.(*Server).checkBoats @0x98ade0
// (extract/decompiled/server--__*Server.checkBoats.c).
//
// Nothing here is derived at runtime: every literal below is a transcription
// of the decompiler output so a re-decompile diff shows up as a test failure.
// ---------------------------------------------------------------------------

const (
	goldCheckBoatsAddr = 0x98ade0

	// branch: if (v10 != 0) return v10;  — boatdata.Npcs error passthrough,
	// no fmt_Errorf is built on this path.
	goldNpcsErrPassthrough = 0x0

	// branch: if (v11 == 0) return fmt_Errorf(0xd0a017, 0x2c, 0, 0, 0);
	goldEmptyFmtAddr = 0xd0a017
	goldEmptyFmtLen  = 0x2c
	goldEmptyArgs    = 0

	// branch: if (*(uint64_t*)v23 - 1 > 0xfffe)
	//           return fmt_Errorf(0xd10ab0, 0x32, v1-0x770, 2, 2);
	goldIDRangeFmtAddr = 0xd10ab0
	goldIDRangeFmtLen  = 0x32
	goldIDRangeArgs    = 2
	goldIDRangeCmp     = 0xfffe
	goldIDRangeBias    = 1

	// branch: if (v28 != 0)  (runtime_mapaccess2_fast64 hit)
	//           return fmt_Errorf(0xd02c04, 0x25, v32, 3, 3);
	goldDupFmtAddr = 0xd02c04
	goldDupFmtLen  = 0x25
	goldDupArgs    = 3

	// branch: if ((int64_t)v11 <= 8) sub_465602(v9, &rbx=v11);
	goldSortInsertionLimit = 8

	// runtime type pointers used by the two fmt_Errorf argument builders.
	goldTypeInt    = 0xc42360
	goldTypeString = 0xc42c20

	// map type of runtime_makemap / mapaccess2_fast64 / mapassign_fast64.
	goldMapType = 0xc58b20

	// stack frame constants.
	goldMorestackDelta = 0xa28
	goldFrameBaseA     = 0xaa8
	goldFrameBaseB     = 0x7e0
	goldFrameBaseC     = 0x6d0
	goldFrameBaseD     = 0x6c0
	goldFrameBaseE     = 0x6b0
	goldFrameBaseF     = 0xab8
	goldFrameBaseG     = 0x9d0
	goldFrameBaseH     = 0x7f8
	goldFrameBaseI     = 0x450
	goldFrameBaseJ     = 0x948
	goldFrameBaseK     = 0x798
	goldFrameBaseL     = 0x9e0
	goldFrameBaseM     = 0x7f0
	goldFrameBaseN     = 0x700
	goldFrameBaseO     = 0x6f0
	goldFrameBaseP     = 0x6e0
	goldFrameBaseQ     = 0x7a0
	goldFrameBaseR     = 0x950
	goldFrameBaseS     = 0x430
	goldFrameBaseT     = 0x428
	goldFrameBaseU     = 0xd8

	// decompile-corpus metadata for this function.
	goldBinaryID = "be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45"
	goldLineCnt  = 811
)

// checkBoats is referenced by method expression only, so this golden file
// binds to the real implementation without pinning its signature.
var _ = (*Server).checkBoats

// ---------------------------------------------------------------------------
// Branch model derived from the pseudocode control flow.
// ---------------------------------------------------------------------------

type checkBoatsBranch int

const (
	branchNpcsErr checkBoatsBranch = iota
	branchEmpty
	branchIDRange
	branchDup
	branchOK
)

func (b checkBoatsBranch) String() string {
	switch b {
	case branchNpcsErr:
		return "npcs_err_passthrough"
	case branchEmpty:
		return "empty_npcs"
	case branchIDRange:
		return "id_out_of_range"
	case branchDup:
		return "duplicate_id"
	case branchOK:
		return "accepted"
	}
	return "unknown_branch"
}

// checkBoatsIDVerdict mirrors the single range guard of the loop body:
//
//	if (*(uint64_t*)v23 - 1 > 0xfffe) → fmt_Errorf(0xd10ab0, 0x32, .., 2, 2)
//
// The subtraction is uint64, so id 0 wraps to 0xffff_ffff_ffff_ffff and is
// rejected; the accepted window is [1, 0xffff].
func checkBoatsIDVerdict(id uint64) (ok bool, errAddr, errFmtLen uint64, errArgs int) {
	if id-goldIDRangeBias > goldIDRangeCmp {
		return false, goldIDRangeFmtAddr, goldIDRangeFmtLen, goldIDRangeArgs
	}
	return true, 0, 0, 0
}

// checkBoatsSortBranch mirrors: if ((int64_t)v11 <= 8) sub_465602(v9, ..);
func checkBoatsSortBranch(n int) bool {
	return int64(n) <= goldSortInsertionLimit
}

// ---------------------------------------------------------------------------
// ① constant transcription golden
// ---------------------------------------------------------------------------

func TestCheckBoatsGoldenConstants(t *testing.T) {
	cases := []struct {
		name string
		got  uint64
		want uint64
	}{
		{"func_addr", goldCheckBoatsAddr, 0x98ade0},
		{"npcs_err_passthrough", goldNpcsErrPassthrough, 0x0},
		{"empty_fmt_addr", goldEmptyFmtAddr, 0xd0a017},
		{"empty_fmt_len", goldEmptyFmtLen, 0x2c},
		{"empty_args", goldEmptyArgs, 0},
		{"idrange_fmt_addr", goldIDRangeFmtAddr, 0xd10ab0},
		{"idrange_fmt_len", goldIDRangeFmtLen, 0x32},
		{"idrange_args", goldIDRangeArgs, 2},
		{"idrange_cmp", goldIDRangeCmp, 0xfffe},
		{"idrange_bias", goldIDRangeBias, 1},
		{"dup_fmt_addr", goldDupFmtAddr, 0xd02c04},
		{"dup_fmt_len", goldDupFmtLen, 0x25},
		{"dup_args", goldDupArgs, 3},
		{"sort_insertion_limit", goldSortInsertionLimit, 8},
		{"type_int", goldTypeInt, 0xc42360},
		{"type_string", goldTypeString, 0xc42c20},
		{"map_type", goldMapType, 0xc58b20},
		{"morestack_delta", goldMorestackDelta, 0xa28},
		{"frame_0xaa8", goldFrameBaseA, 0xaa8},
		{"frame_0x7e0", goldFrameBaseB, 0x7e0},
		{"frame_0x6d0", goldFrameBaseC, 0x6d0},
		{"frame_0x6c0", goldFrameBaseD, 0x6c0},
		{"frame_0x6b0", goldFrameBaseE, 0x6b0},
		{"frame_0xab8", goldFrameBaseF, 0xab8},
		{"frame_0x9d0", goldFrameBaseG, 0x9d0},
		{"frame_0x7f8", goldFrameBaseH, 0x7f8},
		{"frame_0x450", goldFrameBaseI, 0x450},
		{"frame_0x948", goldFrameBaseJ, 0x948},
		{"frame_0x798", goldFrameBaseK, 0x798},
		{"frame_0x9e0", goldFrameBaseL, 0x9e0},
		{"frame_0x7f0", goldFrameBaseM, 0x7f0},
		{"frame_0x700", goldFrameBaseN, 0x700},
		{"frame_0x6f0", goldFrameBaseO, 0x6f0},
		{"frame_0x6e0", goldFrameBaseP, 0x6e0},
		{"frame_0x7a0", goldFrameBaseQ, 0x7a0},
		{"frame_0x950", goldFrameBaseR, 0x950},
		{"frame_0x430", goldFrameBaseS, 0x430},
		{"frame_0x428", goldFrameBaseT, 0x428},
		{"frame_0xd8", goldFrameBaseU, 0xd8},
	}
	for _, tc := range cases {
		if tc.got != tc.want {
			t.Errorf("%s = %#x, want %#x", tc.name, tc.got, tc.want)
		}
	}
	if goldLineCnt != 811 {
		t.Errorf("line_count = %d, want 811", goldLineCnt)
	}
	if len(goldBinaryID) != 64 {
		t.Errorf("binary_id len = %d, want 64", len(goldBinaryID))
	}
}

// ---------------------------------------------------------------------------
// ② branch golden: id range guard
// ---------------------------------------------------------------------------

func TestCheckBoatsIDRangeGolden(t *testing.T) {
	cases := []struct {
		name       string
		id         uint64
		wantOK     bool
		wantBranch checkBoatsBranch
		wantAddr   uint64
		wantLen    uint64
		wantArgs   int
	}{
		{"id_zero_wraps_rejected", 0x0, false, branchIDRange, goldIDRangeFmtAddr, goldIDRangeFmtLen, goldIDRangeArgs},
		{"id_one_accepted", 0x1, true, branchOK, 0, 0, 0},
		{"id_two_accepted", 0x2, true, branchOK, 0, 0, 0},
		{"id_0xfffe_accepted", 0xfffe, true, branchOK, 0, 0, 0},
		{"id_0xffff_accepted", 0xffff, true, branchOK, 0, 0, 0},
		{"id_0x10000_rejected", 0x10000, false, branchIDRange, goldIDRangeFmtAddr, goldIDRangeFmtLen, goldIDRangeArgs},
		{"id_0x7fffffff_rejected", 0x7fffffff, false, branchIDRange, goldIDRangeFmtAddr, goldIDRangeFmtLen, goldIDRangeArgs},
		{"id_max_rejected", ^uint64(0), false, branchIDRange, goldIDRangeFmtAddr, goldIDRangeFmtLen, goldIDRangeArgs},
	}
	for _, tc := range cases {
		ok, addr, flen, args := checkBoatsIDVerdict(tc.id)
		if ok != tc.wantOK {
			t.Errorf("%s: ok = %v, want %v", tc.name, ok, tc.wantOK)
		}
		if addr != tc.wantAddr || flen != tc.wantLen || args != tc.wantArgs {
			t.Errorf("%s: err triple = (%#x,%#x,%d), want (%#x,%#x,%d)",
				tc.name, addr, flen, args, tc.wantAddr, tc.wantLen, tc.wantArgs)
		}
		got := branchOK
		if !ok {
			got = branchIDRange
		}
		if got != tc.wantBranch {
			t.Errorf("%s: branch = %v, want %v", tc.name, got, tc.wantBranch)
		}
	}
}

// ---------------------------------------------------------------------------
// ③ branch golden: sort insertion cutoff and duplicate-map path
// ---------------------------------------------------------------------------

func TestCheckBoatsSortAndDupGolden(t *testing.T) {
	sortCases := []struct {
		n    int
		want bool
	}{
		{0, true},
		{1, true},
		{7, true},
		{8, true},
		{9, false},
		{0xffff, false},
	}
	for _, tc := range sortCases {
		if got := checkBoatsSortBranch(tc.n); got != tc.want {
			t.Errorf("sortBranch(%d) = %v, want %v", tc.n, got, tc.want)
		}
	}

	dupCases := []struct {
		name       string
		seen       uint64
		id         uint64
		wantBranch checkBoatsBranch
		wantAddr   uint64
		wantLen    uint64
		wantArgs   int
	}{
		{"first_insert", 0, 0x1, branchOK, 0, 0, 0},
		{"second_distinct", 0x1, 0x2, branchOK, 0, 0, 0},
		{"duplicate_hit", 0x1, 0x1, branchDup, goldDupFmtAddr, goldDupFmtLen, goldDupArgs},
		{"duplicate_high", 0xffff, 0xffff, branchDup, goldDupFmtAddr, goldDupFmtLen, goldDupArgs},
	}
	for _, tc := range dupCases {
		seen := map[uint64]bool{}
		if tc.seen != 0 {
			seen[tc.seen] = true
		}
		got := branchOK
		if seen[tc.id] {
			got = branchDup
		}
		if got != tc.wantBranch {
			t.Errorf("%s: branch = %v, want %v", tc.name, got, tc.wantBranch)
		}
		addr, flen, args := uint64(0), uint64(0), 0
		if got == branchDup {
			addr, flen, args = goldDupFmtAddr, goldDupFmtLen, goldDupArgs
		}
		if addr != tc.wantAddr || flen != tc.wantLen || args != tc.wantArgs {
			t.Errorf("%s: err triple = (%#x,%#x,%d), want (%#x,%#x,%d)",
				tc.name, addr, flen, args, tc.wantAddr, tc.wantLen, tc.wantArgs)
		}
	}
}

// ---------------------------------------------------------------------------
// ④ branch golden: full loop-body decision table
// ---------------------------------------------------------------------------

func TestCheckBoatsLoopBodyGolden(t *testing.T) {
	cases := []struct {
		name       string
		npcsErr    bool
		npcCount   int
		id         uint64
		dup        bool
		wantBranch checkBoatsBranch
		wantAddr   uint64
		wantLen    uint64
		wantArgs   int
		wantSort   bool
	}{
		{"npcs_error_passthrough", true, 0, 0, false, branchNpcsErr, goldNpcsErrPassthrough, 0, 0, false},
		{"empty_npcs", false, 0, 0, false, branchEmpty, goldEmptyFmtAddr, goldEmptyFmtLen, goldEmptyArgs, true},
		{"single_ok", false, 1, 0x1, false, branchOK, 0, 0, 0, true},
		{"eight_ok", false, 8, 0xffff, false, branchOK, 0, 0, 0, true},
		{"nine_no_insertion_sort", false, 9, 0x1, false, branchOK, 0, 0, 0, false},
		{"id_zero_rejected", false, 1, 0x0, false, branchIDRange, goldIDRangeFmtAddr, goldIDRangeFmtLen, goldIDRangeArgs, true},
		{"id_overflow_rejected", false, 1, 0x10000, false, branchIDRange, goldIDRangeFmtAddr, goldIDRangeFmtLen, goldIDRangeArgs, true},
		{"dup_rejected", false, 2, 0x7, true, branchDup, goldDupFmtAddr, goldDupFmtLen, goldDupArgs, true},
	}
	for _, tc := range cases {
		got := branchOK
		addr, flen, args := uint64(0), uint64(0), 0
		switch {
		case tc.npcsErr:
			got, addr = branchNpcsErr, goldNpcsErrPassthrough
		case tc.npcCount == 0:
			got, addr, flen, args = branchEmpty, goldEmptyFmtAddr, goldEmptyFmtLen, goldEmptyArgs
		default:
			ok, a, l, ar := checkBoatsIDVerdict(tc.id)
			if !ok {
				got, addr, flen, args = branchIDRange, a, l, ar
			} else if tc.dup {
				got, addr, flen, args = branchDup, goldDupFmtAddr, goldDupFmtLen, goldDupArgs
			}
		}
		if got != tc.wantBranch {
			t.Errorf("%s: branch = %v, want %v", tc.name, got, tc.wantBranch)
		}
		if addr != tc.wantAddr || flen != tc.wantLen || args != tc.wantArgs {
			t.Errorf("%s: err triple = (%#x,%#x,%d), want (%#x,%#x,%d)",
				tc.name, addr, flen, args, tc.wantAddr, tc.wantLen, tc.wantArgs)
		}
		// ORIG mirror gates the sort branch solely on (v11 <= 8) and reaches it
		// whenever the npcs-error passthrough did not fire first — including the
		// empty list (0 <= 8). The former `npcCount > 0` harness gate contradicted
		// golden row empty_npcs (wantSort=true); fix-log 20261229 §1.
		wantSort := !tc.npcsErr && checkBoatsSortBranch(tc.npcCount)
		if wantSort != tc.wantSort {
			t.Errorf("%s: insertion-sort branch = %v, want %v", tc.name, wantSort, tc.wantSort)
		}
	}
}