package protocol

// wiregate.go — P3 發幀前驗形閘（wire-shape gate）。
//
// 目的（pk-a49ecaf6：Go 發明幀形＝三次崩潰根因之一）：每幀發出前比對
// 兩個知識源，未知形回報違規明細（op、hex 前綴、最接近 golden 形）：
//   1. data/wire/*.json declarative spec（orig_samples 即已知形，ORIG 出處）
//   2. data/wire/golden_shapes.json（tools/wire_shapes/gen_golden_shapes.py
//      由 capture/golden-session-1222/analysis/frames.json 72,054 幀抽取的
//      (outer op, 內部 op, 長度級, 恆定前綴) 形庫）
//
// 模式（env TX2_WIRE_GATE，GateMode()）：
//   observe（預設/未設/未知值）— 驗形、只記錄不擋
//   enforce                    — 違規幀拒發（GateOutbound 回 error，呼叫端丟棄）
//   off                        — 完全跳過
//
// 形語義與生成腳本逐位對齊：
//   - outer op = u16le @0；信封幀（0x019c 9c01 down / 0x01b8 b8 up）在 len>=8
//     時另取內部 op = u16le @6（payload 首 2B）；sess4 @2..6 一律不比。
//   - 正規化形 = group 內恆定位元組前綴（'??' 遮罩變動位，樣本<5 全遮罩）
//     ＋ 全長度集合。
//   - lane gate-fix-wiring #12（2026-12-30）：形庫 schema 2
//     golden_shapes.v2.json 改真 op byte（byte@6）為內部 key（91a/91b spec：
//     v1 LE16@6:8 的 byte7 混 movement x-float 低 byte／bodyLen 高 byte）＋
//     eid 位（信封 bytes 9..12）遮罩＋ 0x8200 公式化長度級（len=0x23+
//     name_len，Lane 89）。閘對 v1（LE16）key 未命中時退試 byte-op key；
//     載 v2 用 LoadWireGateFile／TX2_WIRE_GATE_DATA，v1 正本預設不變。
//
// 純檢查不依賴 env：ValidateFrameShape 恆回違規清單（空＝PASS）；
// 模式只在 CheckOutbound / GateOutbound 生效。

import (
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"path/filepath"
	"strings"
	"sync"
)

// 信封 outer op（與 gen_golden_shapes.py ENVELOPE_OUTER 一致）
const (
	wireOuterDownEnvelope = 0x019C // 9c01: tag2+sess4+payload(inner op@6)+trailer
	wireOuterUpEnvelope   = 0x01B8 // b8:   tag2+sess4+payload(inner op@6)+ack4
)

// 閘模式
const (
	GateOff     = "off"
	GateObserve = "observe"
	GateEnforce = "enforce"
)

// ---------------------------------------------------------------- 形庫類型

// goldenShape：形庫單條（golden_shapes.json "shapes" 元素）
type goldenShape struct {
	OuterOp     string   `json:"outer_op"`
	InnerOp     *string  `json:"inner_op"`
	Count       int      `json:"count"`
	Flows       []string `json:"flows"`
	Lengths     []int    `json:"lengths"`
	LengthClass struct {
		Min int `json:"min"`
		Max int `json:"max"`
	} `json:"length_class"`
	// schema 2（lane gate-fix-wiring #12）：公式化長度級——len = base+var，
	// var ∈ [min_var, max_var]（0x8200：len=0x23+name_len，Lane 89 實證；
	// 0x80/0x81 無已證公式，維持離散集）。
	LengthFormula *lenFormula `json:"length_formula,omitempty"`
	PrefixOffset  int         `json:"prefix_offset"`
	Prefix        string      `json:"prefix"` // 16 進位，變動位元組為 '??'
	ConstBytes    int         `json:"const_bytes"`
	MaskedBytes   int         `json:"masked_bytes"`
	Samples       []string    `json:"samples"`

	// 載入時預解析
	key        string // "outer|inner"（inner 空＝非信封）
	pfxBytes   []byte
	pfxMask    []bool // true＝該位置恆定、須比對
	nearestLen func(n int) int
}

// lenFormula：形庫 schema 2 公式化長度級。Var 為欄位名（人讀）；
// ok 判定長度是否落 [base+min_var, base+max_var] 連續級內。
type lenFormula struct {
	Var    string `json:"var"`
	Base   int    `json:"base"`
	MinVar int    `json:"min_var"`
	MaxVar int    `json:"max_var"`
}

