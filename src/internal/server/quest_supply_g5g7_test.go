package server

// RED-batch variant: G6 teleport test only (G5/G7 assertions ride in
// server_quest_key0_test.go / the full quest_supply_g5g7_test.go).

import (
	"testing"

	"tx2/internal/protocol"
)

// TestPortalTeleportRepushesQuestList — G6 (ORIG portalTeleport.func3.c:
// 56-58): after the world-entry burst the teleport path repushes the quest
// list with the avatar's real ids and the done bitmap; a keyed session must
// receive both frames on the loopback.
func TestPortalTeleportRepushesQuestList(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{1301}
	e.QuestFlags = make([]uint32, 41) // 1301 done: slot 40, bit 21
	e.QuestFlags[40] = 1 << 21

	s.portalTeleport(e)
	// portalTeleport's entry burst runs in an afterFunc goroutine; the
	// capture drains for 300ms, which covers it.
	frames := key0Capture(t, rx)

	wantList := protocol.BuildQuestsPropUpdate(uint32(e.WireEID), []uint64{1301}, uint64(key0TestKey), 0)
	if n := chanWrapMatchCount(frames, wantList, key0TestKey); n < 1 {
		t.Fatalf("portal teleport quest-list repush missing (captured %d frames):%s",
			len(frames), key0Hexes(frames))
	}
	wantFlags := protocol.BuildQuestFlagPropUpdate(uint32(e.WireEID), e.QuestFlags, uint64(key0TestKey), 0)
	if n := chanWrapMatchCount(frames, wantFlags, key0TestKey); n < 1 {
		t.Fatalf("portal teleport done-bitmap repush missing (captured %d frames):%s",
			len(frames), key0Hexes(frames))
	}
	key0AssertNoZeroKey(t, frames, "portalTeleport quest repush")
}
