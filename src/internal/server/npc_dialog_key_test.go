package server

// NpcDialog companion push key regression (fix/npckey): sendNpcDialogOpen
// built the b801 NpcDialog push with a5=0, a6=0 (server_dialog.go:141), so
// for keyed sessions rawSend's KEY0 GATE (server_core.go dropKeyZeroEnvelope)
// silently dropped it — cluster 32050 `key0-drop ... b801 00000000 51 0024` —
// and the client only ever saw the (現已刪除的) 0xA6 text frame before the
// stream stalled. Same gate rule as questAccept (server_quest.go:103): the
// key slot is the builder's a6 arg.

import (
	"encoding/binary"
	"testing"

	"tx2/internal/npcdata"
	"tx2/internal/protocol"
)

// TestNpcDialogKeyedPushReachesLoopback — a keyed session's sendNpcDialogOpen
// must put the session key in the b801 header slot [2:6] of the companion
// NpcDialog push, and no key0-shaped envelope may escape the path.
func TestNpcDialogKeyedPushReachesLoopback(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	row := npcdata.Spawn{PlaceID: 415, RoleName: "測試仙"}

	s.sendNpcDialogOpen(sess, e, 415, row)

	frames := key0Capture(t, rx)
	key0AssertNoZeroKey(t, frames, "sendNpcDialogOpen")
	if len(frames) != 1 {
		t.Fatalf("sendNpcDialogOpen: want 1 frame (b3 dialog push; 0xA6 已刪), captured %d — companion push key=00000000 dropped by the KEY0 GATE:%s", len(frames), key0Hexes(frames))
	}
	push := frames[0]
	// fix/chanwrap：真線形 = 9c01 通道信封（key 槽位置不變 [2:6]）。
	if push[0] != 0x9c || push[1] != 0x01 {
		t.Fatalf("frame 2 is not a 9c01 channel envelope: %x", push)
	}
	if key := binary.LittleEndian.Uint32(push[2:6]); key != key0TestKey {
		t.Fatalf("b801 key slot = %08x, want %08x", key, key0TestKey)
	}
}

// TestNpcDialogKey0CanaryStamped — deliberately emitting the pre-npckey
// shape (a5=0, a6=0) on a keyed session is no longer dropped by the KEY0
// GATE (fix/keystamp stamps the channel key at the rawSend layer); the
// frame must arrive with the session key in the slot.
func TestNpcDialogKey0CanaryStamped(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)

	s.rawSend(sess, protocol.BuildNpcDialog(uint32(e.WireEID), 415, "", 2, nil, 0, 0))

	frames := key0Capture(t, rx)
	if len(frames) != 1 {
		t.Fatalf("canary: want exactly 1 stamped frame, captured %d:%s", len(frames), key0Hexes(frames))
	}
	wantKeySlot(t, frames[0], key0TestKey, "canary")
}
