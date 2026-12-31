package server

// gm-mon server slice ② — the console mon tab's server side used to return
// canned OK stubs (audit obs-v3.2/auditgmmon.md). These tests pin the real
// behaviour: real rows from world state, real spawn counts, and no fake
// success (failed ops answer {ok:false,error:...} + HTTP 400).

import (
	"encoding/json"
	"fmt"
	"net/http"
	"net/http/httptest"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"sync"
	"testing"

	"tx2/internal/monsterdata"
)

func gmStubServer() *Server {
	return &Server{world: map[string]*aoiEntry{}, ownSpaces: []uint32{7}}
}

// gmStubRows filters the spawned listing down to the eids a test created.
func gmStubRows(t *testing.T, s *Server, eids map[int32]bool) []gmSpawnedRow {
	t.Helper()
	var out []gmSpawnedRow
	for _, r := range s.gmSpawnedRowsJSON() {
		if eids[r.EID] {
			out = append(out, r)
		}
	}
	return out
}

func TestGMScenesReal(t *testing.T) {
	s := gmStubServer()
	s.ownSpaces = []uint32{3, 9}
	scenes := s.gmScenes()
	if len(scenes) != 2 {
		t.Fatalf("want 2 scenes for ownSpaces=[3 9], got %d (%v)", len(scenes), scenes)
	}
	seen := map[uint32]gmScene{}
	for _, sc := range scenes {
		seen[sc.Space] = sc
		if sc.Name == "" || sc.Key == "" {
			t.Fatalf("scene %v has empty key/name", sc)
		}
	}
	if _, ok := seen[3]; !ok {
		t.Fatalf("space 3 missing from scenes: %v", scenes)
	}
	if _, ok := seen[9]; !ok {
		t.Fatalf("space 9 missing from scenes: %v", scenes)
	}
}

func TestGMMonsterCatalogRowsShape(t *testing.T) {
	rows := gmMonsterCatalogRows()
	// Content depends on data/monsters.json at TW2_ROOT (loaded at package
	// init); the shape contract is: one row per loaded monster, ids positive.
	if len(rows) != monsterdata.Total() {
		t.Fatalf("catalog rows=%d want %d (monsterdata.Total)", len(rows), monsterdata.Total())
	}
	for _, r := range rows {
		if r.ID <= 0 || r.Name == "" {
			t.Fatalf("bad catalog row %+v", r)
		}
	}
}

func TestGMSpawnFormCoordinates(t *testing.T) {
	s := gmStubServer()
	rec := httptest.NewRecorder()
	req := httptest.NewRequest("POST", "/gm/api/spawn?no=1001&lv=5&space=3&x=12.5&z=-4.25", nil)
	s.gmSpawnHandler(rec, req)
	if rec.Code != http.StatusOK {
		t.Fatalf("spawn: http %d body=%s", rec.Code, rec.Body.String())
	}
	var res gmSpawnResult
	if err := json.Unmarshal(rec.Body.Bytes(), &res); err != nil {
		t.Fatalf("spawn body not json: %v", err)
	}
	if !res.OK || res.EID == 0 {
		t.Fatalf("spawn failed: %+v", res)
	}
	rows := gmStubRows(t, s, map[int32]bool{res.EID: true})
	if len(rows) != 1 {
		t.Fatalf("spawned rows missing eid %d", res.EID)
	}
	r := rows[0]
	if r.Space != 3 || r.X != 12.5 || r.Z != -4.25 || r.Lv != 5 || r.MonsterNo != 1001 {
		t.Fatalf("row coords/space wrong: %+v", r)
	}
	if r.Creator != "gm" || r.CreatedAt == "" {
		t.Fatalf("row creator/createdAt wrong: %+v", r)
	}
	// crash-0x7f2298 fixed: world entry must exist so clients see the
	// monster (props payload now carries the ORIG tagged rows).
	if we := s.worldGet(worldKey(int(res.EID), 3)); we == nil {
		t.Fatal("monster world entry missing: clients would never see the monster")
	}
}

