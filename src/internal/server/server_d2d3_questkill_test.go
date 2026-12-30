package server

import (
	"os"
	"path/filepath"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/questdata"
	"tx2/internal/store"
)

// D2/D3 (d2d3-persist-20261221) slice tests — 戰鬥落盤 + 任務落盤閉環.
// ORIG anchors: creditSceneKill @0x9aaf20, questKillInc @0x9a26a0,
// questNeedOf @0x9a2460, questProgressPayload @0x9a2500, questKillsFor
// @0x9a2a00, questKillsSnapshot @0x9a2c40, questKillsSeed @0x9a2f40,
// questKillsDrop @0x9a33c0, killMonsterBy credit call @0x9a9300 (:491/:592),
// grantKillDrop inventory tail @0x9d82e0, aoiLeave persist @aoiLeave.c:290,
// aoiEnter seed @aoiEnter.c:1827, onAbandonQuestIE drop @:232.
//
// Lifecycle under test: 殺怪戰功 → questProgress runtime → 落盤 → store
// reopen (the cluster-restart analogue) → progress survives; abandon drops
// the counters before the save; drop roll + space exit persist inventory.

// TestMain makes the real quest tables available to slice tests (questdata
// init runs before TW2_ROOT can be set in-process, so reload here when the
// tables came up empty).
func TestMain(m *testing.M) {
	if len(questdata.AllIDs()) == 0 {
		os.Setenv("TW2_ROOT", "../../..")
		questdata.Reload()
	}
	os.Exit(m.Run())
}

// d2d3NeedPair picks a quest with a positive-count need row (real exports
// data); skips the suite only when no data is present at all.
func d2d3NeedPair(t *testing.T) (qid, id, need int) {
	t.Helper()
	for _, q := range questdata.AllIDs() {
		for _, p := range questdata.NeedItems(q) {
			if p.ID > 0 && p.Count > 0 {
				return q, p.ID, p.Count
			}
		}
	}
	t.Skip("no quest need rows loaded (data/quest_items.json missing)")
	return 0, 0, 0
}

func TestD3QuestNeedOf(t *testing.T) {
	qid, id, need := d2d3NeedPair(t)
	if got := questNeedOf(qid, id); got != need {
		t.Fatalf("questNeedOf(%d,%d)=%d, want %d", qid, id, got, need)
	}
	if got := questNeedOf(qid, id+1000000); got != 0 {
		t.Fatalf("questNeedOf unknown id = %d, want 0", got)
	}
	if got := questNeedOf(-1, id); got != 0 {
		t.Fatalf("questNeedOf bad qid = %d, want 0", got)
	}
}

func TestD3QuestKillIncCappedAtNeed(t *testing.T) {
	qid, id, need := d2d3NeedPair(t)
	e := &aoiEntry{Name: "D3IncCap", Level: 10}
	for i := 0; i < need+2; i++ {
		if got := questKillInc(e, qid, id); got != min(i+1, need) {
			t.Fatalf("questKillInc call %d = %d, want %d", i, got, min(i+1, need))
		}
	}
	if got := e.QuestProgress[qid][id]; got != need {
		t.Fatalf("counter above need: %d, want %d", got, need)
	}
}

func TestD3QuestKillIncUncappedWithoutNeed(t *testing.T) {
	e := &aoiEntry{Name: "D3IncFree"}
	const qid, mon = 999999, 7777 // no such quest/need rows
	for i := 1; i <= 3; i++ {
		if got := questKillInc(e, qid, mon); got != i {
			t.Fatalf("uncapped inc call %d = %d", i, got)
		}
	}
}

func TestD3QuestProgressPayloadClamp(t *testing.T) {
	qid, id, need := d2d3NeedPair(t)
	e := &aoiEntry{Name: "D3Payload"}
	if payload := questProgressPayload(e, qid); payload != nil && len(payload) != 0 {
		t.Fatalf("payload with no counters must be empty, got %v", payload)
	}
	for i := 0; i < need+3; i++ {
		questKillInc(e, qid, id)
	}
	payload := questProgressPayload(e, qid)
	if payload[uint64(id)] != int64(need) {
		t.Fatalf("payload[%d]=%d, want clamped %d", id, payload[uint64(id)], need)
	}
	// ORIG @0x9a2500: quest with no need rows -> nil payload.
	if got := questProgressPayload(e, 999999); got != nil {
		t.Fatalf("payload for quest without need rows = %v, want nil", got)
	}
}

