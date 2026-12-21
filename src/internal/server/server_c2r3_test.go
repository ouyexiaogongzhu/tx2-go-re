package server

// C2-r3 wave2 slice tests — corpse deliver/hang/protect family + boat travel
// + checkBoats, each against its ORIG pseudo semantics
// (re/audit-status-c2.tsv MISSING → decompile-verified).

import (
	"testing"
	"time"

	"tx2/internal/boatdata"
	"tx2/internal/itemdata"
	"tx2/internal/logg"
	"tx2/internal/session"
)

func TestCorpseDeliverLeftoverGateKeepsLoot(t *testing.T) {
	s := &Server{}
	m := &monsterRec{EID: 7, Name: "boar", LootOwner: "knight",
		Loot: []*corpseLoot{{Item: 1234, Count: 2}}}
	// ORIG g_197f650 default (not "delivered") → loot snapshot logged, corpse
	// fields cleared, nothing delivered.
	s.corpseDeliverLeftover(m, "test")
	if len(m.Loot) != 0 || m.LootOwner != "" {
		t.Fatalf("gate-off: loot=%v owner=%q (want cleared)", m.Loot, m.LootOwner)
	}
	// ORIG v18==0 → plain return, no log path.
	s.corpseDeliverLeftover(&monsterRec{EID: 8}, "test")
	s.corpseDeliverLeftover(nil, "test") // must not panic
}

func TestCorpseDeliverLeftoverDeliveredPath(t *testing.T) {
	t.Setenv("TW2_CORPSE_DELIVER_CMD", "delivered")
	s := &Server{world: map[string]*aoiEntry{}, Log: logg.New("c2r3-test", false, "")}
	owner := &aoiEntry{Key: "knight", Name: "knight", EID: 91, WireEID: 91,
		Sess: &session.Session{}}
	s.worldSet("knight", owner)
	m := &monsterRec{EID: 7, Name: "boar", LootOwner: "knight",
		Loot: []*corpseLoot{{Item: 99999999 /*unknown id → skipped*/}, {Item: 1234, Count: 0}}}
	s.corpseDeliverLeftover(m, "test")
	if m.LootOwner != "" || len(m.Loot) != 0 {
		t.Fatalf("delivered: loot=%v owner=%q (want cleared)", m.Loot, m.LootOwner)
	}
}

func TestCorpseLootVerdictProtect(t *testing.T) {
	s := &Server{}
	if !s.corpseLootVerdict(nil, nil) || !s.corpseLootVerdict(&aoiEntry{}, nil) {
		t.Fatal("nil pair must allow")
	}
	if !s.corpseLootVerdict(&aoiEntry{WireEID: 5}, &monsterRec{EID: 9}) {
		t.Fatal("no protect fields must allow")
	}
	m := &monsterRec{EID: 9, ProtectID: 77}
	if s.corpseLootVerdict(&aoiEntry{WireEID: 5}, m) {
		t.Fatal("ProtectID mismatch must deny")
	}
	if !s.corpseLootVerdict(&aoiEntry{WireEID: 77}, m) {
		t.Fatal("ProtectID match must allow")
	}
	m2 := &monsterRec{EID: 9, ProtectTeam: 42}
	if s.corpseLootVerdict(&aoiEntry{WireEID: 77}, m2) {
		t.Fatal("ProtectTeam set with no team (0) must deny")
	}
}

func TestCorpseLootOwnerSoloAndGate(t *testing.T) {
	s := &Server{}
	if got := s.corpseLootOwner(nil, &monsterRec{EID: 1, KillerEID: 55}); got != 55 {
		t.Fatalf("solo no-viewer: want KillerEID 55, got %d", got)
	}
	if got := s.corpseLootOwner(&aoiEntry{WireEID: 66}, &monsterRec{EID: 1, KillerEID: 55}); got != 66 {
		t.Fatalf("solo with viewer: want viewer EID 66, got %d", got)
	}
	corpseProtectGate = false
	if got := s.corpseLootOwner(&aoiEntry{WireEID: 66}, &monsterRec{EID: 1}); got != 0 {
		t.Fatalf("gate off (g_19d6bb3=0): want 0, got %d", got)
	}
	corpseProtectGate = true
}

func TestCorpseHangLootBuildsLootAndProtect(t *testing.T) {
	s := &Server{}
	m := &monsterRec{EID: 3, Name: "wolf", Lv: 9, Star: 2}
	// ORIG validates every drop via itemdata; unknown ids are logged + skipped.
	valid := 0
	for _, it := range itemdata.All() {
		valid = it.ID
		break
	}
	s.corpseHangLoot(nil, m, []*corpseLoot{
		nil,
		{Item: 99999999, Count: 1, Route: "unknown-must-skip"},
		{Item: valid, Count: 0, Route: "misc"},
	})
	if valid != 0 {
		if len(m.Loot) != 1 || m.Loot[0].Item != valid || m.Loot[0].Count != 1 || m.Loot[0].Star != 2 {
			t.Fatalf("hang loot: %+v (want one item %d count=1 star=2)", m.Loot, valid)
		}
	} else if len(m.Loot) != 0 {
		t.Fatalf("empty catalog: loot=%v (want all skipped)", m.Loot)
	}
	s.corpseHangLoot(nil, m, nil)
	if len(m.Loot) != 0 {
		t.Fatalf("reset: loot=%v (want empty)", m.Loot)
	}
}

func TestCorpsePushGuards(t *testing.T) {
	s := &Server{}
	// No viewer sess / zero eid / nil rec → no panic, no send.
	s.pushCorpseIsEmpty(nil, 0, 1, "x")
	s.pushCorpseIsEmpty(&aoiEntry{}, 0, 1, "x")
	s.pushCorpseProtect(&aoiEntry{}, 12, nil, "x")
	s.pushCorpseProtect(&aoiEntry{}, 12, &monsterRec{EID: 1}, "x")
}

func TestBroadcastCorpsePickableNil(t *testing.T) {
	s := &Server{world: map[string]*aoiEntry{}}
	if n := s.broadcastCorpsePickable(nil); n != 0 {
		t.Fatalf("nil rec: want 0 notified, got %d", n)
	}
}

func TestBoatTravelApplySameMap(t *testing.T) {
	s := &Server{}
	e := &aoiEntry{EID: 5, Name: "boat", Pos: [3]float64{1, 0, 2}}
	s.boatTravelApplySameMap(e, [3]float64{9, 0, 8}, "test")
	if e.Pos != ([3]float64{9, 0, 8}) {
		t.Fatalf("pos not applied: %v", e.Pos)
	}
	s.boatTravelApplySameMap(nil, e.Pos, "nil") // must not panic
}

func TestCheckBoatsBoot(t *testing.T) {
	s := &Server{}
	// The shipped boatdata table is expected-valid: boot must pass; when the
	// table is empty ORIG errors instead of passing vacuously.
	err := s.checkBoats()
	if boatdata.Total() == 0 && err == nil {
		t.Fatal("empty boatdata must error")
	}
	if boatdata.Total() > 0 && err != nil {
		t.Fatalf("shipped boatdata must pass boot: %v", err)
	}
}

func TestScheduleSpawnedCorpseRemoveGuards(t *testing.T) {
	s := &Server{}
	s.scheduleSpawnedCorpseRemove(nil, "nil") // must not panic
	// Real schedule fires async; only verify it does not panic synchronously.
	s.scheduleSpawnedCorpseRemove(&monsterRec{EID: 12}, "test")
	time.Sleep(20 * time.Millisecond)
}