func TestGMSpawnRejectsMissingNo(t *testing.T) {
	s := gmStubServer()
	rec := httptest.NewRecorder()
	req := httptest.NewRequest("POST", "/gm/api/spawn?x=1&z=2", nil)
	s.gmSpawnHandler(rec, req)
	if rec.Code != http.StatusBadRequest {
		t.Fatalf("spawn without no: http %d want 400 body=%s", rec.Code, rec.Body.String())
	}
	var res gmSpawnResult
	_ = json.Unmarshal(rec.Body.Bytes(), &res)
	if res.OK {
		t.Fatalf("spawn without no must not fake success: %+v", res)
	}
}

func TestGMSpawnedOpsReal(t *testing.T) {
	// patrol
	s := gmStubServer()
	sp := s.gmSpawnMonsterEx(1002, 3, 7, 5, 0, 6, true, false, false, "gm")
	if !sp.OK {
		t.Fatalf("seed spawn failed: %+v", sp)
	}
	res := s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(sp.EID))+"&patrol=12.5&space=7", nil))
	if !res.OK || res.Patrol != 12.5 {
		t.Fatalf("patrol: %+v", res)
	}
	if r := gmStubRows(t, s, map[int32]bool{sp.EID: true})[0]; r.Patrol != 12.5 {
		t.Fatalf("patrol not reflected in rows: %+v", r)
	}
	if bad := s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET", "/?eid=999999&patrol=1", nil)); bad.OK {
		t.Fatalf("patrol on unknown eid faked success: %+v", bad)
	}
	// rest
	res = s.gmSetSpawnedRestQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(sp.EID))+"&from=22&to=6&space=7", nil))
	if !res.OK || !res.RestWindow || res.RestFrom != 22 || res.RestTo != 6 {
		t.Fatalf("rest: %+v", res)
	}
	if r := gmStubRows(t, s, map[int32]bool{sp.EID: true})[0]; !r.RestWindow || r.RestFrom != 22 || r.RestTo != 6 {
		t.Fatalf("rest not reflected in rows: %+v", r)
	}
	// route
	pts := `[{"x":1,"y":0,"z":2},{"x":3,"y":0,"z":4}]`
	res = s.gmSetSpawnRouteQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(sp.EID))+"&points="+pts+"&space=7", nil))
	if !res.OK {
		t.Fatalf("route: %+v", res)
	}
	if r := gmStubRows(t, s, map[int32]bool{sp.EID: true})[0]; len(r.Route) != 2 || r.Route[1].Z != 4 {
		t.Fatalf("route not reflected in rows: %+v", r)
	}
	if bad := s.gmSetSpawnRouteQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(sp.EID))+"&points=notjson", nil)); bad.OK {
		t.Fatalf("route with bad json faked success: %+v", bad)
	}
}

func TestGMSpawnPersistFileRoundtrip(t *testing.T) {
	s := gmStubServer()
	t.Setenv("TW2_SPAWNED_DIR", t.TempDir())
	sp := s.gmSpawnMonsterEx(1003, 2, 7, 8, 0, 9, true, false, true, "gm")
	if !sp.OK {
		t.Fatalf("seed spawn failed: %+v", sp)
	}
	doc := spawnedPersistLoad(7)
	if doc == nil || doc.Count != len(doc.Monsters) || len(doc.Monsters) != 1 {
		t.Fatalf("persist doc after spawn: %+v", doc)
	}
	if doc.Monsters[0].MonsterNo != 1003 || doc.Monsters[0].Creator != "gm" {
		t.Fatalf("persist row content: %+v", doc.Monsters[0])
	}
	// persist off removes the row again
	if res := s.gmSetSpawnedPersistQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(sp.EID))+"&persist=0&space=7", nil)); !res.OK || res.Persist {
		t.Fatalf("persist off: %+v", res)
	}
	if doc := spawnedPersistLoad(7); doc != nil && len(doc.Monsters) != 0 {
		t.Fatalf("persist off left rows: %+v", doc)
	}
}

