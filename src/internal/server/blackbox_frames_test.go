package server

import (
	"os"
	"path/filepath"
	"strings"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// lane obs2 P1：環保留最後 200 幀；dump 檔 header＋最後幀 hex＋flag（mode=）。
func TestBlackboxRingDumpKeepsLast200(t *testing.T) {
	bbDumpDir = t.TempDir()
	defer func() { bbDumpDir = filepath.Join("logs", "blackbox") }()
	s := New(nil, logg.New("gate-test", false, filepath.Join(t.TempDir(), "main.log")))
	sess := &session.Session{Log: s.Log, Tag: "192.168.100.183:44764", Selected: "T01"}

	// 最舊 2 幀經真實 choke point（證 emit hook 有接通；250 入環後會被擠出）。
	s.emitTxFrame(sess, "192.168.100.183:44764",
		[]byte{0x00, 0x0a, 0x00, 0x04, 0x11, 0x00, 0x00, 0x00}, 0)
	s.emitRxFrame(sess, "客戶", "192.168.100.183:44764",
		[]byte{0xb8, 0x01, 0x01, 0x00, 0x00, 0x00, 0xc0, 0x02}, 0)
	// 中間 248 幀直入環 → 共 250，環應只留最後 200。
	for i := 0; i < 248; i++ {
		s.bbRecord(sess, "tx", "synth", "192.168.100.183:44764",
			[]byte{0x00, 0x0a, 0x00, 0x04, byte(i), 0, 0, 0}, 0)
	}
	// 最新一幀再經 choke point：必留喺環內，供 flag 欄位斷言。
	s.emitTxFrame(sess, "192.168.100.183:44764",
		[]byte{0x00, 0x0a, 0x00, 0x04, 0xde, 0xc0, 0xad, 0xde}, 0)

	s.bbDump(sess, "192.168.100.183:44764", "T01", "timeout", 305)

	entries, err := os.ReadDir(bbDumpDir)
	if err != nil || len(entries) != 1 {
		t.Fatalf("expected 1 dump file, got %d (err=%v)", len(entries), err)
	}
	b, err := os.ReadFile(filepath.Join(bbDumpDir, entries[0].Name()))
	if err != nil {
		t.Fatal(err)
	}
	out := string(b)
	if !strings.HasPrefix(out, "blackbox conn=192.168.100.183:44764 char=T01 reason=timeout idle_s=305 frames=200\n") {
		t.Fatalf("bad header:\n%s", out[:200])
	}
	if !strings.Contains(out, "dir=tx origin=synth mode=- len=8") {
		t.Fatalf("missing flag fields (dir/origin/mode/len):\n%s", out[:400])
	}
	if !strings.Contains(out, "de c0 ad de") { // choke-point 幀 hex
		t.Fatal("missing hooked tx frame hex")
	}
	if !strings.Contains(out, "f7 00 00 00") { // 最後一幀 i=247
		t.Fatal("missing last frame hex")
	}
	if strings.Contains(out, "00 0a 00 04 00 00 00 00") { // i=0 已被環擠出
		t.Fatal("oldest frame not evicted")
	}
	if n := strings.Count(out, "op=0x0a(createEntity)"); n != 200 {
		t.Fatalf("expected 200 createEntity records (251 total − 51 evicted), got %d", n)
	}
	// 環已清（防 leak）。
	s.bbMu.Lock()
	left := len(s.bbRings)
	s.bbMu.Unlock()
	if left != 0 {
		t.Fatalf("ring not released: %d left", left)
	}
}

// dump 目錄不可寫時，斷線處理不受影響（session 照刪、不 panic）。
func TestBlackboxDumpFailureDoesNotBreakDrop(t *testing.T) {
	root := t.TempDir()
	notADir := filepath.Join(root, "notadir")
	if err := os.WriteFile(notADir, []byte("x"), 0o644); err != nil {
		t.Fatal(err)
	}
	bbDumpDir = notADir
	defer func() { bbDumpDir = filepath.Join("logs", "blackbox") }()
	s := New(nil, logg.New("gate-test", false, filepath.Join(root, "main.log")))
	stale := &session.Session{
		Log: s.Log, Tag: "192.168.100.183:44765", Selected: "T03",
		LastSeen: time.Now().Add(-6 * time.Minute),
	}
	s.sessions[stale.Tag] = stale
	s.bbRecord(stale, "tx", "synth", stale.Tag, []byte{0x00, 0x0a, 0x00, 0x04, 1, 0, 0, 0}, 0)

	s.ReapIdleSessions(300 * time.Second) // 必須完整走完

	if s.sessions[stale.Tag] != nil {
		t.Fatal("session not removed despite dump failure")
	}
	s.bbMu.Lock()
	left := len(s.bbRings)
	s.bbMu.Unlock()
	if left != 0 {
		t.Fatalf("ring not released on failed dump: %d left", left)
	}
}
