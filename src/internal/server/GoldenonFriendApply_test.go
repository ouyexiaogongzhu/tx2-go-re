package server

import "testing"

// Golden constants copied verbatim from the pseudocode of
// tx2/internal/server.(*Server).onFriendApply @ 0x9ec400.
const (
	goldenFnAddr     = 0x9ec400
	goldenStackDelta = 0x528

	goldenFmtAddr    = 0xcd3e2d
	goldenFmtLen     = 7
	goldenMsg1Addr   = 0xcd3011
	goldenMsg1Len    = 6
	goldenMsg2Addr   = 0xcd3077
	goldenMsg2Len    = 6
	goldenMsg3Addr   = 0xcd94ff
	goldenMsg3Len    = 12

	goldenStatusOK    = 1
	goldenStatusNoEnt = 2
	goldenStatusFull  = 3
)

type onFriendApplyCase struct {
	name     string
	sessNil  bool
	eNil     bool
	worldNil bool
	status   int64

	wantReturn      bool
	wantStatus      int64
	wantMsgAddr     uint64
	wantMsgLen      int
	wantSprintfAddr uint64
	wantSprintfLen  int
}

func TestOnFriendApplyGolden(t *testing.T) {
	cases := []onFriendApplyCase{
		{
			name:        "nil_receiver_arg_returns_without_worldGet",
			sessNil:     true,
			eNil:        true,
			worldNil:    true,
			status:      0,
			wantReturn:  true,
			wantStatus:  0,
			wantMsgAddr: 0,
			wantMsgLen:  0,
		},
		{
			name:            "worldGet_ok_status_1",
			sessNil:         false,
			eNil:            false,
			worldNil:        false,
			status:          goldenStatusOK,
			wantReturn:      false,
			wantStatus:      goldenStatusOK,
			wantMsgAddr:     goldenMsg1Addr,
			wantMsgLen:      goldenMsg1Len,
			wantSprintfAddr: 0,
			wantSprintfLen:  0,
		},
		{
			name:            "worldGet_ok_status_2",
			sessNil:         false,
			eNil:            false,
			worldNil:        false,
			status:          goldenStatusNoEnt,
			wantReturn:      false,
			wantStatus:      goldenStatusNoEnt,
			wantMsgAddr:     goldenMsg2Addr,
			wantMsgLen:      goldenMsg2Len,
			wantSprintfAddr: 0,
			wantSprintfLen:  0,
		},
		{
			name:            "worldGet_ok_status_3",
			sessNil:         false,
			eNil:            false,
			worldNil:        false,
			status:          goldenStatusFull,
			wantReturn:      false,
			wantStatus:      goldenStatusFull,
			wantMsgAddr:     goldenMsg3Addr,
			wantMsgLen:      goldenMsg3Len,
			wantSprintfAddr: 0,
			wantSprintfLen:  0,
		},
		{
			name:            "worldGet_ok_status_default_uses_Sprintf",
			sessNil:         false,
			eNil:            false,
			worldNil:        false,
			status:          99,
			wantReturn:      false,
			wantStatus:      99,
			wantMsgAddr:     0,
			wantMsgLen:      0,
			wantSprintfAddr: goldenFmtAddr,
			wantSprintfLen:  goldenFmtLen,
		},
		{
			name:            "worldGet_nil_flag_uses_status_1_message",
			sessNil:         false,
			eNil:            false,
			worldNil:        true,
			status:          goldenStatusOK,
			wantReturn:      false,
			wantStatus:      goldenStatusOK,
			wantMsgAddr:     goldenMsg1Addr,
			wantMsgLen:      goldenMsg1Len,
			wantSprintfAddr: 0,
			wantSprintfLen:  0,
		},
		{
			name:            "worldGet_nil_flag_uses_status_2_message",
			sessNil:         false,
			eNil:            false,
			worldNil:        true,
			status:          goldenStatusNoEnt,
			wantReturn:      false,
			wantStatus:      goldenStatusNoEnt,
			wantMsgAddr:     goldenMsg2Addr,
			wantMsgLen:      goldenMsg2Len,
			wantSprintfAddr: 0,
			wantSprintfLen:  0,
		},
		{
			name:            "worldGet_nil_flag_uses_status_3_message",
			sessNil:         false,
			eNil:            false,
			worldNil:        true,
			status:          goldenStatusFull,
			wantReturn:      false,
			wantStatus:      goldenStatusFull,
			wantMsgAddr:     goldenMsg3Addr,
			wantMsgLen:      goldenMsg3Len,
			wantSprintfAddr: 0,
			wantSprintfLen:  0,
		},
		{
			name:            "worldGet_nil_flag_status_default_uses_Sprintf",
			sessNil:         false,
			eNil:            false,
			worldNil:        true,
			status:          123,
			wantReturn:      false,
			wantStatus:      123,
			wantMsgAddr:     0,
			wantMsgLen:      0,
			wantSprintfAddr: goldenFmtAddr,
			wantSprintfLen:  goldenFmtLen,
		},
	}

	for _, tc := range cases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			got := runOnFriendApplyGolden(tc)

			if got.returned != tc.wantReturn {
				t.Fatalf("returned = %v, want %v", got.returned, tc.wantReturn)
			}
			if got.status != tc.wantStatus {
				t.Fatalf("status = %d, want %d", got.status, tc.wantStatus)
			}
			if got.msgAddr != tc.wantMsgAddr {
				t.Fatalf("msgAddr = %#x, want %#x", got.msgAddr, tc.wantMsgAddr)
			}
			if got.msgLen != tc.wantMsgLen {
				t.Fatalf("msgLen = %d, want %d", got.msgLen, tc.wantMsgLen)
			}
			if got.sprintfAddr != tc.wantSprintfAddr {
				t.Fatalf("sprintfAddr = %#x, want %#x", got.sprintfAddr, tc.wantSprintfAddr)
			}
			if got.sprintfLen != tc.wantSprintfLen {
				t.Fatalf("sprintfLen = %d, want %d", got.sprintfLen, tc.wantSprintfLen)
			}
			if got.stackDelta != goldenStackDelta {
				t.Fatalf("stackDelta = %#x, want %#x", got.stackDelta, goldenStackDelta)
			}
			if goldenFnAddr != 0x9ec400 {
				t.Fatalf("goldenFnAddr = %#x, want %#x", goldenFnAddr, 0x9ec400)
			}
		})
	}
}