func TestGMSpawnDeleteReal(t *testing.T) {
	s := gmStubServer()
	sp := s.gmSpawnMonsterEx(1004, 1, 7, 3, 0, 4, true, false, false, "gm")
	if !sp.OK {
		t.Fatalf("seed spawn failed: %+v", sp)
	}
	if bad := s.gmDeleteSpawnedQuery(httptest.NewRequest("GET", "/?eid=424242", nil)); bad.OK {
		t.Fatalf("delete unknown eid faked success: %+v", bad)
	}
	res := s.gmDeleteSpawnedQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(sp.EID))+"&space=7", nil))
	if !res.OK || res.Count != 1 {
		t.Fatalf("delete: %+v", res)
	}
	if monsterByEID(sp.EID) != nil {
		t.Fatalf("eid %d still in registry after delete", sp.EID)
	}
	if we := s.worldGet(worldKey(int(sp.EID), 7)); we != nil {
		t.Fatalf("world entry still present after delete")
	}
}

func TestGMSpawnAreaRealCount(t *testing.T) {
	s := gmStubServer()
	before := len(s.gmSpawnedRowsJSON())
	res := s.gmSpawnAreaQuery(httptest.NewRequest("GET", "/?no=1005&lv=2&space=7&x1=0&z1=0&x2=40&z2=40&count=5&minGap=4", nil))
	if !res.OK || res.Spawned == 0 {
		t.Fatalf("spawn_area: %+v", res)
	}
	if res.Spawned > 5 {
		t.Fatalf("spawn_area overcount: %+v", res)
	}
	if res.Spawned != len(res.EIDs) || res.Spawned+res.Failed != 5 {
		t.Fatalf("spawn_area accounting wrong: %+v", res)
	}
	if after := len(s.gmSpawnedRowsJSON()); after != before+res.Spawned {
		t.Fatalf("registry grew %d -> %d, want +%d", before, after, res.Spawned)
	}
	keep := map[int32]bool{}
	for _, eid := range res.EIDs {
		keep[eid] = true
	}
	for _, r := range gmStubRows(t, s, keep) {
		if r.Space != 7 || r.X < 0 || r.X > 40 || r.Z < 0 || r.Z > 40 {
			t.Fatalf("spawn_area row outside rect/space: %+v", r)
		}
	}
	// missing monster no must not fake success
	if bad := s.gmSpawnAreaQuery(httptest.NewRequest("GET", "/?x1=0&z1=0&x2=1&z2=1&count=3", nil)); bad.OK || bad.Spawned != 0 {
		t.Fatalf("spawn_area without no faked success: %+v", bad)
	}
}

func TestGMBatchRealAndUnsupported(t *testing.T) {
	s := gmStubServer()
	t.Setenv("TW2_SPAWNED_DIR", t.TempDir())
	a := s.gmSpawnMonsterEx(1006, 1, 7, 1, 0, 1, true, false, false, "gm")
	b := s.gmSpawnMonsterEx(1007, 1, 7, 2, 0, 2, true, false, false, "gm")
	items := `[{"eid":` + strconv.Itoa(int(a.EID)) + `,"space":7},{"eid":` + strconv.Itoa(int(b.EID)) + `,"space":7}]`
	res := s.gmBatchSpawnedQuery(httptest.NewRequest("GET", "/?action=persist_on&items="+items, nil))
	if !res.OK || res.Count != 2 {
		t.Fatalf("batch persist_on: %+v", res)
	}
	if !monsterByEID(a.EID).Persist || !monsterByEID(b.EID).Persist {
		t.Fatalf("batch persist_on did not set flags")
	}
	if doc := spawnedPersistLoad(7); doc == nil || len(doc.Monsters) != 2 {
		t.Fatalf("batch persist_on did not write rows: %+v", doc)
	}
	res = s.gmBatchSpawnedQuery(httptest.NewRequest("GET", "/?action=del&items="+items, nil))
	if !res.OK || res.Count != 2 {
		t.Fatalf("batch del: %+v", res)
	}
	if monsterByEID(a.EID) != nil || monsterByEID(b.EID) != nil {
		t.Fatalf("batch del left monsters in registry")
	}
	if bad := s.gmBatchSpawnedQuery(httptest.NewRequest("GET", "/?action=nuke&items="+items, nil)); bad.OK || bad.Error != "unsupported" {
		t.Fatalf("batch unknown action faked success: %+v", bad)
	}
	if bad := s.gmBatchSpawnedQuery(httptest.NewRequest("GET", "/?action=del&items=notjson", nil)); bad.OK {
		t.Fatalf("batch bad items faked success: %+v", bad)
	}
	// handler level: unsupported must be a 4xx, not a silent 200
	rec := httptest.NewRecorder()
	s.gmSpawnedBatchHandler(rec, httptest.NewRequest("POST", "/gm/api/spawned/batch?action=nuke&items=[]", nil))
	if rec.Code < 400 || rec.Code >= 500 {
		t.Fatalf("unsupported batch: http %d want 4xx body=%s", rec.Code, rec.Body.String())
	}
}

