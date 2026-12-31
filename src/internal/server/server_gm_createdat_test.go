package server

// auditgmstub: spawned persist rows carry createdAt/creator so boot-loaded
// monsters stay distinguishable from pristine world monsters, and the rows
// survive a reboot round-trip without drifting.

import (
	"net/http"
	"net/http/httptest"
	"os"
	"path/filepath"
	"testing"
	"time"
)

// gmCreatedAtCleanup drops the test's monsters from the global registry so
// later registry-delta tests are unaffected.
func gmCreatedAtCleanup(t *testing.T, nos map[int]bool) {
	t.Helper()
	t.Cleanup(func() {
		monstersMu.Lock()
		for eid, m := range monsters {
			if m != nil && nos[m.MonsterNo] {
				delete(monsters, eid)
			}
		}
		monstersMu.Unlock()
	})
}

func TestGMSpawnPersistCreatedAtCreator(t *testing.T) {
	s := gmStubServer()
	t.Setenv("TW2_SPAWNED_DIR", t.TempDir())
	gmCreatedAtCleanup(t, map[int]bool{1020: true, 1021: true})

	// creator param lands on the persist row; missing creator stays "gm".
	rec := httptest.NewRecorder()
	s.gmSpawnHandler(rec, httptest.NewRequest("POST", "/gm/api/spawn?no=1020&lv=1&space=7&x=8&z=9&persist=1&creator=alice", nil))
	rec2 := httptest.NewRecorder()
	s.gmSpawnHandler(rec2, httptest.NewRequest("POST", "/gm/api/spawn?no=1021&lv=1&space=7&x=9&z=10&persist=1", nil))
	if rec.Code != http.StatusOK || rec2.Code != http.StatusOK {
		t.Fatalf("spawn http: %d %d", rec.Code, rec2.Code)
	}

	doc := spawnedPersistLoad(7)
	if doc == nil || len(doc.Monsters) != 2 {
		t.Fatalf("persist rows: %+v", doc)
	}
	byCreator := map[string]spawnedPersistRow{}
	for _, r := range doc.Monsters {
		byCreator[r.Creator] = r
	}
	rA, ok := byCreator["alice"]
	if !ok {
		t.Fatalf("creator=alice row missing: %+v", doc.Monsters)
	}
	if _, err := time.Parse("2006-01-02 15:04:05", rA.CreatedAt); err != nil {
		t.Fatalf("createdAt not parseable: %q (%v)", rA.CreatedAt, err)
	}
	rD, ok := byCreator["gm"]
	if !ok {
		t.Fatalf("default creator row missing: %+v", doc.Monsters)
	}
	if rD.CreatedAt == "" {
		t.Fatalf("default creator row has empty createdAt")
	}

	// rows report the same values as the persist file (no drift).
	rows := s.gmSpawnedRowsJSON()
	seen := map[string]string{}
	for _, r := range rows {
		if r.MonsterNo == 1020 || r.MonsterNo == 1021 {
			seen[r.Creator] = r.CreatedAt
		}
	}
	if seen["alice"] != rA.CreatedAt {
		t.Fatalf("rows createdAt drift: rows=%q file=%q", seen["alice"], rA.CreatedAt)
	}
	if _, ok := seen["gm"]; !ok {
		t.Fatalf("rows missing default creator: %+v", rows)
	}
}

func TestGMLoadSpawnedRestoresCreatedAtCreator(t *testing.T) {
	// config.EnvStr lowercases TW2_SPAWNED_DIR, so the dir must be lowercase
	// (t.TempDir embeds the test name).
	dir, err := os.MkdirTemp("", "gm-createdat-")
	if err != nil {
		t.Fatalf("setup: %v", err)
	}
	t.Cleanup(func() { os.RemoveAll(dir) })
	t.Setenv("TW2_SPAWNED_DIR", dir)
	gmCreatedAtCleanup(t, map[int]bool{1022: true, 1023: true})
	// new-style row (has both fields) + legacy row (fields absent: zero values,
	// no error) — old spawned_*.json must keep booting.
	doc := `{"version":1,"space":7,"savedAt":"2026-12-27 00:00:00","count":2,"monsters":[` +
		`{"space":7,"x":1,"y":0,"z":2,"anchorX":1,"anchorZ":2,"patrol":30,"monsterNo":1022,"name":"newstyle","lv":1,"prototype":1022,"createdAt":"2026-12-27 10:00:00","creator":"bob"},` +
		`{"space":7,"x":3,"y":0,"z":4,"anchorX":3,"anchorZ":4,"patrol":30,"monsterNo":1023,"name":"legacy","lv":1,"prototype":1023}]}`
	if err := os.WriteFile(filepath.Join(dir, "spawned_7.json"), []byte(doc), 0o644); err != nil {
		t.Fatalf("setup: %v", err)
	}

	s := gmStubServer()
	s.loadSpawnedOnce()

	var mNew, mOld *monsterRec
	monstersMu.RLock()
	for _, m := range monsters {
		if m == nil {
			continue
		}
		if m.MonsterNo == 1022 {
			mNew = m
		}
		if m.MonsterNo == 1023 {
			mOld = m
		}
	}
	monstersMu.RUnlock()
	if mNew == nil || mOld == nil {
		t.Fatalf("boot rows not registered: new=%v old=%v", mNew, mOld)
	}
	if mNew.Creator != "bob" {
		t.Fatalf("new-style creator not restored: %+v", mNew.Creator)
	}
	want := time.Date(2026, 12, 27, 10, 0, 0, 0, time.UTC)
	if !mNew.CreatedAt.Equal(want) {
		t.Fatalf("new-style createdAt not restored: %v want %v", mNew.CreatedAt, want)
	}
	if mOld.Creator != "" || !mOld.CreatedAt.IsZero() {
		t.Fatalf("legacy row must load with zero values: creator=%q createdAt=%v", mOld.Creator, mOld.CreatedAt)
	}
}
