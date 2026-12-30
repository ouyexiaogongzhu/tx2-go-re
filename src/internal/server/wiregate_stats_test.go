package server

import (
	"os"
	"path/filepath"
	"strings"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
)

// lane obs2 P2：家族計數＋聚合行格式（只列>0，排序穩定）。
func TestWireGateFamilyCountersAndAggLine(t *testing.T) {
	s := New(nil, logg.New("gate-test", false, filepath.Join(t.TempDir(), "main.log")))
	b8 := []protocol.Violation{{Op: "0x01b8", InnerOp: "0x0006", Kind: "prefix-mismatch"}}
	f0 := []protocol.Violation{{Op: "0x0f00", Kind: "unknown-op"}}
	s.wgCountFamily(b8)
	s.wgCountFamily(b8)
	s.wgCountFamily(f0)
	if got, want := s.wgStatsLine(), "wire-gate stats: 0x01b8|0x0006=2 0x0f00=1"; got != want {
		t.Fatalf("agg line:\n got %q\nwant %q", got, want)
	}
	if got := s.wgStatsLine(); strings.Contains(got, "=0") {
		t.Fatalf("zero-count family listed: %q", got)
	}
}

// 新家族首現 WARN 觸發一次（第二次同家族不再 WARN）。
func TestWireGateNewFamilyWarnOnce(t *testing.T) {
	mainFile := filepath.Join(t.TempDir(), "main.log")
	s := New(nil, logg.New("gate-test", false, mainFile))
	v := []protocol.Violation{{Op: "0x019c", InnerOp: "0x00f1", Kind: "bad-length"}}
	s.wgCountFamily(v)
	s.wgCountFamily(v)

	b, err := os.ReadFile(mainFile)
	if err != nil {
		t.Fatal(err)
	}
	if n := strings.Count(string(b), "wire-gate new-family 0x019c|0x00f1 first-seen"); n != 1 {
		t.Fatalf("expected exactly 1 new-family WARN, got %d:\n%s", n, b)
	}
}
