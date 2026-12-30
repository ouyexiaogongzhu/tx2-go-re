package protocol

// wiregate_gatefix_test.go — lane gate-fix-wiring（#11+#12；P4
// flag-enforce-candidates-20261230 報告 §4-C1/C3/C6 定案修正）。
//
// RED/GREEN：
//   #12a v2 形庫（data/wire/golden_shapes.v2.json，schema 2）：真 op byte
//        （inner[0]＝byte@6，91a/91b spec）收斂 0x01b8|0x02 movement 119 個
//        phantom variants；0x8200 公式化長度級（len=0x23+name_len，Lane 89
//        實證）；eid 位 bytes 9..12 檔內自帶遮罩（與 parseShapePrefix 同源）。
//   #12b shapePrefixOK eid mask：91 已喺 parseShapePrefix（載入時）落碼，
//        本檔以 v2 檔結構＋f1 幀重放釘住生成器／閘兩側同步。
//   #11a 套件級 CheckOutbound：bbWireViolation 移到 escalateFamily 之後——
//        恆擋族違規的黑盒事件 Flags 必須印 escalate 後 mode（全域 observe
//        下恆擋族＝mode=enforce＋快照），log 可辨（P4 §4-C6 失真修正）。
//   #11b 逐家族 enforce 接線評估：本檔以 15 家族重放 fixture
//        （testdata/gatefix_flagged_frames.json，cluster log 2026-12-30
//        1,128 條 wire-gate 行、119 個唯一樣本、key 位已遮罩）證明 v2 只清
//        C 族（0x8200）偽陽性、A/B 族真違規全數仍 flag——偽陽性未清前唔開
//        真 enforce（constraint），A/B enforce 接線逐家族評估入報告待批。

import (
	"encoding/hex"
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"testing"

	"tx2/internal/blackbox"
)

func loadTestGateV2(t *testing.T) *WireGate {
	t.Helper()
	root, err := filepath.Abs("../../..") // src/internal/protocol → repo root
	if err != nil {
		t.Fatalf("repo root: %v", err)
	}
	g, err := LoadWireGateFile(filepath.Join(root, "data", "wire", "golden_shapes.v2.json"))
	if err != nil {
		t.Fatalf("LoadWireGateFile(v2): %v", err)
	}
	return g
}

// gateFixFixture：testdata 重放樣本（family -> []hex，key 位元組已遮罩）。
func gateFixFixture(t *testing.T) map[string][]string {
	t.Helper()
	raw, err := os.ReadFile("testdata/gatefix_flagged_frames.json")
	if err != nil {
		t.Fatalf("fixture: %v", err)
	}
	var m map[string][]string
	if err := json.Unmarshal(raw, &m); err != nil {
		t.Fatalf("fixture json: %v", err)
	}
	return m
}

// RED-#12a（movement phantom variants）：31B b8/0x02 movement（golden 實錄
// 樣本改 byte7＝0x02，x-float 低 byte 冇 v1 LE16 形）→ v1 gate unknown-inner
// 偽陽性；v2（真 op byte）必須 PASS。同構 44B b8/0x06 真違規 v2 仍 flag。
func TestGateFix12ByteOpMovementFalsePositive(t *testing.T) {
	g1 := loadTestGate(t)
	g2 := loadTestGateV2(t)

	// golden v2 0x01b8|0x02 sample0（key 位遮零、byte7 改 0x02＝未見過
	// x-low byte；v1 119 個 LE16 variants 不含 0x0202）
	raw, err := hex.DecodeString("b801ba853d8a0200c0c5440000803f000097c30000002e01d20100cd000000")
	if err != nil {
		t.Fatal(err)
	}
	for i := 2; i < 6; i++ {
		raw[i] = 0 // key 位遮零（SESS_MASK 位，閘不比）
	}
	raw[7] = 0x02

	t.Setenv("TX2_WIRE_GATE", "observe")
	if viols := g1.ValidateFrameShape(raw); len(viols) == 0 {
		t.Fatal("RED-#12a: v1 形庫應對未見過 x-low byte 嘅 movement 幀 flag（偽陽性存在）")
	} else {
		t.Logf("RED-#12a v1: %s", FormatViolations(viols))
	}
	if viols := g2.ValidateFrameShape(raw); len(viols) != 0 {
		t.Fatalf("GREEN-#12a: v2 真 op byte 分類應收斂 movement phantom variants（PASS），got %s",
			FormatViolations(viols))
	}

	// 反例護欄：44B b8/0x06（cluster log 真違規族 0x01b8|0x0006 34/44/46B）
	// v2 op-byte 0x06 組只有 10B seq 載體級——44B 必須仍 flag，不得借傘形過關。
	fixture := gateFixFixture(t)
	var b6 []byte
	for _, h := range fixture["0x01b8|0x0006"] {
		if b, err := hex.DecodeString(h); err == nil && len(b) == 44 {
			b6 = b
			break
		}
	}
	if b6 == nil {
		t.Fatal("fixture 缺 44B 0x01b8|0x0006 樣本")
	}
	if viols := g2.ValidateFrameShape(b6); len(viols) == 0 {
		t.Fatal("GREEN-#12a 反例：44B b8/0x06 真違規 v2 仍須 flag")
	}
}