func TestD3QuestKillsSeedClamp(t *testing.T) {
	qid, id, need := d2d3NeedPair(t)
	e := &aoiEntry{Name: "D3Seed"}
	stored := map[int]map[int]int{
		qid: {id: need + 5}, // above need -> clamp
	}
	questKillsSeed(e, stored)
	if got := e.QuestProgress[qid][id]; got != need {
		t.Fatalf("seed clamp: %d, want %d", got, need)
	}
	// below-need stored progress seeds as-is (ORIG: raise only, never lower)
	low := map[int]map[int]int{qid: {id: 1}}
	questKillsSeed(e, low)
	if got := e.QuestProgress[qid][id]; got != need {
		t.Fatalf("seed must never lower (kept %d, want %d)", got, need)
	}
}

func TestD3QuestKillsForAndSnapshotAndDrop(t *testing.T) {
	qid, id, need := d2d3NeedPair(t)
	e := &aoiEntry{Name: "D3Snap"}
	questKillInc(e, qid, id)
	kills := questKillsFor(e, qid)
	if kills[id] != 1 {
		t.Fatalf("questKillsFor = %v, want [%d]=1", kills, id)
	}
	snap := questKillsSnapshot(e)
	if snap[qid][id] != 1 {
		t.Fatalf("questKillsSnapshot lost [%d][%d]: %v", qid, id, snap)
	}
	// snapshot is a copy, not a view
	questKillsDrop(e, qid)
	if _, ok := e.QuestProgress[qid]; ok {
		t.Fatalf("questKillsDrop left [%d] behind", qid)
	}
	if snap[qid][id] != 1 {
		t.Fatalf("snapshot must survive the drop: %v", snap)
	}
	if got := questKillsFor(e, qid); len(got) != 0 {
		t.Fatalf("questKillsFor after drop = %v, want empty", got)
	}
	_ = need
}

