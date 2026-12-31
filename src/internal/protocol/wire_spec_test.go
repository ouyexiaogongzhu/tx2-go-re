package protocol

// wire_spec_test.go — Data isolation Phase 1 (Hybrid scope): generic
// declarative wire-spec validator over data/wire/*.json.
//
// Layer design (docs/superpowers/specs/2026-12-19-wire-protocol-spec-separation.md):
// builders stay imperative; the JSON specs externalize the ORIG-verified
// frame knowledge (field layout, provenance, ORIG samples, embeddings) and
// this test validates builder output + captures against them. Coexists with
// the six pre-existing golden tests (ccp_golden_test.go, ccp_modes_test.go,
// golden169*.go, aoi_storm_golden_test.go, gmchat/stall) — none are modified.
//
// Provenance quarantine (plan v2.4): fixture bytes come ONLY from
// tx2-runtime/tx2-decompile/tx2-asset sources; lead/unknown fields never
// contribute to golden assertions (enforced by TestWireSpecDirQuarantine).
//
// Failure mode: every byte assertion reports the byte offset + context diff
// (assertBytesAt), per the task requirement.

import (
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"math"
	"os"
	"path/filepath"
	"sort"
	"strings"
	"testing"

	"tx2/internal/ccpattr"
)

// ---------------------------------------------------------------- types

type wireSpecField struct {
	Name       string `json:"name"`
	Type       string `json:"type"`
	Enc        string `json:"enc"`
	Offset     *int   `json:"offset"`
	TailOffset *int   `json:"tail_offset"`
	Provenance string `json:"provenance"`
	Source     string `json:"source"`
	Transform  string `json:"transform"`
	Note       string `json:"note"`
	RangeUI    string `json:"range_ui"`
	RangeProv  string `json:"range_provenance"`
}

type wireSpecSample struct {
	Hex        string         `json:"hex"`
	Desc       string         `json:"desc"`
	Decoded    map[string]any `json:"decoded"`
	Provenance string         `json:"provenance"`
	Sources    []string       `json:"sources"`
	Note       string         `json:"note"`
}

type wireSpecAbsOffset struct {
	Capture string `json:"capture"`
	Abs     int    `json:"abs"`
}

type wireSpecEmbedding struct {
	Frame       string              `json:"frame"`
	Builder     string              `json:"builder"`
	Location    string              `json:"location"`
	TailOffset  int                 `json:"tail_offset"`
	BodyFormula string              `json:"body_offset_formula"`
	AbsOffsets  []wireSpecAbsOffset `json:"verified_abs_offsets"`
	Provenance  string              `json:"provenance"`
	Note        string              `json:"note"`
}

type wireSpecDivergence struct {
	ID     string `json:"id"`
	Status string `json:"status"`
	Detail string `json:"detail"`
}

type wireIDEntry struct {
	Name      string `json:"name"`
	ID        int    `json:"id"`
	PropHex   string `json:"prop_hex"`
	MsgID0x40 string `json:"msgid_0x40"`
	Status    string `json:"status"`
	Evidence  string `json:"evidence"`
	Source    string `json:"source"`
	GoBuilder string `json:"go_builder"`
}

type wireSpec struct {
	SpecVersion   int                  `json:"spec_version"`
	Frame         string               `json:"frame"`
	Desc          string               `json:"desc"`
	Fields        []wireSpecField      `json:"fields"`
	OrigSamples   []wireSpecSample     `json:"orig_samples"`
	Embeddings    []wireSpecEmbedding  `json:"embeddings"`
	Divergences   []wireSpecDivergence `json:"divergences"`
	Entries       []wireIDEntry        `json:"entries"`
	EnvelopeForm  string               `json:"-"`
	EnvelopeProv  string               `json:"-"`
	StoredMapping json.RawMessage      `json:"stored_physique_mapping"`
}

// ---------------------------------------------------------------- loader

func wireSpecDir(t *testing.T) string {
	t.Helper()
	root, err := filepath.Abs("../../..") // src/internal/protocol -> repo root
	if err != nil {
		t.Fatal(err)
	}
	dir := filepath.Join(root, "data", "wire")
	if _, err := os.Stat(dir); err != nil {
		t.Fatalf("data/wire dir: %v", err)
	}
	return dir
}

func loadWireSpec(t *testing.T, name string) wireSpec {
	t.Helper()
	p := filepath.Join(wireSpecDir(t), name)
	raw, err := os.ReadFile(p)
	if err != nil {
		t.Fatalf("read spec %s: %v", p, err)
	}
	var s wireSpec
	if err := json.Unmarshal(raw, &s); err != nil {
		t.Fatalf("parse spec %s: %v", p, err)
	}
	// envelope lives in a nested object for char_create_c2
	var probe struct {
		Envelope *struct {
			Form       string `json:"form"`
			Provenance string `json:"provenance"`
		} `json:"envelope"`
	}
	_ = json.Unmarshal(raw, &probe)
	if probe.Envelope != nil {
		s.EnvelopeForm, s.EnvelopeProv = probe.Envelope.Form, probe.Envelope.Provenance
	}
	return s
}

func wireSpecNames(t *testing.T) []string {
	t.Helper()
	entries, err := os.ReadDir(wireSpecDir(t))
	if err != nil {
		t.Fatal(err)
	}
	var names []string
	for _, e := range entries {
		if e.IsDir() || !strings.HasSuffix(e.Name(), ".json") {
			continue
		}
		// golden_shapes.json 不是 declarative wire spec：它是 wire-shape gate
		// 的形庫（P3，tools/wire_shapes/gen_golden_shapes.py 由 ORIG golden
		// session 生成），無 fields/orig_samples spec 結構，自驗在
		// TestWireGateShapesFileLoaded／gen 腳本。不納入 spec 隔離檢查。
		// v2（lane gate-fix-wiring #12）：golden_shapes.v2.json 同為形庫
		// 非 spec——golden_shapes* 一律跳過。
		if strings.HasPrefix(e.Name(), "golden_shapes") {
			continue
		}
		names = append(names, e.Name())
	}
	sort.Strings(names)
	if len(names) == 0 {
		t.Fatal("no specs found in data/wire/")
	}
	return names
}

var trustedProvenance = map[string]bool{
	"tx2-runtime": true, "tx2-decompile": true, "tx2-asset": true,
}

// ---------------------------------------------------------------- helpers

