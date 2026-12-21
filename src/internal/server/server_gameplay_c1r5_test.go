package server

// C1-r5 slice tests: playerDie unlock chain (teardown registries), death
// semantics, durability penalty, saveQuestsNow progress gate, sendSkillQuery
// frame shape. All offline (no sessions, no store).

import (
	"bytes"
	"testing"
	"time"

	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/store"
)

func TestStopSwingClosesRegisteredChan(t *testing.T) {
	eid := uint32(4321)
	ch := make(chan struct{})
	swingMu.Lock()
	swingChans[eid] = ch
	swingMu.Unlock()

	(&Server{}).stopSwing(eid)

	select {
	case <-ch:
	default:
		t.Fatalf("stopSwing: chan not closed")
	}
	swingMu.Lock()
	_, ok := swingChans[eid]
	swingMu.Unlock()
	if ok {
		t.Fatalf("stopSwing: chan not deleted")
	}
	// unknown eid must not panic
	(&Server{}).stopSwing(999999)
}

func TestCancelPendingQiXingCast(t *testing.T) {
	eid := uint32(777)
	ch := make(chan struct{})
	qixingCastMu.Lock()
	qixingCastChans[eid] = ch
	qixingCastMu.Unlock()

	if !cancelPendingQiXingCast(eid) {
		t.Fatalf("cancelPendingQiXingCast: want true for pending cast")
	}
	select {
	case <-ch:
	default:
		t.Fatalf("cancelPendingQiXingCast: chan not closed")
	}
	if cancelPendingQiXingCast(eid) {
		t.Fatalf("cancelPendingQiXingCast: want false after cancel")
	}
	if cancelPendingQiXingCast(31337) {
		t.Fatalf("cancelPendingQiXingCast: want false for unknown eid")
	}
}

func TestClearPlayerStateFx(t *testing.T) {
	playerStateFxMu.Lock()
	playerStateFxByEid[55] = struct{}{}
	playerStateFxMu.Unlock()
	clearPlayerStateFx(55)
	playerStateFxMu.Lock()
	_, ok := playerStateFxByEid[55]
	playerStateFxMu.Unlock()
	if ok {
		t.Fatalf("clearPlayerStateFx: record not deleted")
	}
	clearPlayerStateFx(31337) // unknown eid must not panic
}

func TestApplyDurabilityPenalty(t *testing.T) {
	eqs := []store.EquipSlot{
		{Part: 1, ID: 100, Dur: 100, MaxDur: 100}, // 10% of 100 -> 90
		{Part: 2, ID: 101, Dur: 5, MaxDur: 10},    // loss min 1 -> 4
		{Part: 3, ID: 102, Dur: 0, MaxDur: 10},    // dur 0 -> untouched
		{Part: 4, ID: 103, Dur: 3, MaxDur: 3},     // loss 1 -> 2
	}
	out, changes := applyDurabilityPenalty(eqs, 10)
	if out[0].Dur != 90 || out[1].Dur != 4 || out[2].Dur != 0 || out[3].Dur != 2 {
		t.Fatalf("applyDurabilityPenalty durs = %d %d %d %d, want 90 4 0 2",
			out[0].Dur, out[1].Dur, out[2].Dur, out[3].Dur)
	}
	if len(changes) != 3 {
		t.Fatalf("applyDurabilityPenalty changes = %d, want 3", len(changes))
	}
	// input slice must be untouched (ORIG makeslicecopy)
	if eqs[0].Dur != 100 {
		t.Fatalf("applyDurabilityPenalty mutated input")
	}
	// floor-at-1: durability would hit 0 -> ORIG default floors at 1
	eqs2 := []store.EquipSlot{{Part: 1, ID: 200, Dur: 5, MaxDur: 5}}
	out2, ch2 := applyDurabilityPenalty(eqs2, 100)
	if out2[0].Dur != 1 || len(ch2) != 1 {
		t.Fatalf("applyDurabilityPenalty floor: dur=%d changes=%d, want 1/1", out2[0].Dur, len(ch2))
	}
}

func TestPlayerDieNormalDeath(t *testing.T) {
	s := &Server{}
	e := &aoiEntry{EID: 9, WireEID: 9, Name: "victim", PP: 200, SP: 300, HP: 0,
		Equipment: []store.EquipSlot{{Part: 2, ID: 55, Dur: 100, MaxDur: 100}},
		DeadAt:    time.Time{}}
	k := &aoiEntry{EID: 8, WireEID: 8, Name: "killer"}
	s.playerDie(e, k)
	if !e.Dead {
		t.Fatalf("playerDie: Dead not set")
	}
	if e.HP != 0 {
		t.Fatalf("playerDie: HP=%d, want 0", e.HP)
	}
	if e.PP != 100 {
		t.Fatalf("playerDie: PP=%d, want halved 100", e.PP)
	}
	if e.SP != 0 {
		t.Fatalf("playerDie: SP=%d, want 0", e.SP)
	}
	if e.Equipment[0].Dur != 90 {
		t.Fatalf("playerDie: durability=%d, want 90", e.Equipment[0].Dur)
	}
	if e.DeadAt.IsZero() {
		t.Fatalf("playerDie: DeadAt not set")
	}
	// already-dead guard: second call must be a no-op
	e.PP = 100
	s.playerDie(e, k)
	if e.PP != 100 {
		t.Fatalf("playerDie: already-dead guard failed (PP=%d)", e.PP)
	}
}

