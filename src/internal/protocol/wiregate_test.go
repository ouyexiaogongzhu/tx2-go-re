package protocol

// wiregate_test.go — P3 發幀前驗形閘（TDD：本檔先寫，RED 先行）。
//
// 形庫源：
//   - data/wire/golden_shapes.json（tools/wire_shapes/gen_golden_shapes.py
//     由 capture/golden-session-1222/analysis/frames.json 72,054 幀生成）
//   - data/wire/*.json declarative spec（orig_samples 即已知形）
//
// 驗收：已知形 PASS（spec 樣本＋golden 0x019c/0x000a 幀）；
// 注入 detailedPosition 式 0x0000 40B 發明形必 FAIL，違規明細帶
// op、hex 前綴、最接近 golden 形。
// 模式：TX2_WIRE_GATE=observe（預設，只記錄不擋）/ enforce（拒發）/ off。

import (
	"encoding/hex"
	"path/filepath"
	"strings"
	"testing"
)

// 帶出處的固定 fixtures（不得無據改字節）：
const (
	// data/wire/aoi_9801_chanpush.json orig_samples[0]（t10_origF fr005 auth push）
	fixtureSpec9801 = "98016509799500000000"
	// capture/golden-session-1222 frames.json：0x019c inner=0x000a 51B 組（272 幀）
	fixtureGolden51B = "9c01ba853d8a0a0021010040002a0079a128c4142e924152f02c45000000020006d4c6ceedcfc9010000d6000000cb00000001"
	// capture/golden-session-1222 frames.json：0x019c inner=0x000a 15B 組
	fixtureGolden15B = "9c01ba853d8a0a0000000a00000001"
)

func loadTestGate(t *testing.T) *WireGate {
	t.Helper()
	root, err := filepath.Abs("../../..") // src/internal/protocol → repo root
	if err != nil {
		t.Fatalf("repo root: %v", err)
	}
	g, err := LoadWireGate(root)
	if err != nil {
		t.Fatalf("LoadWireGate: %v", err)
	}
	if g == nil {
		t.Fatal("LoadWireGate returned nil gate without error")
	}
	return g
}

// TestWireGateShapesFileLoaded: 形庫檔存在、可解析、規模合理、
// 且 0x019c/0x000a（createEntity 下行主幹）在庫。
func TestWireGateShapesFileLoaded(t *testing.T) {
	g := loadTestGate(t)
	if g.ShapeCount() < 1000 {
		t.Fatalf("golden shapes 數量過少: %d", g.ShapeCount())
	}
	s := g.Shape("0x019c", "0x000a")
	if s == nil {
		t.Fatal("形庫缺 0x019c/0x000a（world-entry createEntity 主幹，golden 1166 幀）")
	}
	hasLen := false
	for _, l := range s.Lengths {
		if l == 51 || l == 15 {
			hasLen = true
			break
		}
	}
	if !hasLen {
		t.Fatalf("0x019c/0x000a 長度級缺 15/51: %v", s.Lengths)
	}
}

// 已知形（spec 樣本）必 PASS。
func TestValidateFrameShapeSpecSample(t *testing.T) {
	g := loadTestGate(t)
	frame := wgHex(t, fixtureSpec9801)
	if viols := g.ValidateFrameShape(frame); len(viols) != 0 {
		t.Fatalf("spec 樣本 9801 應 PASS，違規: %s", FormatViolations(viols))
	}
}

// 已知形（golden 0x019c/0x000a）必 PASS — 閘不得破壞 world-entry 主幹
// （對照 pk-72efe989：world-entry 主幹 730/730）。
func TestValidateFrameShapeGoldenCreateEntity(t *testing.T) {
	g := loadTestGate(t)
	for name, hx := range map[string]string{
		"51B": fixtureGolden51B,
		"15B": fixtureGolden15B,
	} {
		if viols := g.ValidateFrameShape(wgHex(t, hx)); len(viols) != 0 {
			t.Fatalf("golden %s 幀應 PASS，違規: %s", name, FormatViolations(viols))
		}
	}
}