// assertBytesAt asserts got[off:off+len(want)] == want, reporting the byte
// offset and a hex context diff on mismatch (task requirement: fail 時報
// byte offset diff).
func assertBytesAt(t *testing.T, got, want []byte, off int, what string) {
	t.Helper()
	if off < 0 || off+len(want) > len(got) {
		t.Fatalf("%s: window [%d:%d] exceeds output len %d", what, off, off+len(want), len(got))
	}
	for i := 0; i < len(want); i++ {
		if got[off+i] != want[i] {
			lo := off + i - 6
			if lo < 0 {
				lo = 0
			}
			hi := off + i + 6
			if hi > len(got) {
				hi = len(got)
			}
			t.Fatalf("%s: byte offset %d (window %d): got %02x want %02x\n got ctx: %x\nwant ctx: %x",
				what, off+i, off, got[off+i], want[i], got[lo:hi], want[lo:hi])
		}
	}
}

// assembleFields encodes decoded values per spec field list (offset+type+enc).
func assembleWireBytes(t *testing.T, s wireSpec, decoded map[string]any, total int) []byte {
	t.Helper()
	out := make([]byte, total)
	for _, f := range s.Fields {
		if f.Offset == nil {
			continue
		}
		v, ok := decoded[f.Name]
		if !ok {
			t.Fatalf("spec field %q missing from decoded sample", f.Name)
		}
		off := *f.Offset
		switch f.Type {
		case "u8":
			fv, ok := v.(float64)
			if !ok {
				t.Fatalf("field %s: decoded value %v not numeric", f.Name, v)
			}
			out[off] = byte(fv)
		case "f32":
			fv, ok := v.(float64)
			if !ok {
				t.Fatalf("field %s: decoded value %v not numeric", f.Name, v)
			}
			bits := math.Float32bits(float32(fv))
			if strings.EqualFold(f.Enc, "be") {
				binary.BigEndian.PutUint32(out[off:off+4], bits)
			} else {
				binary.LittleEndian.PutUint32(out[off:off+4], bits)
			}
		default:
			t.Fatalf("field %s: unsupported type %q", f.Name, f.Type)
		}
	}
	return out
}

// =============================================================== tests

// TestWireSpecDirQuarantine: every spec in data/wire/ parses; provenance
// tags are from the v2.4 vocabulary; fixture bytes (orig_samples) come ONLY
// from trusted tx2-* sources; lead/unknown fields never sit inside the
// sample-covered byte window (quarantine rule: they may not pin bytes).
func TestWireSpecDirQuarantine(t *testing.T) {
	allowedProv := map[string]bool{
		"tx2-runtime": true, "tx2-decompile": true, "tx2-asset": true,
		"lead": true, "unknown": true,
	}
	allowedStatus := map[string]bool{"verified": true, "lead": true, "unknown": true}
	for _, name := range wireSpecNames(t) {
		s := loadWireSpec(t, name)
		if s.SpecVersion != 1 {
			t.Errorf("%s: spec_version %d, want 1", name, s.SpecVersion)
		}
		if s.Frame == "" {
			t.Errorf("%s: missing frame name", name)
		}
		for _, f := range s.Fields {
			if !allowedProv[f.Provenance] {
				t.Errorf("%s: field %s provenance %q not in v2.4 vocabulary", name, f.Name, f.Provenance)
			}
			if f.Provenance != "" && !trustedProvenance[f.Provenance] && f.Source == "" {
				t.Errorf("%s: field %s provenance %s without source", name, f.Name, f.Provenance)
			}
			if f.RangeProv != "" && !allowedProv[f.RangeProv] {
				t.Errorf("%s: field %s range_provenance %q invalid", name, f.Name, f.RangeProv)
			}
		}
		for _, sm := range s.OrigSamples {
			if !trustedProvenance[sm.Provenance] {
				t.Errorf("%s: orig_sample %q provenance %q — fixture bytes require tx2-* source (quarantine rule 1)",
					name, sm.Hex, sm.Provenance)
			}
			if len(sm.Sources) == 0 {
				t.Errorf("%s: orig_sample %q has no sources", name, sm.Hex)
			}
			if _, err := hex.DecodeString(sm.Hex); err != nil {
				t.Errorf("%s: orig_sample %q not valid hex: %v", name, sm.Hex, err)
			}
			// quarantine: lead/unknown fields must not sit inside the
			// sample-covered window (they may not contribute fixture bytes)
			covered := len(sm.Hex) / 2
			for _, f := range s.Fields {
				var off int
				has := false
				if f.Offset != nil {
					off, has = *f.Offset, true
				} else if f.TailOffset != nil {
					off, has = *f.TailOffset, true
				}
				if has && off < covered && !trustedProvenance[f.Provenance] {
					t.Errorf("%s: field %s (provenance %s) sits at offset %d inside sample window (0..%d) — lead/unknown may not pin fixture bytes",
						name, f.Name, f.Provenance, off, covered-1)
				}
			}
		}
		for _, d := range s.Divergences {
			if !allowedStatus[d.Status] && d.Status != "unknown" {
				t.Errorf("%s: divergence %s status %q invalid", name, d.ID, d.Status)
			}
			if d.Detail == "" {
				t.Errorf("%s: divergence %s empty detail", name, d.ID)
			}
		}
		for _, e := range s.Entries {
			if !allowedStatus[e.Status] {
				t.Errorf("%s: wireid %s status %q not in {verified,lead,unknown}", name, e.Name, e.Status)
			}
			if e.Status != "unknown" && e.Source == "" {
				t.Errorf("%s: wireid %s status %s without source", name, e.Name, e.Status)
			}
		}
	}
}

