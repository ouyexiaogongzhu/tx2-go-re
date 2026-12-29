package server

import (
	"bytes"
	"log"
	"os"
	"path/filepath"
	"strings"
	"testing"

	"tx2/internal/logg"
)

// captureSlog swaps the package-level slog writer (same pattern as the
// c1r6/skillchain tests).
func captureSlog(t *testing.T, fn func()) string {
	t.Helper()
	old := slog
	buf := &bytes.Buffer{}
	slog = log.New(buf, "", 0)
	t.Cleanup(func() { slog = old })
	fn()
	return buf.String()
}

// newObsTestServer builds a Server with a split main/frame log pair in a
// temp dir (the TW2_FRAMELOG=1 shape).
func newObsTestServer(t *testing.T) (*Server, string, string) {
	t.Helper()
	dir := t.TempDir()
	mainFile := filepath.Join(dir, "main.log")
	frameFile := filepath.Join(dir, "framelog.log")
	s := New(nil, logg.New("map-test", false, mainFile))
	s.frameLog = logg.NewFrame(frameFile)
	return s, mainFile, frameFile
}

// obs-l1: with the frame log split, per-frame lines live in the frame file
// only; the main log carries no frame echo; RX origin is unknown (never
// inferred from direction) and the legacy fixed src= labels are gone.
func TestFrameEchoSplitAndRxOriginUnknown(t *testing.T) {
	s, mainFile, frameFile := newObsTestServer(t)
	pkt := []byte{0x00, 0x0A, 0x00, 0x04, 1, 2, 3, 4}
	s.emitRxFrame(nil, "登录包", "1.2.3.4:9999", pkt, 0)
	s.emitTxFrame(nil, "1.2.3.4:9999", pkt, 0)

	fb, err := os.ReadFile(frameFile)
	if err != nil {
		t.Fatal(err)
	}
	fs := string(fb)
	if !strings.Contains(fs, "dir=rx origin=unknown") {
		t.Fatalf("rx line missing dir/origin=unknown: %s", fs)
	}
	if !strings.Contains(fs, "dir=tx origin=synth") {
		t.Fatalf("tx line missing dir/origin=synth: %s", fs)
	}
	if !strings.Contains(fs, "mode=") {
		t.Fatalf("frame lines missing mode field: %s", fs)
	}
	if strings.Contains(fs, "src=replay") || strings.Contains(fs, "src=synth") {
		t.Fatalf("legacy src= label still present: %s", fs)
	}

	mb, err := os.ReadFile(mainFile)
	if err != nil {
		t.Fatal(err)
	}
	ms := string(mb)
	if strings.Contains(ms, "收") || strings.Contains(ms, "发") || strings.Contains(ms, "dir=") {
		t.Fatalf("main log carries frame echo: %s", ms)
	}
}

// obs-l1: boot-time registerMonster bursts aggregate into one line (count +
// first/last), duplicates stay per-line, and pre-boot detail lines vanish.
func TestBootAggregationAndDupPerLine(t *testing.T) {
	s, _, _ := newObsTestServer(t)
	out := captureSlog(t, func() {
		for i := 0; i < 3; i++ {
			s.registerMonster(&monsterRec{EID: int32(100 + i), Name: "怪", Lv: 5})
		}
		s.registerMonster(&monsterRec{EID: 100, Name: "怪dup", Lv: 5}) // dup eid → per-line
		s.muBoot.Lock()
		s.booted = true
		s.muBoot.Unlock()
		s.flushBootAgg()
	})
	if !strings.Contains(out, "event=registerMonster count=3") {
		t.Fatalf("boot aggregate missing event/count: %s", out)
	}
	if !strings.Contains(out, "service=map-test") {
		t.Fatalf("boot aggregate missing service field: %s", out)
	}
	if !strings.Contains(out, "DUP eid=100") {
		t.Fatalf("duplicate registration not logged per-line: %s", out)
	}
	if strings.Count(out, "DUP") != 1 {
		t.Fatalf("expected exactly one DUP line: %s", out)
	}
	if strings.Contains(out, "registerMonster eid=101") {
		t.Fatalf("pre-boot registration leaked per-line: %s", out)
	}
}

// Post-boot registrations (GM/quest spawns) keep the full per-line detail.
func TestPostBootRegisterMonsterPerLine(t *testing.T) {
	s, _, _ := newObsTestServer(t)
	s.muBoot.Lock()
	s.booted = true
	s.muBoot.Unlock()
	out := captureSlog(t, func() {
		s.registerMonster(&monsterRec{EID: 900, Name: "GM怪", Lv: 9})
	})
	if !strings.Contains(out, "registerMonster eid=900 GM怪 lv=9") {
		t.Fatalf("post-boot registration lost detail: %s", out)
	}
}
