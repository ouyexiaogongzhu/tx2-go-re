package server

// fix/key-blind regression — key0-audit §4-G non-zero wrong-key blind spots
// (13 sites). The b8/9c/bc envelope a5 slot pkt[2:6] is the session channel
// key slot: golden-1222 downlink carries a non-zero channel key in all
// 40,967 frames; the quest/npcKey keyed family is the reference form. The
// 17585db builders/callers put flags=1 (8 EntityProperty sites) or the
// method id / 0xffffffff (5 ForcedPosition sites) into that slot, which the
// keystamp「只蓋零槽」layer never touches. Coverage: builder slot semantics +
// 10 sites over a real loopback UDP capture; portal-burst
// (server_space.go:782,797) and onCorpseGetItem (server_corpse.go:156) are
// setup-heavy (async closure / full loot-parse path) and only compile-checked
// here — they use the exact same sessKeyOf/portalForcedPosMethod expressions
// as the covered siblings (docs/fix-log-20261227-keyblind.md).

import (
	"encoding/binary"
	"net"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

const keyblindKey = uint32(0x5bec55ec) // live ghost-push session key (§4-G evidence)

// frameKey returns the b8/9c/bc-envelope key slot pkt[2:6].
func frameKey(t *testing.T, pkt []byte) uint32 {
	t.Helper()
	if len(pkt) < 7 || pkt[1] != 0x01 || (pkt[0] != 0xb8 && pkt[0] != 0x9c && pkt[0] != 0xbc) {
		t.Fatalf("not a keyed envelope: len=%d hex=%x", len(pkt), pkt)
	}
	return binary.LittleEndian.Uint32(pkt[2:6])
}

// keyblindCapture binds a loopback rx, arms sess with a channel key, runs
// send and returns the first keyed envelope whose msgID byte is wantMsgID.
func keyblindCapture(t *testing.T, s *Server, sess *session.Session, wantMsgID byte, send func()) []byte {
	t.Helper()
	rx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("rx bind: %v", err)
	}
	defer rx.Close()
	tx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("tx bind: %v", err)
	}
	defer tx.Close()
	s.loginSock = tx
	sess.LoginPeer = rx.LocalAddr().(*net.UDPAddr)
	sess.ChannelKey = keyblindKey
	send()
	if err := rx.SetReadDeadline(time.Now().Add(2 * time.Second)); err != nil {
		t.Fatalf("deadline: %v", err)
	}
	buf := make([]byte, 65535)
	for {
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			t.Fatalf("no msgID %#x frame within deadline: %v", wantMsgID, err)
		}
		pkt := buf[:n]
		if len(pkt) >= 7 && pkt[1] == 0x01 &&
			(pkt[0] == 0xb8 || pkt[0] == 0x9c || pkt[0] == 0xbc) && pkt[6] == wantMsgID {
			return append([]byte(nil), pkt...)
		}
	}
}

func keyblindServer() *Server {
	return &Server{Log: logg.New("keyblind-test", false, ""), world: map[string]*aoiEntry{}}
}

// --- builder slot semantics ---

func TestKeyblindEntityPropertySlot(t *testing.T) {
	pkt := protocol.BuildEntityProperty(7, 0x1a, []byte{0}, uint64(keyblindKey), 0, 0)
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("EntityProperty key slot = %#x, want %#x (hex=%x)", got, keyblindKey, pkt)
	}
	if pkt[6] != 0xda { // msgID = 0x1a|0xc0
		t.Fatalf("msgID=%#x, want 0xda", pkt[6])
	}
	// zero slot stays key0 — keystamp stamps it per viewer at rawSend.
	if got := frameKey(t, protocol.BuildEntityProperty(7, 0, []byte{1}, 0, 0, 0)); got != 0 {
		t.Fatalf("zero slot corrupted: %#x", got)
	}
}

func TestKeyblindForcedPositionKeyMethodSplit(t *testing.T) {
	// ORIG 0x7fe9e0 tail: slot_a5=key, slot_a6, methodSel — the 17585db
	// signature conflated key slot with methodSel (audit §4-G root cause).
	const key = uint64(0x8a3d85ba) // golden-1222 forcedPosition sample slot
	pkt := protocol.BuildForcedPosition(7, 100, 200, 0.5, 1, 2, 3, 4, 5, key, 0, 0x34)
	if got := frameKey(t, pkt); got != 0x8a3d85ba {
		t.Fatalf("ForcedPosition key slot = %#x (hex=%x)", got, pkt)
	}
	if pkt[6] != 0x34 {
		t.Fatalf("msgID=%#x, want 0x34", pkt[6])
	}
	// methodSel<=0 falls to the 0x34 default with the key slot intact.
	pkt = protocol.BuildForcedPosition(7, 100, 200, 0.5, 1, 2, 3, 4, 5, key, 0, 0)
	if got := frameKey(t, pkt); got != 0x8a3d85ba || pkt[6] != 0x34 {
		t.Fatalf("default-methodSel frame: slot=%#x msgID=%#x", frameKey(t, pkt), pkt[6])
	}
	// key0 → bare fixed frame (legal non-b8 form), msgID from methodSel.
	pkt = protocol.BuildForcedPosition(7, 100, 200, 0.5, 1, 2, 3, 4, 5, 0, 0, 0xffffffffffffffff)
	if len(pkt) < 2 || pkt[0] != 0x00 || pkt[1] != 0x34 {
		t.Fatalf("key0 methodSel=-1 frame: %x", pkt)
	}
}

// --- EntityProperty sites (want msgID 0x1a|0xc0=0xda or 0|0xc0=0xc0) ---