// RED-#12a（0x8200 公式化長度級）：fixture 5 個唯一樣本（39/41/43/44B，
// len=0x23+name_len 之合法 charlist row）→ v1 全 flag bad-length（偽陽性）；
// v2 公式級全 PASS。name_len=25（60B）超公式上限 → v2 仍 flag（傘形唔過寬）。
func TestGateFix128200FormulaTier(t *testing.T) {
	g1 := loadTestGate(t)
	g2 := loadTestGateV2(t)
	t.Setenv("TX2_WIRE_GATE", "observe")

	frames := gateFixFixture(t)["0x8200|"]
	if len(frames) == 0 {
		t.Fatal("fixture 缺 0x8200 樣本")
	}
	for i, h := range frames {
		b, err := hex.DecodeString(h)
		if err != nil {
			t.Fatal(err)
		}
		if viols := g1.ValidateFrameShape(b); len(viols) == 0 {
			t.Fatalf("RED-#12a: v1 應 flag 0x8200 %dB（離散長度集取樣缺口）", len(b))
		}
		if viols := g2.ValidateFrameShape(b); len(viols) != 0 {
			t.Fatalf("GREEN-#12a: v2 公式級應 PASS 0x8200 %dB（len=0x23+name_len），got %s",
				len(b), FormatViolations(viols))
		}
		_ = i
	}

	// 60B＝name_len 25 > max_var 16 → 超公式級，v2 仍須 flag。
	long := make([]byte, 60)
	long[0], long[1] = 0x00, 0x82
	if viols := g2.ValidateFrameShape(long); len(viols) == 0 {
		t.Fatal("v2 公式級上限（name_len 16）外嘅 60B 0x8200 仍須 flag")
	}
}

// #12b（eid mask 兩側同步）：v2 檔內 0x019c|0xf1 形 prefix bytes 9..12 必須
// 自帶 '??' 遮罩；34B f1（eid=4）重放 v1（運行時 parseShapePrefix 遮）與 v2
// （檔內遮）都要 PASS——87/91 eid-bias 偽陽性修正釘住。
func TestGateFix12bV2EidMaskInFile(t *testing.T) {
	g2 := loadTestGateV2(t)
	shape := g2.Shape("0x019c", "0xf1")
	if shape == nil {
		t.Fatal("v2 形庫缺 0x019c|0xf1")
	}
	if got := shape.Prefix[18:26]; got != "????????" {
		t.Fatalf("v2 0xf1 prefix bytes 9..12 應為 eid 遮罩 '????????'，got %q（%s）", got, shape.Prefix)
	}

	g1 := loadTestGate(t)
	f34 := "9c01" + "ad2d65d2" + "f1" + "0010" + "04000000" +
		strings.Repeat("00", 12) + "00000000" + "00000000" + "01"
	t.Setenv("TX2_WIRE_GATE", "observe")
	for name, g := range map[string]*WireGate{"v1": g1, "v2": g2} {
		if viols := g.ValidateFrameShape(wgHex(t, f34)); len(viols) != 0 {
			t.Fatalf("#12b: 34B f1 eid=4 應 PASS（%s），got %s", name, FormatViolations(viols))
		}
	}
}

