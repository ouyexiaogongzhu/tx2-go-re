package server

// golden-1222 idx 44692 (71B wire): the b3 open-dialog body must carry the
// u16 pair [60 00][21 00] after the eid - the live path used to send the
// spawn id (88 00 00 00 for place=136) in that slot, so the client read a
// different param than ORIG ever produced.

import (
	"bytes"
	"testing"

	"tx2/internal/npcdata"
)

func TestSendNpcDialogOpenGoldenParam(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	row := npcdata.Spawn{PlaceID: 136, RoleName: "羅三"}

	s.sendNpcDialogOpen(sess, e, 136, row)

	frames := key0Capture(t, rx)
	if len(frames) != 1 {
		t.Fatalf("want 1 b3 push, captured %d", len(frames))
	}
	b := frames[0]
	if b[6] != 0xb3 {
		t.Fatalf("frame msgID = %02x, want b3", b[6])
	}
	// wire body starts at [9]: [eid u32][60 00][21 00][textLen]...
	if !bytes.Equal(b[13:17], []byte{0x60, 0x00, 0x21, 0x00}) {
		t.Fatalf("b3 param slot = %x, want 60002100 (golden idx 44692)", b[13:17])
	}
}
