package server

// Lane 76 quest-flag-bitmap-fix: G1 — completion stamps the ORIG done bitmap
// (slot=qid>>5, bit=1<<(qid&31), pseudo onQuestCompleteIE.c:283-336) and
// pushes it as f2 immediately (:341-392); G2 — the bitmap rides the persisted
// questFlags column across relogin; G3/G4 — ORIG's complete path sends no
// 0x59 state=2 frame and no chain-next auto-offer. Golden bit positions from
// families.csv real f2 frames: 1301→slot40 bit21 (0x200000), array length 41.

import (
	"encoding/json"
	"fmt"
	"testing"

	"tx2/internal/protocol"
	"tx2/internal/questdata"
)

func TestQuestCompleteFlagBitmapPush(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{1301}

	s.questComplete(e, 1301)

	// G1: slot=1301>>5=40, bit=1<<21, array grows to slot+1.
	if len(e.QuestFlags) != 41 || e.QuestFlags[40] != 1<<21 {
		t.Fatalf("done bitmap: len=%d slot40=%#x, want 41/0x200000", len(e.QuestFlags), e.QuestFlags[40])
	}
	for i := 0; i < 40; i++ {
		if e.QuestFlags[i] != 0 {
			t.Fatalf("slot %d = %#x, want 0", i, e.QuestFlags[i])
		}
	}
	frames := key0Capture(t, rx)
	// G1: fresh bitmap goes out as f2 with the session key.
	f2 := protocol.BuildQuestFlagPropUpdate(uint32(e.WireEID), e.QuestFlags, uint64(key0TestKey), 0)
	if n := chanWrapMatchCount(frames, f2, key0TestKey); n < 1 {
		t.Fatalf("f2 flag push missing on loopback (captured %d):\n want inner %x%s",
			len(frames), f2[6:len(f2)-4], key0Hexes(frames))
	}
	// G3: ORIG complete path sends no 0x59 state=2 frame.
	g59 := protocol.BuildQuestDataUpdate(uint32(e.WireEID), 1301, 2, map[uint64]int64{1: 1}, 0, uint64(key0TestKey))
	if n := chanWrapMatchCount(frames, g59, key0TestKey); n != 0 {
		t.Fatalf("0x59 state=2 frame sent after completion (ORIG onQuestCompleteIE has none)")
	}
	// G4: ORIG complete path sends no chain-next auto-offer.
	if next := questdata.NextInChain(1301); next > 0 {
		dhist := protocol.BuildNpcDialog(uint32(e.WireEID), npcDialogParam1222, "", 2,
			[]protocol.NpcOption{{Value: next, Text: fmt.Sprintf("継続任務:%s", questNameOrID(next)), Flag: 0}},
			0, uint64(key0TestKey))
		if n := chanWrapMatchCount(frames, dhist, key0TestKey); n != 0 {
			t.Fatalf("chain-next auto-offer sent after completion (ORIG onQuestCompleteIE has none)")
		}
	}
	key0AssertNoZeroKey(t, frames, "questComplete flags")
	if len(e.Quests) != 0 {
		t.Fatalf("completed quest still held: %v", e.Quests)
	}
}

// G2: completion → roleToCharacter → store JSON column → reload projection
// (store_impl.go unmarshalCol("questFlags") → server_login.go entry
// QuestFlags) keeps the done bit without any session-scoped list.
func TestQuestFlagPersistRoundtrip(t *testing.T) {
	s, sess, _ := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{1301}
	s.questComplete(e, 1301)

	c := roleToCharacter(e)
	b, err := json.Marshal(c.QuestFlags)
	if err != nil {
		t.Fatalf("marshal questFlags: %v", err)
	}
	var back []uint32
	if err := json.Unmarshal(b, &back); err != nil {
		t.Fatalf("unmarshal questFlags: %v", err)
	}
	if len(back) != 41 || back[40] != 1<<21 {
		t.Fatalf("roundtrip bitmap: len=%d slot40=%#x, want 41/0x200000", len(back), back[40])
	}
}

func TestQuestDoneBitReadsBitmap(t *testing.T) {
	e := &aoiEntry{}
	if questDoneBit(e, 1301) {
		t.Fatalf("empty bitmap must not report done")
	}
	e.QuestFlags = make([]uint32, 41)
	e.QuestFlags[40] = 1 << 21
	if !questDoneBit(e, 1301) {
		t.Fatalf("slot40 bit21 must report 1301 done")
	}
	if questDoneBit(e, 1302) {
		t.Fatalf("bit21 only covers 1301, not 1302")
	}
}