// TestPhysique9SpecSelfConsistency: the physique9 fixture assembles
// byte-exact from the spec fields (decoded map -> bytes == orig_samples hex)
// and round-trips (hex -> decode per fields -> re-encode == hex).
func TestPhysique9SpecSelfConsistency(t *testing.T) {
	s := loadWireSpec(t, "physique9.json")
	if len(s.OrigSamples) == 0 {
		t.Fatal("physique9.json: no orig_samples")
	}
	sm := s.OrigSamples[0]
	raw, err := hex.DecodeString(sm.Hex)
	if err != nil {
		t.Fatal(err)
	}
	if len(raw) != 9 {
		t.Fatalf("physique9 fixture len %d, want 9", len(raw))
	}
	got := assembleWireBytes(t, s, sm.Decoded, 9)
	assertBytesAt(t, got, raw, 0, "physique9 fixture assembly")
	// round-trip: decode each field per spec and re-encode
	var back [9]byte
	copy(back[:], raw)
	for _, f := range s.Fields {
		if f.Offset == nil {
			continue
		}
		off := *f.Offset
		switch f.Type {
		case "u8":
			if v, ok := sm.Decoded[f.Name].(float64); ok && float64(back[off]) != v {
				t.Fatalf("field %s: fixture byte %d = %d, decoded says %v", f.Name, off, back[off], v)
			}
		case "f32":
			var bits uint32
			if strings.EqualFold(f.Enc, "be") {
				bits = binary.BigEndian.Uint32(back[off : off+4])
			} else {
				bits = binary.LittleEndian.Uint32(back[off : off+4])
			}
			if v, ok := sm.Decoded[f.Name].(float64); ok && math.Float32bits(float32(v)) != bits {
				t.Fatalf("field %s: fixture f32 bits %08x, decoded says %v", f.Name, bits, v)
			}
		}
	}
}

// TestPhysique9CCPEmbeddingBuilderGolden: the task's core golden — the CCP
// 0007 builder output must contain the ORIG-verified physique fixture
// 090100000000000080 at the spec-declared offset, byte-exact. Checked
// against (a) the live builder output, (b) the UX1 616B ORIG capture golden,
// (c) the origF frame 020 617B ORIG capture golden.
func TestPhysique9CCPEmbeddingBuilderGolden(t *testing.T) {
	s := loadWireSpec(t, "physique9.json")
	fixture, err := hex.DecodeString(s.OrigSamples[0].Hex)
	if err != nil {
		t.Fatal(err)
	}
	if len(fixture) != 9 {
		t.Fatalf("physique9 fixture len %d, want 9", len(fixture))
	}
	// (a) builder output
	ch := lv1School9CCP() // lv1 school9 ORIG live shape (UX1)
	ch.Physique9 = [9]byte(fixture)
	body := BuildCellPlayerFrame(CCPOrig155, ch)
	var ccpEmb *wireSpecEmbedding
	for i := range s.Embeddings {
		if s.Embeddings[i].Frame == "ccp_0007_createCellPlayer" {
			ccpEmb = &s.Embeddings[i]
		}
	}
	if ccpEmb == nil {
		t.Fatal("physique9.json: no ccp_0007 embedding")
	}
	// body layout: 32B header + 155B attr + namelen + name + tail
	off := 32 + 155 + 1 + len(ch.Name) + ccpEmb.TailOffset
	assertBytesAt(t, body, fixture, off, "CCP builder output physique @tail+"+fmt.Sprint(ccpEmb.TailOffset))
	if got := hex.EncodeToString(body[off : off+9]); got != s.OrigSamples[0].Hex {
		t.Fatalf("builder physique %s want %s", got, s.OrigSamples[0].Hex)
	}
	// (b) UX1 616B capture golden (ccp_modes_test.go)
	ux, err := hex.DecodeString(lv1School9GoldenHex)
	if err != nil {
		t.Fatal(err)
	}
	if len(ux) != 616 {
		t.Fatalf("UX1 golden len %d want 616", len(ux))
	}
	for _, vo := range ccpEmb.AbsOffsets {
		if strings.Contains(vo.Capture, "UX1") {
			assertBytesAt(t, ux, fixture, vo.Abs, "UX1 ORIG capture (616B) physique")
		}
	}
	// (c) origF frame 020 617B capture golden (inlined below)
	f020, err := hex.DecodeString(origF020GoldenHex)
	if err != nil {
		t.Fatal(err)
	}
	if len(f020) != 617 {
		t.Fatalf("origF frame020 golden len %d want 617", len(f020))
	}
	for _, vo := range ccpEmb.AbsOffsets {
		if strings.Contains(vo.Capture, "frame 020") {
			assertBytesAt(t, f020, fixture, vo.Abs, "origF frame020 ORIG capture (617B) physique")
		}
	}
}

// origF020GoldenHex — ORIG tw2106serverc v1.0.106 live capture, char 甲乙:
// capture/t10/t10_origF.txt "FRAME origF 020 S>C len=617" (world-entry CCP
// 0007). Provenance tx2-runtime. Byte-identical to the UX1 616B golden
// except the name node (UX1 -> 甲乙 GBK bcd7d2d2, len 3->4) and the header
// body length (0x0264 -> 0x0265); physique 090100000000000080 at abs 213
// (tail-relative 17).
const origF020GoldenHex = "00070265010000000000000000c0c5440000803f000097c300000000000000000000000000010200000000005c000000f0000000020000000000000000000000000000803f030000004a01300000000300000000000000000006000000030003000600040004000600030000000600060000000800000006000600000000000000000000000000030000000000000000001800000000000000000000000000000000000000000000000000000000000000ff0000000000000000000000000004bcd7d2d20000000000000000000000000000000000090100000000000080000000000000780001000000000000000000000000000000000000000000000000000000000000000000000000000106000600060006000600060006000600060006000600060006005c000000f0000000000000000000000000000000000002000000000000000000000000020000000580024b002e0580024b002e00000000000000000680027d71002e000000000000000000000680027d71002e0000000000000000000000000680027d71002e00000000000000000000000000000000060000001a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e0680027d71002e04000000000000000000000000000000000000000000000000000000000000"

// TestCCPOrig155JiaYiFrame020Parity: full-frame byte parity of the orig155
// builder against the ORIG 617B CCP capture (frame 020, char 甲乙) — the
// capture named in the task provenance chain (ORIG CCP 617B + fa00a4a +
// pk-6b2b9363). Complements TestCCPOrig155Lv1School9Parity (UX1 616B).
func TestCCPOrig155JiaYiFrame020Parity(t *testing.T) {
	raw, err := hex.DecodeString(origF020GoldenHex)
	if err != nil {
		t.Fatal(err)
	}
	ch := lv1School9CCP()
	ch.Name = "\xbc\xd7\xd2\xd2" // 甲乙 GBK wire bytes (origF frame 020)
	body := BuildCellPlayerFrame(CCPOrig155, ch)
	frame := append([]byte{0x00, 0x07}, byte(len(body)>>8), byte(len(body)))
	frame = append(frame, body...)
	if len(frame) != len(raw) {
		t.Fatalf("frame len %d, golden %d", len(frame), len(raw))
	}
	for i := range raw {
		if frame[i] != raw[i] {
			lo := i - 8
			if lo < 0 {
				lo = 0
			}
			t.Fatalf("byte %d: got %02x want %02x (ctx got=%x want=%x)",
				i, frame[i], raw[i], frame[lo:i+8], raw[lo:i+8])
		}
	}
	// explicit spec-driven physique assertion (belt and braces)
	s := loadWireSpec(t, "physique9.json")
	fixture, _ := hex.DecodeString(s.OrigSamples[0].Hex)
	assertBytesAt(t, frame, fixture, 213, "frame020 physique abs 213")
}

