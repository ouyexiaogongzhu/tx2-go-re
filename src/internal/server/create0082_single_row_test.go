package server

import (
	"testing"
	"time"
)

// Live run cluster-manual-obs-9da78db (2026-12-26 19:21:56, account ProbeChar):
// a successful slot==1 create pushed TWO 0x82 characterDetail rows — the
// create-resp row (server_login.go onCreateRoleWrapped) AND a second one from
// selectCharacterImpl. ORIG golden-1222 (frames.json #1218, Qwen4 audit) sends
// exactly ONE 0x82 per create completion, and ORIG selectCharacter never calls
// BuildCharacterDetail at all (extract/decompiled pseudo-code: only
// 0005/BuildCreateBasePlayer/BuildSpaceData/BuildCellPlayerAttrStream/
// BuildCellPlayerHeaderV). selectCharacterImpl therefore no longer pushes the
// row. This test locks: one C2 create (whose auto world-entry runs
// selectCharacterImpl) must put exactly ONE 0x82 row on the wire.
func TestCreateEmitsSingle82DetailRow(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", nil, 0xb106b184, 18)
	name := "ProbeChar"
	body := append([]byte{byte(len(name))}, []byte(name)...)
	// rest 9B: [sex][face][hair][hairColor][scale f32 LE=1.0][birthplace]
	body = append(body, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x01)
	s.onCreateRoleWrapped(sess, body)
	buf := make([]byte, 65535)
	count82 := 0
	deadline := time.Now().Add(700 * time.Millisecond)
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(60 * time.Millisecond)
		b := buf[:n]
		if n >= 4+21 && b[0] == 0x00 && b[1] == 0x82 && b[4] == 0x01 {
			count82++
		}
	}
	if count82 != 1 {
		t.Fatalf("create pushed %d 0x82 characterDetail rows (eid=1, body>=21B), want exactly 1 (golden-1222 frames.json #1218; live obs-9da78db pushed 2: create-resp + selectCharacterImpl duplicate)", count82)
	}
}
