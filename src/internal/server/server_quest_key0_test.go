package server

// Key0 residual downlink (inworld-fix-audit.md §項2 L2): after the headerless
// accept repair, the quest completion / kill-progress / sync-list paths still
// built their frames with a zero key. rawSend's KEY0 GATE
// (server_core.go dropKeyZeroEnvelope) drops zero-key reliable envelopes for
// sessions that own a channel key — golden-1222 has key0 in 0 of 40,967 down
// frames — so keyed players never received these pushes. The tests here give
// the session a real key, run the path, and demand the key-slotted frames on
// a loopback socket (byte-exact against the fixed builders).

import (
	"encoding/hex"
	"fmt"
	"net"
	"testing"
	"time"

	"tx2/internal/protocol"
	"tx2/internal/questdata"
)

// key0TestKey — a non-zero channel key like a real b801 session owns (the
// KEY0 GATE only arms once ChannelKey is set).
const key0TestKey = 0x5bec55ec

// key0Capture drains the loopback socket until the deadline expires.
func key0Capture(t *testing.T, rx *net.UDPConn) [][]byte {
	t.Helper()
	var out [][]byte
	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	for {
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		b := make([]byte, n)
		copy(b, buf[:n])
		out = append(out, b)
		rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
	}
	return out
}

// key0AssertNoZeroKey — no captured reliable envelope may be key0-shaped:
// for a keyed session the gate must never see one from these paths.
func key0AssertNoZeroKey(t *testing.T, frames [][]byte, what string) {
	t.Helper()
	for i, f := range frames {
		if dropKeyZeroEnvelope(f) {
			t.Fatalf("%s: frame %d is key0-shaped: %s", what, i, hex.EncodeToString(f))
		}
	}
}

func key0Hexes(frames [][]byte) string {
	s := ""
	for i, f := range frames {
		s += fmt.Sprintf("\n  [%d] %s", i, hex.EncodeToString(f))
	}
	return s
}

// key0ChainPair picks a quest whose chain has a next link (real
// quest_chain_graph.json data via the package TestMain). Prefers a quest that
// also pays money/exp so the cash/exp pushes in the completion block are
// covered by the loopback sweep too.
func key0ChainPair(t *testing.T) (qid, next int) {
	t.Helper()
	fallback := 0
	for _, q := range questdata.AllChainIDs() {
		n := questdata.NextInChain(q)
		if n <= 0 {
			continue
		}
		if fallback == 0 {
			fallback = q
		}
		if questdata.BonusMoney(q) > 0 || questdata.BonusExp(q) > 0 {
			return q, n
		}
	}
	if fallback == 0 {
		t.Skip("no quest chain with a next link loaded")
	}
	return fallback, questdata.NextInChain(fallback)
}