// TestCreateFormatSpecAnchors: the C2 create-format spec samples must be
// byte-exact against the ORIG capture anchors, and the 9B tail must
// reassemble byte-exact from the spec fields (quarantine: only tx2-runtime
// fields feed the fixture — TestWireSpecDirQuarantine enforces the window).
func TestCreateFormatSpecAnchors(t *testing.T) {
	s := loadWireSpec(t, "char_create_c2.json")
	if len(s.OrigSamples) < 2 {
		t.Fatal("char_create_c2.json: want 2 orig_samples")
	}
	// ORIG capture anchors (inlined from capture files, provenance in spec):
	// frame 009 varlen-stripped name node + consumed 9B tail (probe values:
	// sex=1 face=0 rate=0.0 hair=0 hc=0x80 bp=0x3f)
	anchorJiaYi, err := hex.DecodeString("04bcd7d2d201000000000000803f")
	if err != nil {
		t.Fatal(err)
	}
	// live capture 20261218 ProbeChar C2 name node (name-only form)
	anchorProbe, err := hex.DecodeString("0950726f626543686172")
	if err != nil {
		t.Fatal(err)
	}
	if s.OrigSamples[0].Hex != hex.EncodeToString(anchorJiaYi) {
		t.Fatalf("sample0 %s want ORIG frame009 anchor %s", s.OrigSamples[0].Hex, hex.EncodeToString(anchorJiaYi))
	}
	if s.OrigSamples[1].Hex != hex.EncodeToString(anchorProbe) {
		t.Fatalf("sample1 %s want live ProbeChar anchor %s", s.OrigSamples[1].Hex, hex.EncodeToString(anchorProbe))
	}
	// reassemble the 9B tail (anchor bytes 5..14) from spec fields + decoded
	tailWant := anchorJiaYi[5:14]
	tailGot := make([]byte, 9)
	for _, f := range s.Fields {
		if f.TailOffset == nil || *f.TailOffset >= 9 {
			continue
		}
		v, ok := s.OrigSamples[0].Decoded[f.Name]
		if !ok {
			t.Fatalf("field %s missing from decoded", f.Name)
		}
		fv, ok := v.(float64)
		if !ok {
			t.Fatalf("field %s: %v not numeric", f.Name, v)
		}
		off := *f.TailOffset
		switch f.Type {
		case "u8":
			tailGot[off] = byte(fv)
		case "f32":
			if strings.EqualFold(f.Enc, "be") {
				binary.BigEndian.PutUint32(tailGot[off:off+4], math.Float32bits(float32(fv)))
			} else {
				binary.LittleEndian.PutUint32(tailGot[off:off+4], math.Float32bits(float32(fv)))
			}
		default:
			t.Fatalf("field %s unsupported type %q", f.Name, f.Type)
		}
	}
	assertBytesAt(t, tailGot, tailWant, 0, "C2 tail reassembly (frame009 anchor)")
	// quarantine spot-check: the 9B consumed-tail fields are all tx2-runtime
	for _, f := range s.Fields {
		if f.TailOffset != nil && *f.TailOffset < 9 && !trustedProvenance[f.Provenance] {
			t.Fatalf("field %s (tail_offset %d, provenance %s) feeds the fixture but is not tx2-*",
				f.Name, *f.TailOffset, f.Provenance)
		}
	}
}

// TestCharlistWireIDsTable: table integrity (12 entries, unique ids in
// 0..0x3f, hex consistency, provenance grading) + builder msgID consistency
// for every entry with a Go builder (roleName/shapeshift/exp) + the
// BuildEntityProperty msgID formula for the id-range entries.
func TestCharlistWireIDsTable(t *testing.T) {
	s := loadWireSpec(t, "charlist_wireids.json")
	if len(s.Entries) != 12 {
		t.Fatalf("wireid table has %d entries, want 12", len(s.Entries))
	}
	seen := map[int]string{}
	for _, e := range s.Entries {
		if e.ID < 0 || e.ID > 0x3f {
			t.Errorf("%s: id %d outside prop range 0..0x3f", e.Name, e.ID)
		}
		if prev, dup := seen[e.ID]; dup {
			t.Errorf("ids collide: %s and %s both %d", prev, e.Name, e.ID)
		}
		seen[e.ID] = e.Name
		if want := fmt.Sprintf("0x%x", e.ID); e.PropHex != want {
			t.Errorf("%s: prop_hex %s want %s", e.Name, e.PropHex, want)
		}
		if want := fmt.Sprintf("0x%x", 0x40|e.ID); e.MsgID0x40 != want {
			t.Errorf("%s: msgid_0x40 %s want %s", e.Name, e.MsgID0x40, want)
		}
	}
	byName := map[string]wireIDEntry{}
	for _, e := range s.Entries {
		byName[e.Name] = e
	}
	// builder msgID consistency: BuildClientInterface output =
	// [b8 01][a5 u32][msgID u8][len BE16][body][a6 u32] -> msgID at [6]
	checkBuilder := func(name string, out []byte) {
		t.Helper()
		e := byName[name]
		if len(out) < 7 {
			t.Fatalf("%s: builder output too short (%d)", name, len(out))
		}
		if out[0] != 0xb8 || out[1] != 0x01 {
			t.Fatalf("%s: unexpected wrapper %x", name, out[:2])
		}
		if got := out[6] & 0x3f; int(got) != e.ID {
			t.Fatalf("%s: builder msgID prop %d, spec id %d", name, got, e.ID)
		}
	}
	if e, ok := byName["roleName"]; ok && e.GoBuilder != "" {
		checkBuilder("roleName", BuildRoleNameProperty(1, "A", 0, 0))
	}
	if e, ok := byName["shapeshift"]; ok && e.GoBuilder != "" {
		checkBuilder("shapeshift", BuildShapeshiftProperty(1, 1, 0, 0, 0))
	}
	if e, ok := byName["exp"]; ok && e.GoBuilder != "" {
		checkBuilder("exp", BuildExpPropUpdate(1, 100, 0, 0))
	}
	// msgID formula pin for the direct BuildEntityProperty ids
	for _, name := range []string{"hp", "sp", "pp", "isAlive"} {
		e, ok := byName[name]
		if !ok {
			t.Fatalf("missing entry %s", name)
		}
		out := BuildEntityProperty(1, uint64(e.ID), []byte{0}, 0, 0, 0)
		if len(out) < 7 || out[6]&0x3f != byte(e.ID) {
			t.Fatalf("%s: BuildEntityProperty msgID prop %x, want %d", name, out[6]&0x3f, e.ID)
		}
	}
}

