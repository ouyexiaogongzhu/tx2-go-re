package server

// Slice tests for the onUseSkill battle-core chain (ORIG 0xb16fa0 port,
// IE 0x0D dispatch). The gate helper bodies are still ledger stubs — these
// tests pin the CHAIN: step order, 0xd3 qiXing branch, body parsing, abort
// paths, and the absence of the old placeholder 0x05 ack.

import (
	"bytes"
	"encoding/binary"
	"log"
	"strings"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/skilldata"
)

func captureServerLogs(t *testing.T) *bytes.Buffer {
	t.Helper()
	var buf bytes.Buffer
	old := slog
	slog = log.New(&buf, "", 0)
	t.Cleanup(func() { slog = old })
	return &buf
}

func newSkillChainServer() *Server {
	return &Server{
		world: make(map[string]*aoiEntry),
		Log:   logg.New("c1r4-test", false, ""),
	}
}

// IE 0x0D body: [0:4 hdr][4:6 skillID u16][6 level u8][7:11 targetEID u32].
func skillBody(skillID uint16, level uint8, target uint32) []byte {
	b := make([]byte, 11)
	b[0], b[1], b[2], b[3] = 0xde, 0xad, 0xbe, 0xef
	binary.LittleEndian.PutUint16(b[4:6], skillID)
	b[6] = level
	binary.LittleEndian.PutUint32(b[7:11], target)
	return b
}

// Chain steps that must appear, in ORIG order, on every full cast.
var wantChainSteps = []string{
	"deadActBlocked: ",
	// cancelProgress dropped from the required steps: the c1r5
	// decompile-verified rewrite (0xa75080) is SILENT when the entry has no
	// active progress deadline (+0x198 not in the future) — ORIG is silent
	// too. Its active/inactive behavior is pinned by
	// server_gameplay_c1r5_test.go.
	"skillEquipGate: ",
	"skillGate: ",
	"consumeSkillSP: ",
	"noteSkillFired: ",
	"wearEquipOnAttack: ",
	"rollSkillFlash: ",
	"applySkillEffect: ",
	"notifySkillFlash: ",
	"soulTryLearnNext: ",
}

func assertStepOrder(t *testing.T, got string, steps []string) {
	t.Helper()
	pos := -1
	for _, step := range steps {
		i := strings.Index(got, step)
		if i < 0 {
			t.Fatalf("chain step %q missing; logs:\n%s", step, got)
		}
		if i < pos {
			t.Fatalf("chain step %q out of order; logs:\n%s", step, got)
		}
		pos = i
	}
}

func TestOnUseSkillChainOrder(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "t1"}
	e := &aoiEntry{Key: "k1", Name: "alice", EID: 1, Sess: sess}
	s.worldSet(e.Key, e)

	buf := captureServerLogs(t)
	before := e.Signal
	s.onUseSkill(sess, skillBody(7, 3, 501))

	assertStepOrder(t, buf.String(), wantChainSteps)
	// Skill 0xd3 branch must NOT run for a normal skill.
	if strings.Contains(buf.String(), "onQiXingHuanHun") {
		t.Fatalf("normal skill took the 0xd3 qiXing branch; logs:\n%s", buf.String())
	}
	// Signal deltas: skillEquipGate + skillGate + consumeSkillSP +
	// applySkillEffect + soulTryLearnNext = 5 (soul gate skipped: no souls).
	if delta := int(e.Signal - before); delta != 5 {
		t.Fatalf("Signal delta = %d, want 5 (5 Signal++ gates on the normal path)", delta)
	}
	// faceTarget runs iff skilldata has the (skill, level) row — ORIG calls
	// it from the LevelOf hit path before consumeSkillSP.
	_, lvOK := skilldata.LevelOf(7, 3)
	hasFace := strings.Contains(buf.String(), "faceTarget: ")
	if hasFace != lvOK {
		t.Fatalf("faceTarget ran=%v but skilldata.LevelOf(7,3) ok=%v; logs:\n%s", hasFace, lvOK, buf.String())
	}
}