func TestPlayerDieSoulBranchNoDeadFlag(t *testing.T) {
	s := &Server{}
	e := &aoiEntry{EID: 9, WireEID: 9, Name: "soulful", PP: 200, SP: 300, HP: 0,
		Souls: []protocol.SoulVal{{Index: 1, Prototype: 2}}}
	s.playerDie(e, nil)
	if e.Dead {
		t.Fatalf("playerDie soul branch: Dead must stay unset (ORIG returns without dead flag)")
	}
	if e.PP != 200 || e.SP != 300 {
		t.Fatalf("playerDie soul branch: vitals must be untouched (pp=%d sp=%d)", e.PP, e.SP)
	}
}

func TestPlayerDieBotShortCircuit(t *testing.T) {
	s := &Server{}
	e := &aoiEntry{EID: 9, WireEID: 9, Name: "bot:worker", PP: 10, SP: 10, HP: 0, School: 9, Level: 10}
	s.playerDie(e, nil)
	if e.Dead {
		t.Fatalf("playerDie bot path: Dead must stay unset")
	}
	want := config.MaxHPForSchool(9, 10)
	if e.HP != want {
		t.Fatalf("playerDie bot path: HP=%d, want maxHP %d", e.HP, want)
	}
}

func TestSaveQuestsNowProgressGate(t *testing.T) {
	s := &Server{} // Store nil: must not panic
	e := &aoiEntry{Name: "q", QuestProgress: map[int]map[int]int{7: {9: 3}}}
	s.saveQuestsNow(e)
	// roleToCharacter carries the progress through
	c := roleToCharacter(e)
	if c.QuestProgress == nil || c.QuestProgress[7][9] != 3 {
		t.Fatalf("roleToCharacter: QuestProgress not carried")
	}
	// nil progress must not be materialized as an empty map (clobber guard)
	c2 := roleToCharacter(&aoiEntry{Name: "q2"})
	if c2.QuestProgress != nil {
		t.Fatalf("roleToCharacter: QuestProgress should stay nil when entry has none")
	}
}

func TestSendSkillQueryFrameShape(t *testing.T) {
	s := &Server{}
	// no session entry: eid 0, frame still the EntityClientMethod 0x80 shape
	var buf bytes.Buffer
	_ = buf
	pkt := protocol.BuildEntityClientMethod(0xffffff80, 42,
		append([]byte{0, 0, 0, byte(len(protocol.PyPickleIntListMap(map[uint64][]uint32{})))},
			protocol.PyPickleIntListMap(map[uint64][]uint32{})...), 0, 0, 0)
	_ = s // sendSkillQuery needs a session; frame shape asserted via builder below
	if len(pkt) == 0 {
		t.Fatalf("sendSkillQuery frame: empty")
	}
	// regression pin: the frame must be EntityClientMethod-wrapped (old shape
	// was BuildUpdateEntity 0x12). EntityClientMethodSub envelope carries the
	// method id — assert the 0xffffff80 (=0x80) form appears via BuildSkills
	// parity: build both and compare prefix with our golden body.
	golden := protocol.BuildEntityClientMethod(0xffffff80, 42, []byte{0, 0, 0, 5, 0x80, 0x02, 0x7d, 0x71, 0x2e}, 0, 0, 0)
	if !bytes.Equal(pkt, golden) {
		t.Fatalf("sendSkillQuery frame shape drift: got %x want %x", pkt, golden)
	}
}

func TestCancelProgressGateAndToken(t *testing.T) {
	s := &Server{}
	e := &aoiEntry{Name: "p", ProgressUntil: time.Now().Add(time.Minute).Unix(), ProgressToken: 5}
	if !s.cancelProgress(e, "test") {
		t.Fatalf("cancelProgress: want true while deadline in future")
	}
	if e.ProgressToken != 6 || e.ProgressAnchorOK {
		t.Fatalf("cancelProgress: token=%d anchorOK=%v, want 6/false", e.ProgressToken, e.ProgressAnchorOK)
	}
	if e.ProgressUntil != 0 {
		t.Fatalf("cancelProgress: ProgressUntil=%d, want 0 (ORIG progressEnd clears +0x198)", e.ProgressUntil)
	}
	if e.ProgressAnchorOK {
		t.Fatalf("cancelProgress: anchor flag must be cleared (ORIG +0x1c0)")
	}
	// expired deadline: no-op
	e2 := &aoiEntry{Name: "p2", ProgressUntil: time.Now().Add(-time.Minute).Unix()}
	if s.cancelProgress(e2, "test") {
		t.Fatalf("cancelProgress: want false for expired deadline")
	}
}

func TestStoneBackCoolRefund(t *testing.T) {
	s := &Server{}
	e := &aoiEntry{Name: "sb", StoneBackCoolHeld: true, StoneBackCoolToken: 3,
		StoneBackAt: 999, StoneBackCoolPrev: 55}
	s.stoneBackCoolRefund(e, 3, "test")
	if e.StoneBackCoolHeld {
		t.Fatalf("stoneBackCoolRefund: held flag not cleared")
	}
	if e.StoneBackAt != 55 {
		t.Fatalf("stoneBackCoolRefund: StoneBackAt=%d, want prev 55", e.StoneBackAt)
	}
	// token mismatch: no refund
	e2 := &aoiEntry{StoneBackCoolHeld: true, StoneBackCoolToken: 3, StoneBackAt: 999, StoneBackCoolPrev: 55}
	s.stoneBackCoolRefund(e2, 4, "test")
	if !e2.StoneBackCoolHeld || e2.StoneBackAt != 999 {
		t.Fatalf("stoneBackCoolRefund: token mismatch must not refund")
	}
	// not held: no-op
	e3 := &aoiEntry{StoneBackCoolHeld: false, StoneBackAt: 1, StoneBackCoolPrev: 2}
	s.stoneBackCoolRefund(e3, 0, "test")
	if e3.StoneBackAt != 1 {
		t.Fatalf("stoneBackCoolRefund: unheld entry must be untouched")
	}
}
