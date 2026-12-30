package server

// User report 2026-12-29 (5 live defects): regression pins for the three
// server-side fixes shipped on fix/user-5issues-20261229 —
//  1) quest exp never leveled (questComplete lacked the table-A walk)
//  2) completed quest re-offered by NPC dialogs (no completion tracking)
//  5) exp/cash display reset after relogin (no exp/cash row at world entry)
// Issues 3 (charlist dup vs bind-crash trade-off) and 4 (shop catalog data
// missing) are ticketed separately — not code fixes here.

import (
	"bytes"
	"encoding/binary"
	"testing"

	"tx2/internal/npcdata"
	"tx2/internal/protocol"
	"tx2/internal/questdata"
)

// TestQuestCompleteLevelsUpOnExpThreshold — issue 1: completing a quest whose
// bonus exp crosses a level boundary must walk the curve, grant attrib points
// and land keyed level frames (same derivation as applyExpGain).
func TestQuestCompleteLevelsUpOnExpThreshold(t *testing.T) {
	qid := 0
	for _, q := range questdata.AllChainIDs() {
		if questdata.BonusExp(q) > 0 {
			qid = q
			break
		}
	}
	if qid == 0 {
		t.Skip("no chain quest pays exp")
	}
	be := questdata.BonusExp(qid)
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{qid}
	e.Level = 1
	e.AttribPoint = 0
	e.Exp = int(expCurveCum[2]) - int(be)
	if e.Exp < 0 {
		e.Exp = 0
	}
	total := int64(e.Exp) + be
	wantLevel := 1
	for wantLevel < 100 {
		need := expCurveCum[wantLevel+1]
		if need == 0 || uint64(total) < need {
			break
		}
		wantLevel++
	}
	if wantLevel < 2 {
		t.Skipf("quest exp %d cannot cross lv2 from this harness", total)
	}

	s.questComplete(e, qid)

	if e.Level != wantLevel {
		t.Fatalf("level after quest exp: got %d want %d (exp=%d)", e.Level, wantLevel, e.Exp)
	}
	if e.AttribPoint != 5*(wantLevel-1) {
		t.Fatalf("attrib points: got %d want %d", e.AttribPoint, 5*(wantLevel-1))
	}
	frames := key0Capture(t, rx)
	// BuildLevelUp drops the key arg (BuildEntityClientMethod family leaves
	// the front slot 0) → zero-slot b8 stamped by the KEY0 gate with the
	// session key; match the stamped wire form exactly (same shape the
	// kill path's applyExpGain produces).
	bl := protocol.BuildLevelUp(uint32(e.WireEID), uint32(wantLevel), 0, 0)
	stamped := append([]byte{}, bl...)
	binary.LittleEndian.PutUint32(stamped[2:6], key0TestKey)
	found := false
	for _, f := range frames {
		if bytes.Equal(f, stamped) {
			found = true
		}
	}
	if !found {
		t.Fatalf("level-up frame missing on loopback (captured %d): want stamped %x", len(frames), stamped)
	}
	// BuildLvPropUpdate carries the channel key like the exp push → 9c01 wrap.
	w := protocol.BuildLvPropUpdate(uint32(e.WireEID), uint32(wantLevel), uint64(key0TestKey), 0)
	if n := chanWrapMatchCount(frames, w, key0TestKey); n < 1 {
		t.Fatalf("LvPropUpdate missing on loopback (captured %d): want inner %x", len(frames), w[6:len(w)-4])
	}
	key0AssertNoZeroKey(t, frames, "questComplete levelup")
}

// TestCompletedQuestNotReOffered — issue 2: a completed quest (persisted
// done bitmap, lane 76 G2) must drop out of NPC offer options; contrast
// proves the filter is what removed it, not the level gate or missing data.
func TestCompletedQuestNotReOffered(t *testing.T) {
	qid, _ := key0ChainPair(t)
	s, sess, _ := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Level = 1
	e.QuestFlags = make([]uint32, qid>>5+1)
	e.QuestFlags[qid>>5] |= 1 << (uint(qid) & 31)
	row := npcdata.Spawn{PlaceID: 999999, RoleName: "测试任务NPC", Function: "任务"}
	opts := s.npcDialogOptions(e, 999999, row)
	for _, o := range opts {
		if o.Flag == 0 && o.Value == qid {
			t.Fatalf("completed quest %d re-offered: %+v", qid, opts)
		}
	}
	if questdata.ReqLv(qid) <= 3 {
		e.QuestFlags = nil
		offered := false
		for _, o := range s.npcDialogOptions(e, 999999, row) {
			if o.Flag == 0 && o.Value == qid {
				offered = true
			}
		}
		if !offered {
			t.Fatalf("sanity: quest %d not offered without done bit (req_lv=%d)", qid, questdata.ReqLv(qid))
		}
	}
}

// TestWorldEntryPushesExpCashRows — issue 5 server side: the world-entry own
// attr push must carry exp/cash rows keyed on the session channel key, so the
// client display survives relogin.
func TestWorldEntryPushesExpCashRows(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Exp = 40
	e.Cash = 20
	s.sendOrigWorldAttrPush(e, 0)
	frames := key0Capture(t, rx)
	for i, w := range [][]byte{
		protocol.BuildExpPropUpdate(uint32(e.WireEID), 40, uint64(key0TestKey), 0),
		protocol.BuildCashPropUpdate(20, 0, uint64(key0TestKey), 0),
	} {
		if n := chanWrapMatchCount(frames, w, key0TestKey); n < 1 {
			t.Fatalf("entry row %d missing on loopback (captured %d): want inner %x", i, len(frames), w[6:len(w)-4])
		}
	}
	key0AssertNoZeroKey(t, frames, "world entry exp/cash")
}