// =============================================================== attr specs
//
// S1 attrstream lock-in (plan v5.0 Track S1, 2026-12-20). The three CCP 0007
// attr-stream formats each carry a data/wire/ccp_attr_*.json spec; exactly
// one is canonical (the ORIG byte-exact one, ccp_attr_orig155) and the
// others are deprecated. ValidateAttrStream (tx2/internal/ccpattr) locks the
// byte-level shape of each format; these tests bind the specs to it.

// attrSpecs — the three CCP attr-stream format specs, canonical last.
var attrSpecs = []string{"ccp_attr_plain32.json", "ccp_attr_zword739.json", "ccp_attr_orig155.json"}

const attrSpecCanonical = "ccp_attr_orig155.json"

// specTopBool/String read extra top-level keys (canonical/status) the shared
// wireSpec struct does not model.
func specTopBool(t *testing.T, name, key string) bool {
	t.Helper()
	var top map[string]json.RawMessage
	raw, err := os.ReadFile(filepath.Join(wireSpecDir(t), name))
	if err != nil {
		t.Fatal(err)
	}
	if err := json.Unmarshal(raw, &top); err != nil {
		t.Fatal(err)
	}
	v, ok := top[key]
	if !ok {
		t.Fatalf("%s: missing top-level key %q", name, key)
	}
	var b bool
	if err := json.Unmarshal(v, &b); err != nil {
		t.Fatalf("%s: key %q not bool: %v", name, key, err)
	}
	return b
}

func specTopString(t *testing.T, name, key string) string {
	t.Helper()
	raw, err := os.ReadFile(filepath.Join(wireSpecDir(t), name))
	if err != nil {
		t.Fatal(err)
	}
	var top map[string]json.RawMessage
	if err := json.Unmarshal(raw, &top); err != nil {
		t.Fatal(err)
	}
	v, ok := top[key]
	if !ok {
		t.Fatalf("%s: missing top-level key %q", name, key)
	}
	var s string
	if err := json.Unmarshal(v, &s); err != nil {
		t.Fatalf("%s: key %q not string: %v", name, key, err)
	}
	return s
}

// TestAttrStreamSpecCanonicalSet: across the three CCP attr-stream specs
// exactly one is canonical and it is the ORIG byte-exact orig155 spec; the
// others are marked deprecated with a reason.
func TestAttrStreamSpecCanonicalSet(t *testing.T) {
	var canonical []string
	for _, name := range attrSpecs {
		isCanon := specTopBool(t, name, "canonical")
		status := specTopString(t, name, "status")
		switch {
		case isCanon:
			canonical = append(canonical, name)
			if status != "canonical" {
				t.Errorf("%s: canonical=true but status=%q", name, status)
			}
		default:
			if status != "deprecated" {
				t.Errorf("%s: canonical=false but status=%q, want deprecated", name, status)
			}
			if specTopString(t, name, "deprecated_reason") == "" {
				t.Errorf("%s: deprecated without deprecated_reason", name)
			}
		}
	}
	if len(canonical) != 1 || canonical[0] != attrSpecCanonical {
		t.Fatalf("canonical set = %v, want exactly [%s]", canonical, attrSpecCanonical)
	}
	// canonical spec must carry tx2-runtime fixture bytes
	s := loadWireSpec(t, attrSpecCanonical)
	if len(s.OrigSamples) == 0 {
		t.Fatalf("%s: canonical spec has no orig_samples", attrSpecCanonical)
	}
	if !trustedProvenance[s.OrigSamples[0].Provenance] {
		t.Fatalf("%s: canonical sample provenance %q not tx2-*", attrSpecCanonical, s.OrigSamples[0].Provenance)
	}
}

// TestAttrStreamCanonicalBlobVsORIGCaptures: the canonical 155B blob equals
// the blob region of BOTH lv1 ORIG captures byte-exact (origF frame 020 甲乙
// 617B and UX1 616B), and the lv70 golden #013 carries the same region
// layout (level/vitals/skill values differ by capture).
func TestAttrStreamCanonicalBlobVsORIGCaptures(t *testing.T) {
	s := loadWireSpec(t, attrSpecCanonical)
	if len(s.OrigSamples) == 0 {
		t.Fatal("canonical spec has no samples")
	}
	blob, err := hex.DecodeString(s.OrigSamples[0].Hex)
	if err != nil {
		t.Fatal(err)
	}
	if len(blob) != 155 {
		t.Fatalf("canonical blob len %d, want 155", len(blob))
	}
	f020, err := hex.DecodeString(origF020GoldenHex)
	if err != nil {
		t.Fatal(err)
	}
	ux, err := hex.DecodeString(lv1School9GoldenHex)
	if err != nil {
		t.Fatal(err)
	}
	// blob offset in a 0007 frame = [00 07][len BE16] + 32B header = 36
	assertBytesAt(t, f020, blob, 36, "origF frame 020 attr blob @36")
	assertBytesAt(t, ux, blob, 36, "UX1 616B attr blob @36")
	if blob[141] != 0xff {
		t.Fatalf("canonical blob[141]=%02x, want ff marker", blob[141])
	}
}

