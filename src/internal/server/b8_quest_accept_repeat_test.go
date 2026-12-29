package server

// ORIG onAcceptQuestIE has no already-have early return: the Quests dedupe
// loop only skips the duplicate append (pseudo-text
// server/__*Server.onAcceptQuestIE.c 行 200-229, break at 行 227), then the
// function still runs pushQuestList (行 250), BuildAcceptQuest (行 251),
// chanWrap (行 254) and rawSend (行 295). The Go questAccept returned
// silently on already-have (live 2026-12-27 19:35:02 "already have q=1301",
// zero downlink), so a client re-tapping the quest NPC got no answer and
// could never re-open the quest — diverging from ORIG, which always answers.
//
// Frame: the captured 78B headerless quest-accept uplink (live sid=34342,
// same wire as TestB8QuestAcceptHeaderless), delivered with q=1301 already
// in e.Quests.

import (
	"encoding/binary"
	"encoding/hex"
	"strings"
	"testing"
	"time"

	"tx2/internal/protocol"
)

func TestB8QuestAcceptAlreadyHaveStillDownlink(t *testing.T) {
	frame, err := hex.DecodeString(questAccept78)
	if err != nil {
		t.Fatalf("hex: %v", err)
	}
	key := binary.LittleEndian.Uint32(frame[2:6])
	logs := captureServerLogs(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, key, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{1301}

	s.onB8Channel(sess, frame)

	var got []string
	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	for {
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		got = append(got, hex.EncodeToString(buf[:n]))
		rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
	}

	acceptHex := hex.EncodeToString(protocol.BuildAcceptQuest(uint32(e.WireEID), 1301, 0, uint64(key)))
	// fix/chanwrap: rawSend wraps the b8 accept frame as
	// [9c 01][key4][inner][seq4][echoTail4][01] where inner == accept[6:len-4]
	// (head 6B replaced, a6 tail 4B dropped). Unwrap 9c01 frames and compare
	// the inner byte-for-byte; zero-slot sessions stay unwrapped — compare
	// the bare frame as before.
	innerHex := acceptHex[12 : len(acceptHex)-8]
	found := false
	for _, h := range got {
		if h == acceptHex ||
			(strings.HasPrefix(h, "9c01") && len(h) >= 30 && h[12:len(h)-18] == innerHex) {
			found = true
			break
		}
	}
	if !found {
		t.Fatalf("already-have accept got no BuildAcceptQuest downlink; frames=%v logs=%q",
			got, logs.String())
	}
	if len(e.Quests) != 1 {
		t.Fatalf("e.Quests=%v, want deduped [1301]", e.Quests)
	}
	if ls := logs.String(); !strings.Contains(ls, "already have q=1301") {
		t.Fatalf("missing already-have log: %q", ls)
	}
}
