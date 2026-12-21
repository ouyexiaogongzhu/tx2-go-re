// Task D golden tests: selfcheck boot-gate behavior ported from the ORIG
// binary (zword decompiles). Wire-invisible (boot log only), so unit tests
// are the acceptance gate per plan Task D step 5.
package selfcheck

import (
	"bytes"
	"io"
	"math"
	"os"
	"strings"
	"testing"
)

func TestBuildReportOrder(t *testing.T) {
	r := BuildReport()
	if len(r.Results) < 20 {
		t.Fatalf("too few results: %d", len(r.Results))
	}
	// ORIG BuildReport @0xb67ca0 order: checkProtocolVectors first ...
	if r.Results[0].Name != "protocol/enterAoI" {
		t.Errorf("first result = %q, want protocol/enterAoI", r.Results[0].Name)
	}
	// ... checkFixedLenTable second: its first result must precede every
	// non-protocol/non-fixedlen result.
	fi, li := -1, -1
	for i, res := range r.Results {
		if strings.HasPrefix(res.Name, "fixedlen/") && fi < 0 {
			fi = i
		}
		if !strings.HasPrefix(res.Name, "protocol/") && !strings.HasPrefix(res.Name, "fixedlen/") && li < 0 {
			li = i
		}
	}
	if fi < 0 {
		t.Error("no fixedlen/* results")
	} else if li >= 0 && fi > li {
		t.Errorf("fixedlen first at %d, but %q at %d", fi, r.Results[li].Name, li)
	}
	// ... checkSQLite last (ends with config/ports.xml).
	last := r.Results[len(r.Results)-1].Name
	if last != "config/ports.xml" && !strings.HasPrefix(last, "sqlite/") {
		t.Errorf("last result = %q, want sqlite/* or config/ports.xml", last)
	}
}

func TestRunPrintsReport(t *testing.T) {
	var buf bytes.Buffer
	_ = Run(&buf) // return value env-dependent; print structure is the contract
	out := buf.String()
	for _, want := range []string{"selfcheck: ", "checks passed"} {
		if !strings.Contains(out, want) {
			t.Errorf("Run output missing %q", want)
		}
	}
	if !strings.Contains(out, "ok    ") && !strings.Contains(out, "FAIL  ") {
		t.Error("Run output missing per-result marker lines")
	}
	// every result name appears on its own line
	r := BuildReport()
	for _, res := range r.Results {
		if !strings.Contains(out, res.Name) {
			t.Errorf("Run output missing result %q", res.Name)
		}
	}
}

func TestRunReturnAllOK(t *testing.T) {
	// ORIG Run returns 1 iff every result is OK. Under a clean env the
	// ported boot gates must pass; data-dependent checks (looks/spawns)
	// may drift with staged data, so assert the contract + the gates.
	os.Clearenv()
	f, _ := os.CreateTemp(t.TempDir(), "ports")
	f.Close()
	os.Setenv("TW2_PORTS", f.Name())
	r := BuildReport()
	pass := 0
	for _, res := range r.Results {
		if res.OK {
			pass++
		}
	}
	if got := Run(io.Discard); got != (pass == len(r.Results)) {
		t.Errorf("Run = %v, want pass==total (%d/%d)", got, pass, len(r.Results))
	}
	byName := map[string]bool{}
	for _, res := range r.Results {
		byName[res.Name] = res.OK
	}
	for _, n := range []string{"protocol/enterAoI", "protocol/charCount",
		"fixedlen/worldclock", "charlist/eid", "team/max", "space/id",
		"aoi/radius", "aoi/cellSplit"} {
		if !byName[n] {
			t.Errorf("boot gate %s failed under clean env", n)
		}
	}
}

func TestMustHex(t *testing.T) {
	// ORIG mustHex @0xb74da0: encoding/hex.Decode, panic on bad input.
	if got := mustHex("0a1b2c"); got != "\n\x1b," {
		t.Errorf("mustHex = %q", got)
	}
	defer func() {
		if recover() == nil {
			t.Error("mustHex on bad hex did not panic")
		}
	}()
	mustHex("zz")
}

