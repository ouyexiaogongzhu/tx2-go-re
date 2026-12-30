package server

// crash491533_rawsend_test.go — rawSend observe 模式下 0x0f00 6B 短形必擋
// （族恆 enforce）；8B golden 形放行。Regression：session 實錄 503 個 6B
// leaveAoI wire-gate 全 flag 但擋=false 照放（crash-491533）。

import (
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

func TestRawSendLeaveAoI0f00ObserveEnforce(t *testing.T) {
	s := &Server{world: map[string]*aoiEntry{}, Log: logg.New("c91533", false, "")}
	sess := &session.Session{Tag: "c91533"}

	t.Setenv("TX2_WIRE_GATE", "observe")
	s.rawSend(sess, []byte{0x00, 0x0f, 0x02, 0x00, 0x00, 0x00})
	if sess.AvatarUpdates != 0 {
		t.Fatal("observe 模式 0x0f00 6B 短形也應被 rawSend 丟棄（AvatarUpdates 未動）")
	}
	s.rawSend(sess, protocol.BuildLeaveAoI(2, 0, 0))
	if sess.AvatarUpdates != 1 {
		t.Fatalf("8B golden 幀 observe 應放行, AvatarUpdates=%d", sess.AvatarUpdates)
	}
}