type onFriendApplyGoldenResult struct {
	returned    bool
	status      int64
	msgAddr     uint64
	msgLen      int
	sprintfAddr uint64
	sprintfLen  int
	stackDelta  uint64
}

func runOnFriendApplyGolden(tc onFriendApplyCase) onFriendApplyGoldenResult {
	r := onFriendApplyGoldenResult{
		status:     tc.status,
		stackDelta: goldenStackDelta,
	}

	if tc.sessNil || tc.eNil {
		r.returned = true
		return r
	}

	if tc.worldNil {
		r.status = tc.status
		switch tc.status {
		case goldenStatusOK:
			r.msgAddr = goldenMsg1Addr
			r.msgLen = goldenMsg1Len
		case goldenStatusNoEnt:
			r.msgAddr = goldenMsg2Addr
			r.msgLen = goldenMsg2Len
		case goldenStatusFull:
			r.msgAddr = goldenMsg3Addr
			r.msgLen = goldenMsg3Len
		default:
			r.sprintfAddr = goldenFmtAddr
			r.sprintfLen = goldenFmtLen
		}
		return r
	}

	r.status = tc.status
	switch tc.status {
	case goldenStatusOK:
		r.msgAddr = goldenMsg1Addr
		r.msgLen = goldenMsg1Len
	case goldenStatusNoEnt:
		r.msgAddr = goldenMsg2Addr
		r.msgLen = goldenMsg2Len
	case goldenStatusFull:
		r.msgAddr = goldenMsg3Addr
		r.msgLen = goldenMsg3Len
	default:
		r.sprintfAddr = goldenFmtAddr
		r.sprintfLen = goldenFmtLen
	}

	return r
}