package protocol

// wiregate_envelope_491533_test.go — crash-491533 round 2（Lane 91）RED/GREEN
// protocol 側：0x019c/0x00e5·0x00e6·0x0006 長度級 enforce＋gate prefix
// eid-mask 偽陽性修正（87 報告 §4 P1(c)＋§2：golden 單一 session 玩家
// eid=2 造成「const 02 00 00 00」bias，bytes 9..12＝body 頭 eid u32）。

import (
	"strings"
	"testing"
)

// RED-3(c)：0x019c/0x00e5·0x00e6·0x0006 長度級違規 → observe 模式也升
// enforce（族恆擋；GateOutbound 拒發）。hex 同構 87 報告 §0 實錄（9c01 化）。
func TestEnvelopeFamily491533LengthClassEnforce(t *testing.T) {
	g := loadTestGate(t)
	cases := []struct{ name, hex string }{
		// 21B ∉ golden [26]（session1 實錄 21B b8 之 9c01 同構）
		{"e5-21B", "9c01ad2d65d2" + "e50008030000006500000000000000"},
		{"e6-21B", "9c01ad2d65d2" + "e60008030000006500000000000000"},
		// 34B ∉ golden [15]（session2 實錄 34B 0x0006 之 9c01 同構）
		{"0006-34B", "9c01ad2d65d2" + "06" + "0010" + "04000000" +
			strings.Repeat("00", 12) + "00000000" + "00000000" + "01"},
	}
	t.Setenv("TX2_WIRE_GATE", "observe")
	for _, tc := range cases {
		frame := wgHex(t, tc.hex)
		viols, mode := g.CheckOutbound(frame)
		if len(viols) == 0 {
			t.Fatalf("%s: 應 flag 違規（長度級外）", tc.name)
		}
		if mode != GateEnforce {
			t.Fatalf("%s: observe 下應升 enforce（族恆擋），got %s", tc.name, mode)
		}
		if err := g.GateOutbound(frame); err == nil {
			t.Fatalf("%s: enforce 應拒發（error）", tc.name)
		}
	}
}

// RED-3(d)（prefix eid-mask，87 報告 §2 偽陽性修正）：34B 0x00f1（eid=4，
// 非 golden 玩家 eid=2）→ PASS；38B（k=5 超 golden class 26/30/34）→
// 仍 flag、observe 維持 observe。
func TestEnvelopeFamily491533PrefixEidMask(t *testing.T) {
	g := loadTestGate(t)
	f34 := "9c01" + "ad2d65d2" + "f1" + "0010" + "04000000" +
		strings.Repeat("00", 12) + "00000000" + "00000000" + "01"
	t.Setenv("TX2_WIRE_GATE", "observe")
	if viols := g.ValidateFrameShape(wgHex(t, f34)); len(viols) != 0 {
		t.Fatalf("RED-3(d): 34B f1 eid=4 應 PASS（prefix eid 位 bytes 9..12 須 mask），got %s",
			FormatViolations(viols))
	}
	f38 := "9c01" + "ad2d65d2" + "f1" + "0014" + "04000000" +
		strings.Repeat("00", 20) + "00000000" + "00000000" + "01"
	viols, mode := g.CheckOutbound(wgHex(t, f38))
	if len(viols) == 0 {
		t.Fatal("RED-3(d): 38B f1（k=5）應仍 flag（超 golden 長度級）")
	}
	if mode != GateObserve {
		t.Fatalf("38B f1 非恆擋族，observe 應維持 observe，got %s", mode)
	}
}

// GREEN 回歸（87 報告 §5.4）：W1 之 15B 0x0fbd keepalive reply 與 44B
// 0x0333 detailedPosition 逐 byte＝golden parity，閘必須持續 PASS。
func TestEnvelopeFamily491533W1GoldenParity(t *testing.T) {
	g := loadTestGate(t)
	w1 := []string{
		// 15B 9c01/0x0fbd（W1 40.809）
		"9c01" + "ad2d65d2" + "bd0f0000" + "f7030000" + "01",
		// 44B 9c01/0x0333 detailedPosition（W1 40.813）
		"9c01" + "ad2d65d2" + "33" + "03000000" + "9decc944" + "185462bf" +
			"1ad990c3" + "00000000" + "00000000" + "00000000" + "be0f0000" +
			"f7030000" + "01",
	}
	for i, h := range w1 {
		if viols := g.ValidateFrameShape(wgHex(t, h)); len(viols) != 0 {
			t.Fatalf("W1 幀 %d 應持續 PASS（golden parity），got %s", i, FormatViolations(viols))
		}
	}
}
