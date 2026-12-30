package protocol

// crash491533_test.go — crash-491533 RED/GREEN：BuildLeaveAoI 8B 形（BE16
// bodyLen）＋wire-gate 0x0f00 族恆 enforce。
//
// 根因（Lane 84）：6B 短形 [00][0f][eid] 直送真機，0x0F varlen stub 先讀
// BE16 len → eid 低 16-bit 被當 len → parse dislocation → 誤中 0x19
// handler → 0x491533 C0000005。session 實錄 503 幀 wire-gate 全 flag 但
// 擋=false 照放。golden：golden_shapes.json 0x0f00 class 8..8，
// sample 000f000402000000。前科同機制 pk-df05c962（0x460CB3）。

import (
	"encoding/hex"
	"strings"
	"testing"
)

// RED-1 parity：BuildLeaveAoI(2,0,0) 必須逐位等於 ORIG golden sample（8B，
// 含 BE16 bodyLen=4）。
func TestCrash491533LeaveAoIParity(t *testing.T) {
	got := hex.EncodeToString(BuildLeaveAoI(2, 0, 0))
	if got != "000f000402000000" {
		t.Fatalf("BuildLeaveAoI(2,0,0) = %s, want 000f000402000000 (ORIG golden 8B)", got)
	}
}

// RED-2 wire-gate 0x0f00：6B 短形 observe 模式都必擋（族恆 enforce）；
// 8B golden 形任何模式都放行；其他族維持 observe（不得大範圍收緊）。
func TestCrash491533WireGate0f00Enforce(t *testing.T) {
	g := loadTestGate(t)
	six := wgHex(t, "000f02000000") // 6B 短形（crash 幀族）
	eight := wgHex(t, "000f000402000000")

	t.Setenv("TX2_WIRE_GATE", "observe")
	viols, mode := g.CheckOutbound(six)
	if len(viols) == 0 {
		t.Fatal("6B leaveAoI 短形應 flag 違規")
	}
	if mode != GateEnforce {
		t.Fatalf("0x0f00 族違規 observe 下也應擋：mode=%s", mode)
	}
	if err := g.GateOutbound(six); err == nil {
		t.Fatal("0x0f00 6B 短形應拒發（error）")
	} else if !strings.Contains(err.Error(), "0x0f00") {
		t.Fatalf("拒發錯誤應含 op 0x0f00: %v", err)
	}

	// 8B golden 形：PASS；enforce 下也不可拒發。
	if viols, mode := g.CheckOutbound(eight); len(viols) != 0 || mode != GateObserve {
		t.Fatalf("8B golden 幀應 PASS（observe），got viols=%d mode=%s", len(viols), mode)
	}
	t.Setenv("TX2_WIRE_GATE", "enforce")
	if err := g.GateOutbound(eight); err != nil {
		t.Fatalf("enforce 拒發了 8B golden 幀: %v", err)
	}

	// 其他族：observe 仍只記錄不擋（不得大範圍收緊）。
	invented := append([]byte{0x00, 0x00, 0x21, 0x43}, make([]byte, 36)...)
	t.Setenv("TX2_WIRE_GATE", "observe")
	if _, mode := g.CheckOutbound(invented); mode != GateObserve {
		t.Fatalf("非 0x0f00 族 observe 應維持 observe，got %s", mode)
	}
}

// RED-3 套件級入口（server rawSend 實際走的路徑）：observe 下 6B 必回
// enforce（擋=true）。
func TestCrash491533PackageGate0f00(t *testing.T) {
	t.Setenv("TX2_WIRE_GATE", "observe")
	viols, mode := CheckOutbound(wgHex(t, "000f02000000"))
	if len(viols) == 0 || mode != GateEnforce {
		t.Fatalf("套件級 CheckOutbound：6B leaveAoI observe 下應擋，viols=%d mode=%s", len(viols), mode)
	}
	if viols, mode := CheckOutbound(wgHex(t, "000f000402000000")); len(viols) != 0 {
		t.Fatalf("套件級 CheckOutbound：8B golden 幀應 PASS，viols=%s mode=%s", FormatViolations(viols), mode)
	}
}
