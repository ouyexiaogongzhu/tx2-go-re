package server

// PARITY-3 dispatch tests (fix/parity3): raw ids 0xc4/0xd7/0xd8 route like
// ORIG onBaseAppPacketLocked (0xc4 -> onDisconnect 0x96a3a0; 0xd7/0xd8 ->
// friendTeleportAct 0x9f16a0 mode 0/1). pk-e61da359 parity-3 worklist.

import (
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// TestParity3C4DropsSessionAndEntry: raw 0xc4 is the client disconnect
// notice (ORIG onDisconnect 0x96a3a0: aoiLeave -> teamForget ->
// dropSessionLocked). The dispatch must tear down the world entry and the
// session — previously it fell to logUnknownIe and the ghost stayed parked.
func TestParity3C4DropsSessionAndEntry(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	s.mu.Lock()
	s.sessions[sess.Tag] = sess
	s.mu.Unlock()

	s.dispatchIE(sess, &protocol.IE{ID: 0xc4, Body: []byte{1, 2, 3}, Len: 3})

	s.mu.Lock()
	_, sessAlive := s.sessions[sess.Tag]
	s.mu.Unlock()
	if sessAlive {
		t.Fatalf("0xc4 did not drop the session (ORIG dropSessionLocked tail)")
	}
	if s.worldGet(e.Key) != nil {
		t.Fatalf("0xc4 left the world entry parked (ORIG aoiLeave/freeEntry)")
	}
	if !e.LeftOnce {
		t.Fatalf("0xc4 did not run aoiLeave (LeftOnce unset)")
	}
}

// TestParity3C4KillSwitch: TW2_C4_DISCONNECT=0 reverts 0xc4 to the old
// default-log path (session/entry untouched).
func TestParity3C4KillSwitch(t *testing.T) {
	t.Setenv("TW2_C4_DISCONNECT", "0")
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0xc4, Body: nil, Len: 0})

	if s.worldGet(e.Key) == nil {
		t.Fatalf("TW2_C4_DISCONNECT=0 still tore down the entry")
	}
}

// tpBody — friendParseArg plain body form: [u8 nameLen][GBK name bytes].
func tpBody(name string) []byte {
	return append([]byte{byte(len(name))}, name...)
}

// TestParity3D7D8RouteFriendTeleport: 0xd7/0xd8 reach friendTeleportAct
// (ORIG 0x9f16a0 mode 0/1). A body that parses to nothing takes the ORIG
// parse-fail exit (log, no effects) — previously both ids fell to
// logUnknownIe. Deep-port observables live in the TestParity3Friend* cases
// below (fix/friendparse).
func TestParity3D7D8RouteFriendTeleport(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0xd7, Body: []byte{0x00, 0x41, 0x41}, Len: 3})
	s.dispatchIE(sess, &protocol.IE{ID: 0xd8, Body: []byte{0x02}, Len: 1})
	if e.Signal != 0 {
		t.Fatalf("junk bodies produced effects (Signal=%d, ORIG parse-fail exit)", e.Signal)
	}
	if s.unknownIeCount[0xd7] != 0 || s.unknownIeCount[0xd8] != 0 {
		t.Fatalf("0xd7/0xd8 still counted as unknown IE: %d/%d",
			s.unknownIeCount[0xd7], s.unknownIeCount[0xd8])
	}
}

// TestParity3FriendTPBeginHappyPath: a plain-form body naming a listed
// friend, sender level >= 20, charm in bag (mode 0 -> _FOLLOW 4054, mode 1
// -> _LEAD 4055) reaches the friendTPBegin stub (Signal bumps).
func TestParity3FriendTPBeginHappyPath(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	e.Level = 25
	e.Friends.List = []store.FriendRow{{Name: "Wanderer"}}
	e.Inventory = []store.InvSlot{{ID: 4054, Count: 1}, {ID: 4055, Count: 1}}

	s.dispatchIE(sess, &protocol.IE{ID: 0xd7, Body: tpBody("Wanderer"), Len: 9})
	if e.Signal != 1 {
		t.Fatalf("0xd7 happy path did not reach friendTPBegin (Signal=%d)", e.Signal)
	}
	s.dispatchIE(sess, &protocol.IE{ID: 0xd8, Body: tpBody("Wanderer"), Len: 9})
	if e.Signal != 2 {
		t.Fatalf("0xd8 happy path did not reach friendTPBegin (Signal=%d)", e.Signal)
	}
}

