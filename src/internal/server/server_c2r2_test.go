package server

// C2-r2 slice tests — every ported function exercised against its ORIG
// pseudo semantics (re/audit-status-c2.tsv MISSING → decompile-verified).

import (
	"testing"
	"time"
)

func TestMonsterSpendSpClamp(t *testing.T) {
	s := &Server{}
	m := &monsterRec{Lv: 3, Sp: 700}
	// Lv>0 → max = 200*3+100 = 700
	ok, sp, msp := s.monsterSpendSp(m, 250)
	if !ok || sp != 450 || msp != 700 {
		t.Fatalf("spend: ok=%v sp=%d msp=%d (want true,450,700)", ok, sp, msp)
	}
	ok2, sp3, _ := s.monsterSpendSp(m, 450)
	if !ok2 || sp3 != 0 {
		t.Fatalf("drain: ok=%v sp=%d (want true,0)", ok2, sp3)
	}
	if ok, _, _ := s.monsterSpendSp(m, 1); ok {
		t.Fatal("spend beyond empty SP must fail")
	}
	m2 := &monsterRec{Lv: 0, Sp: 100}
	ok, sp2, msp2 := s.monsterSpendSp(m2, 100)
	if sp2 != 0 {
		t.Fatalf("spend-to-zero: sp=%d want 0", sp2)
	}
	if !ok || msp2 != 100 {
		t.Fatalf("Lv0 max: ok=%v msp=%d (want true,100)", ok, msp2)
	}
}

func TestMonsterAttackDamageOnPetBounds(t *testing.T) {
	s := &Server{}
	m := &monsterRec{AtkLo: 0, AtkHi: 0}
	if d := s.monsterAttackDamageOnPet(m); d != 1 {
		t.Fatalf("empty band: want 1, got %d", d)
	}
	m = &monsterRec{AtkLo: 7, AtkHi: 2} // unsorted pair
	for i := 0; i < 50; i++ {
		d := s.monsterAttackDamageOnPet(m)
		if d < 2 || d > 7 {
			t.Fatalf("roll %d outside [2,7]", d)
		}
	}
}

func TestMonsterShownEID(t *testing.T) {
	s := &Server{}
	if got := s.monsterShownEID(nil); got != 0 {
		t.Fatalf("nil: want 0, got %d", got)
	}
	if got := s.monsterShownEID(&monsterRec{EID: 42}); got != 42 {
		t.Fatalf("identity: want 42, got %d", got)
	}
}

func TestNpcAliasWarnAllowedTwoSecondWindow(t *testing.T) {
	s := &Server{}
	if !s.npcAliasWarnAllowed() {
		t.Fatal("first warn must be allowed (loud-first)")
	}
	if s.npcAliasWarnAllowed() {
		t.Fatal("second warn within 2s must be suppressed")
	}
	s.npcAliasWarnAt = time.Now().Add(-3 * time.Second)
	if !s.npcAliasWarnAllowed() {
		t.Fatal("warn after 2s window must be allowed again")
	}
}

func TestNpcAliasMaps(t *testing.T) {
	s := &Server{
		npcAliases: map[int32]int{},
		npcRepush:  map[string]*npcRepushState{},
	}
	e := &aoiEntry{EID: 9}
	s.npcAliasBind(e, 77)
	if got := s.npcAliasFor(e); got != 77 {
		t.Fatalf("alias roundtrip: want 77, got %d", got)
	}
	if got := s.npcAliasInUse(); got != 1 {
		t.Fatalf("inUse: want 1, got %d", got)
	}
	s.npcRepushDrop("k")
	if s.npcAliasRoomBudget() != -1 {
		t.Fatal("default budget must be unlimited (-1)")
	}
}

func TestBoatSeenBeginCommitClearLocked(t *testing.T) {
	s := &Server{boatSeen: map[string]map[int32]int32{}}
	e := &aoiEntry{Key: "v1", EID: 5, SpaceID: 1}
	s.boatSeenBegin(e)
	s.boatSeenCommit(e)
	if len(s.boatSeen["v1"]) != 1 {
		t.Fatal("seen set must hold the binding")
	}
	// ClearLocked runs under boatSeenMu (portalTeleport locked path)
	s.boatSeenMu.Lock()
	s.boatSeenClearLocked(e)
	s.boatSeenMu.Unlock()
	if len(s.boatSeen["v1"]) != 0 {
		t.Fatal("clear must empty the seen set")
	}
}

func TestSpawnedSeenTakeAndLeave(t *testing.T) {
	s := &Server{}
	m := &monsterRec{EID: 12, Space: 1}
	key := "1:12"
	if bound := spawnedSeenBookTakeKey(key, m.EID); bound != 0 {
		t.Fatal("unbound take must yield 0")
	}
	spawnedSeenBookBindIfAbsent(key, m.EID)
	spawnedLiveBookFor(m)
	if !s.spawnedTakeAndLeave(m) {
		t.Fatal("bound take must report leave")
	}
	if bound := spawnedSeenBookTakeKey(key, m.EID); bound != 0 {
		t.Fatal("second take must find the key gone")
	}
}

func TestMonsterDamagePlayerNeverLethalPath(t *testing.T) {
	s := &Server{}
	e := &aoiEntry{Level: 10, HP: 100}
	dealt := s.monsterDamagePlayer(&monsterRec{Name: "怪"}, e, 5000)
	if e.HP != 1 || dealt != 99 {
		t.Fatalf("cap: dealt=%d hp=%d (want 99,1 — never lethal)", dealt, e.HP)
	}
	// god mode caps at current HP instead
	t.Setenv("TW2_GOD_MODE", "1")
	e2 := &aoiEntry{Level: 10, HP: 50}
	dealt2 := s.monsterDamagePlayer(&monsterRec{Name: "怪"}, e2, 5000)
	if dealt2 != 50 || e2.HP != 0 {
		t.Fatalf("god cap: dealt=%d hp=%d (want 50,0)", dealt2, e2.HP)
	}
}

func TestPushMonsterCombatOnIdempotent(t *testing.T) {
	s := &Server{}
	m := &monsterRec{EID: 3, CombatOn: true, CombatAt: time.Now()}
	s.pushMonsterCombatOn(m) // must not flip CombatAt again
	m.CombatOn = false
	s.pushMonsterCombatOn(m)
	if !m.CombatOn || m.CombatAt.IsZero() {
		t.Fatal("combat-on must arm the record")
	}
	s.pushMonsterCombatOff(m)
	if m.CombatOn {
		t.Fatal("combat-off must clear the record")
	}
}

func TestBoatLandingFor(t *testing.T) {
	s := &Server{}
	if _, ok := s.boatLandingFor(nil); ok {
		t.Fatal("nil entry must not resolve")
	}
	// no boat data loaded → unresolved
	if _, ok := s.boatLandingFor(&aoiEntry{Type: 65535}); ok {
		t.Fatal("unknown boat must not resolve")
	}
}

func TestSpawnedBroadcastRawEmpty(t *testing.T) {
	s := &Server{}
	s.spawnedBroadcastRaw(nil) // must not panic
	s.spawnedBroadcastRaw([]byte{})
}