func TestGMSnapYContract(t *testing.T) {
	s := gmStubServer()
	sp := s.gmSpawnMonsterEx(1008, 1, 7, 6, 0, 7, true, false, false, "gm")
	if !sp.OK {
		t.Fatalf("seed spawn failed: %+v", sp)
	}
	res := s.gmSnapSpawnedYQuery(httptest.NewRequest("GET", "/?space=7", nil))
	m := monsterByEID(sp.EID)
	want := terrainYAtSrc(7, 6, 7)
	if want == 0 {
		// no terrain source in the test env: the honest answer is a 400-style
		// failure, never a fake "snapped" OK.
		if res.OK {
			t.Fatalf("snap_y without terrain faked success: %+v", res)
		}
		return
	}
	if !res.OK || res.Count != 1 {
		t.Fatalf("snap_y: %+v", res)
	}
	if m.Pos[1] != want {
		t.Fatalf("snap_y y=%v want %v", m.Pos[1], want)
	}
}


// --- feat/gm-followup @17585db (auditgmstub F1-F4 follow-up) ---

func TestGMSpawnAreaHandlerFailureIs400(t *testing.T) {
	// F1: a failed spawn_area must be 400 + ok:false, not a silent 200.
	s := gmStubServer()
	rec := httptest.NewRecorder()
	s.gmSpawnAreaHandler(rec, httptest.NewRequest("POST", "/gm/api/spawn_area?x1=0&z1=0&x2=1&z2=1&count=3", nil))
	if rec.Code != http.StatusBadRequest {
		t.Fatalf("spawn_area without no: http %d want 400 body=%s", rec.Code, rec.Body.String())
	}
	var res gmAreaSpawnResult
	_ = json.Unmarshal(rec.Body.Bytes(), &res)
	if res.OK || res.Spawned != 0 {
		t.Fatalf("spawn_area failure body must be ok:false: %+v", res)
	}
}

func TestGMSpawnedOpsPersistRoundtrip(t *testing.T) {
	// F2: patrol/rest/route on Persist monsters rewrite spawned_<space>.json
	// so a restart keeps the change.
	for _, tc := range []struct {
		name  string
		op    func(*Server, int32) gmSpawnResult
		check func(*spawnedPersistRow) bool
	}{
		{"patrol", func(s *Server, eid int32) gmSpawnResult {
			return s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(eid))+"&patrol=13.5&space=7", nil))
		}, func(r *spawnedPersistRow) bool { return r.Patrol == 13.5 }},
		{"rest", func(s *Server, eid int32) gmSpawnResult {
			return s.gmSetSpawnedRestQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(eid))+"&from=22&to=6&space=7", nil))
		}, func(r *spawnedPersistRow) bool { return r.RestWindow && r.RestFrom == 22 && r.RestTo == 6 }},
		{"route", func(s *Server, eid int32) gmSpawnResult {
			return s.gmSetSpawnRouteQuery(httptest.NewRequest("GET", "/?eid="+strconv.Itoa(int(eid))+"&points="+`[{"x":1,"y":0,"z":2}]`+"&space=7", nil))
		}, func(r *spawnedPersistRow) bool { return len(r.Route) == 1 && r.Route[0].Z == 2 }},
	} {
		t.Run(tc.name, func(t *testing.T) {
			s := gmStubServer()
			t.Setenv("TW2_SPAWNED_DIR", t.TempDir())
			sp := s.gmSpawnMonsterEx(1009, 2, 7, 4, 0, 5, true, false, true, "gm")
			if !sp.OK {
				t.Fatalf("seed spawn failed: %+v", sp)
			}
			if doc := spawnedPersistLoad(7); doc == nil || len(doc.Monsters) != 1 {
				t.Fatalf("seed persist row missing: %+v", doc)
			}
			if res := tc.op(s, sp.EID); !res.OK {
				t.Fatalf("%s: %+v", tc.name, res)
			}
			doc := spawnedPersistLoad(7)
			if doc == nil || len(doc.Monsters) != 1 {
				t.Fatalf("persist row after %s: %+v", tc.name, doc)
			}
			if !tc.check(&doc.Monsters[0]) {
				t.Fatalf("%s not persisted to row: %+v", tc.name, doc.Monsters[0])
			}
		})
	}
}