// TestParity3FriendTPItemModeSplit: mode 0 (0xd7) checks _FOLLOW 4054 only,
// mode 1 (0xd8) checks _LEAD 4055 only — the missing-charm reject fires per
// mode.
func TestParity3FriendTPItemModeSplit(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	e.Level = 25
	e.Friends.List = []store.FriendRow{{Name: "Wanderer"}}
	e.Inventory = []store.InvSlot{{ID: 4054, Count: 1}} // no 4055

	s.dispatchIE(sess, &protocol.IE{ID: 0xd7, Body: tpBody("Wanderer"), Len: 9})
	if e.Signal != 1 {
		t.Fatalf("mode 0 should pass the gate on charm 4054 (Signal=%d)", e.Signal)
	}
	s.dispatchIE(sess, &protocol.IE{ID: 0xd8, Body: tpBody("Wanderer"), Len: 9})
	if e.Signal != 1 {
		t.Fatalf("mode 1 must reject without charm 4055 (Signal=%d)", e.Signal)
	}
}

// TestParity3FriendTPLevelGate: sender below 20 is rejected with the
// level notice (ORIG g_cfe081/g_d2b846), charm in bag notwithstanding.
func TestParity3FriendTPLevelGate(t *testing.T) {
	t.Setenv("TW2_FRIEND_TP_NOTICE", "1")
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	e.Level = 10
	e.Friends.List = []store.FriendRow{{Name: "Wanderer"}}
	e.Inventory = []store.InvSlot{{ID: 4054, Count: 3}}

	before := sess.AvatarUpdates
	s.dispatchIE(sess, &protocol.IE{ID: 0xd7, Body: tpBody("Wanderer"), Len: 9})
	if e.Signal != 0 {
		t.Fatalf("level-10 sender must not reach friendTPBegin (Signal=%d)", e.Signal)
	}
	if sess.AvatarUpdates == before {
		t.Fatalf("level gate did not send the 需要等级 notice")
	}
}

// TestParity3FriendTPNotFriendNotice: unlisted target sends the
// 不在你的好友列表里 notice when TW2_FRIEND_TP_NOTICE=1 (ORIG g_d09bcb).
func TestParity3FriendTPNotFriendNotice(t *testing.T) {
	t.Setenv("TW2_FRIEND_TP_NOTICE", "1")
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	e.Level = 25

	before := sess.AvatarUpdates
	s.dispatchIE(sess, &protocol.IE{ID: 0xd7, Body: tpBody("Stranger"), Len: 9})
	if sess.AvatarUpdates == before {
		t.Fatalf("unlisted target did not send the friend-list notice")
	}
	if e.Signal != 0 {
		t.Fatalf("unlisted target reached friendTPBegin (Signal=%d)", e.Signal)
	}
}

// TestParity3FriendTPNoticeOffDefault: TW2_FRIEND_TP_NOTICE unset (ORIG
// EnvBool default false) → same reject, no chat frame.
func TestParity3FriendTPNoticeOffDefault(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	e.Level = 25

	before := sess.AvatarUpdates
	// direct friendTeleportAct call (stub05: the onFriendTeleport 0x05 ack
	// frame is gone, dispatch would no longer bump AvatarUpdates either);
	// "no notice sent" is asserted at the act level (dispatch route is
	// covered by the other Parity3 tests).
	s.friendTeleportAct(sess, tpBody("Stranger"), 0)
	if sess.AvatarUpdates != before {
		t.Fatalf("notice sent with TW2_FRIEND_TP_NOTICE unset (ORIG default off)")
	}
}