func TestKeyblindCorpsePickableKey(t *testing.T) { // server_corpse.go:64
	s := keyblindServer()
	sess := &session.Session{}
	killer := &aoiEntry{Key: "k", Name: "k", Sess: sess}
	pkt := keyblindCapture(t, s, sess, 0xda, func() { s.pushCorpsePickable(killer, &monsterRec{EID: 7, Name: "boar"}) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("pushCorpsePickable key slot = %#x (hex=%x)", got, pkt)
	}
}

func TestKeyblindCorpseEmptyKey(t *testing.T) { // server_c2r3.go:54
	s := keyblindServer()
	sess := &session.Session{}
	e := &aoiEntry{Sess: sess}
	pkt := keyblindCapture(t, s, sess, 0xda, func() { s.pushCorpseIsEmpty(e, 5, 1, "x") })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("pushCorpseIsEmpty key slot = %#x (hex=%x)", got, pkt)
	}
}

func TestKeyblindCombatOffKey(t *testing.T) { // server_gameplay.go:1705
	s := keyblindServer()
	sess := &session.Session{}
	e := &aoiEntry{WireEID: 9, CombatOn: true, CombatTarget: 3, Sess: sess}
	pkt := keyblindCapture(t, s, sess, 0xc0, func() { s.pushCombatOff(e) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("pushCombatOff key slot = %#x (hex=%x)", got, pkt)
	}
}

func TestKeyblindCombatOffIdleKey(t *testing.T) { // server_gameplay.go:1775
	s := keyblindServer()
	sess := &session.Session{}
	e := &aoiEntry{WireEID: 9, CombatOn: true, Sess: sess}
	pkt := keyblindCapture(t, s, sess, 0xc0, func() { s.pushCombatOffIdle(e) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("pushCombatOffIdle key slot = %#x (hex=%x)", got, pkt)
	}
}

// monsterai broadcast trio: one shared pkt → key slot must be 0 at build
// time (keystamp stamps per viewer); captured frame must carry the viewer key.
func keyblindMonsterBroadcast(t *testing.T, send func(*Server, *monsterRec)) []byte {
	t.Helper()
	s := keyblindServer()
	sess := &session.Session{}
	s.worldSet("v", &aoiEntry{Key: "v", Name: "v", Sess: sess, SpaceID: 1})
	m := &monsterRec{EID: 7, Name: "boar", Space: 1}
	return keyblindCapture(t, s, sess, 0xc0, func() { send(s, m) })
}

func TestKeyblindMonsterSendCombatKey(t *testing.T) { // server_monsterai.go:731
	m := &monsterRec{EID: 7, Name: "boar", Space: 1, CombatOn: true}
	pkt := keyblindMonsterBroadcast(t, func(s *Server, _ *monsterRec) { s.monsterSendCombat(m) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("monsterSendCombat key slot = %#x (hex=%x)", got, pkt)
	}
}

func TestKeyblindMonsterCombatOnKey(t *testing.T) { // server_monsterai.go:781
	pkt := keyblindMonsterBroadcast(t, func(s *Server, m *monsterRec) { s.pushMonsterCombatOn(m) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("pushMonsterCombatOn key slot = %#x (hex=%x)", got, pkt)
	}
}

func TestKeyblindMonsterCombatOffKey(t *testing.T) { // server_monsterai.go:794
	pkt := keyblindMonsterBroadcast(t, func(s *Server, m *monsterRec) { m.CombatOn = true; s.pushMonsterCombatOff(m) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("pushMonsterCombatOff key slot = %#x (hex=%x)", got, pkt)
	}
}

// --- ForcedPosition sites (want msgID 0x34) ---

func TestKeyblindForcedPosSelfIDKey(t *testing.T) { // server_space.go:236
	s := keyblindServer() // knob 0 → default method 0x34
	sess := &session.Session{EnterPos: [3]float64{1.5, 2.5, 3.5}}
	pkt := keyblindCapture(t, s, sess, 0x34, func() { s.sendForcedPositionSelfID(sess, 9, 1) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("sendForcedPositionSelfID key slot = %#x (hex=%x)", got, pkt)
	}
	if pkt[6] != 0x34 {
		t.Fatalf("msgID=%#x, want 0x34", pkt[6])
	}
}

func TestKeyblindForcedPosAfterEnterKey(t *testing.T) { // server_core.go:1584
	s := keyblindServer()
	sess := &session.Session{}
	e := &aoiEntry{WireEID: 9, Pos: [3]float64{1.5, 2.5, 3.5}, Sess: sess}
	pkt := keyblindCapture(t, s, sess, 0x34, func() { s.afterEnterForcedPosition(e) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("afterEnterForcedPosition key slot = %#x (hex=%x)", got, pkt)
	}
	if pkt[6] != 0x34 {
		t.Fatalf("msgID=%#x, want 0x34", pkt[6])
	}
}

func TestKeyblindForcedPosGmPushKey(t *testing.T) { // server_gm3.go:766
	s := keyblindServer()
	sess := &session.Session{}
	e := &aoiEntry{WireEID: 9, Pos: [3]float64{1.5, 2.5, 3.5}, Sess: sess}
	pkt := keyblindCapture(t, s, sess, 0x34, func() { s.gmPushForcedPosition(e) })
	if got := frameKey(t, pkt); got != keyblindKey {
		t.Fatalf("gmPushForcedPosition key slot = %#x (hex=%x)", got, pkt)
	}
}

func TestKeyblindPortalForcedPosMethod(t *testing.T) { // server_space.go:782,797 knob
	s := &Server{}
	if got := s.portalForcedPosMethod(); got != 0xffffffffffffffff {
		t.Fatalf("knob 0 → %#x, want -1 (ciID default 0x34)", got)
	}
	s.forcedPosID = 0x34
	if got := s.portalForcedPosMethod(); got != 0x34 {
		t.Fatalf("knob 0x34 → %#x", got)
	}
}