func TestGMSpawnedOpsPersistFailureReported(t *testing.T) {
	// F2: a persist write failure is reported in the reply, never swallowed.
	s := gmStubServer()
	// config.EnvStr lowercases TW2_SPAWNED_DIR, so force the failure inside
	// the lowered path: spawned_7.json as a directory makes WriteFile fail.
	lower := strings.ToLower(t.TempDir())
	if err := os.MkdirAll(filepath.Join(lower, "spawned_7.json"), 0o755); err != nil {
		t.Fatalf("setup: %v", err)
	}
	t.Setenv("TW2_SPAWNED_DIR", lower)
	sp := s.gmSpawnMonsterEx(1010, 1, 7, 4, 0, 5, true, false, true, "gm")
	if !sp.OK {
		t.Fatalf("seed spawn failed: %+v", sp)
	}
	res := s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET", fmt.Sprintf("/?eid=%d&patrol=9&space=7", sp.EID), nil))
	if !res.OK || !strings.Contains(res.Msg, "persist failed") {
		t.Fatalf("persist failure not reported: %+v", res)
	}
}

func TestGMSpawnOwnSpacesGuard(t *testing.T) {
	// F3: space=0 with an empty ownSpaces must fail cleanly, not panic.
	s := &Server{world: map[string]*aoiEntry{}}
	res := s.gmSpawnMonsterEx(1011, 1, 0, 0, 0, 0, false, false, false, "gm")
	if res.OK || res.Error == "" {
		t.Fatalf("empty ownSpaces must fail cleanly, not panic: %+v", res)
	}
}

func TestGMSpawnExplicitYHonored(t *testing.T) {
	// F4: only an absent y snaps to terrain; explicit y (incl. 0) is kept.
	// auditgmfollow finding 2: the snap target must be non-zero at the spawn
	// point, else "explicit y=0" and "snap to terrain" are indistinguishable
	// and this test passes on broken code too (stub env had terrain 0).
	RegisterTerrainPoints(7, []terrainPt{{X: 3, Y: 6.5, Z: 4}})
	t.Cleanup(func() { RegisterTerrainPoints(7, nil) })
	if y := terrainYAtSrc(7, 3, 4); y != 6.5 {
		t.Fatalf("fixture broken: terrainYAtSrc(7,3,4)=%v, want 6.5", y)
	}
	s := gmStubServer()
	for _, tc := range []struct {
		name string
		y    float64
		hasY bool
		want float64
	}{
		{"explicit y=5 kept", 5, true, 5},
		{"explicit y=0 kept, not terrain 6.5", 0, true, 0},
		{"absent y snaps terrain 6.5", 0, false, 6.5},
	} {
		t.Run(tc.name, func(t *testing.T) {
			sp := s.gmSpawnMonsterEx(1012, 1, 7, 3, tc.y, 4, true, tc.hasY, false, "gm")
			if !sp.OK {
				t.Fatalf("spawn failed: %+v", sp)
			}
			m := monsterByEID(sp.EID)
			if m == nil || m.Pos[1] != tc.want {
				t.Fatalf("%s: y=%v want %v (m=%v)", tc.name, m.Pos[1], tc.want, m)
			}
		})
	}
	// handler level: the console form sending y=0 explicitly keeps 0
	rec := httptest.NewRecorder()
	s.gmSpawnHandler(rec, httptest.NewRequest("POST", "/gm/api/spawn?no=1013&space=7&x=3&z=4&y=0", nil))
	if rec.Code != http.StatusOK {
		t.Fatalf("spawn y=0: http %d body=%s", rec.Code, rec.Body.String())
	}
	var res gmSpawnResult
	if err := json.Unmarshal(rec.Body.Bytes(), &res); err != nil {
		t.Fatalf("spawn body not json: %v", err)
	}
	if m := monsterByEID(res.EID); m == nil || m.Pos[1] != 0 {
		t.Fatalf("handler explicit y=0 overridden: y=%v", m.Pos[1])
	}
}

