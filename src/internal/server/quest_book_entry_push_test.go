package server

// quest-book-entry-push (2026-12-30, tw2cluster-20261230.log
// "repushQuestProgress quests=1 sent=0"): a C3 select / world entry with an
// active quest rendered an EMPTY client journal — the user read it as the
// quest having been reset (Lane 88: DB not reset; pure entry-push gap).
//
// ORIG parity evidence (⑮ ORIG tw2106serverc pseudocode):
//   - AdoptMigratedSession (cluster map-adoption = every login into the
//     world) runs aoiEnter (:314) then portalTeleport (:415), whose func3
//     (__*Server.portalTeleport.func3.c:56-77) pushes the journal list
//     (pushQuestList -> 0x00f1 [eid u32][count u8][3x00][qid u32 xcount])
//     and the flag bitmap (BuildQuestFlagPropUpdate), and func4 ->
//     repushQuestProgress.
//   - Go selectCharacterImpl runs aoiEnter only; aoiEnter's
//     repushQuestProgress (ORIG aoiEnter.func14 parity) skips zero-progress
//     quests (questProgressPayload keeps count>0 rows only, ORIG
//     questProgressPayload.c:63-66 identical) -> quests=1 sent=0 and the
//     0x00f1 list never went out on the login path.
//   - golden-1222 frames.json idx 4685/4686: the 0x00f1 body shape
//     9c01..f100 0c 02000000 01 000000 15050000 = [eid 2][count 1][3x00]
//     [qid 1301] (91b 0x00f1 定案).
//
// Locks: selecting a char with active quest 1301 must emit the 0x00f1 list
// frame and the flag bitmap during the entry burst.

import (
	"encoding/hex"
	"testing"
	"time"

	"tx2/internal/protocol"
)

func TestQuestBookEntryPushOnC3Select(t *testing.T) {
	key := uint32(0xb106b184)
	s, sess, rx := c2c3AckHarness(t, "qbook", []string{"QBookP"}, key, 18)
	cs, err := s.Store.ListCharacters("qbook")
	if err != nil || len(cs) != 1 {
		t.Fatalf("seed chars: %v n=%d", err, len(cs))
	}
	// qid 1301: flag word 1301>>5=40, bit 1301&31=29
	flags := make([]uint32, 41)
	flags[40] = 1 << 29
	cs[0].Quests = []int{1301}
	cs[0].QuestFlags = flags
	if err := s.Store.SaveCharacterQuests(cs[0]); err != nil {
		t.Fatalf("seed quests: %v", err)
	}
	frame, _ := hex.DecodeString("b80184b106b1c30651426f6f6b50") // C3 select "QBookP"
	s.onB8Channel(sess, frame)

	var frames [][]byte
	buf := make([]byte, 65535)
	// relogin-state-restore (2026-12-30): the push is a paced post-entry
	// step (+2.2s, after the 0005 RESET) — capture past it.
	deadline := time.Now().Add(3800 * time.Millisecond)
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		// paced entry delivery has >1s gaps between steps — a short idle
		// timeout truncates the capture before the +2.2s push lands.
		deadline = time.Now().Add(1200 * time.Millisecond)
		frames = append(frames, append([]byte(nil), buf[:n]...))
	}

	// eid: whatever the select path assigned (harness gives eid=2).
	ent := s.sessionEntity(sess)
	if ent == nil {
		t.Fatalf("no world entity after C3 select")
	}
	wantList := protocol.BuildQuestsPropUpdate(uint32(ent.WireEID), []uint64{1301}, uint64(key), 0)
	if n := chanWrapMatchCount(frames, wantList, key); n != 1 {
		t.Fatalf("world entry emitted no 0x00f1 quest-list frame (matched %d, frames=%d) — client journal renders empty after relogin (repushQuestProgress quests=1 sent=0)", n, len(frames))
	}
	wantFlags := protocol.BuildQuestFlagPropUpdate(uint32(ent.WireEID), flags, uint64(key), 0)
	if n := chanWrapMatchCount(frames, wantFlags, key); n != 1 {
		t.Fatalf("world entry emitted no quest flag bitmap frame (matched %d, frames=%d)", n, len(frames))
	}
}
