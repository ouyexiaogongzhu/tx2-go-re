package server

import (
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// RED (zombie-gate-session-ticket-20261228): gate 會話表對死客戶端無 300s
// 收割路徑——session 59722 客戶端死後 tx=264 仍爬升。ReapIdleSessions 必須
// 把 LastSeen 超過 maxIdle 的會話拆除（表刪除＋disconnect 記錄），新鮮會話保留。
func TestReapIdleSessionsDropsSilentSessions(t *testing.T) {
	s := New(nil, &logg.Logger{})

	stale := &session.Session{Log: s.Log, Tag: "127.0.0.1:59722", CreatedAt: time.Now().Add(-10 * time.Minute), LastSeen: time.Now().Add(-6 * time.Minute)}
	fresh := &session.Session{Log: s.Log, Tag: "127.0.0.1:60000", CreatedAt: time.Now(), LastSeen: time.Now()}
	s.sessions[stale.Tag] = stale
	s.sessions[fresh.Tag] = fresh

	s.ReapIdleSessions(300 * time.Second)

	if s.sessions[stale.Tag] != nil {
		t.Fatal("stale session (LastSeen > 300s) not reaped")
	}
	if s.sessions[fresh.Tag] == nil {
		t.Fatal("fresh session (LastSeen < 300s) wrongly reaped")
	}
}

// LastSeen 零值（新建/測試組裝會話）不得被誤殺——與 sessDead 同一守則。
func TestReapIdleSessionsKeepsZeroLastSeen(t *testing.T) {
	s := New(nil, &logg.Logger{})
	ss := &session.Session{Log: s.Log, Tag: "127.0.0.1:60001", CreatedAt: time.Now()}
	s.sessions[ss.Tag] = ss

	s.ReapIdleSessions(300 * time.Second)

	if s.sessions[ss.Tag] == nil {
		t.Fatal("zero-LastSeen session wrongly reaped")
	}
}

// RED (fix2-rework, r8 FAIL 20261228): loopback-session-merge leaves two keys
// (login peer + LAN alias) on the same session object; Tag points at the newer
// key. dropSessionLocked(ss.Tag) used to delete only that key, stranding the
// old one forever: the reaper became a no-op spin every 30s, synth tx kept
// climbing, and repeated onDisconnect re-stamped C0LogoutAt (in-world zombie).
// The reaper must remove EVERY key pointing at the same session object.
func TestReapIdleSessionsDropsAllKeysOfMergedSession(t *testing.T) {
	s := New(nil, &logg.Logger{})

	merged := &session.Session{Log: s.Log, Tag: "192.168.100.235:39664", CreatedAt: time.Now().Add(-10 * time.Minute), LastSeen: time.Now().Add(-6 * time.Minute)}
	s.sessions["127.0.0.1:39664"] = merged // old login key (merge never deletes it)
	s.sessions[merged.Tag] = merged        // new LAN key (= Tag)

	s.ReapIdleSessions(300 * time.Second)

	if len(s.sessions) != 0 {
		t.Fatalf("merged session left %d key(s) behind: %v", len(s.sessions), s.sessions)
	}
}