// auditgmfollow finding 1: wander moves Pos, so the patrol writeback must
// match the row by eid — the old no+pos<1m match appended a duplicate row
// that a reboot turned into a second monster.
func TestGMPersistRowEIDStableAfterWander(t *testing.T) {
	s := gmStubServer()
	dir := strings.ToLower(t.TempDir())
	t.Setenv("TW2_SPAWNED_DIR", dir)
	sp := s.gmSpawnMonsterEx(200101, 1, 7, 4, 0, 5, true, false, true, "gm")
	if !sp.OK {
		t.Fatalf("seed: %+v", sp)
	}
	m := monsterByEID(sp.EID)
	m.Pos[0] += 5 // wander: monsterHomeStep carries Pos away from the anchor
	if res := s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET",
		fmt.Sprintf("/?eid=%d&patrol=13.5&space=7", sp.EID), nil)); !res.OK {
		t.Fatalf("patrol: %+v", res)
	}
	doc := spawnedPersistLoad(7)
	if doc == nil || len(doc.Monsters) != 1 {
		t.Fatalf("want 1 row after wander+patrol, got %+v", doc)
	}
	if doc.Monsters[0].Patrol != 13.5 || doc.Monsters[0].X != 9 || doc.Monsters[0].EID != sp.EID {
		t.Fatalf("row not updated in place: %+v", doc.Monsters[0])
	}
}

// auditgmfollow finding 1: rows written before rows carried an eid — and rows
// whose eid went stale across a restart — must still be replaced, not appended.
func TestGMPersistRowLegacyCompat(t *testing.T) {
	for _, tc := range []struct {
		name string
		seed spawnedPersistRow
	}{
		{"legacy no-eid row with anchor", spawnedPersistRow{Space: 7, X: 4, Z: 5, AnchorX: 4, AnchorZ: 5, Patrol: 30, MonsterNo: 200102}},
		{"anchor-less legacy row", spawnedPersistRow{Space: 7, X: 4, Z: 5, Patrol: 30, MonsterNo: 200102}},
		{"restart-stale eid row", spawnedPersistRow{Space: 7, X: 4, Z: 5, AnchorX: 4, AnchorZ: 5, Patrol: 30, MonsterNo: 200102, EID: 9999}},
	} {
		t.Run(tc.name, func(t *testing.T) {
			s := gmStubServer()
			dir := strings.ToLower(t.TempDir())
			t.Setenv("TW2_SPAWNED_DIR", dir)
			seed := tc.seed
			if err := spawnedPersistSave(&spawnedPersistDoc{Version: 1, Space: 7, Monsters: []spawnedPersistRow{seed}}); err != nil {
				t.Fatalf("seed: %v", err)
			}
			sp := s.gmSpawnMonsterEx(200102, 1, 7, 4, 0, 5, true, false, true, "gm")
			if !sp.OK {
				t.Fatalf("spawn: %+v", sp)
			}
			m := monsterByEID(sp.EID)
			m.Pos[0] += 5
			if res := s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET",
				fmt.Sprintf("/?eid=%d&patrol=13.5&space=7", sp.EID), nil)); !res.OK {
				t.Fatalf("patrol: %+v", res)
			}
			got := spawnedPersistLoad(7)
			if got == nil || len(got.Monsters) != 1 {
				t.Fatalf("want 1 row, got %+v", got)
			}
			if got.Monsters[0].Patrol != 13.5 || got.Monsters[0].EID != sp.EID {
				t.Fatalf("row not updated in place: %+v", got.Monsters[0])
			}
		})
	}
}