// TestValidateAttrStreamSpecLocked: every spec sample validates through
// ccpattr.ValidateAttrStream, and the live builders of all three modes
// validate too. Negative cases report the offending byte offset.
func TestValidateAttrStreamSpecLocked(t *testing.T) {
	// (a) plain32: spec sample IS the 32B body
	ps := loadWireSpec(t, "ccp_attr_plain32.json")
	pb, err := hex.DecodeString(ps.OrigSamples[0].Hex)
	if err != nil {
		t.Fatal(err)
	}
	if err := ccpattr.ValidateAttrStream(pb); err != nil {
		t.Fatalf("plain32 spec sample: %v", err)
	}
	// builder must agree
	if err := ccpattr.ValidateAttrStream(BuildCellPlayerFrame(CCPPlain32, lv1School9CCP())); err != nil {
		t.Fatalf("plain32 builder: %v", err)
	}
	// negative: truncated body
	if err := ccpattr.ValidateAttrStream(pb[:31]); err == nil {
		t.Fatal("plain32 truncated body: want error, got nil")
	}
	// negative: non-zero vehicleID
	bad := append([]byte{}, pb...)
	bad[4] = 0x01
	if err := ccpattr.ValidateAttrStream(bad); err == nil {
		t.Fatal("plain32 vehicleID!=0: want error, got nil")
	}

	// (b) orig155: rebuild a full body around the canonical blob
	os_ := loadWireSpec(t, attrSpecCanonical)
	blob, err := hex.DecodeString(os_.OrigSamples[0].Hex)
	if err != nil {
		t.Fatal(err)
	}
	ch := lv1School9CCP()
	ch.Physique9 = [9]byte{0x09, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80}
	ob := BuildCellPlayerFrame(CCPOrig155, ch)
	// builder blob must equal the canonical sample blob
	assertBytesAt(t, ob, blob, 32, "orig155 builder blob == canonical sample")
	if err := ccpattr.ValidateAttrStream(ob); err != nil {
		t.Fatalf("orig155 builder body: %v", err)
	}
	// negative: corrupt the ff marker at blob offset 141 (body offset 32+141=173)
	bad2 := append([]byte{}, ob...)
	bad2[173] = 0x00
	if err := ccpattr.ValidateAttrStream(bad2); err == nil {
		t.Fatal("orig155 blob[141] ff marker cleared: want error, got nil")
	}

	// (c) zword739: spec sample IS the full body (live capture)
	zs := loadWireSpec(t, "ccp_attr_zword739.json")
	zb, err := hex.DecodeString(zs.OrigSamples[0].Hex)
	if err != nil {
		t.Fatal(err)
	}
	if err := ccpattr.ValidateAttrStream(zb); err != nil {
		t.Fatalf("zword739 spec sample: %v", err)
	}
	if err := ccpattr.ValidateAttrStream(BuildCellPlayerFrame(CCPZword739, lv1School9CCP())); err != nil {
		t.Fatalf("zword739 builder: %v", err)
	}
	// negative: corrupt the 28B golden tail constants (last byte)
	bad3 := append([]byte{}, zb...)
	bad3[len(bad3)-1] ^= 0xff
	if err := ccpattr.ValidateAttrStream(bad3); err == nil {
		t.Fatal("zword739 tail constant corrupted: want error, got nil")
	}

	// (d) unknown shape rejected
	if err := ccpattr.ValidateAttrStream(make([]byte, 100)); err == nil {
		t.Fatal("unknown 100B shape: want error, got nil")
	}
}

// =============================================================== P4 build_* specs
//
// P4 wire-spec migration (feat/wire-shape-gate wave p2b-wave2, 2026-12-24):
// the Tier1 Build* frame shapes locked by golden169_test.go / golden169b_test.go
// are mirrored as field-level specs in data/wire/build_*.json. The golden tests
// stay untouched (byte-exact ground truth); this half is data-driven:
//
//  1. builder output must equal orig_samples[i] byte-exact,
//  2. every spec field must decode the golden bytes to the documented value,
//  3. the frame must reassemble from fields+decoded alone.
//
// Provenance: tx2-decompile (zword extract/decompiled/protocol--Build*.c refs +
// golden169 live-builder captures field-verified against them, per the golden169
// headers). Envelope forms (see build_client_interface spec for the full
// envelope layout): client_interface / client_interface_nolen / fixed.

type buildSpecCase struct {
	spec     string
	sample   int    // index into spec.orig_samples
	scope    string // "body" (fields relative to extracted body) | "frame"
	envelope string // "" | "client_interface" | "client_interface_nolen" | "fixed"
	build    func() []byte
}