func (f *lenFormula) ok(n int) bool {
	v := n - f.Base
	return v >= f.MinVar && v <= f.MaxVar
}

type goldenShapesFile struct {
	Schema                 int            `json:"schema"`
	Source                 string         `json:"source"`
	SourceFrameCount       int            `json:"source_frame_count"`
	ShapeCount             int            `json:"shape_count"`
	DroppedSingletonGroups int            `json:"dropped_singleton_groups"`
	MinShapeCount          int            `json:"min_shape_count"`
	Shapes                 []*goldenShape `json:"shapes"`
}

// Violation：驗形違規明細
type Violation struct {
	Op           string // outer op hex，如 "0x0198"
	InnerOp      string // 內部 op hex；非信封幀為 ""
	Kind         string // unknown-op | unknown-inner | bad-length | prefix-mismatch | too-short
	HexPrefix    string // 幀前 8 位元組 hex（不足則全幀）
	Detail       string // 人讀明細（引 spec 檔名／golden 形）
	NearestOp    string // 最接近 golden 形的 outer op
	NearestInner string
	NearestDist  int    // 恆定位置不符數（0＝形同、僅長度異）
	NearestLen   int    // 最接近 golden 形的最近長度級
	Source       string // tag 命中的 spec："spec:<frame>"；無則 ""
}

func (v *Violation) String() string {
	inner := ""
	if v.InnerOp != "" {
		inner = " inner=" + v.InnerOp
	}
	return fmt.Sprintf("%s%s %s hex=%s nearest=%s/%s dist=%d len~%d src=%s: %s",
		v.Op, inner, v.Kind, v.HexPrefix, v.NearestOp, v.NearestInner,
		v.NearestDist, v.NearestLen, v.Source, v.Detail)
}

// FormatViolations：多條違規合一行（log 用）
func FormatViolations(vs []Violation) string {
	parts := make([]string, len(vs))
	for i := range vs {
		parts[i] = vs[i].String()
	}
	return strings.Join(parts, "; ")
}

// ---------------------------------------------------------------- spec 側

type wgSpecField struct {
	Name   string `json:"name"`
	Type   string `json:"type"`
	Offset int    `json:"offset"`
}

type wgSpecSample struct {
	Hex  string `json:"hex"`
	Desc string `json:"desc"`
}

type wgSpecDoc struct {
	Frame       string         `json:"frame"`
	Fields      []wgSpecField  `json:"fields"`
	OrigSamples []wgSpecSample `json:"orig_samples"`

	name       string       // 檔名（含 spec: 前綴於 Source）
	tag        uint16       // offset0 u16le_const 值
	sampleLens map[int]bool // orig_samples 全長度集合
}

// ---------------------------------------------------------------- WireGate

// WireGate：驗形閘。enabled=false（形庫載入失敗）時一律放行——
// 閘自身的失敗不可阻斷發幀路徑。
type WireGate struct {
	enabled    bool
	byKey      map[string]*goldenShape
	specsByTag map[uint16][]*wgSpecDoc
	shapeList  []*goldenShape
	source     string
	shapeCount int
}

// LoadWireGate：root＝repo 根（內含 data/wire/）。預設載 v1 正本
// golden_shapes.json；A/B 測試 v2 形庫用 LoadWireGateFile 指定檔。
func LoadWireGate(root string) (*WireGate, error) {
	return LoadWireGateFile(filepath.Join(root, "data", "wire", "golden_shapes.json"))
}