func TestOnUseSkillQiXingBranch(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "t2"}
	e := &aoiEntry{Key: "k2", Name: "bob", EID: 2, Sess: sess}
	s.worldSet(e.Key, e)

	buf := captureServerLogs(t)
	s.onUseSkill(sess, skillBody(0xd3, 1, 77))

	got := buf.String()
	assertStepOrder(t, got, []string{
		"deadActBlocked: ", "skillEquipGate: ", "qiXingGate: ", "skillGate: ",
		"consumeSkillSP: ", "rollSkillFlash: ", "onQiXingHuanHun: ",
		"notifySkillFlash: ", "soulTryLearnNext: ",
	})
	if strings.Contains(got, "applySkillEffect: ") {
		t.Fatalf("0xd3 must take onQiXingHuanHun, not applySkillEffect; logs:\n%s", got)
	}
}

func TestOnUseSkillShortBodyRejected(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "t3"}
	e := &aoiEntry{Key: "k3", Name: "carol", EID: 3, Sess: sess}
	s.worldSet(e.Key, e)

	buf := captureServerLogs(t)
	s.onUseSkill(sess, skillBody(7, 1, 1)[:5]) // len<0xb

	if !strings.Contains(buf.String(), "short body") {
		t.Fatalf("short-body path not logged; logs:\n%s", buf.String())
	}
	if strings.Contains(buf.String(), "skillGate: ") {
		t.Fatalf("chain entered despite short body; logs:\n%s", buf.String())
	}
}

func TestOnUseSkillWorldGetMiss(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "nobody"} // no world entry for this session

	buf := captureServerLogs(t)
	s.onUseSkill(sess, skillBody(7, 1, 1))

	if !strings.Contains(buf.String(), "worldGet miss") {
		t.Fatalf("worldGet miss not logged; logs:\n%s", buf.String())
	}
	if strings.Contains(buf.String(), "consumeSkillSP: ") {
		t.Fatalf("chain ran despite worldGet miss; logs:\n%s", buf.String())
	}
}

func TestOnUseSkillSoulGateRunsForSoulBearers(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "t4"}
	e := &aoiEntry{Key: "k4", Name: "dave", EID: 4, Sess: sess, Souls: []protocol.SoulVal{{}}}
	s.worldSet(e.Key, e)

	buf := captureServerLogs(t)
	before := e.Signal
	s.onUseSkill(sess, skillBody(7, 1, 1))

	if !strings.Contains(buf.String(), "soulSkillUnlocked: ") {
		t.Fatalf("soul gate skipped for soul-bearing entry; logs:\n%s", buf.String())
	}
	// Soul-bearing: +soulSkillUnlocked = 6 Signal++ gates total.
	if delta := int(e.Signal - before); delta != 6 {
		t.Fatalf("Signal delta = %d, want 6 (soul gate included)", delta)
	}
	assertStepOrder(t, buf.String(), wantChainSteps)
}

// ---- soul trio (0xb1c440 / 0xb225c0 / 0xb1bf60) slice tests ----

func TestSoulHunPunishDeductsPowerAndSettles(t *testing.T) {
	s := newSkillChainServer()
	e := &aoiEntry{
		Name:  "soulman",
		Souls: []protocol.SoulVal{{Index: 3, Prototype: 777, Power: 100}},
		SoulShift: &soulShiftState{Slot: 3},
	}

	soulHunPunishAmount = 30
	defer func() { soulHunPunishAmount = 0 }()

	captureServerLogs(t)
	s.soulHunPunish(e, "death")

	if e.Souls[0].Power != 70 {
		t.Fatalf("soul power = %d, want 70 (100-30)", e.Souls[0].Power)
	}
	if !e.SoulShift.HunSettled {
		t.Fatalf("shift slot not marked HunSettled")
	}
}