var buildSpecCases = []buildSpecCase{
	{"build_login_status.json", 0, "body", "client_interface", func() []byte { return BuildLoginStatus(1, 2, "10.0.0.1", 0, 0) }},
	{"build_character_count.json", 0, "body", "client_interface", func() []byte { return BuildCharacterCount(1, 1, 3, 4, "劍俠", 0, 0) }},
	{"build_character_detail.json", 0, "body", "client_interface", func() []byte {
		return BuildCharacterDetail(0x1234, 1, "劍俠", 9, [25]byte{1, 2, 3}, 0x0102, [10]byte{9, 8, 7}, 0xff, 0, 0)
	}},
	{"build_create_entity.json", 0, "body", "client_interface", func() []byte {
		return BuildCreateEntity(7, 4, [3]float32{1.5, 2.5, 3.5}, [3]float64{0, 0, 0}, []byte{0xAA, 0xBB}, -1, 0, 0)
	}},
	{"build_create_base_player.json", 0, "body", "client_interface", func() []byte { return BuildCreateBasePlayer(1, 2, 0, 0) }},
	{"build_enter_aoi.json", 0, "body", "fixed", func() []byte { return BuildEnterAoI(7, 0xff, 0, 0) }},
	{"build_enter_aoi_on_vehicle.json", 0, "body", "fixed", func() []byte { return BuildEnterAoIOnVehicle(7, 9, 0xff, 0, 0) }},
	{"build_leave_aoi.json", 0, "body", "fixed", func() []byte { return BuildLeaveAoI(2, 0, 0) }},
	{"build_leave_aoi_batch.json", 0, "body", "client_interface", func() []byte { return BuildLeaveAoIBatch([]uint32{3, 4, 5}, -1, 0, 0) }},
	{"build_space_data.json", 0, "body", "client_interface", func() []byte {
		return BuildSpaceData(9, 0, 64, 64, 12, [16]uint32{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}, "江南", 0, 0)
	}},
	{"build_space_data_tod.json", 0, "body", "client_interface", func() []byte { return BuildSpaceDataTod(9, 0, 100, 200, 0.5, 1.5, 0, 0) }},
	{"build_space_data_remove_entry.json", 0, "body", "client_interface", func() []byte { return BuildSpaceDataRemoveEntry(9, 42, 0, 0) }},
	{"build_server_time.json", 0, "body", "client_interface", func() []byte { return BuildServerTime(3, 0x6b3404cb, 0x6b341016, 0, 0) }},
	{"build_cell_player_header_v.json", 0, "body", "client_interface", func() []byte {
		return BuildCellPlayerHeaderV(0x11223344, 0x55667788, [6]float32{1, 2, 3, 4, 5, 6}, []byte{0xDE, 0xAD}, 0, 0)
	}},
	{"build_update_entity.json", 0, "body", "client_interface", func() []byte { return BuildUpdateEntity(7, []byte{0x01, 0x02}, 0, 0x12, 0, 0) }},
	{"build_forced_position.json", 0, "body", "fixed", func() []byte { return BuildForcedPosition(7, 100, 200, 0.5, 1, 2, 3, 4, 5, 0, 0, 0) }},
	{"build_forced_position.json", 1, "body", "client_interface_nolen", func() []byte {
		return BuildForcedPosition(7, 100, 200, 0.5, 1, 2, 3, 4, 5, 0xffffffffffffffff, 0, 0)
	}},
	{"build_detailed_position.json", 0, "body", "fixed", func() []byte {
		return BuildDetailedPosition(7, [3]float32{1, 2, 3}, [3]float32{0, 0, -1}, [3]float32{9, 9, 9}, 0, 0)
	}},
	{"build_avatar_update_rel.json", 0, "body", "fixed", func() []byte { return BuildAvatarUpdateRel(7, 0, 0, -1, 1.5, 2.5, 3.5, 0, 0, 0) }},
	{"build_client_interface.json", 0, "frame", "", func() []byte { return BuildClientInterface(0x42, []byte{1, 2, 3}, 3, 3, 0xaabbccdd, 0x11223344) }},
	{"build_client_interface.json", 1, "frame", "", func() []byte { return BuildClientInterfaceFixed(0x42, []byte{1, 2, 3}, 3, 3, 0, 0) }},
	{"build_client_interface.json", 2, "frame", "", func() []byte { return BuildClientInterfaceFixed(0x42, []byte{1, 2, 3}, 3, 3, 0xaabbccdd, 0x11223344) }},
	{"build_entity_client_method.json", 0, "body", "client_interface", func() []byte { return BuildEntityClientMethod(0x93, 7, []byte{1, 2}, 0, 0, 0) }},
	{"build_entity_client_method.json", 1, "body", "client_interface", func() []byte { return BuildEntityClientMethodSub(0x56, 7, 3, []byte{1, 2}, 0, 0, 0) }},
	{"build_entity_client_method.json", 2, "body", "client_interface", func() []byte { return BuildEntityProperty(7, 0x1b, []byte{0xff}, 0, 0, 0) }},
}

// specScopeBytes extracts the region the spec fields are relative to.
func specScopeBytes(t *testing.T, frame []byte, scope, envelope string) []byte {
	t.Helper()
	switch scope {
	case "frame":
		return frame
	case "body":
		switch envelope {
		case "client_interface": // [b8 01][a5 u32][msgID u8][len BE16][body][a6 u32]
			if len(frame) < 13 || frame[0] != 0xb8 || frame[1] != 0x01 {
				t.Fatalf("envelope client_interface: bad head %x len %d", frame[:2], len(frame))
			}
			n := int(binary.BigEndian.Uint16(frame[7:9]))
			if len(frame) != 9+n+4 {
				t.Fatalf("envelope client_interface: len %d, want 9+%d+4", len(frame), n)
			}
			return frame[9 : 9+n]
		case "client_interface_nolen": // [b8 01][a5 u32][msgID u8][body][a6 u32]
			if len(frame) < 11 || frame[0] != 0xb8 || frame[1] != 0x01 {
				t.Fatalf("envelope client_interface_nolen: bad head %x len %d", frame[:2], len(frame))
			}
			return frame[7 : len(frame)-4]
		case "fixed": // [00][msgID u8][body]
			if len(frame) < 2 || frame[0] != 0x00 {
				t.Fatalf("envelope fixed: bad head %x", frame[:1])
			}
			return frame[2:]
		default:
			t.Fatalf("unknown envelope %q", envelope)
		}
	default:
		t.Fatalf("unknown scope %q", scope)
	}
	return nil
}

// specFieldSpan returns [off, size) of fields[i]: fields are contiguous,
// size bounded by the next field offset (fields sorted ascending) or the
// region end (trailing var_bytes/raw).
func specFieldSpan(fields []wireSpecField, i, total int) (int, int) {
	off := *fields[i].Offset
	end := total
	for j := i + 1; j < len(fields); j++ {
		if fields[j].Offset != nil && *fields[j].Offset > off {
			end = *fields[j].Offset
			break
		}
	}
	return off, end - off
}

// specParseUint accepts decimal and 0x-prefixed hex strings only.
func specParseUint(s string) (uint64, bool) {
	base, digits := 10, s
	if strings.HasPrefix(strings.ToLower(s), "0x") {
		base, digits = 16, s[2:]
	}
	if digits == "" {
		return 0, false
	}
	var n uint64
	for i := 0; i < len(digits); i++ {
		c := digits[i]
		var d uint64
		switch {
		case c >= '0' && c <= '9':
			d = uint64(c - '0')
		case base == 16 && c >= 'a' && c <= 'f':
			d = uint64(c-'a') + 10
		case base == 16 && c >= 'A' && c <= 'F':
			d = uint64(c-'A') + 10
		default:
			return 0, false
		}
		n = n*uint64(base) + d
	}
	return n, true
}

func specWantUint64(want any) (uint64, bool) {
	switch v := want.(type) {
	case float64:
		return uint64(v), true
	case string:
		return specParseUint(v)
	}
	return 0, false
}