// LoadWireGateFile：載入指定形庫檔（v1 schema 1／v2 schema 2 皆可；
// spec 側取同目錄 *.json，golden_shapes* 本身跳過）。lane gate-fix-wiring
// #12：v2 A/B 測試／TX2_WIRE_GATE_DATA 入口。
func LoadWireGateFile(shapesPath string) (*WireGate, error) {
	raw, err := os.ReadFile(shapesPath)
	if err != nil {
		return nil, fmt.Errorf("wire-gate 形庫: %w", err)
	}
	var sf goldenShapesFile
	if err := json.Unmarshal(raw, &sf); err != nil {
		return nil, fmt.Errorf("wire-gate 形庫解析 %s: %w", shapesPath, err)
	}
	g := &WireGate{
		enabled:    true,
		byKey:      make(map[string]*goldenShape, len(sf.Shapes)),
		specsByTag: make(map[uint16][]*wgSpecDoc),
		shapeList:  sf.Shapes,
		source:     sf.Source,
		shapeCount: len(sf.Shapes),
	}
	for _, s := range sf.Shapes {
		s.key = shapeKey(s.OuterOp, ptrVal(s.InnerOp))
		parseShapePrefix(s)
		lo := 1 << 30
		for _, l := range s.Lengths {
			if l < lo {
				lo = l
			}
		}
		s.nearestLen = func(n int) int { return closestLen(s.Lengths, n) }
		if _, dup := g.byKey[s.key]; !dup {
			g.byKey[s.key] = s
		}
	}
	// spec 側：形庫同目錄 *.json（golden_shapes* 本身跳過——v2 亦然）
	specDir := filepath.Dir(shapesPath)
	entries, _ := os.ReadDir(specDir)
	for _, e := range entries {
		name := e.Name()
		if e.IsDir() || !strings.HasSuffix(name, ".json") ||
			strings.HasPrefix(name, "golden_shapes") {
			continue
		}
		sraw, err := os.ReadFile(filepath.Join(specDir, name))
		if err != nil {
			continue
		}
		var doc wgSpecDoc
		if err := json.Unmarshal(sraw, &doc); err != nil {
			continue
		}
		if len(doc.Fields) == 0 || doc.Fields[0].Type != "u16le_const" || doc.Fields[0].Offset != 0 {
			continue
		}
		if len(doc.OrigSamples) == 0 {
			continue
		}
		sb, err := hex.DecodeString(doc.OrigSamples[0].Hex)
		if err != nil || len(sb) < 2 {
			continue
		}
		doc.name = strings.TrimSuffix(name, ".json")
		doc.tag = binary.LittleEndian.Uint16(sb[:2])
		doc.sampleLens = make(map[int]bool, len(doc.OrigSamples))
		for _, sm := range doc.OrigSamples {
			doc.sampleLens[len(sm.Hex)/2] = true
		}
		g.specsByTag[doc.tag] = append(g.specsByTag[doc.tag], &doc)
	}
	return g, nil
}

func parseShapePrefix(s *goldenShape) {
	n := len(s.Prefix) / 2
	s.pfxBytes = make([]byte, n)
	s.pfxMask = make([]bool, n)
	for i := 0; i < n; i++ {
		tok := s.Prefix[i*2 : i*2+2]
		if tok == "??" {
			s.pfxMask[i] = false
			s.pfxBytes[i] = 0
		} else {
			s.pfxMask[i] = true
			b, _ := hex.DecodeString(tok)
			s.pfxBytes[i] = b[0]
		}
	}
	// crash-491533 round 2（Lane 91；87 報告 §2）：golden-1222 是單一
	// session（玩家 eid=2），entity-method body 頭 4B（信封幀 bytes
	// 9..12＝[inner op@6][BE16 len@7..9] 之後的 body[0:4] eid u32）被
	// 生成器當恆定「02 00 00 00」→ 我方 eid≠2 的同構幀全數
	// prefix-mismatch 偽陽性（0x00f1 34B／0x00e5·0x00e6 實錄）。信封形
	// 一律遮罩 bytes 9..12；非信封形（0x0f00 等）eid 位置不同、不動。
	if ptrVal(s.InnerOp) != "" {
		for i := 9; i < 13 && i < n; i++ {
			s.pfxMask[i] = false
		}
	}
}

func shapeKey(outer, inner string) string { return outer + "|" + inner }

func ptrVal(p *string) string {
	if p == nil {
		return ""
	}
	return *p
}

func closestLen(lengths []int, n int) int {
	best := lengths[0]
	for _, l := range lengths {
		if abs(l-n) < abs(best-n) {
			best = l
		}
	}
	return best
}

func abs(x int) int {
	if x < 0 {
		return -x
	}
	return x
}

// ---------------------------------------------------------------- 查詢 API

// ShapeCount：形庫條數。
func (g *WireGate) ShapeCount() int { return g.shapeCount }

// Enabled：形庫是否載入成功（false＝停用閘，恆放行）。
func (g *WireGate) Enabled() bool { return g != nil && g.enabled }

