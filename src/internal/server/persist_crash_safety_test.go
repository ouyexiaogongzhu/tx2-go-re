package server

import (
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/store"
)

// persist-crash-safety (lane 88, 2026-12-30) — crash without logout must not
// lose level/exp/quests/position.
//
// 取證結論 (tw2cluster-20261230.log, user session 10:55-11:04, T001 id=2):
// DB row survived the real client crashes intact (level=2 exp=80 cash=40
// quests=[1303,1305,1380] pos=(1488.44,-0.37,-287.20) savedAt=11:04:19) —
// the "logout-only persist" premise is falsified: persistRoleData rides
// applyExpGain (per-change), roleSaveTick (TW2_ROLE_SAVE_MS=5000 cadence),
// and the disconnect/c0Logout teardown.
//
// ORIG parity anchors (pseudo):
//   persistRoleData     @0xae7f40 — SaveCharacter* chain incl. position
//   roleSaveTick        @0xae9ac0 — g_19d74f8<=0 -> return; worldValues scan;
//                                   fingerprint dedup (pos-only ticks skip)
//   roleSaveFingerprint @0xae8d40 — quests/flags/kill counters/cash/pp/{hp,sp}/
//                                   {exp,leveldata_ToLocal(exp,lv)}/inv/equip/
//                                   skills/skilldata/souls/shortcut — NO pos
//                                   (ORIG onPoseUpdate @0x9578e0 also never
//                                   touches the store; pos-only travel between
//                                   state changes rolls back on crash in ORIG
//                                   too — parity, not a defect)
//
// The tests below pin the crash-safety invariant (no-logout kill preserves
// everything the last tick saved) and the ORIG fingerprint-skip parity.

func TestPersistCrashSafetyNoLogoutKill(t *testing.T) {
	t.Setenv("TW2_ROLE_SAVE_MS", "1")
	db := filepath.Join(t.TempDir(), "persist-crash.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "PcSafe", 4)

	// session shape: 升級 + 接任務 + 移動 (level/exp/quest/pos all changed)
	e.Level = 71
	e.Exp = 1300
	e.Quests = []int{1303, 1305}
	e.QuestFlags = make([]uint32, 40)
	e.QuestFlags[39] = 23068672 // live T001 pattern (server_login_g.go:530)
	e.QuestProgress = map[int]map[int]int{1303: {9001: 2}}
	e.Pos = [3]float64{9.5, 8.25, -3.5} // as if movementFramePos fed it

	// the periodic tick save — then the process "dies": no onDisconnect,
	// no c0LogoutTick, just store close (crash analogue).
	s.roleScanAt = time.Now().Add(-time.Hour)
	s.roleSaveTick()
	if e.roleSavedN != 1 {
		t.Fatalf("tick must save before crash, roleSavedN=%d", e.roleSavedN)
	}
	st.Close()

	// relogin path: fresh store, read the row back
	st2, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	defer st2.Close()
	rows, err := st2.ListCharacters("v")
	if err != nil || len(rows) != 1 {
		t.Fatalf("ListCharacters: %v n=%d", err, len(rows))
	}
	got := rows[0]
	if got.Level != 71 || got.Exp != 1300 {
		t.Fatalf("level/exp lost on crash: level=%d exp=%d", got.Level, got.Exp)
	}
	if len(got.Quests) != 2 || got.Quests[0] != 1303 || got.Quests[1] != 1305 {
		t.Fatalf("quests lost on crash: %v", got.Quests)
	}
	if len(got.QuestFlags) != 40 || got.QuestFlags[39] != 23068672 {
		t.Fatalf("questFlags lost on crash: %v", got.QuestFlags)
	}
	if len(got.QuestProgress) != 1 || got.QuestProgress[1303][9001] != 2 {
		t.Fatalf("questProgress lost on crash: %v", got.QuestProgress)
	}
	if got.SpaceID != 4 || got.PosX != 9.5 || got.PosY != 8.25 || got.PosZ != -3.5 {
		t.Fatalf("position lost on crash: space=%d pos=(%v,%v,%v)",
			got.SpaceID, got.PosX, got.PosY, got.PosZ)
	}
}

// ORIG parity pin: a position-only change does NOT advance the fingerprint
// (ORIG @0xae8d40 hashes no pos domain; onPoseUpdate @0x9578e0 never calls
// the store) so the tick dedups it. Removing this skip without a CORRECTION
// record would be a silent ORIG divergence.
func TestPersistCrashSafetyPosOnlyTickSkipParity(t *testing.T) {
	t.Setenv("TW2_ROLE_SAVE_MS", "1")
	db := filepath.Join(t.TempDir(), "persist-posonly.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "PcPosOnly", 4)

	s.roleScanAt = time.Now().Add(-time.Hour)
	s.roleSaveTick()
	if e.roleSavedN != 1 {
		t.Fatalf("baseline tick save missing, roleSavedN=%d", e.roleSavedN)
	}

	// walk-only: no quest/exp/cash/vitals change — fingerprint must NOT move
	// (pos is not a fingerprint domain, ORIG @0xae8d40 parity)
	e.Pos = [3]float64{77.5, 0.5, -12.25}
	if roleSaveFingerprint(e) != e.roleSavedFP {
		t.Fatalf("pos-only change must not advance the fingerprint (ORIG @0xae8d40 has no pos domain)")
	}
	s.roleScanAt = time.Now().Add(-time.Hour)
	s.roleSaveTick()
	if e.roleSavedN != 1 {
		t.Fatalf("pos-only change must dedup (ORIG @0xae8d40 has no pos domain), got roleSavedN=%d", e.roleSavedN)
	}
	rows, _ := st.ListCharacters("v")
	if len(rows) != 1 || rows[0].PosX != 1.0 {
		t.Fatalf("pos-only walk must not rewrite the row (ORIG parity), got posX=%v", rows[0].PosX)
	}
}
