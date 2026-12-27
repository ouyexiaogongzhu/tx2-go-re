package server

import (
	"encoding/hex"
	"testing"
	"time"
)

// a6 (0xa6 npc dialog): ORIG selectCharacter (extract/decompiled pseudo-code,
// 1985 lines) sends exactly five frame classes and NEVER calls
// protocol.BuildCharacterDetail (0x82): rawSendQuiet 3B 0005 (line 333),
// BuildCreateBasePlayer (line 949), BuildSpaceData (line 985),
// BuildCellPlayerAttrStream (line 1522), BuildCellPlayerHeaderV (line 1840).
// The earlier H3 "0x82 before the 0005 RESET" bind2 mitigation is dropped:
// its bind-record assumption at 0x48eb90/0x490b90 was never verified on the
// live client. Locks: on the C3 cold select the wire carries NO 0x82
// characterDetail row, and the immediate 0005 RESET (bare 3B [00][05][00])
// still fires before the entry bundle.
func TestC3ColdSelectEmitsNo82Before0005(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", []string{"ProbeChar"}, 0xb106b184, 18)
	frame, _ := hex.DecodeString("b80184b106b1c30950726f626543686172")
	s.onB8Channel(sess, frame)
	buf := make([]byte, 65535)
	deadline := time.Now().Add(700 * time.Millisecond)
	n82, idx05 := 0, -1
	for i := 0; ; i++ {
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
		// immediate select-entry RESET is the bare FIXED 3B [00][05][00]
		if n >= 3 && b[0] == 0x00 && b[1] == 0x05 && idx05 < 0 {
			idx05 = i
		}
	}
	if n82 != 0 {
		t.Fatalf("cold C3 select emitted %d 0x82 characterDetail rows, want 0 (ORIG selectCharacter never calls BuildCharacterDetail)", n82)
	}
	if idx05 < 0 {
		t.Fatalf("C3 select emitted no 0005 RESET (immediate select-entry RESET)")
	}
}