// TestQuestCompleteKeyedDownlinkReachesLoopback — completion path: the f2
// flag push and finish must land with the session key in the b801 header
// slot, and nothing key0-shaped may escape. ORIG's complete path
// (onQuestCompleteIE.c:341/506) sends no 0x59 state=2 and no chain-next
// dialog — lane 76 G3/G4 pins their absence.
func TestQuestCompleteKeyedDownlinkReachesLoopback(t *testing.T) {
	qid, next := key0ChainPair(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{qid}

	s.questComplete(e, qid)

	frames := key0Capture(t, rx)
	want := [][]byte{
		protocol.BuildQuestFlagPropUpdate(uint32(e.WireEID), e.QuestFlags, uint64(key0TestKey), 0),
		protocol.BuildFinishQuest(uint32(e.WireEID), uint16(qid), 0, uint64(key0TestKey)),
	}
	// fix/chanwrap：以真線形（9c01 封裝）比對，seq/echo 不 pin。
	for i, w := range want {
		if n := chanWrapMatchCount(frames, w, key0TestKey); n < 1 {
			t.Fatalf("completion frame %d missing on loopback (captured %d):\n want inner %x%s",
				i, len(frames), w[6:len(w)-4], key0Hexes(frames))
		}
	}
	removed := [][]byte{
		protocol.BuildQuestDataUpdate(uint32(e.WireEID), uint16(qid), 2, map[uint64]int64{1: 1}, 0, uint64(key0TestKey)),
		protocol.BuildNpcDialog(uint32(e.WireEID), npcDialogParam1222, "", 2,
			[]protocol.NpcOption{{Value: next, Text: fmt.Sprintf("継続任務:%s", questNameOrID(next)), Flag: 0}},
			0, uint64(key0TestKey)),
	}
	for i, w := range removed {
		if n := chanWrapMatchCount(frames, w, key0TestKey); n != 0 {
			t.Fatalf("removed completion frame %d still sent (ORIG onQuestCompleteIE has none):%s",
				i, key0Hexes(frames))
		}
	}
	key0AssertNoZeroKey(t, frames, "questComplete")
	if len(e.Quests) != 0 {
		t.Fatalf("completed quest still held: %v", e.Quests)
	}
}

// TestQuestKillProgressKeyedDownlinkReachesLoopback — creditSceneKill push
// (server_d2d3_questkill.go) must land keyed on loopback.
func TestQuestKillProgressKeyedDownlinkReachesLoopback(t *testing.T) {
	qid, id, _ := d2d3NeedPair(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{qid}

	s.creditSceneKill(e, &monsterRec{EID: 9, Name: "slime", MonsterNo: id, Lv: 3})

	frames := key0Capture(t, rx)
	want := protocol.BuildQuestDataUpdate(uint32(e.WireEID), uint16(qid), 0,
		map[uint64]int64{uint64(id): 1}, 0, uint64(key0TestKey))
	if n := chanWrapMatchCount(frames, want, key0TestKey); n < 1 {
		t.Fatalf("kill-progress frame missing on loopback (captured %d):\n want inner %x%s",
			len(frames), want[6:len(want)-4], key0Hexes(frames))
	}
	key0AssertNoZeroKey(t, frames, "creditSceneKill")
}

// TestSyncQuestPushesKeyedDownlinkReachesLoopback — pushQiXingReliveQuest /
// pushQuestList (server_sync.go) only run for in-world entries (e.Sess set),
// so their pushes must carry the session key too.
func TestSyncQuestPushesKeyedDownlinkReachesLoopback(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)

	s.pushQiXingReliveQuest(e)
	s.pushQuestList(e)

	frames := key0Capture(t, rx)
	want := protocol.BuildQuestsPropUpdate(uint32(e.WireEID), nil, uint64(key0TestKey), 0)
	if len(frames) != 2 {
		t.Fatalf("want exactly 2 keyed pushes, captured %d:%s", len(frames), key0Hexes(frames))
	}
	// fix/chanwrap：兩個 push 內容相同但 seq 各自遞增 — 以真線形逐幀比對。
	if n := chanWrapMatchCount(frames, want, key0TestKey); n != 2 {
		t.Fatalf("want 2 wrapped keyed pushes, matched %d:%s", n, key0Hexes(frames))
	}
}

// TestQuestAcceptReqLvGate — pins the questdata.ReqLv gate in questAccept
// (audit: the gate body had no test). Test only — no behavior change.
func TestQuestAcceptReqLvGate(t *testing.T) {
	qid, rl := 0, 0
	for _, q := range questdata.AllChainIDs() {
		if v := questdata.ReqLv(q); v > 3 {
			qid, rl = q, v
			break
		}
	}
	if qid == 0 {
		t.Skip("no quest with req_lv > 3 loaded")
	}
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)

	e.Level = 1 // rl > 1+2: gate must close
	s.questAccept(e, qid)
	frames := key0Capture(t, rx)
	if len(e.Quests) != 0 {
		t.Fatalf("ReqLv gate let q=%d through (rl=%d lv=1): held %v", qid, rl, e.Quests)
	}
	if n := len(frames); n != 0 {
		t.Fatalf("gated accept still pushed %d frames:%s", n, key0Hexes(frames))
	}

	e.Level = rl - 2 // rl > lv+2 is false: gate must open
	s.questAccept(e, qid)
	frames = key0Capture(t, rx)
	want := protocol.BuildAcceptQuest(uint32(e.WireEID), uint16(qid), 0, uint64(key0TestKey))
	found := chanWrapMatchCount(frames, want, key0TestKey) >= 1
	if !found {
		t.Fatalf("accept frame missing at lv=%d rl=%d (captured %d):\n want %s%s",
			e.Level, rl, len(frames), want, key0Hexes(frames))
	}
	held := false
	for _, q := range e.Quests {
		if q == qid {
			held = true
		}
	}
	if !held {
		t.Fatalf("quest %d not held at lv=%d (rl=%d)", qid, e.Level, rl)
	}
}