// 已知 op 但長度違反 spec（9801 spec=10B，注入 8B）必 FAIL，明細引 spec。
func TestValidateFrameShapeSpecWrongLength(t *testing.T) {
	g := loadTestGate(t)
	viols := g.ValidateFrameShape(wgHex(t, "9801650979950000"))
	if len(viols) == 0 {
		t.Fatal("9801 8B 短幀應 FAIL")
	}
	v := viols[0]
	if v.Op != "0x0198" {
		t.Fatalf("違規 op = %s, want 0x0198", v.Op)
	}
	if !strings.Contains(v.Detail, "aoi_9801_chanpush") {
		t.Fatalf("明細應引 spec 檔名: %s", v.Detail)
	}
}

// 注入 detailedPosition 式 0x0000 40B 發明形必 FAIL；
// 明細須含 op、hex 前綴、最接近 golden 形（pk-a49ecaf6：Go 發明幀形＝崩潰根因）。
func TestValidateFrameShapeInventedDetailedPosition(t *testing.T) {
	g := loadTestGate(t)
	invented := append([]byte{0x00, 0x00}, make([]byte, 38)...)
	invented[2] = 0x21
	invented[3] = 0x43
	viols := g.ValidateFrameShape(invented)
	if len(viols) == 0 {
		t.Fatal("0x0000 40B 發明形應 FAIL")
	}
	v := viols[0]
	if v.Op != "0x0000" {
		t.Fatalf("違規 op = %s, want 0x0000", v.Op)
	}
	if !strings.HasPrefix(v.HexPrefix, "00002143") {
		t.Fatalf("hex 前綴 = %s, want 00002143…", v.HexPrefix)
	}
	if v.NearestOp == "" || v.NearestOp == v.Op {
		t.Fatalf("應回報最接近 golden 形: %+v", v)
	}
	if v.Kind != "unknown-op" {
		t.Fatalf("kind = %s, want unknown-op", v.Kind)
	}
}

// 模式：off 不驗；observe 回違規但不拒發（nil error）；enforce 拒發（error）。
func TestWireGateModes(t *testing.T) {
	g := loadTestGate(t)
	invented := append([]byte{0x00, 0x00}, make([]byte, 38)...)

	t.Setenv("TX2_WIRE_GATE", "off")
	if viols, _ := g.CheckOutbound(invented); len(viols) != 0 {
		t.Fatalf("off 模式不應驗形: %s", FormatViolations(viols))
	}

	t.Setenv("TX2_WIRE_GATE", "observe")
	viols, mode := g.CheckOutbound(invented)
	if mode != GateObserve || len(viols) == 0 {
		t.Fatalf("observe: mode=%s viols=%d, want observe + 違規記錄", mode, len(viols))
	}
	if err := g.GateOutbound(invented); err != nil {
		t.Fatalf("observe 模式只記錄不擋, got err=%v", err)
	}
	// 已知形在 enforce 下也不可拒發（既有 PASS 路徑不被破壞）。
	t.Setenv("TX2_WIRE_GATE", "enforce")
	if err := g.GateOutbound(wgHex(t, fixtureGolden51B)); err != nil {
		t.Fatalf("enforce 拒發了已知形: %v", err)
	}
	if err := g.GateOutbound(invented); err == nil {
		t.Fatal("enforce 模式發明形應拒發（error）")
	} else if !strings.Contains(err.Error(), "0x0000") {
		t.Fatalf("拒發錯誤應含 op: %v", err)
	}
}

func wgHex(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatalf("hex %q: %v", s, err)
	}
	return b
}

// DefaultGate：路徑探測（cwd=src/internal/protocol → ../../../data/wire）
// 必須啟用——regression：曾因少一層 Dir 變成 data/data/wire 而靜默停用。
func TestWireGateDefaultGateEnabled(t *testing.T) {
	g := DefaultGate()
	if !g.Enabled() {
		t.Fatal("DefaultGate 未啟用（形庫路徑探測失敗）")
	}
	if g.ShapeCount() < 1000 {
		t.Fatalf("DefaultGate 形數 %d 過少", g.ShapeCount())
	}
}
