package server

import (
	"encoding/hex"
	"testing"
	"time"
)

// bind2 (VM build tw2-vm.exe md5 76b31ae4, crash 0xc0000005 @0x491533,
// sid=46961): own-player binding (client 0x490b90, caller 0x483270, record
// from 0x49c780) requires record[0x21]==1. Static chain (this build):
// LoginReplyHandler::handleMessage 0x48eb90 stores the FIRST byte of the
// 0x82 characterDetail stream into record[0x21] (mov [edi+0x21],al) and
// then requires >=0x14 more bytes (cmp eax,0x14; jl "unexpected size");
// the 0x82 body starts with the entityID u32 LE — rows carry eid=1
// (pk-0a51c41a G13), so [0x21]=1 only for eid=1 rows. On reply timeout
// 0x48c0f0 sets record[0x21]=2 and the pump 0x483190 hands the record to
// bind, which skips the copy path — [esi+0x1ddc] stays 0 and the first
// own-avatar client method (0xa6 npc dialog) crashes at 0x491533.
//
// Golden-1222 sends a 0x82 row on EVERY create/select completion (create:
// frames.json #1218 right after the C2 at #1205); our C3 select path
// (selectCharacterImpl) sends NO 0x82 (framelog-obs-b00ef91.log n=76:
// C3 -> only 9c01 ack, then the entry burst). This test locks: a C3
// select must emit a 0x82 detail row (eid=1, >=21B body) BEFORE the
// world-entry burst.
func TestC3SelectEmits82DetailRowBeforeEntry(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", []string{"ProbeChar"}, 0xb106b184, 18)
	frame, _ := hex.DecodeString("b80184b106b1c30950726f626543686172")
	s.onB8Channel(sess, frame)
	buf := make([]byte, 65535)
	deadline := time.Now().Add(700 * time.Millisecond)
	saw82, saw05, order82before05 := false, false, false
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(60 * time.Millisecond)
		b := buf[:n]
		if n >= 4+21 && b[0] == 0x00 && b[1] == 0x82 && b[4] == 0x01 {
			if !saw82 && saw05 {
				t.Fatalf("0x82 detail row arrived AFTER the 0005 entry burst (golden order: detail row first)")
			}
			saw82 = true
		}
		if n >= 4 && b[0] == 0x00 && b[1] == 0x05 {
			saw05 = true
			if !saw82 {
				order82before05 = false
			}
		}
		if saw82 && saw05 {
			order82before05 = true
		}
	}
	if !saw82 {
		t.Fatalf("C3 select emitted no 0x82 characterDetail row (eid=1, body>=21B): client LoginReplyHandler times out, record[0x21]=2, own-player bind skipped -> crash 0x491533 on first own-avatar method")
	}
	if saw05 && !order82before05 {
		t.Fatalf("0005 entry burst seen but 0x82 detail row never preceded it")
	}
}
