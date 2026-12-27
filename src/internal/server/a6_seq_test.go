package server

import (
	"encoding/hex"
	"testing"
	"time"
)

// a6/H3 (crash 0x491533, live C3 @11.068 -> 0005 resetEntities @11.073 ->
// 0x82 @11.079, reports/obs-v3.2/crash491533c-analysis.md): the B9 immediate
// 0005 RESET sits on the select-entry path BEFORE the 0x82 characterDetail
// row, so the client consumes its pending bind record at the RESET
// ([0x21]!=1) and own-player bind stays 0. Golden-1222 order is 0x82 first,
// 0005 +1.1s later (frames.json #1218 / #1305-1313). Locks: on the C3 cold
// select the 0x82 row must hit the wire BEFORE the first 0005 RESET, and
// exactly once (no duplicate row).
func TestC3SelectEmits82Before0005(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", []string{"ProbeChar"}, 0xb106b184, 18)
	frame, _ := hex.DecodeString("b80184b106b1c30950726f626543686172")
	s.onB8Channel(sess, frame)
	buf := make([]byte, 65535)
	deadline := time.Now().Add(700 * time.Millisecond)
	idx82, idx05, n82 := -1, -1, 0
	for i := 0; ; i++ {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(60 * time.Millisecond)
		b := buf[:n]
		if n >= 5 && b[0] == 0x00 && b[1] == 0x82 && b[4] == 0x01 {
			if idx82 < 0 {
				idx82 = i
			}
			n82++
		}
		// immediate select-entry RESET is the bare FIXED 3B [00][05][00]
		if n >= 3 && b[0] == 0x00 && b[1] == 0x05 && idx05 < 0 {
			idx05 = i
		}
	}
	if idx82 < 0 {
		t.Fatalf("C3 select emitted no 0x82 characterDetail row (eid=1)")
	}
	if n82 != 1 {
		t.Fatalf("C3 select emitted %d 0x82 characterDetail rows, want exactly 1 (no duplicate)", n82)
	}
	if idx05 < 0 {
		t.Fatalf("C3 select emitted no 0005 RESET (immediate select-entry RESET)")
	}
	if idx82 > idx05 {
		t.Fatalf("0x82 characterDetail (frame #%d) arrived AFTER the 0005 RESET (frame #%d): client consumes the pending bind record at the RESET, [0x21]!=1, bind stays 0 -> crash 0x491533", idx82, idx05)
	}
}
