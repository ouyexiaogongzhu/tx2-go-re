package protocol

// P2b-inbound golden alignment tests (branch fix/p2b-inbound, 2026-12-24).
//
// Fixtures are GENERATED from the golden captures by
// tools/frame_audit/gen_p2bi_golden.py into
// testdata/p2bi_golden_frames.json — 禁止手抄長 hex 進本檔。
// Sources: capture/golden/session-v-20261218T002816.json + capture/
// golden-session-1222/analysis/frames.json (c2s frames only, hex 原文).
//
// Four ORIG c2s maintenance frames (outer op u16le), attribution:
// docs/audit/maintenance-frame-attribution-20261224.md (P2a);
// this file pins the Go parse semantics per golden instance (P2b).
//
//	a100 (0x00a1) buildLoginRequest mirror — 163B login keeper
//	0401 (0x0104) 6B one-way ping, ORIG draws no reply
//	0001 (0x0100) startBusiness pkt1 [00 01][channelKey LE]
//	0100 (0x0001) 20B baseAppLogin fixed-form canon

import (
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"os"
	"path/filepath"
	"testing"
)

type p2biGoldenFrame struct {
	Op      string  `json:"op"`
	OpValue int     `json:"op_value"`
	Source  string  `json:"source"`
	Chan    string  `json:"chan"`
	T       float64 `json:"t"`
	Length  int     `json:"length"`
	Hex     string  `json:"hex"`
}

type p2biGoldenFile struct {
	GeneratedBy string            `json:"generated_by"`
	Sources     []string          `json:"sources"`
	Frames      []p2biGoldenFrame `json:"frames"`
}

func loadP2BIGolden(t *testing.T) p2biGoldenFile {
	t.Helper()
	raw, err := os.ReadFile(filepath.Join("testdata", "p2bi_golden_frames.json"))
	if err != nil {
		t.Fatalf("read testdata: %v (run tools/frame_audit/gen_p2bi_golden.py first)", err)
	}
	var doc p2biGoldenFile
	if err := json.Unmarshal(raw, &doc); err != nil {
		t.Fatalf("parse testdata: %v", err)
	}
	if len(doc.Frames) == 0 {
		t.Fatal("empty p2bi golden fixture")
	}
	if len(doc.Sources) != 2 {
		t.Errorf("sources = %v, want both golden capture sources", doc.Sources)
	}
	return doc
}

func p2biDecode(t *testing.T, f p2biGoldenFrame) []byte {
	t.Helper()
	b, err := hex.DecodeString(f.Hex)
	if err != nil {
		t.Fatalf("op %s hex: %v", f.Op, err)
	}
	if f.Length != 0 && len(b) != f.Length {
		t.Errorf("op %s: decoded len %d, capture len %d", f.Op, len(b), f.Length)
	}
	return b
}

// TestP2BIOpCoverage asserts the fixture covers all four maintenance ops
// from both capture sources (a100/0401/0001/0100).
func TestP2BIOpCoverage(t *testing.T) {
	doc := loadP2BIGolden(t)
	perOp := map[string]int{}
	perSrc := map[string]map[string]bool{}
	for _, f := range doc.Frames {
		if _, ok := perOp[f.Op]; !ok {
			perOp[f.Op] = 0
		}
		perOp[f.Op]++
		if perSrc[f.Op] == nil {
			perSrc[f.Op] = map[string]bool{}
		}
		perSrc[f.Op][f.Source] = true
	}
	want := map[string]int{"a100": 2, "0401": 2, "0001": 2, "0100": 2}
	for op, minN := range want {
		n := perOp[op]
		if n < minN {
			t.Errorf("op %s: %d golden instances, want >= %d", op, n, minN)
		}
		if len(perSrc[op]) != 2 {
			t.Errorf("op %s: instances from %d sources, want 2", op, len(perSrc[op]))
		}
	}
	if got := len(perOp); got != 4 {
		t.Errorf("ops covered = %d (%v), want 4", got, perOp)
	}
}

