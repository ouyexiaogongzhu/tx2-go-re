package server

// Q1 headerless quest-accept compound (2026-12-26, live sid=34342
// 12:24:37.342, run/cluster-manual-a8626fe.log n=394 seq=387).
//
// The client's quest-accept tap rides a headerless [id][len u16 BE]
// compound (same record shape as the ORIG manifest burst): rec1
// id=0x80 len=6 = [u32 LE eid=1129809][u16 LE qid=1301], rec2/rec3
// id=0xbd len=16 sub-slot records, tail 21B movement record. The legacy
// [id][len u8] lenient walk split it into phantom IE{0x80,len=0} +
// overrun IE{0x06,len=81} — the live log pair "onAcceptQuestIE: short
// body len=0" + "unknown IE 0x06 len=81" — and the accept payload never
// reached onAcceptQuestReal, so the quest could never be taken.
//
// The frame below is the real captured 78B uplink, verbatim.

import (
	"encoding/binary"
	"encoding/hex"
	"strings"
	"testing"
	"time"

	"tx2/internal/protocol"
)

const questAccept78 = "b8018768de69800006513d11001505bd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e024348c544aaa8bcbe5a5290c3a900002affdf414483010000"

func TestB8QuestAcceptHeaderless(t *testing.T) {
	frame, err := hex.DecodeString(questAccept78)
	if err != nil {
		t.Fatalf("hex: %v", err)
	}
	key := binary.LittleEndian.Uint32(frame[2:6])
	wantSeq := binary.LittleEndian.Uint32(frame[len(frame)-4:]) // 387
	logs := captureServerLogs(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, key, 7)
	e := d20WorldEntry(s, sess)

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

	// fix/chanwrap：下行出口把 b8 方法幀封裝成 9c01 通道幀 — 以真線形比對。
	var frames [][]byte
	for _, h := range got {
		if b, err := hex.DecodeString(h); err == nil {
			frames = append(frames, b)
		}
	}
	accept := protocol.BuildAcceptQuest(uint32(e.WireEID), 1301, 0, uint64(key))
	if n := chanWrapMatchCount(frames, accept, key); n != 1 {
		t.Fatalf("no wrapped BuildAcceptQuest(wire=%d,1301) downlink (matched %d); frames=%v logs=%q",
			e.WireEID, n, got, logs.String())
	}
	inQuests := false
	for _, q := range e.Quests {
		if q == 1301 {
			inQuests = true
		}
	}
	if !inQuests {
		t.Fatalf("e.Quests=%v, want 1301", e.Quests)
	}
	if ls := logs.String(); strings.Contains(ls, "short body len=0") || strings.Contains(ls, "unknown IE 0x06 len=81") {
		t.Fatalf("phantom-split logs reproduced: %q", ls)
	}
	acks := 0
	for _, h := range got {
		b, _ := hex.DecodeString(h)
		if len(b) == 15 && b[0] == 0x9c && b[1] == 0x01 {
			acks++
			if echo := binary.LittleEndian.Uint32(b[10:14]); echo != wantSeq {
				t.Fatalf("ack echo %d, want %d", echo, wantSeq)
			}
		}
	}
	if acks != 1 {
		t.Fatalf("want exactly 1 9c01 ack, got %d (frames=%d)", acks, len(got))
	}
}
