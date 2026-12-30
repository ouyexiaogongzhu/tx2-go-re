package server

import (
	"encoding/hex"
	"testing"
	"time"
)

// a6/CHARDUP (phantom duplicate card, session :56565 2026-12-30 10:59:03.517):
// the cold C3 select path used to emit a 0x82 characterDetail row BEFORE the
// immediate 0005 RESET (bind2/H3, crash 0x491533). ORIG never sends a 0x82 on
// a C3 select: orig_fresh_20261218.log:55-58 (C3 "ProbeChar" -> 9c01 ack +
// bare 000500 only) and golden-1222 sniff.log (the create-completion 0x82 at
// +360.655 is the session's LAST 0x82; the C3 at +361.338 draws ack only).
// The extra row appended a second same-name card to the client's
// already-built charlist -> phantom duplicate at world entry (DB has no dup
// row). The 0x491533 crash root cause was the leaveAoI 6B short form
// (Lane 86, 53008242), and the bind record [0x21] is satisfied by the
// charlist-phase eid=1 rows. Locks: on a cold C3 select NO 0x82 hits the
// wire, and the immediate 0005 RESET is still present.
func TestC3SelectEmitsNo82(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", []string{"ProbeChar"}, 0xb106b184, 18)
	frame, _ := hex.DecodeString("b80184b106b1c30950726f626543686172")
	s.onB8Channel(sess, frame)
	buf := make([]byte, 65535)
	deadline := time.Now().Add(700 * time.Millisecond)
	n82, saw05 := 0, false
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(60 * time.Millisecond)
		b := buf[:n]
		if n >= 5 && b[0] == 0x00 && b[1] == 0x82 && b[4] == 0x01 {
			n82++
		}
		if n >= 3 && b[0] == 0x00 && b[1] == 0x05 {
			saw05 = true
		}
	}
	if n82 != 0 {
		t.Fatalf("cold C3 select emitted %d 0x82 characterDetail row(s): ORIG sends none on C3 (orig_fresh_20261218.log:55-58, golden-1222 sniff.log +361.338); the extra row appends a same-name phantom card to the client charlist", n82)
	}
	if !saw05 {
		t.Fatalf("cold C3 select emitted no 0005 RESET (immediate select-entry RESET missing)")
	}
}