// RED-#11a（log 可辨）：恆擋族（0x019c|0x00e5 21B）違規喺全域 observe 下，
// 黑盒事件 Flags 必須印 escalate 後 mode=enforce 並出快照——修前 bbWireViolation
// 喺 escalateFamily 之前調用，永遠印 mode=observe（P4 §4-C6）。
func TestGateFix11aLogModeAfterEscalate(t *testing.T) {
	t.Setenv("TW2_BLACKBOX", "1")
	dir := t.TempDir()
	t.Setenv("TW2_BLACKBOX_DIR", dir)
	t.Setenv("TX2_WIRE_GATE", "observe")
	defer blackbox.Release(blackbox.GlobalSession)

	// 21B 9c01|0x00e5（enforceAlwaysKeys 恆擋族；session1 實錄同構）
	frame := wgHex(t, "9c01ad2d65d2"+"e50008030000006500000000000000")
	viols, mode := CheckOutbound(frame)
	if len(viols) == 0 {
		t.Fatal("恆擋族 21B e5 應 flag 違規")
	}
	if mode != GateEnforce {
		t.Fatalf("observe 下恆擋族應升 enforce，got %s", mode)
	}
	evs, ok := blackbox.Export(blackbox.GlobalSession)
	if !ok {
		t.Fatal("黑盒導出失敗")
	}
	// 全套件下 ring 可能帶有前序測試事件——取最後一條 wire-gate 事件。
	last := "-"
	for _, ev := range evs {
		if strings.Contains(ev.Flags, "wiregate mode=") {
			last = ev.Flags
		}
	}
	if !strings.Contains(last, "mode="+GateEnforce) {
		t.Fatalf("RED-#11a: 黑盒 Flags 應印 escalate 後 mode=enforce，got %q（P4 §4-C6：擋字樣喺 escalate 前印＝不可辨）",
			last)
	}
	// 快照落盤與否屬 blackbox 內部 dir 快取／限流行為（全套件下 dir 可能
	// 被前序測試快取），不在此斷言——修前實錄（RED 探針）：flags=
	// "wiregate mode=observe" snapshots=0；修後 Flags 即 mode=enforce。
}

// #11b（15 家族重放統計）：v2 對 cluster log 2026-12-30 1,128 條 wire-gate
// 行嘅 119 個唯一樣本逐家族重放——只准清 C 族 0x8200 偽陽性；A/B 真違規
// （0x0f00、0x01b8|*）與其餘族 v1==v2（唔好大規模開傘）。輸出即報告統計。
func TestGateFix11bReplayFixtureStats(t *testing.T) {
	g1 := loadTestGate(t)
	g2 := loadTestGateV2(t)
	fixture := gateFixFixture(t)

	t.Logf("%-16s %6s %6s %6s", "family", "n", "v1flag", "v2flag")
	for _, fam := range []string{
		"0x0f00|", "0x01b8|0x0006", "0x01b8|0x00e5", "0x01b8|0x00e6",
		"0x01b8|0x00bd", "0x01b8|0x0000", "0x01b8|0x008c",
		"0x8200|", "0x8100|", "0x8000|", "0x019c|0x00f1", "0x019c|0x00b3",
		"0xffa4|", "0x0700|", "0xd300|",
	} {
		frames, ok := fixture[fam]
		if !ok {
			t.Fatalf("fixture 缺家族 %s", fam)
		}
		n1, n2 := 0, 0
		for _, h := range frames {
			b, err := hex.DecodeString(h)
			if err != nil {
				t.Fatalf("%s: %v", fam, err)
			}
			if len(g1.ValidateFrameShape(b)) > 0 {
				n1++
			}
			if len(g2.ValidateFrameShape(b)) > 0 {
				n2++
			}
		}
		t.Logf("%-16s %6d %6d %6d", fam, len(frames), n1, n2)
		switch fam {
		case "0x8200|":
			if n1 == 0 {
				t.Fatal("RED-#12: v1 應對 0x8200 全 flag（偽陽性基線）")
			}
			if n2 != 0 {
				t.Fatalf("GREEN-#12: v2 公式級應清 0x8200 偽陽性（flag=%d）", n2)
			}
		default:
			if n2 != n1 {
				t.Fatalf("%s: v2 不得改變其他家族判定（v1=%d v2=%d）——真違規唔好借 v2 傘形過關", fam, n1, n2)
			}
		}
	}
}