// TestParity3FriendTPMasterKillSwitch: TW2_FRIEND_TP=0 → nothing moves
// (ORIG g_19d6ba0 EnvNotOff master, g_d21f10 log exit).
func TestParity3FriendTPMasterKillSwitch(t *testing.T) {
	t.Setenv("TW2_FRIEND_TP", "0")
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	e.Friends.List = []store.FriendRow{{Name: "Wanderer"}}
	e.Level = 25
	e.Inventory = []store.InvSlot{{ID: 4054, Count: 1}}

	before := sess.AvatarUpdates
	s.friendTeleportAct(sess, tpBody("Wanderer"), 0)
	if e.Signal != 0 || sess.AvatarUpdates != before {
		t.Fatalf("TW2_FRIEND_TP=0 still moved something (Signal=%d)", e.Signal)
	}
}

// TestParity3FriendTPDeadReject: dead sender takes the 黄泉/天牢 gate
// (ORIG g_d14718/g_d346ab), notice on.
func TestParity3FriendTPDeadReject(t *testing.T) {
	t.Setenv("TW2_FRIEND_TP_NOTICE", "1")
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	e.Dead = true
	e.Level = 25
	e.Friends.List = []store.FriendRow{{Name: "Wanderer"}}
	e.Inventory = []store.InvSlot{{ID: 4054, Count: 1}}

	before := sess.AvatarUpdates
	s.dispatchIE(sess, &protocol.IE{ID: 0xd7, Body: tpBody("Wanderer"), Len: 9})
	if e.Signal != 0 {
		t.Fatalf("dead sender reached friendTPBegin (Signal=%d)", e.Signal)
	}
	if sess.AvatarUpdates == before {
		t.Fatalf("dead reject did not send the 死亡状态 notice")
	}
}

// TestParity3FriendTPCooldown: a fresh TPActAt stamp inside
// TW2_FRIEND_TP_CD blocks the second act (ORIG friendTPCoolLeft 0x9f5220,
// g_d064ac).
func TestParity3FriendTPCooldown(t *testing.T) {
	t.Setenv("TW2_FRIEND_TP_CD", "30")
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)
	e.Level = 25
	e.Friends.List = []store.FriendRow{{Name: "Wanderer"}}
	e.Inventory = []store.InvSlot{{ID: 4054, Count: 2}}
	e.TPActAt = time.Now().Add(-2 * time.Second) // 2s ago, cd 30s

	s.dispatchIE(sess, &protocol.IE{ID: 0xd7, Body: tpBody("Wanderer"), Len: 9})
	if e.Signal != 0 {
		t.Fatalf("cooldown window did not block friendTPBegin (Signal=%d)", e.Signal)
	}
	if left := friendTPCoolLeft(e, time.Now()); left < 27 || left > 30 {
		t.Fatalf("friendTPCoolLeft = %d, want ~28", left)
	}
}

// TestFriendParseArgForms: plain [len][name], oid [u32][len][name], junk,
// and the oid zero-name reject (fix/friendparse, server--friendParseArg.c).
func TestFriendParseArgForms(t *testing.T) {
	if got, ok := friendParseArg(tpBody("Wanderer")); !ok || got != "Wanderer" {
		t.Fatalf("plain form: got %q ok=%v", got, ok)
	}
	oid := append([]byte{0x07, 0x00, 0x00, 0x00, 3}, []byte("abc")...)
	if got, ok := friendParseArg(oid); !ok || got != "abc" {
		t.Fatalf("oid form: got %q ok=%v", got, ok)
	}
	for _, bad := range [][]byte{
		{0x02},                    // too short
		{0x00, 0x41, 0x41},        // zero length byte
		{0x05, 0x41, 0x41},        // length mismatch
		{0x02, 0x01, 0x41},        // control byte in payload
		{0x07, 0, 0, 0, 0, 0x41},  // oid form, zero name length
		{0x07, 0, 0, 0, 2, 0x41},  // oid form, length mismatch
	} {
		if got, ok := friendParseArg(bad); ok {
			t.Fatalf("junk % X parsed as %q", bad, got)
		}
	}
}
