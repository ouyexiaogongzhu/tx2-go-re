package server

import (
	"bytes"
	"encoding/binary"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// TestD7PhysiqueFallbackLiteral: sendOrigWorldAttrPush attrBlock 的 d7
// fallback（PhysiqueHex 空）必須是 school + `02 01 00 00 80 3f 00 02`。
// 雙源同形：golden t=931.978 school=5 → 05 02 01 00 00 80 3f 00 02
//（attr-family-reconcile.md:37）＋ map-2.log:468 entry 模板 school=9 →
// 09 02 01 0000803f 00 02。舊字面量 {school,1,3,0,0,0x80,0x3f,2,3} 有
// 4 個字節錯（idx1 01≠02、idx2 03≠01、idx7 02≠00、idx8 03≠02）。
// 校法照 d1_inworld_test.go 的 d1UDPCapture/d1ReadFrame（rawSend 需有
// bound socket 才不丟包）。
func TestD7PhysiqueFallbackLiteral(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	e := &aoiEntry{Sess: sess, WireEID: 7, Level: 9, School: 5}
	s.sendOrigWorldAttrPush(e, 0)

	deadline := time.Now().Add(2 * time.Second)
	var payload []byte
	for len(payload) == 0 {
		buf := make([]byte, 4096)
		ln.SetReadDeadline(deadline)
		n, _, err := ln.ReadFromUDP(buf)
		if err != nil {
			t.Fatalf("d7 frame not captured: %v", err)
		}
		f := buf[:n]
		// chanMethodFrame: [9c 01][key 4][msgID][BE16 len][body]; body = eid u32 + payload
		if len(f) >= 9 && f[6] == 0xd7 {
			n := int(f[7])<<8 | int(f[8]) // BE16 body len (eid u32 + physique 9B)
			payload = f[9 : 9+n]
		}
	}
	if len(payload) != 13 {
		t.Fatalf("d7 body len=%d want 13 (eid u32 + physique 9B)", len(payload))
	}
	if got := binary.LittleEndian.Uint32(payload[:4]); got != uint32(e.WireEID) {
		t.Fatalf("d7 eid got %d want %d", got, e.WireEID)
	}
	want := append([]byte{byte(e.School)}, 2, 1, 0, 0, 0x80, 0x3f, 0, 2)
	if !bytes.Equal(payload[4:], want) {
		t.Fatalf("d7 physique=% x want school+tail % x", payload[4:], want)
	}
}
