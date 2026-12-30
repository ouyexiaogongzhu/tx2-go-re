package server

import (
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/store"
)

// timeout-reap-persist (lane Q3, 2026-12-30) — parity pin, not a fix.
//
// 取證：Lane 88 標記「timeout reap 落點未決」。源碼對照 ORIG 偽代碼判 parity
// （無漏，唔落 persist 碼）：
//
//	ORIG sweepSessions @0xaf70e0 — Session.Expired 過濾 → log →
//	  dropSessionLocked（→ releaseSessionStateLocked：avatarIDFree / mapdelete /
//	  recvClockForget / tradeDropSession，純清理，無 persistRoleData）。
//	ORIG timeout persist 落點 = keepalive.c:315-378 → aoiLeave（persistRoleData
//	  @aoiLeave.c:290），idle 0x1d4c0=120s。
//	Go 側三層覆蓋（ORIG superset）：
//	  1. keepaliveScan (server_core.go:1781) → aoiLeave (server_space.go:116)
//	     — ORIG parity，已由 TestKeepaliveScanPersistsIdleEntry 釘住；
//	  2. c0LogoutTick (server_gameplay.go:979) → freeEntry → aoiLeave → persist；
//	  3. sweepSessions (server_core.go:749) → ReapIdleSessions (server_core.go:760)
//	     → onDisconnect (server_core.go:801) → persistRoleData — Go 加碼層，
//	     ORIG sweep 本身無 persist；本測試釘住呢層。
//
// 釘死嘅 invariant：timeout reap 喺 drop 前必須把未滿 roleSaveTick（5s）週期
// 嘅改動（level/exp/pos）落盤；session 移除；C0LogoutAt 蓋章（teardown 交
// c0LogoutTick，ORIG logout-stamp parity）。
func TestTimeoutReapPersistsUnsavedRoleBeforeDrop(t *testing.T) {
	db := filepath.Join(t.TempDir(), "reap-persist.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	e, sess := d1SeedEntry(t, st, s, "ReapPersist", 4)

	// 未滿 roleSaveTick 週期嘅改動：fingerprint 未 commit（roleSavedN=0），
	// 呢啲改動嘅最後保存機會就係 timeout reap 嗰下 onDisconnect。
	e.Level = 72
	e.Exp = 1400
	e.Pos = [3]float64{42.5, 1.5, -8.25}
	if e.roleSavedN != 0 {
		t.Fatalf("precondition: tick already saved, roleSavedN=%d", e.roleSavedN)
	}
	sess.Tag = "127.0.0.1:40001"
	sess.LastSeen = time.Now().Add(-6 * time.Minute) // past reap window
	s.sessions[sess.Tag] = sess

	s.ReapIdleSessions(300 * time.Second)

	if s.sessions[sess.Tag] != nil {
		t.Fatal("timeout session not reaped")
	}
	got, err := st.FindCharacter("v", 0)
	if err != nil || got == nil {
		t.Fatalf("FindCharacter: %v %v", got, err)
	}
	if got.Level != 72 || got.Exp != 1400 {
		t.Fatalf("level/exp lost on timeout reap: level=%d exp=%d", got.Level, got.Exp)
	}
	if got.SpaceID != 4 || got.PosX != 42.5 || got.PosY != 1.5 || got.PosZ != -8.25 {
		t.Fatalf("position lost on timeout reap: space=%d pos=(%v,%v,%v)",
			got.SpaceID, got.PosX, got.PosY, got.PosZ)
	}
	if sess.C0LogoutAt.IsZero() {
		t.Fatal("C0LogoutAt not stamped — c0LogoutTick teardown not armed (ORIG logout-stamp parity)")
	}
}