// TestP2BILoginRequestA1Golden pins ParseLoginRequest on every golden a100
// instance: ORIG buildLoginRequest (0x875640) mirror shape — op 0x00a1,
// Declared=0x0093 (be16), requestID u32le @4, account width 0x22 @10,
// GBK account @11, zero-padded tail (NOT a password digest, sfB11).
func TestP2BILoginRequestA1Golden(t *testing.T) {
	doc := loadP2BIGolden(t)
	n := 0
	for _, f := range doc.Frames {
		if f.Op != "a100" {
			continue
		}
		n++
		b := p2biDecode(t, f)
		if len(b) != 163 {
			t.Errorf("a100: len %d, want 163 (buildLoginRequest makeslice 0xa3)", len(b))
			continue
		}
		if b[0] != 0xa1 || b[1] != 0x00 {
			t.Errorf("a100: op bytes %02x%02x, want a1 00 (u16le 0x00a1)", b[0], b[1])
		}
		lr := ParseLoginRequest(b)
		if lr == nil {
			t.Fatal("nil LoginRequest")
		}
		if lr.Error != "" {
			t.Errorf("a100: parse error %q", lr.Error)
		}
		if lr.Flags != 0xa1 {
			t.Errorf("a100: Flags 0x%02x, want 0xa1", lr.Flags)
		}
		if lr.Declared != 0x0093 {
			t.Errorf("a100: Declared 0x%04x, want 0x0093 (be16 @2)", lr.Declared)
		}
		wantReq := binary.LittleEndian.Uint32(b[4:8])
		if wantReq == 0 {
			t.Errorf("a100: requestID @4 is 0, golden ts-echo expected")
		}
		if lr.RequestID != wantReq {
			t.Errorf("a100: RequestID %d, want u32le@4 = %d", lr.RequestID, wantReq)
		}
		if b[10] != 0x22 || lr.AccountWidth != 0x22 {
			t.Errorf("a100: account width @10 = 0x%02x (parsed %d), want 0x22 (buildLoginRequest +0x0a)", b[10], lr.AccountWidth)
		}
		if lr.Account != "v" {
			t.Errorf("a100: Account %q, want \"v\" (GBK @0x0b)", lr.Account)
		}
		// Golden a100 tail is NOT 32 NULs: the task9 digest heuristic (beyond
		// the ORIG decompile — protocol--ParseLoginRequest.c stops at the
		// account hex) used to read a PHANTOM digest = 28 NULs + 4 chars
		// ("7aee"/"e506") from the zero-pad + token region and feed it into
		// Store.Login (server_login.go:76-84) for known accounts.
		// FIXED 2026-12-24 (p2b-inbound ③): the consecutive-NUL guard in
		// ParseLoginRequest now suppresses it — PwdDigest must be empty. See
		// docs/fix-log-20261224-p2b-inbound-fix.md.
		if lr.PwdDigest != "" {
			t.Errorf("a100: PwdDigest %q, want \"\" (28-NUL+4-char tail is not a credential — consecutive-NUL guard, fix ③)", lr.PwdDigest)
		}
	}
	if n == 0 {
		t.Fatal("no a100 frames in fixture")
	}
}

// TestP2BIPing0104Golden pins the Go fallback parse of the 6B 0401 ping.
// ORIG has no 0x104 constant anywhere in the corpus (one-way frame) and the
// golden capture shows NO s2c reply — the server contract is silence.
// Parse semantics stay pinned: ParseBaseAppPacketWith flags==1 ->
// Error "seq-packet", no IEs, HasSeq=false; mercury.StripTail still reads
// flags from data[0]=0x04 -> Acks=[1] (parse faithful to the ORIG
// decompile, NOT changed). FIXED 2026-12-24 (p2b-inbound ②) at the HANDLER
// entry instead: onBaseAppPacketLocked early-returns on the 6B [04 01]
// maintenance shape with zero state side effects, so the fake ack no longer
// reaches LastAckedClientSeq — covered by
// TestP2BIFix2Ping0104NoStateSideEffects (server package). See
// docs/fix-log-20261224-p2b-inbound-fix.md.
func TestP2BIPing0104Golden(t *testing.T) {
	doc := loadP2BIGolden(t)
	n := 0
	for _, f := range doc.Frames {
		if f.Op != "0401" {
			continue
		}
		n++
		b := p2biDecode(t, f)
		want := []byte{0x04, 0x01, 0x00, 0x00, 0x00, 0x01}
		if string(b) != string(want) {
			t.Errorf("0401: bytes %x, want %x (fixed 6B ping)", b, want)
		}
		pk := ParseBaseAppPacket(b)
		if pk == nil {
			t.Fatal("nil BaseAppPacket")
		}
		if pk.Error != "seq-packet" {
			t.Errorf("0401: Error %q, want \"seq-packet\" (flags==1 branch, parse.go)", pk.Error)
		}
		if pk.IECount != 0 || len(pk.IEs) != 0 {
			t.Errorf("0401: IEs %d/%d, want 0 (no IE dispatch)", pk.IECount, len(pk.IEs))
		}
		if pk.HasSeq {
			t.Error("0401: HasSeq true — server would emit a reliable-ack frame, ORIG is silent")
		}
		if pk.RequestID != 0x01000000 {
			t.Errorf("0401: RequestID 0x%08x, want 0x01000000 (u32le of payload)", pk.RequestID)
		}
		if pk.AckCount != 7 {
			t.Errorf("0401: AckCount %d, want 7 (seq-packet branch constant)", pk.AckCount)
		}
		if len(pk.Acks) != 1 || pk.Acks[0] != 1 {
			t.Errorf("0401: Acks %v, want [1] (mercury.StripTail reads flags from data[0]=0x04 -> ack tail = data[1:5]; parse stays pinned — the HANDLER now early-returns on this 6B shape so LastAckedClientSeq is no longer polluted, fix ② p2b-inbound, see docs/fix-log-20261224-p2b-inbound-fix.md)", pk.Acks)
		}
	}
	if n == 0 {
		t.Fatal("no 0401 frames in fixture")
	}
}

