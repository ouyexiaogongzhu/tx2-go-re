package server

import (
	"encoding/hex"
	"testing"
	"time"
)

// bind2/CHARDUP: client LoginReplyHandler::handleMessage (0x48eb90) stores
// the first byte of every 0x82 characterDetail row into the bind record at
// [0x21] and requires >=0x14 more bytes; rows carry eid=1 (pk-0a51c41a G13),
// so the CHARLIST-phase rows (always sent at login) satisfy record[0x21]=1.
// ORIG never re-sends a 0x82 on the C3 select: orig_fresh_20261218.log:55-58
// (C3 "ProbeChar" -> 9c01 + bare 000500 only) and golden-1222 sniff.log (last
// 0x82 is the create-completion row at +360.655; C3 at +361.338 draws ack
// only). The old bind2/H3 select-time row appended a second same-name card
// to the client's already-built charlist -> phantom duplicate at world entry
// (session :56565 2026-12-30, DB has no dup row); the 0x491533 crash root
// cause was the leaveAoI 6B short form (Lane 86, 53008242). Locks: charlist
// phase emits >=1 eid=1 row; the C3 select adds ZERO more.
func TestC3AddsNo82AfterCharlistRows(t *testing.T) {
	// TW2_ACTCODE=off: otherwise the R446 actcode gate holds the charlist
	// (no 0xC0 in the harness) and phase 1 would see no rows at all.
	t.Setenv("TW2_ACTCODE", "off")
	s, sess, rx := c2c3AckHarness(t, "probe", []string{"ProbeChar"}, 0xb106b184, 18)
	// Phase 1: enableEntities -> ORIG charlist burst (0x82 rows + 0x81 + 0x80).
	// The R195 pwd gate holds the group up to its 400ms fallback, so the
	// drain window must not return before 1200ms.
	enableEnt, _ := hex.DecodeString("b80184b106b108d3d3d3d3d3d3d3d301000000")
	s.onB8Channel(sess, enableEnt)
	buf := make([]byte, 65535)
	drain := func(windowMs int) (n82 int) {
		end := time.Now().Add(time.Duration(windowMs) * time.Millisecond)
		for {
			dl := time.Now().Add(60 * time.Millisecond)
			if end.After(dl) {
				dl = end
			}
			rx.SetReadDeadline(dl)
			n, _, err := rx.ReadFromUDP(buf)
			if err != nil {
				if !time.Now().Before(end) {
					return n82
				}
				continue
			}
			if n >= 5 && buf[0] == 0x00 && buf[1] == 0x82 && buf[4] == 0x01 {
				n82++
			}
		}
	}
	charlist82 := drain(1200)
	if charlist82 < 1 {
		t.Fatalf("charlist phase emitted no eid=1 0x82 row: bind record [0x21] would stay unsatisfied")
	}
	// Phase 2: cold C3 select of the existing char.
	c3, _ := hex.DecodeString("b80184b106b1c30950726f626543686172")
	s.onB8Channel(sess, c3)
	select82 := drain(1200)
	if select82 != 0 {
		t.Fatalf("C3 select emitted %d extra 0x82 row(s) after the charlist burst: ORIG sends none on C3 (orig_fresh_20261218.log:55-58, golden-1222 sniff.log +361.338); each extra row appends a same-name phantom card", select82)
	}
}
