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

// udp-session-drop-log (20261230): T01 session 客端彈「與服務器斷開連接」，
// 盲區掃描 disconnect/掉线/斷開/close 全零命中——gate 移除路徑只輸出
// `斷線 frameSummary`／`session dropped` 兩行，無 reason/idle_s/char 欄位，
// 監控無法按原因歸類斷線。dropSessionLocked 必須補統一格式：
//
//	session-drop conn=<id> char=<名> reason=<timeout|closed|error> idle_s=<N>
//
// RED 證據（patch 前）：TestSessionDropLogTimeoutReap FAIL——log 只有
// `斷線 frameSummary sess=44764 ...`，無 session-drop 行。
func TestSessionDropLogTimeoutReap(t *testing.T) {
	dir := t.TempDir()
	mainFile := filepath.Join(dir, "main.log")
	s := New(nil, logg.New("gate-test", false, mainFile))

	stale := &session.Session{
		Log: s.Log, Tag: "192.168.100.183:44764", Selected: "T01",
		CreatedAt: time.Now().Add(-10 * time.Minute),
		LastSeen:  time.Now().Add(-6 * time.Minute),
	}
	s.sessions[stale.Tag] = stale

	s.ReapIdleSessions(300 * time.Second)

	b, err := os.ReadFile(mainFile)
	if err != nil {
		t.Fatal(err)
	}
	out := string(b)
	if !strings.Contains(out, "session-drop conn=192.168.100.183:44764 char=T01 reason=timeout idle_s=") {
		t.Fatalf("timeout reap missing session-drop line:\n%s", out)
	}
}

// 顯式斷開路徑（客端 0xc4 / GM 踢人 / 同帳重登清舊）必須標 reason=closed，
// 與 300s timeout reap（reason=timeout）可區分。
func TestSessionDropLogClosedReason(t *testing.T) {
	dir := t.TempDir()
	mainFile := filepath.Join(dir, "main.log")
	s := New(nil, logg.New("gate-test", false, mainFile))

	ss := &session.Session{
		Log: s.Log, Tag: "192.168.100.183:60010", Selected: "T02",
		CreatedAt: time.Now().Add(-3 * time.Minute),
		LastSeen:  time.Now().Add(-20 * time.Second),
	}
	s.sessions[ss.Tag] = ss

	s.dropSessionLocked(ss.Tag, "closed")

	b, err := os.ReadFile(mainFile)
	if err != nil {
		t.Fatal(err)
	}
	out := string(b)
	if !strings.Contains(out, "session-drop conn=192.168.100.183:60010 char=T02 reason=closed idle_s=") {
		t.Fatalf("closed drop missing session-drop line:\n%s", out)
	}
	if s.sessions[ss.Tag] != nil {
		t.Fatal("session not removed from table")
	}
}