// TestP2BIStartBusinessGolden pins the 0001 startBusiness pkt1 wire shape:
// [00 01][channelKey u32 LE] — routed at server_login.go:225 (ChannelKey
// adopted, then silent; ORIG onBaseApp 0x876780 drops via body[1]==1).
func TestP2BIStartBusinessGolden(t *testing.T) {
	doc := loadP2BIGolden(t)
	keys := map[uint32]string{}
	n := 0
	for _, f := range doc.Frames {
		if f.Op != "0001" {
			continue
		}
		n++
		b := p2biDecode(t, f)
		if len(b) != 6 {
			t.Errorf("0001: len %d, want 6", len(b))
			continue
		}
		if b[0] != 0x00 || b[1] != 0x01 {
			t.Errorf("0001: op bytes %02x%02x, want 00 01 (u16le 0x0100)", b[0], b[1])
		}
		key := binary.LittleEndian.Uint32(b[2:6])
		if key == 0 {
			t.Error("0001: channelKey u32le @2 is 0")
		}
		keys[key] = f.Source
	}
	if len(keys) < 2 {
		t.Errorf("0001: distinct channelKeys %d (%v), want >=2 across sessions", len(keys), keys)
	}
	if n == 0 {
		t.Fatal("no 0001 frames in fixture")
	}
}

// TestP2BIBaseAppLoginGolden pins the 20B 0100 baseAppLogin fixed-form
// canon: [01 00][00 08][rid u32le][u32 0x51010000][u32 0x51e5][u32 0x10000]
// — routed at server_login.go:240 -> onBaseAppLogin (claims 00ff + 9801).
// Golden note: the audit doc's "0151e551 constant column" reading was a
// mis-slice; the constant region is bytes 8..15 = two u32s 0x51010000/0x51e5,
// and the per-session word @4 is the requestID (0x5d86 / 0x01f8b8).
func TestP2BIBaseAppLoginGolden(t *testing.T) {
	doc := loadP2BIGolden(t)
	rids := map[uint32]string{}
	n := 0
	for _, f := range doc.Frames {
		if f.Op != "0100" {
			continue
		}
		n++
		b := p2biDecode(t, f)
		if len(b) != 20 {
			t.Errorf("0100: len %d, want 20", len(b))
			continue
		}
		if b[0] != 0x01 || b[1] != 0x00 {
			t.Errorf("0100: op bytes %02x%02x, want 01 00 (u16le 0x0001)", b[0], b[1])
		}
		if b[2] != 0x00 || b[3] != 0x08 {
			t.Errorf("0100: bytes @2 = %02x%02x, want 00 08", b[2], b[3])
		}
		if got := binary.LittleEndian.Uint32(b[8:12]); got != 0x51010000 {
			t.Errorf("0100: u32le@8 0x%08x, want 0x51010000", got)
		}
		if got := binary.LittleEndian.Uint32(b[12:16]); got != 0x000051e5 {
			t.Errorf("0100: u32le@12 0x%08x, want 0x000051e5", got)
		}
		if got := binary.LittleEndian.Uint32(b[16:20]); got != 0x00010000 {
			t.Errorf("0100: u32le@16 0x%08x, want 0x00010000", got)
		}
		rid := binary.LittleEndian.Uint32(b[4:8])
		if rid == 0 {
			t.Error("0100: requestID u32le @4 is 0")
		}
		rids[rid] = f.Source
	}
	if len(rids) < 2 {
		t.Errorf("0100: distinct requestIDs %d (%v), want >=2 across sessions", len(rids), rids)
	}
	if n == 0 {
		t.Fatal("no 0100 frames in fixture")
	}
}
