package server

// lane #92 rx-hex-log 單測：rx 包觀測日誌必須含 op/len/peer 欄位，
// 且連續同 (op,len) 去重（首筆全欄位 + run 結束補 count 行）。

import (
	"net"
	"os"
	"path/filepath"
	"strings"
	"testing"

	"tx2/internal/logg"
)

func rxLogTestServer(t *testing.T) (*Server, string) {
	t.Helper()
	mainLog := filepath.Join(t.TempDir(), "main.log")
	s := &Server{Log: logg.New("rxlog-test", false, mainLog)}
	return s, mainLog
}

func readMainLog(t *testing.T, path string) string {
	t.Helper()
	b, err := os.ReadFile(path)
	if err != nil {
		t.Fatalf("read main log: %v", err)
	}
	return string(b)
}

func TestRxOpLogFields(t *testing.T) {
	s, mainLog := rxLogTestServer(t)
	peer := &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 5555}
	pkt := []byte{0x23, 0xf0, 0x28, 0x00, 0x00, 0x00, 0x01}
	s.logRxOp(peer, pkt)
	out := readMainLog(t, mainLog)
	for _, want := range []string{"op=0x23", "len=7", "peer=127.0.0.1:5555", "hex=23f0280000"} {
		if !strings.Contains(out, want) {
			t.Fatalf("rx log missing %q in:\n%s", want, out)
		}
	}
}

func TestRxOpLogDedupConsecutive(t *testing.T) {
	s, mainLog := rxLogTestServer(t)
	peer := &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 5555}
	mov := []byte{0x03, 0x02, 0x01, 0x02, 0x03}
	s.logRxOp(peer, mov)
	for i := 0; i < 16; i++ { // 同 op 同 len 連續重複 → 只計數，不再記行
		s.logRxOp(peer, mov)
	}
	other := []byte{0x23, 0xaa} // 鍵變化 → 沖刷 count 行 + 記新首筆
	s.logRxOp(peer, other)
	out := readMainLog(t, mainLog)
	if got := strings.Count(out, "hex=0302010203"); got != 1 {
		t.Fatalf("op=0x03 hex-dump lines = %d, want 1 (首筆):\n%s", got, out)
	}
	if !strings.Contains(out, "op=0x03 len=5 count=17") {
		t.Fatalf("missing dedup count line in:\n%s", out)
	}
	if !strings.Contains(out, "op=0x23 len=2 peer=") {
		t.Fatalf("missing new-run first line in:\n%s", out)
	}
}

func TestRxOpLogHexTruncated(t *testing.T) {
	s, mainLog := rxLogTestServer(t)
	peer := &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 5555}
	pkt := make([]byte, 40)
	for i := range pkt {
		pkt[i] = byte(i)
	}
	s.logRxOp(peer, pkt)
	out := readMainLog(t, mainLog)
	if !strings.Contains(out, "hex=000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f") {
		t.Fatalf("hex[:32] not truncated to 32B in:\n%s", out)
	}
	if strings.Contains(out, "hex=000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f2021222324252627") {
		t.Fatalf("hex must truncate to 32B, full dump leaked:\n%s", out)
	}
	if !strings.Contains(out, "len=40") {
		t.Fatalf("len must report the full datagram (40), got:\n%s", out)
	}
}