// Shape：以 (outer op hex, 內部 op hex) 查形；inner 傳 "" 查非信封形。
func (g *WireGate) Shape(outer, inner string) *goldenShape {
	if g == nil || !g.enabled {
		return nil
	}
	return g.byKey[shapeKey(outer, inner)]
}

// outerInnerOp：與生成腳本逐位對齊的 (outer, 內部 op) 抽取。
func outerInnerOp(frame []byte) (uint16, string, bool) {
	if len(frame) < 2 {
		return 0, "", false
	}
	outer := binary.LittleEndian.Uint16(frame[:2])
	if (outer == wireOuterDownEnvelope || outer == wireOuterUpEnvelope) && len(frame) >= 8 {
		return outer, fmt.Sprintf("0x%04x", binary.LittleEndian.Uint16(frame[6:8])), true
	}
	return outer, "", false
}

// ValidateFrameShape：純驗形（不受 TX2_WIRE_GATE 影響）。
// 形庫未載入（enabled=false）→ 恆 PASS（閘不得自己變成阻斷點）。
func (g *WireGate) ValidateFrameShape(frame []byte) []Violation {
	if g == nil || !g.enabled {
		return nil
	}
	if len(frame) < 2 {
		return []Violation{{
			Op: "-", Kind: "too-short",
			HexPrefix: hex.EncodeToString(frame),
			Detail:    fmt.Sprintf("幀長 %d < 2，無 outer op", len(frame)),
		}}
	}
	outer, inner, isEnv := outerInnerOp(frame)
	opHex := fmt.Sprintf("0x%04x", outer)
	prefixHex := frame[:min(8, len(frame))]
	hp := hex.EncodeToString(prefixHex)

	// 1) spec 側：tag 命中且長度 ∈ orig_samples 長度集 → PASS
	specHit := ""
	specOK := false
	for _, sp := range g.specsByTag[outer] {
		specHit = "spec:" + sp.name
		if sp.sampleLens[len(frame)] {
			specOK = true
			break
		}
	}
	// 2) golden 側：形 key 命中＋長度級＋恆定前綴 → PASS
	key := shapeKey(opHex, inner)
	shape := g.byKey[key]
	if shape == nil && isEnv && len(frame) >= 7 {
		// schema 2（lane gate-fix-wiring #12a）：真 op byte＝byte@6
		// （91a/91b spec；v1 LE16@6:8 的 byte7 混 movement x-float 低
		// byte／bodyLen 高 byte）——v1（LE16）key 未命中時退試 byte-op key。
		shape = g.byKey[shapeKey(opHex, fmt.Sprintf("0x%02x", frame[6]))]
	}
	goldenOK := false
	if shape != nil && shapePrefixOK(shape, frame) {
		if lenIn(shape.Lengths, len(frame)) {
			goldenOK = true
		} else if f := shape.LengthFormula; f != nil && f.ok(len(frame)) {
			goldenOK = true // 公式化長度級（schema 2）：0x8200 len=0x23+name_len 等
		}
	}
	// 例外（crash-491533 round 2 P1(c)）：e5/e6/0006 長度級恆以 golden
	// 形為準、不得借 spec 傘形過關——aoi_9c01_storm 傘形的 ORIG 長度集
	// 含 21B（inner 0x000c/0x0c51 樣本），會令 21B e5 偽 PASS。
	if specOK && !(isEnv && envelopeLenClassOps[inner]) {
		return nil
	}
	if goldenOK {
		return nil
	}

	// 3) 違規明細＋最接近 golden 形
	nearest, dist := g.nearestShape(frame, opHex, inner)
	v := Violation{
		Op: opHex, InnerOp: inner,
		HexPrefix: hp,
		Source:    specHit,
	}
	if nearest != nil {
		v.NearestOp = nearest.OuterOp
		v.NearestInner = ptrVal(nearest.InnerOp)
		v.NearestDist = dist
		v.NearestLen = nearest.nearestLen(len(frame))
	}
	switch {
	case shape == nil && isEnv:
		v.Kind = "unknown-inner"
		v.Detail = fmt.Sprintf("長度 %d：%s 內部 op %s 無 golden 形（形庫源 %s）",
			len(frame), opHex, inner, g.source)
	case shape == nil:
		v.Kind = "unknown-op"
		v.Detail = fmt.Sprintf("長度 %d：outer op %s 無 golden 形（形庫源 %s）",
			len(frame), opHex, g.source)
	case !lenIn(shape.Lengths, len(frame)):
		v.Kind = "bad-length"
		v.Detail = fmt.Sprintf("長度 %d 不在 golden 長度級內（%d..%d）",
			len(frame), shape.LengthClass.Min, shape.LengthClass.Max)
		if f := shape.LengthFormula; f != nil {
			v.Detail += fmt.Sprintf("；公式級 %s %d..%d 亦不含",
				f.Var, f.Base+f.MinVar, f.Base+f.MaxVar)
		}
		if specHit != "" {
			v.Detail += fmt.Sprintf("；%s spec 樣本長度亦不含 %d", specHit, len(frame))
		}
	default:
		v.Kind = "prefix-mismatch"
		v.Detail = fmt.Sprintf("恆定前綴不符（golden 形 %s）", shape.Prefix)
	}
	return []Violation{v}
}

