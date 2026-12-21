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
	return &Server{world: make(map[string]*aoiEntry)}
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
	"cancelProgress: ",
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