func TestSoulHunPunishNoopByDefault(t *testing.T) {
	// ORIG amount global g_19d7548 not derivable — default 0 keeps the
	// death path behavior-neutral (ORIG: amount<=0 → return).
	s := newSkillChainServer()
	e := &aoiEntry{
		Name:      "soulman",
		Souls:     []protocol.SoulVal{{Index: 3, Prototype: 777, Power: 100}},
		SoulShift: &soulShiftState{Slot: 3},
	}
	captureServerLogs(t)
	s.soulHunPunish(e, "death")
	if e.Souls[0].Power != 100 || e.SoulShift.HunSettled {
		t.Fatalf("default config must keep hun punish inert: power=%d settled=%v",
			e.Souls[0].Power, e.SoulShift.HunSettled)
	}
}

func TestSoulEndShiftClearsSlotRestoresVitals(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "s1"}
	e := &aoiEntry{
		Name:  "shifter",
		Sess:  sess,
		HP:    1,
		SP:    2,
		Souls: []protocol.SoulVal{{Index: 5, Prototype: 42, Power: 100, SsTime: 3.5}},
		SoulShift: &soulShiftState{Slot: 5, HunSettled: true, SavedHP: 500, SavedSP: 200},
	}

	buf := captureServerLogs(t)
	s.soulEndShift(sess, e, "death")

	if e.SoulShift != nil {
		t.Fatalf("soul shift slot not cleared")
	}
	if e.Souls[0].SsTime != 0 {
		t.Fatalf("SsTime not zeroed: %v", e.Souls[0].SsTime)
	}
	if e.HP != 500 || e.SP != 200 {
		t.Fatalf("saved vitals not restored: hp=%d sp=%d, want 500/200", e.HP, e.SP)
	}
	if !strings.Contains(buf.String(), "broadcastShapeshift") {
		t.Fatalf("broadcastShapeshift missing; logs:\n%s", buf.String())
	}
}

func TestSoulEndShiftNoSlotPushesShapeAndReturns(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "s2"}
	e := &aoiEntry{Name: "plain", Sess: sess, Souls: []protocol.SoulVal{{Index: 1, Prototype: 9, Power: 5}}}

	buf := captureServerLogs(t)
	s.soulEndShift(sess, e, "death")

	if !strings.Contains(buf.String(), "pushShapeshift") {
		t.Fatalf("no-slot path must pushShapeshift and return; logs:\n%s", buf.String())
	}
	if e.SoulShift != nil {
		t.Fatalf("soul shift slot appeared out of nowhere")
	}
}

func TestSoulDropIfEmptyRemovesOnlyEmptySlotMatch(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "s3"}
	e := &aoiEntry{Souls: []protocol.SoulVal{
		{Index: 1, Prototype: 55, Power: 0},
		{Index: 2, Prototype: 56, Power: 10},
	}}

	if !s.soulDropIfEmpty(sess, e, 1, "death") {
		t.Fatalf("empty soul (slot 1) not dropped")
	}
	if len(e.Souls) != 1 || e.Souls[0].Index != 2 {
		t.Fatalf("wrong soul removed: %+v", e.Souls)
	}
	// Powered soul (Power>0) must survive the same slot match.
	if s.soulDropIfEmpty(sess, e, 2, "death") {
		t.Fatalf("non-empty soul dropped")
	}
	// No slot match → no drop.
	if s.soulDropIfEmpty(sess, e, 9, "death") {
		t.Fatalf("dropped soul with no slot match")
	}
	if len(e.Souls) != 1 {
		t.Fatalf("souls mutated on no-op drops: %+v", e.Souls)
	}
}

// ---- pushCombat family (0x9a6760 / 0x9a62c0 / 0x9ac3c0 / 0x9acd80 /
// 0xae7be0) slice tests ----

