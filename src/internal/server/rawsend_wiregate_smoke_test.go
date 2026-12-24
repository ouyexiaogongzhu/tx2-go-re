package server

// rawsend_wiregate_smoke_test.go — P3 wire-shape gate 接線煙霧測試：
// rawSend 必須經 protocol.CheckOutbound（observe 記錄不擋；enforce 拒發）。
// Regression：DefaultGate 曾因路徑少一層 Dir 靜默停用（data/data/wire）。

import (
	"strings"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

func TestRawSendWireGateSmoke(t *testing.T) {
	s := &Server{world: map[string]*aoiEntry{}, Log: logg.New("wg-smoke", false, "")}

	// enforce：發明形（detailedPosition 式 0x0000 40B）必被拒——
	// sess 仍存在（AvatarUpdates 不增＝幀被丟）。
	t.Setenv("TX2_WIRE_GATE", "enforce")
	invented := append([]byte{0x00, 0x00, 0x21, 0x43}, make([]byte, 36)...)
	sess := &session.Session{Tag: "wg-smoke"}
	s.rawSend(sess, invented)
	if sess.AvatarUpdates != 0 {
		t.Fatal("enforce 模式發明形應被 rawSend 丟棄（AvatarUpdates 未動）")
	}

	// observe：同一幀只記錄不擋——幀進入發送統計。
	t.Setenv("TX2_WIRE_GATE", "observe")
	s.rawSend(sess, invented)
	if sess.AvatarUpdates != 1 {
		t.Fatalf("observe 模式不應擋幀, AvatarUpdates=%d", sess.AvatarUpdates)
	}
	if !protocol.DefaultGate().Enabled() {
		t.Fatal("DefaultGate 應啟用（形庫 data/wire/golden_shapes.json）")
	}
	if !strings.Contains(protocol.GateMode(), "observe") {
		t.Fatal("GateMode 解析錯誤")
	}
}