func TestMaxHorizSpanSelf(t *testing.T) {
	pts := []pt3{{0, 0, 0}, {3, 9, 4}, {-1, 0, 0}}
	// pairs: (0,0)-(3,4)=5, (0,0)-(-1,0)=1, (3,4)-(-1,0)=sqrt(32)≈5.657
	if got := maxHorizSpanSelf(pts); math.Abs(got-math.Sqrt(32)) > 1e-9 {
		t.Errorf("maxHorizSpanSelf = %v, want sqrt(32)", got)
	}
	if got := maxHorizSpanSelf(nil); got != 0 {
		t.Errorf("empty = %v", got)
	}
}

func TestDefaultArmR219(t *testing.T) {
	os.Clearenv()
	if defaultArmR219() != 1 {
		t.Error("default should be armed")
	}
	os.Setenv("TW2_TOD", "1")
	if defaultArmR219() != 0 {
		t.Error("TW2_TOD=1 disarms")
	}
	os.Clearenv()
	os.Setenv("TW2_TIME_TOD_ONLY", "1")
	if defaultArmR219() != 0 {
		t.Error("TW2_TIME_TOD_ONLY=1 disarms")
	}
	os.Clearenv()
	os.Setenv("TW2_TIME_SYNC", "1")
	if defaultArmR219() != 0 {
		t.Error("TW2_TIME_SYNC=1 disarms")
	}
	os.Setenv("TW2_TIME_SYNC", "0")
	if defaultArmR219() != 1 {
		t.Error("TW2_TIME_SYNC=0 stays armed")
	}
	os.Clearenv()
}

func TestEnvBool16(t *testing.T) {
	// ORIG func10 @0xb75100 semantics: ""/0/no/off/false -> false else true.
	cases := map[string]bool{"": true, "0": false, "no": false, "off": false,
		"false": false, "OFF": false, "1": true, "yes": true, " on ": true}
	for in, want := range cases {
		os.Setenv("TW2_TEST_ENVBOOL", in)
		if got := envBool16("TW2_TEST_ENVBOOL"); got != want {
			t.Errorf("envBool16(%q) = %v, want %v", in, got, want)
		}
	}
	os.Unsetenv("TW2_TEST_ENVBOOL")
}

func TestLegacyEnterAoICapture(t *testing.T) {
	capStatusByte = 0x77
	b := legacyEnterAoI(1)
	if len(b) == 0 {
		t.Fatal("empty packet")
	}
	if capStatusByte != 0x77 {
		t.Errorf("capture slot not restored: %v", capStatusByte)
	}
	legacyEnterAoIVehicle(1, 2, 0)
}

func TestDescribeIEs(t *testing.T) {
	if describeIEs(nil) != "" {
		t.Error("empty")
	}
	if describeIEs([]string{"a", "b"}) != "a,b" {
		t.Error("join")
	}
}

func TestStaticsRun(t *testing.T) {
	// boot-time aggregators must run clean on whatever data is staged
	c := staticCountPerSpace()
	_ = c
	p := staticPointsPerSpace()
	_ = p
	m := staticSpanMaxPerSpace(map[uint32][]pt3{1: {{0, 0, 0}, {10, 0, 0}}})
	if m[1] != 10 {
		t.Errorf("span = %v", m[1])
	}
	w := staticWorstViewportPerSpace(m)
	if w[1] != 10 {
		t.Errorf("worst = %v", w[1])
	}
}

func TestFixedLenVectors(t *testing.T) {
	r := &Report{}
	r.checkFixedLenTable()
	byName := map[string]Result{}
	for _, res := range r.Results {
		byName[res.Name] = res
	}
	if _, ok := byName["fixedlen/chatToView"]; !ok {
		t.Error("missing chatToView vector")
	}
	if _, ok := byName["fixedlen/chatDirect"]; !ok {
		t.Error("missing chatDirect vector")
	}
	if _, ok := byName["fixedlen/entityClientMethod"]; !ok {
		t.Error("missing entityClientMethod vector")
	}
	if !byName["fixedlen/worldclock"].OK {
		t.Error("worldclock freeze failed")
	}
}

func TestByteAt(t *testing.T) {
	w := uint64(0x0807060504030201)
	for i := 0; i < 8; i++ {
		if byteAt(w, i) != byte(0x01+i) {
			t.Errorf("byteAt(%d) = %v", i, byteAt(w, i))
		}
	}
}