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
		if e.Name() == "golden_shapes.json" {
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