// auditgmfollow finding 3: loadSpawnedOnce restores Patrol/Rest/Route and
// marks loaded rows Persist, so post-restart writebacks keep working.
func TestGMLoadSpawnedRestoresFields(t *testing.T) {
	s := gmStubServer()
	dir := strings.ToLower(t.TempDir())
	t.Setenv("TW2_SPAWNED_DIR", dir)
	if err := spawnedPersistSave(&spawnedPersistDoc{Version: 1, Space: 7, Monsters: []spawnedPersistRow{{
		Space: 7, X: 4, Y: 1, Z: 5, AnchorX: 4, AnchorZ: 5, Patrol: 13.5, MonsterNo: 200103,
		Name: "還原怪", Lv: 3, RestWindow: true, RestFrom: 1, RestTo: 2,
		Route: []SpawnRoutePoint{{X: 4, Y: 1, Z: 5}},
	}}}); err != nil {
		t.Fatalf("seed: %v", err)
	}
	s.loadSpawnedOnce()
	var m *monsterRec
	monstersMu.RLock()
	for _, r := range monsters {
		if r.MonsterNo == 200103 {
			m = r
		}
	}
	monstersMu.RUnlock()
	if m == nil {
		t.Fatal("row not loaded")
	}
	if m.LeashM != 13.5 || !m.Persist || !m.RestWindow || m.RestFrom != 1 || m.RestTo != 2 || len(m.Route) != 1 {
		t.Fatalf("fields not restored: leash=%v persist=%v rest=%v/%v/%v route=%v",
			m.LeashM, m.Persist, m.RestWindow, m.RestFrom, m.RestTo, m.Route)
	}
	// post-restart writeback: the row eid is stale, anchor fallback replaces
	// it in place instead of appending.
	if res := s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET",
		fmt.Sprintf("/?eid=%d&patrol=7&space=7", m.EID), nil)); !res.OK {
		t.Fatalf("patrol: %+v", res)
	}
	got := spawnedPersistLoad(7)
	if got == nil || len(got.Monsters) != 1 || got.Monsters[0].Patrol != 7 {
		t.Fatalf("post-restart patrol writeback: %+v", got)
	}
}

// auditgmfollow finding 4: a non-numeric y is a 400, not a silent explicit-0.
func TestGMSpawnBadYRejected(t *testing.T) {
	s := gmStubServer()
	rec := httptest.NewRecorder()
	s.gmSpawnHandler(rec, httptest.NewRequest("POST", "/gm/api/spawn?no=200104&space=7&x=3&z=4&y=abc", nil))
	if rec.Code != http.StatusBadRequest {
		t.Fatalf("bad y: http %d body=%s", rec.Code, rec.Body.String())
	}
	var res gmSpawnResult
	if err := json.Unmarshal(rec.Body.Bytes(), &res); err != nil {
		t.Fatalf("body not json: %v", err)
	}
	if res.OK || res.Error != "bad_request" {
		t.Fatalf("bad y result: %+v", res)
	}
}

// auditgmfollow finding 5: persist saves are serialized and atomic —
// concurrent writebacks cannot lose each other's row and no .tmp is left.
func TestGMPersistSaveAtomicAndLocked(t *testing.T) {
	s := gmStubServer()
	dir := strings.ToLower(t.TempDir())
	t.Setenv("TW2_SPAWNED_DIR", dir)
	sp := s.gmSpawnMonsterEx(200105, 1, 7, 4, 0, 5, true, false, true, "gm")
	if !sp.OK {
		t.Fatalf("seed: %+v", sp)
	}
	var wg sync.WaitGroup
	for i := 0; i < 16; i++ {
		wg.Add(1)
		go func(v float64) {
			defer wg.Done()
			s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET",
				fmt.Sprintf("/?eid=%d&patrol=%v&space=7", sp.EID, v), nil))
		}(float64(i + 1))
	}
	wg.Wait()
	got := spawnedPersistLoad(7)
	if got == nil || len(got.Monsters) != 1 {
		t.Fatalf("concurrent patrols: want 1 row, got %+v", got)
	}
	if tmp, _ := filepath.Glob(filepath.Join(dir, "*.tmp")); len(tmp) != 0 {
		t.Fatalf("leftover temp files: %v", tmp)
	}
}