// TestD2CreditSceneKillPersists: 殺怪戰功 → e.QuestProgress → 落盤 →
// store reopen keeps the progress (cluster-restart analogue).
func TestD2CreditSceneKillPersists(t *testing.T) {
	qid, id, _ := d2d3NeedPair(t)
	db := filepath.Join(t.TempDir(), "d2credit.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "D2Credit", 4)
	e.Quests = []int{qid}

	s.creditSceneKill(e, &monsterRec{EID: 9, Name: "slime", MonsterNo: id, Lv: 3})
	if got := e.QuestProgress[qid][id]; got != 1 {
		t.Fatalf("creditSceneKill counter = %d, want 1", got)
	}
	// monster without a need id: no counter movement
	s.creditSceneKill(e, &monsterRec{EID: 10, Name: "deer", MonsterNo: id + 777777, Lv: 3})
	if got := e.QuestProgress[qid][id]; got != 1 {
		t.Fatalf("unneeded monster moved the counter: %d", got)
	}
	if errs := s.persistRoleData(e, "test"); errs != 0 {
		t.Fatalf("persistRoleData errs=%d", errs)
	}
	st.Close()

	st2, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	defer st2.Close()
	rows, err := st2.ListCharacters("v")
	if err != nil || len(rows) != 1 {
		t.Fatalf("ListCharacters: %v n=%d", err, len(rows))
	}
	if got := rows[0].QuestProgress[qid][id]; got != 1 {
		t.Fatalf("questProgress lost across store reopen: [%d][%d]=%d", qid, id, got)
	}
}

// TestD2GrantKillDropPersistsInventory: drop roll tail saves the bag
// (ORIG grantKillDrop @0x9d82e0 end).
func TestD2GrantKillDropPersistsInventory(t *testing.T) {
	db := filepath.Join(t.TempDir(), "d2drop.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "D2Drop", 4)
	e.Inventory = []store.InvSlot{{Page: 0, Pos: 0, ID: 1234, Count: 2}}

	s.grantKillDrop(e, &monsterRec{EID: 11, Name: "boar", MonsterNo: 3100, Lv: 5, Star: 1, Dropf: 0})
	st.Close()

	st2, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	defer st2.Close()
	rows, err := st2.ListCharacters("v")
	if err != nil || len(rows) != 1 {
		t.Fatalf("ListCharacters: %v n=%d", err, len(rows))
	}
	inv := rows[0].Inventory
	if len(inv) != 1 || inv[0].ID != 1234 || inv[0].Count != 2 {
		t.Fatalf("inventory not persisted by grantKillDrop tail: %+v", inv)
	}
}

// TestD2AoiLeavePersistsVitals: space exit persists HP/exp/position
// (ORIG aoiLeave.c:290) — the combat-state leave-time save.
func TestD2AoiLeavePersistsVitals(t *testing.T) {
	db := filepath.Join(t.TempDir(), "d2leave.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "D2Leave", 4)
	e.HP, e.SP, e.Exp = 55, 44, 4321
	e.Pos = [3]float64{7.5, 8.5, 9.5}

	s.aoiLeave(e)
	st.Close()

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
	if got.HP != 55 || got.SP != 44 || got.Exp != 4321 {
		t.Fatalf("vitals/exp not persisted on aoiLeave: hp=%d sp=%d exp=%d", got.HP, got.SP, got.Exp)
	}
	if got.PosX != 7.5 || got.PosY != 8.5 || got.PosZ != 9.5 {
		t.Fatalf("position not persisted on aoiLeave: %v,%v,%v", got.PosX, got.PosY, got.PosZ)
	}
}

// TestD3AoiEnterSeedsClampedProgress: world entry seeds the runtime counters
// from the stored column (ORIG aoiEnter.c:1827). ORIG seeds the empty runtime
// global from the stored map; Go carries both in e.QuestProgress, so aoiEnter
// re-seeds from a snapshot (stored values clamped to need, raise-only).
func TestD3AoiEnterSeedsClampedProgress(t *testing.T) {
	qid, id, need := d2d3NeedPair(t)
	db := filepath.Join(t.TempDir(), "d3seed.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "D3Enter", 4)
	e.QuestProgress = map[int]map[int]int{qid: {id: need + 9}} // stored column analogue

	s.aoiEnter(e)
	if got := e.QuestProgress[qid][id]; got != need {
		t.Fatalf("aoiEnter seed not clamped: %d, want %d", got, need)
	}
}

// TestD3AbandonDropsCounters: abandon removes the runtime counters before the
// save (ORIG onAbandonQuestIE.c:232 -> :321) and persists the removal.
func TestD3AbandonDropsCounters(t *testing.T) {
	qid, id, _ := d2d3NeedPair(t)
	db := filepath.Join(t.TempDir(), "d3abandon.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	e, sess := d1SeedEntry(t, st, s, "D3Abandon", 4)
	e.Quests = []int{qid}
	e.QuestProgress = map[int]map[int]int{qid: {id: 2}}

	body := make([]byte, 6)
	body[4], body[5] = byte(qid), byte(qid>>8) // [u32 wire][u16 questID]
	s.onAbandonQuestReal(sess, body)
	if _, ok := e.QuestProgress[qid]; ok {
		t.Fatalf("abandon left runtime counters for q=%d", qid)
	}
	if len(e.Quests) != 0 {
		t.Fatalf("abandon left quest list: %v", e.Quests)
	}
	st.Close()

	st2, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	defer st2.Close()
	rows, err := st2.ListCharacters("v")
	if err != nil || len(rows) != 1 {
		t.Fatalf("ListCharacters: %v n=%d", err, len(rows))
	}
	if _, ok := rows[0].QuestProgress[qid]; ok {
		t.Fatalf("abandoned quest progress still in store: %v", rows[0].QuestProgress)
	}
}