// specCheckField decodes data per field type and compares with the spec's
// documented decoded value.
func specCheckField(t *testing.T, label, typ string, data []byte, want any) {
	t.Helper()
	switch typ {
	case "u8", "u16le", "u16be", "u32le", "u64le":
		var got uint64
		switch typ {
		case "u8":
			got = uint64(data[0])
		case "u16le":
			got = uint64(binary.LittleEndian.Uint16(data))
		case "u16be":
			got = uint64(binary.BigEndian.Uint16(data))
		case "u32le":
			got = uint64(binary.LittleEndian.Uint32(data))
		case "u64le":
			got = binary.LittleEndian.Uint64(data)
		}
		w, ok := specWantUint64(want)
		if !ok {
			t.Fatalf("%s: numeric want %v (%T) unparsable", label, want, want)
		}
		if got != w {
			t.Fatalf("%s: got %d (0x%x), spec says %v", label, got, got, want)
		}
	case "f32le":
		fv, ok := want.(float64)
		if !ok {
			t.Fatalf("%s: f32 want %v not numeric", label, want)
		}
		bits := binary.LittleEndian.Uint32(data)
		if math.Float32bits(float32(fv)) != bits {
			t.Fatalf("%s: f32 bits %08x, spec says %v", label, bits, want)
		}
	case "raw", "var_bytes":
		hx, ok := want.(string)
		if !ok {
			t.Fatalf("%s: %s want %v not a hex string", label, typ, want)
		}
		hx = strings.ToLower(strings.TrimPrefix(hx, "0x"))
		if got := hex.EncodeToString(data); got != hx {
			t.Fatalf("%s: got %s, spec says %s", label, got, hx)
		}
	default:
		t.Fatalf("%s: unsupported field type %q", label, typ)
	}
}

// specAssembleField is the encode mirror of specCheckField.
func specAssembleField(t *testing.T, label, typ string, dst []byte, want any) {
	t.Helper()
	switch typ {
	case "u8", "u16le", "u16be", "u32le", "u64le":
		w, ok := specWantUint64(want)
		if !ok {
			t.Fatalf("%s: numeric want %v (%T) unparsable", label, want, want)
		}
		switch typ {
		case "u8":
			dst[0] = byte(w)
		case "u16le":
			binary.LittleEndian.PutUint16(dst, uint16(w))
		case "u16be":
			binary.BigEndian.PutUint16(dst, uint16(w))
		case "u32le":
			binary.LittleEndian.PutUint32(dst, uint32(w))
		case "u64le":
			binary.LittleEndian.PutUint64(dst, w)
		}
	case "f32le":
		fv, ok := want.(float64)
		if !ok {
			t.Fatalf("%s: f32 want %v not numeric", label, want)
		}
		binary.LittleEndian.PutUint32(dst, math.Float32bits(float32(fv)))
	case "raw", "var_bytes":
		hx, ok := want.(string)
		if !ok {
			t.Fatalf("%s: %s want %v not a hex string", label, typ, want)
		}
		b, err := hex.DecodeString(strings.TrimPrefix(strings.ToLower(hx), "0x"))
		if err != nil {
			t.Fatalf("%s: bad hex %q: %v", label, hx, err)
		}
		copy(dst, b)
	default:
		t.Fatalf("%s: unsupported field type %q", label, typ)
	}
}

// TestBuildSpecFieldLevelLocked: for every migrated build_* spec, the live
// builder output equals the golden orig_sample byte-exact, every field decodes
// to the documented value, and the frame reassembles from fields+decoded.
func TestBuildSpecFieldLevelLocked(t *testing.T) {
	if len(buildSpecCases) < 15 {
		t.Fatalf("build spec cases = %d, want >= 15 (P4 Tier1 migration)", len(buildSpecCases))
	}
	for _, tc := range buildSpecCases {
		s := loadWireSpec(t, tc.spec)
		if tc.sample >= len(s.OrigSamples) {
			t.Fatalf("%s: sample %d out of range (%d)", tc.spec, tc.sample, len(s.OrigSamples))
		}
		got := tc.build()
		sm := s.OrigSamples[tc.sample]
		if hex.EncodeToString(got) != sm.Hex {
			t.Fatalf("%s sample %d: builder output %s != orig_sample %s",
				tc.spec, tc.sample, hex.EncodeToString(got), sm.Hex)
		}
		if len(sm.Decoded) == 0 {
			continue // byte-exact-only samples (secondary envelope forms)
		}
		buf := specScopeBytes(t, got, tc.scope, tc.envelope)
		for i := range s.Fields {
			f := s.Fields[i]
			if f.Offset == nil {
				continue
			}
			want, ok := sm.Decoded[f.Name]
			if !ok {
				t.Fatalf("%s: field %s missing from orig_samples[%d].decoded", tc.spec, f.Name, tc.sample)
			}
			off, n := specFieldSpan(s.Fields, i, len(buf))
			if off < 0 || off+n > len(buf) {
				t.Fatalf("%s: field %s span [%d,+%d) exceeds region len %d", tc.spec, f.Name, off, n, len(buf))
			}
			specCheckField(t, fmt.Sprintf("%s sample%d field %s", tc.spec, tc.sample, f.Name), f.Type, buf[off:off+n], want)
		}
		re := make([]byte, len(buf))
		for i := range s.Fields {
			f := s.Fields[i]
			if f.Offset == nil {
				continue
			}
			off, n := specFieldSpan(s.Fields, i, len(buf))
			specAssembleField(t, fmt.Sprintf("%s sample%d reassembly field %s", tc.spec, tc.sample, f.Name), f.Type, re[off:off+n], sm.Decoded[f.Name])
		}
		assertBytesAt(t, re, buf, 0, fmt.Sprintf("%s sample%d field reassembly", tc.spec, tc.sample))
	}
}

// TestBuildSpecMigrationInventory: every build_*.json spec is bound to at
// least one builder case (no orphan data), every referenced spec exists, and
// the migrated set stays within the P4 Tier1 envelope (15..20 files).
func TestBuildSpecMigrationInventory(t *testing.T) {
	bound := map[string]bool{}
	for _, tc := range buildSpecCases {
		bound[tc.spec] = true
	}
	nBuild := 0
	for _, n := range wireSpecNames(t) {
		if strings.HasPrefix(n, "build_") {
			nBuild++
			if !bound[n] {
				t.Errorf("spec %s not bound to any builder case (orphan)", n)
			}
		}
	}
	if nBuild < 15 || nBuild > 20 {
		t.Errorf("build_* specs = %d, want 15..20 (P4 Tier1 envelope)", nBuild)
	}
}
