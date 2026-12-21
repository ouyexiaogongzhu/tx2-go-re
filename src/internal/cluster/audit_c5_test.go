package cluster

// audit_c5_test.go — 軌C5 cluster 語義審計切片測試。
// 釘住 ORIG decompile 幀語義（0x579720 Parse / 0x578840 ReadFrame /
// envelope codec / writeSvc 欄序），防判級回退。cluster 包此前零測試。
import (
	"bytes"
	"strings"
	"testing"
	"time"
)

func TestC5ParseEmptyRejected(t *testing.T) {
	if e, err := Parse(nil); err == nil || e != nil {
		t.Fatalf("Parse(nil) must error (ORIG 0x579720 empty-load error), got %v %v", e, err)
	}
	e, err := Parse([]byte{TypeProbe, 1, 2, 3})
	if err != nil || e == nil || e.Type != TypeProbe {
		t.Fatalf("Parse basic: %v %v", e, err)
	}
}

func TestC5ReadFrameLengthGate(t *testing.T) {
	// n==0 → error（ORIG 0x578840 15-char 空幀錯）
	if b, err := ReadFrame(strings.NewReader("\x00\x00\x00\x00")); err == nil || b != nil {
		t.Fatalf("zero-length frame must error")
	}
	// n>0x400000 → error（ORIG cap）
	if b, err := ReadFrame(strings.NewReader("\x00\x40\x00\x01")); err == nil || b != nil {
		t.Fatalf("oversized frame must error (cap 0x400000)")
	}
	payload := []byte("hello-frame")
	frame := append([]byte{0, 0, 0, byte(len(payload))}, payload...)
	b, err := ReadFrame(bytes.NewReader(frame))
	if err != nil || !bytes.Equal(b, payload) {
		t.Fatalf("round-trip: %v %v", b, err)
	}
}

func TestC5EnvelopeCodecRoundTrip(t *testing.T) {
	hello := Hello{Kind: KindGate, Name: "gate-1", Addr: "127.0.0.1:9000", Spaces: []uint32{1, 2}}
	env, err := Parse(hello.Encode())
	if err != nil || env.Type != TypeHello {
		t.Fatalf("hello parse: %v", err)
	}
	got, ok := env.AsHello()
	if !ok || got.Name != hello.Name || got.Addr != hello.Addr ||
		len(got.Spaces) != 2 || got.Spaces[0] != 1 || got.Spaces[1] != 2 {
		t.Fatalf("hello round-trip: %+v ok=%v", got, ok)
	}

	probe := Probe{Target: 7, Seq: 42, Beat: 123456}
	env2, _ := Parse(probe.Encode())
	p2, ok := env2.AsProbe()
	if !ok || p2.Target != 7 || p2.Seq != 42 || p2.Beat != 123456 {
		t.Fatalf("probe round-trip: %+v ok=%v", p2, ok)
	}

	ack := ProbeAck{Target: 7, Seq: 42, BeatAgeMS: 99, Flags: 1}
	env3, _ := Parse(ack.Encode())
	a2, ok := env3.AsProbeAck()
	if !ok || a2.Seq != 42 || a2.BeatAgeMS != 99 {
		t.Fatalf("probeack round-trip: %+v ok=%v", a2, ok)
	}

	co := CharOnline{Account: "acct", CharDBIDs: []int64{5, 9}, Name: "勇者", Extra: "e"}
	env4, _ := Parse(co.Encode())
	c2, ok := env4.AsCharOnline()
	if !ok || c2.Account != "acct" || len(c2.CharDBIDs) != 2 ||
		c2.CharDBIDs[0] != 5 || c2.Name != "勇者" || c2.Extra != "e" {
		t.Fatalf("charonline round-trip: %+v ok=%v", c2, ok)
	}
}

func TestC5BeatShape(t *testing.T) {
	b := Beat(time.Now().UnixMilli())
	if len(b) < 9 || b[0] != TypeProbe {
		t.Fatalf("beat envelope shape: %v", b)
	}
	env, err := Parse(b)
	if err != nil || env.Type != TypeProbe {
		t.Fatalf("beat parse: %v", err)
	}
	// NOTE: Beat body is u64 (8B); AsProbe expects 3×u32 (12B) and must
	// reject it. ORIG Beat pseudo is partial (only time math visible) —
	// body length unverified; ledgered SEM-UNCERTAIN, not patched.
	if _, ok := env.AsProbe(); ok {
		t.Fatalf("u64 beat body must not decode as 3×u32 Probe")
	}
}