func shapePrefixOK(s *goldenShape, frame []byte) bool {
	if len(frame) < len(s.pfxBytes) {
		return false
	}
	for i := range s.pfxBytes {
		if s.pfxMask[i] && frame[i] != s.pfxBytes[i] {
			return false
		}
	}
	return true
}

// nearestShape：全形庫線性掃描——恆定位置不符數最小者；
// 平手取長度距離近者，再取 count 大者。
func (g *WireGate) nearestShape(frame []byte, opHex, inner string) (*goldenShape, int) {
	var best *goldenShape
	bestDist := 1 << 30
	bestLenDist := 1 << 30
	for _, s := range g.shapeList {
		dist := 0
		n := len(s.pfxBytes)
		if len(frame) < n {
			n = len(frame)
			dist += len(s.pfxBytes) - len(frame) // 短幀：未及位視為不符
		}
		for i := 0; i < n; i++ {
			if s.pfxMask[i] && frame[i] != s.pfxBytes[i] {
				dist++
			}
		}
		ld := abs(s.nearestLen(len(frame)) - len(frame))
		if dist < bestDist || (dist == bestDist && ld < bestLenDist) {
			best, bestDist, bestLenDist = s, dist, ld
		}
	}
	return best, bestDist
}

func lenIn(lengths []int, n int) bool {
	for _, l := range lengths {
		if l == n {
			return true
		}
	}
	return false
}

func min(a, b int) int {
	if a < b {
		return a
	}
	return b
}

// ---------------------------------------------------------------- 模式與接線

// enforceAlwaysKeys：無視全域 observe 模式必擋嘅形族（shapeKey
// "outer|inner"）。crash-491533（2026-12-30）：BuildLeaveAoI 6B 短形
// [00][0f][eid] 直送真機 → 0x0F varlen stub 把 eid 低 16-bit 當 len →
// parse dislocation → C0000005；session 實錄 503 幀全 flag 但 observe
// 照放。golden 0x0f00 只有 8B [00][0f][BE16 len][eid]。
// crash-491533 round 2（Lane 91）加三條長度級：0x019c/0x00e5·0x00e6 恆
// 26B、0x019c/0x0006 恆 15B（87 報告 §4 P1(c)）——session1 21B e5/e6、
// session2 34/44/46B 0x0006 同為 raw-b8 信封族成員。
var enforceAlwaysKeys = map[string]bool{
	"0x0f00|":       true,
	"0x019c|0x00e5": true,
	"0x019c|0x00e6": true,
	"0x019c|0x0006": true,
}

// envelopeLenClassOps：P1(c) 三個 inner op 長度級恆以 golden 形為準
// （不得借 spec 傘形過關，見 ValidateFrameShape）。
var envelopeLenClassOps = map[string]bool{
	"0x00e5": true,
	"0x00e6": true,
	"0x0006": true,
}

// escalateFamily：幀屬恆擋族且驗形違規 → mode 升 enforce；
// off 維持 off（操作員明確關閘），無違規不動。
func escalateFamily(frame []byte, viols []Violation, mode string) string {
	if mode == GateOff || len(viols) == 0 || len(frame) < 2 {
		return mode
	}
	outer, inner, _ := outerInnerOp(frame)
	opHex := fmt.Sprintf("0x%04x", outer)
	if enforceAlwaysKeys[shapeKey(opHex, inner)] {
		return GateEnforce
	}
	// schema 2（lane gate-fix-wiring #11b）：v2 形庫以真 op byte（byte@6）
	// 為 key——恆擋清單同時認 byte-op 形（如 "0x019c|0xe5"），待批
	// enforce 接線批准後可用 v2 語法（P4 §4-C5）。
	if len(frame) >= 7 && enforceAlwaysKeys[shapeKey(opHex, fmt.Sprintf("0x%02x", frame[6]))] {
		return GateEnforce
	}
	return mode
}