func TestPushCombatOffClearsStateAndPushesFrames(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "c1"}
	e := &aoiEntry{Key: "k1", Name: "fighter", EID: 1, WireEID: 1001, Sess: sess, CombatOn: true, CombatTarget: 42}

	buf := captureServerLogs(t)
	s.pushCombatOff(e)

	if e.CombatOn || e.CombatTarget != 0 {
		t.Fatalf("combat state not cleared: on=%v target=%d", e.CombatOn, e.CombatTarget)
	}
	if !strings.Contains(buf.String(), "pushCombatOff: eid=1 wireEID=1001") {
		t.Fatalf("pushCombatOff log missing; logs:\n%s", buf.String())
	}
}

func TestPushCombatOffNoopWhenIdle(t *testing.T) {
	// ORIG: {on,target} both zero → return before any frame.
	s := newSkillChainServer()
	e := &aoiEntry{EID: 2, WireEID: 1002, CombatOn: false, CombatTarget: 0}
	captureServerLogs(t)
	s.pushCombatOff(e)
	if e.CombatOn || e.CombatTarget != 0 {
		t.Fatalf("state mutated on no-op path")
	}
}

func TestPushCombatNoticeSendsChatFrame(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "c3"}
	e := &aoiEntry{Key: "k3", Name: "scout", EID: 3, WireEID: 1003, Sess: sess}

	buf := captureServerLogs(t)
	s.pushCombatNotice(e, "技能鎖定")

	if !strings.Contains(buf.String(), "pushCombatNotice: eid=3") {
		t.Fatalf("pushCombatNotice log missing; logs:\n%s", buf.String())
	}
}

func TestPushCombatMsgGuardsAndRoutes(t *testing.T) {
	s := newSkillChainServer()
	sess := &session.Session{Tag: "c4"}
	e := &aoiEntry{Key: "k4", Name: "msg", EID: 4, WireEID: 1004, Sess: sess}

	buf := captureServerLogs(t)
	if !s.pushCombatMsg(e, "attacker", "閃避了攻擊") {
		t.Fatalf("valid pushCombatMsg reported failure")
	}
	if !strings.Contains(buf.String(), "pushCombatNotice: eid=4") {
		t.Fatalf("pushCombatMsg did not route to notice; logs:\n%s", buf.String())
	}
	// Guards: empty sender / empty msg / nil sess.
	if s.pushCombatMsg(e, "", "x") || s.pushCombatMsg(e, "a", "") {
		t.Fatalf("guard failed on empty args")
	}
	noSess := &aoiEntry{EID: 5, WireEID: 1005}
	if s.pushCombatMsg(noSess, "a", "b") {
		t.Fatalf("guard failed on nil Sess")
	}
}

func TestPushCombatOffIdleClearsOnlyOpenState(t *testing.T) {
	s := newSkillChainServer()

	// Open combat, no target → clears and reports true.
	sess := &session.Session{Tag: "c6"}
	e := &aoiEntry{EID: 6, WireEID: 1006, Sess: sess, CombatOn: true, CombatTarget: 0}
	captureServerLogs(t)
	if !s.pushCombatOffIdle(e) {
		t.Fatalf("pushCombatOffIdle did not clear open state")
	}
	if e.CombatOn {
		t.Fatalf("CombatOn not cleared")
	}

	// Target set → refuses (ORIG: +0x04 != 0 → unlock+return 0).
	e2 := &aoiEntry{EID: 7, WireEID: 1007, CombatOn: true, CombatTarget: 9}
	if s.pushCombatOffIdle(e2) {
		t.Fatalf("pushCombatOffIdle cleared state with live target")
	}
	if !e2.CombatOn {
		t.Fatalf("state mutated on target-set path")
	}

	// Already off → false.
	e3 := &aoiEntry{EID: 8, WireEID: 1008}
	if s.pushCombatOffIdle(e3) {
		t.Fatalf("pushCombatOffIdle reported clear on idle entry")
	}
}