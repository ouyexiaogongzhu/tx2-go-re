package server

// D1/D2/D4 fix evidence 2026-12-28 (evidence file
// rea-work/tx2-dispatch-evidence/20261228-four-defects.md, run
// obs-07fb8da-r2):
//
// D1 — the turn-in tap rides a headerless [81][len u16 BE=7] compound
// (live 01:15:33.645, log:41630-41660, frame below verbatim); the lenient
// [id][len u8] walk read len=0x00 and the stub logged len=0 and appended
// uint32(len(body)) into QuestFlags (DB id=13 questFlags=[0,0]). After the
// rescue + delegation the same frame must reach questComplete and the
// QuestFlags append must be gone.
//
// D2 — aoiEnter must rebuild the client quest journal (0xf1 count=N,
// golden idx 4685/4976/46995 byte-form); a quest with no need rows sends
// no 0x59 progress (ORIG repushQuestProgress empties on slot-3 rows).
//
// D4 — a stale-account entry must leave s.world at relogin (freeEntry
// teardown), not linger until the C0 sweep (same-name entity overlap).

import (
	"encoding/binary"
	"encoding/hex"
	"strings"
	"testing"
	"time"

	"tx2/internal/protocol"
)

// live 01:15:33.645 sid frame, run/cluster-manual-obs-07fb8da-r2.log:41630-41660
const questTurnin41 = "b801" + "b8328433" +
	"810007" + "513d1100150500" +
	"02c01ec544aaa8bcbee7a88fc3ed000028ffe0a64b" +
	"e8030000"

func drainFrames(rx interface{ ReadFromUDP([]byte) (int, interface{ String() string }, error) }) {}

func TestD1TurninHeaderless81(t *testing.T) {
	frame, err := hex.DecodeString(questTurnin41)
	if err != nil {
		t.Fatalf("hex: %v", err)
	}
	if len(frame) != 41 {
		t.Fatalf("frame len=%d, want 41", len(frame))
	}
	key := binary.LittleEndian.Uint32(frame[2:6])
	logs := captureServerLogs(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, key, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{1301}

	s.onB8Channel(sess, frame)

	var frames [][]byte
	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	for {
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		if b := make([]byte, n); true {
			copy(b, buf[:n])
			frames = append(frames, b)
		}
		rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
	}

	// questComplete ran: 1301 left the active list and the updated list
	// (count=0) went out — golden idx 4976 form.
	list := protocol.BuildQuestsPropUpdate(uint32(e.WireEID), nil, uint64(key), 0)
	if n := chanWrapMatchCount(frames, list, key); n != 1 {
		t.Fatalf("no wrapped BuildQuestsPropUpdate(count=0) downlink (matched %d); frames=%d logs=%q", n, len(frames), logs.String())
	}
	if len(e.Quests) != 0 {
		t.Fatalf("e.Quests=%v, want empty after turn-in", e.Quests)
	}
	// Lane 76 G1: the turn-in now stamps the ORIG done bitmap (slot=qid>>5,
	// bit=1<<(qid&31)) — exactly slot40 bit21 for 1301, no uint32(len(body))
	// stub pollution.
	if len(e.QuestFlags) != 41 || e.QuestFlags[40] != 1<<21 {
		t.Fatalf("e.QuestFlags len=%d slot40=%#x, want 41/0x200000 (ORIG bitmap, stub pollution gone)",
			len(e.QuestFlags), e.QuestFlags[40])
	}
	if ls := logs.String(); strings.Contains(ls, "short body len=0") || !strings.Contains(ls, "quest complete: char=") {
		t.Fatalf("logs want 'quest complete: char=', no 'short body len=0': %q", ls)
	}
}

func TestD2AoiEnterRepushQuestJournal(t *testing.T) {
	key := uint32(0x11223344)
	logs := captureServerLogs(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, key, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{1301}

	s.aoiEnter(e)

	var frames [][]byte
	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	for {
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		b := make([]byte, n)
		copy(b, buf[:n])
		frames = append(frames, b)
		rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
	}

	// ORIG-faithful contract: aoiEnter.func14 repushes per-quest 0x59 ONLY
	// when the payload is non-empty; q1301 has no need rows -> nothing is
	// sent and the entry stays otherwise silent (G2 pre-entry guard).
	if n := chanWrapMatchCount(frames, protocol.BuildQuestsPropUpdate(uint32(e.WireEID), []uint64{1301}, uint64(key), 0), key); n != 0 {
		t.Fatalf("journal-list frame at aoiEnter violates the ORIG/G2 silence contract (matched %d)", n)
	}
	if !strings.Contains(logs.String(), "repushQuestProgress: char=\"D20Tester\" quests=1 sent=0") {
		t.Fatalf("repushQuestProgress not wired into aoiEnter: %q", logs.String())
	}
}

func TestD4LeaveStaleEntryTeardown(t *testing.T) {
	key1, key2 := uint32(0x11111111), uint32(0x22222222)
	s, sess1, _ := c2c3AckHarness(t, "v", nil, key1, 7)
	_, sess2, _ := c2c3AckHarness(t, "v", nil, key2, 7)
	// Same server for both sessions.
	s2, _, _ := c2c3AckHarness(t, "v", nil, key2, 7)
	_ = s2

	e1 := d20WorldEntry(s, sess1)
	e2 := &aoiEntry{Key: worldKey(3, 1), Sess: sess2, EID: 3, WireEID: 3,
		SpaceID: 1, Type: 4, Name: "VSecond"}
	s.worldSet(e2.Key, e2)
	if s.worldLen() != 2 {
		t.Fatalf("worldLen=%d, want 2", s.worldLen())
	}

	s.leaveStaleAccountEntry(sess2)

	if s.worldGet(e1.Key) != nil {
		t.Fatalf("stale entry e1 still in world (leak reproduced)")
	}
	if s.worldGet(e2.Key) != e2 {
		t.Fatalf("new entry e2 missing from world")
	}
	if s.worldLen() != 1 {
		t.Fatalf("worldLen=%d, want 1 after stale-account leave", s.worldLen())
	}
	if !e1.LeftOnce {
		t.Fatalf("e1.LeftOnce=false — aoiLeave (broadcast+persist) did not run")
	}
}