// GateMode：TX2_WIRE_GATE — off / observe（預設・未設・未知值） / enforce。
func GateMode() string {
	switch strings.ToLower(strings.TrimSpace(os.Getenv("TX2_WIRE_GATE"))) {
	case GateOff:
		return GateOff
	case GateEnforce:
		return GateEnforce
	default:
		return GateObserve
	}
}

// CheckOutbound：回 (違規清單, 當前模式)。off → (nil, off)。
func (g *WireGate) CheckOutbound(frame []byte) ([]Violation, string) {
	mode := GateMode()
	if mode == GateOff {
		return nil, mode
	}
	viols := g.ValidateFrameShape(frame)
	return viols, escalateFamily(frame, viols, mode)
}

// GateOutbound：發幀前閘。observe/off → nil（只記錄由呼叫端處理）；
// enforce 且違規 → error（呼叫端須丟棄該幀）。
func (g *WireGate) GateOutbound(frame []byte) error {
	viols, mode := g.CheckOutbound(frame)
	if len(viols) == 0 || mode != GateEnforce {
		return nil
	}
	return errors.New("wire-gate enforce 拒發: " + FormatViolations(viols))
}

// ---- 套件級預設閘（程序內單例；路徑探測失敗 → 恆放行的停用閘） ----

var (
	defaultGateOnce sync.Once
	defaultGate     *WireGate
)

// DefaultGate：延遲載入的套件級閘。TX2_WIRE_GATE_DATA 若設定，指向形庫
// 檔本身（v2 A/B 測試：TX2_WIRE_GATE_DATA=<repo>/data/wire/
// golden_shapes.v2.json，lane gate-fix-wiring #12）；載入失敗印警告並退回
// 預設探測。探測順序：cwd/data/wire → ../../../data/wire（src/internal/*）
// → ../data/wire（bin/ 與 data/ 同層）。全部落空 → enabled=false。
func DefaultGate() *WireGate {
	defaultGateOnce.Do(func() {
		if p := os.Getenv("TX2_WIRE_GATE_DATA"); p != "" {
			g, err := LoadWireGateFile(p)
			if err == nil {
				defaultGate = g
				return
			}
			fmt.Fprintf(os.Stderr,
				"wire-gate: TX2_WIRE_GATE_DATA=%s 載入失敗（退回預設探測）: %v\n", p, err)
		}
		cands := []string{
			filepath.Join("data", "wire", "golden_shapes.json"),
			filepath.Join("..", "..", "..", "data", "wire", "golden_shapes.json"),
			filepath.Join("..", "data", "wire", "golden_shapes.json"),
		}
		for _, p := range cands {
			if st, err := os.Stat(p); err == nil && !st.IsDir() {
				root := filepath.Dir(filepath.Dir( // data/wire/golden_shapes.json → repo 根
					filepath.Dir(p)))
				g, err := LoadWireGate(root)
				if err != nil {
					fmt.Fprintf(os.Stderr, "wire-gate: 形庫載入失敗（閘停用）: %v\n", err)
					defaultGate = &WireGate{}
					return
				}
				defaultGate = g
				return
			}
		}
		defaultGate = &WireGate{} // 探測落空：停用（恆放行）
	})
	return defaultGate
}

// CheckOutbound：套件級入口（server 發幀路徑呼叫）。
func CheckOutbound(frame []byte) ([]Violation, string) {
	mode := GateMode()
	if mode == GateOff {
		return nil, mode
	}
	viols := DefaultGate().ValidateFrameShape(frame)
	if len(viols) > 0 {
		mode = escalateFamily(frame, viols, mode) // 0x0f00 族恆 enforce（crash-491533）
		// lane gate-fix-wiring #11a（P4 §4-C6）：黑盒事件必須印 escalate
		// 後 mode——修前喺 escalate 之前調用，恆擋族真擋咗都印
		// observe(擋=false)，enforce 生效與否 log 不可辨。
		bbWireViolation(frame, viols, mode)
	}
	return viols, mode
}
