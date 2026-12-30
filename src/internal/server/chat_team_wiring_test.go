package server

// Lane #23 chat-team-wiring wiring tests. data/wire has NO golden chat/team
// frames (zero-sample lane) — plumbing + shape tests per the task contract:
// wire bytes are asserted against the protocol lane's decompile-recovered
// builders (BuildChatToView 0x7e2fa8) via a loopback UDP sink, not against
// captured samples (inferred annotation).

import (
	"bytes"
	"encoding/binary"
	"net"
	"testing"
	"time"

	"tx2/internal/cluster"
	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/textenc"
)

// chatWireEntry parks a live in-world entry for sess with an explicit OID
// (entryByOIDLocked matches Order) — the team handlers resolve targets by
// that OID.
func chatWireEntry(s *Server, sess *session.Session, eid int, name string) *aoiEntry {
	e := &aoiEntry{Key: worldKey(eid, 1), Sess: sess, EID: eid, WireEID: eid,
		Order: eid, SpaceID: 1, Type: 4, Name: name, Level: 10, School: 1}
	s.worldSet(e.Key, e)
	return e
}

// udpSink binds a loopback UDP pair and wires the server's base socket so
// rawSend delivers real frames to the returned reader.
func udpSink(t *testing.T, s *Server, sess *session.Session) *net.UDPConn {
	t.Helper()
	rx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1)})
	if err != nil {
		t.Fatalf("rx bind: %v", err)
	}
	tx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1)})
	if err != nil {
		t.Fatalf("tx bind: %v", err)
	}
	s.baseSock = tx
	sess.BasePeer = rx.LocalAddr().(*net.UDPAddr)
	t.Cleanup(func() { rx.Close(); tx.Close() })
	return rx
}

func readFrame(t *testing.T, rx *net.UDPConn) []byte {
	t.Helper()
	rx.SetReadDeadline(time.Now().Add(2 * time.Second))
	buf := make([]byte, 4096)
	n, _, err := rx.ReadFromUDP(buf)
	if err != nil {
		t.Fatalf("read frame: %v", err)
	}
	return buf[:n]
}

// noFrame asserts nothing arrived within a short window.
func noFrame(t *testing.T, rx *net.UDPConn, what string) {
	t.Helper()
	rx.SetReadDeadline(time.Now().Add(150 * time.Millisecond))
	buf := make([]byte, 4096)
	if n, err := rx.Read(buf); err == nil {
		t.Fatalf("%s: unexpected frame (%d bytes): %x", what, n, buf[:n])
	}
}

// chatUpFrame builds the ORIG 0x956000 uplink parse shape:
// [4B hdr][u8 n][GBK text].
func chatUpFrame(t *testing.T, text string) []byte {
	t.Helper()
	tb, err := textenc.EncodeGBK(text)
	if err != nil {
		t.Fatalf("gbk: %v", err)
	}
	b := make([]byte, 5, 5+len(tb))
	b[4] = byte(len(tb))
	return append(b, tb...)
}

func oidArg(e *aoiEntry) []byte {
	b := make([]byte, 4)
	binary.LittleEndian.PutUint32(b, uint32(e.Order))
	return b
}

// TestChatIEFanoutExcludesSender — onChatIE parses [4B hdr][u8 n][GBK text]
// and fans the display to every OTHER live same-space entry (ORIG
// worldValuesExcluding; the sender is not echoed).
func TestChatIEFanoutExcludesSender(t *testing.T) {
	t.Setenv("TX2_WIRE_GATE", "observe")
	s := New(nil, nil)
	a := chatWireEntry(s, session.New(&logg.Logger{}, 1), 2, "Alice")
	b := chatWireEntry(s, session.New(&logg.Logger{}, 2), 3, "Bob")
	far := chatWireEntry(s, session.New(&logg.Logger{}, 3), 4, "Far")
	far.SpaceID = 9 // different space: must NOT receive

	rxA := udpSink(t, s, a.Sess) // sender: expect silence
	rxB := udpSink(t, s, b.Sess)
	rxFar := udpSink(t, s, far.Sess)

	s.onChatIE(a.Sess, chatUpFrame(t, "你好"))

	got := readFrame(t, rxB)
	gb, _ := textenc.EncodeGBK("你好")
	if !bytes.Contains(got, gb) {
		t.Fatalf("Bob frame missing GBK text: %x", got)
	}
	if !bytes.Contains(got, []byte{3, 0, 0, 0}) { // targetID = Bob wire eid
		t.Fatalf("Bob frame missing target eid=3: %x", got)
	}
	noFrame(t, rxA, "sender echo")
	noFrame(t, rxFar, "other-space delivery")
}

// TestDeliverChatBcastAudience — DeliverChatBcast (ORIG 0x96e8a0) delivers
// to chatAudienceFor(sender) INCLUDING the sender, same space only.
func TestDeliverChatBcastAudience(t *testing.T) {
	t.Setenv("TX2_WIRE_GATE", "observe")
	s := New(nil, nil)
	a := chatWireEntry(s, session.New(&logg.Logger{}, 1), 2, "Alice")
	b := chatWireEntry(s, session.New(&logg.Logger{}, 2), 3, "Bob")
	rxA := udpSink(t, s, a.Sess)
	rxB := udpSink(t, s, b.Sess)

	n := s.DeliverChatBcast(a, "world", "Sys", "公告", 0)
	if n != 2 {
		t.Fatalf("DeliverChatBcast delivered=%d, want 2 (sender included)", n)
	}
	gb, _ := textenc.EncodeGBK("公告")
	for _, rx := range []*net.UDPConn{rxA, rxB} {
		if got := readFrame(t, rx); !bytes.Contains(got, gb) {
			t.Fatalf("audience frame missing GBK text: %x", got)
		}
	}
}

// TestTeamSubDispatchTable — onTeamSub (ORIG 0xb4bfa0) sub-op map, sub
// re-attached at args[0]; every op lands on the onTeamAsk callback with the
// recovered op number and target name.
func TestTeamSubDispatchTable(t *testing.T) {
	t.Setenv("TX2_WIRE_GATE", "observe")
	s := New(nil, nil)
	a := chatWireEntry(s, session.New(&logg.Logger{}, 1), 2, "Alice")
	bob := chatWireEntry(s, session.New(&logg.Logger{}, 2), 3, "Bob")

	type ask struct {
		op   uint8
		peer cluster.TeamPeer
		name string
		x    uint32
	}
	var got ask
	n := 0
	s.SetTeamAsk(func(op uint8, peer cluster.TeamPeer, name string, x uint32) error {
		got = ask{op, peer, name, x}
		n++
		return nil
	})

	cases := []struct {
		sub      byte
		body     []byte
		wantOp   uint8
		wantName string
		wantX    uint32
	}{
		{0x00, oidArg(bob), 3, "Bob", 0},
		{0x01, oidArg(bob), 4, "Bob", 0},
		{0x02, oidArg(bob), 5, "Bob", 0},
		{0x11, append([]byte{0, 0, 0, 0, 3}, []byte("Bob")...), 8, "Bob", 0}, // [4B hdr][u8 n][name]
		{0x12, append([]byte{3}, []byte("Bob")...), 0xa, "Bob", 0},           // bare [u8 n][name]
		{0x13, []byte{7}, 0xb, "", 7},                                        // x = last byte
		{0x14, nil, 6, "", 0},
		{0x15, nil, 7, "", 0},
		{0x16, append([]byte{3}, []byte("Bob")...), 9, "Bob", 0},
	}
	for i, c := range cases {
		n = 0
		s.onTeamSub(a.Sess, append([]byte{c.sub}, c.body...))
		if n != 1 {
			t.Fatalf("case %d sub=0x%02x: onTeamAsk calls=%d, want 1", i, c.sub, n)
		}
		if got.op != c.wantOp || got.name != c.wantName || got.x != c.wantX {
			t.Fatalf("case %d sub=0x%02x: got op=%d name=%q x=%d, want op=%d name=%q x=%d",
				i, c.sub, got.op, got.name, got.x, c.wantOp, c.wantName, c.wantX)
		}
		if got.peer.Name != "Alice" || got.peer.EID != 2 || got.peer.Space != 1 {
			t.Fatalf("case %d sub=0x%02x: peer=%+v, want Alice/EID=2/Space=1", i, c.sub, got.peer)
		}
	}

	// unknown sub -> no callback (ORIG logs only)
	n = 0
	s.onTeamSub(a.Sess, append([]byte{0x03}, oidArg(bob)...))
	if n != 0 {
		t.Fatalf("unknown sub must not call onTeamAsk (calls=%d)", n)
	}
}

// TestTeamApplyWiring — onTeamApply (ORIG 0xb4bb40): OID = LE32 last 4
// bytes -> sendTeamAsk(op=2, sender, targetName); offline target -> system
// notice frame to the sender; self -> no callback.
func TestTeamApplyWiring(t *testing.T) {
	t.Setenv("TX2_WIRE_GATE", "observe")
	s := New(nil, nil)
	a := chatWireEntry(s, session.New(&logg.Logger{}, 1), 2, "Alice")
	bob := chatWireEntry(s, session.New(&logg.Logger{}, 2), 3, "Bob")
	rxA := udpSink(t, s, a.Sess)

	var op uint8
	var name string
	called := 0
	s.SetTeamAsk(func(o uint8, _ cluster.TeamPeer, nm string, _ uint32) error {
		op, name, called = o, nm, called+1
		return nil
	})

	s.onTeamApply(a.Sess, oidArg(bob))
	if called != 1 || op != 2 || name != "Bob" {
		t.Fatalf("online target: called=%d op=%d name=%q, want 1/2/Bob", called, op, name)
	}

	// offline target -> notice frame (sendChatToPlayer), no callback
	called = 0
	offline := make([]byte, 4)
	binary.LittleEndian.PutUint32(offline, 777)
	s.onTeamApply(a.Sess, offline)
	if called != 0 {
		t.Fatalf("offline target must not call onTeamAsk (calls=%d)", called)
	}
	got := readFrame(t, rxA) // system notice to the asker
	gb, _ := textenc.EncodeGBK("組隊對象不在線上")
	if !bytes.Contains(got, gb) {
		t.Fatalf("offline notice frame missing GBK text: %x", got)
	}

	// self-ask -> no callback
	called = 0
	s.onTeamApply(a.Sess, oidArg(a))
	if called != 0 {
		t.Fatalf("self-ask must not call onTeamAsk (calls=%d)", called)
	}
}

// TestSendTeamAskNilCallback — ORIG nil branch: unset onTeamAsk logs only,
// no panic, no frame.
func TestSendTeamAskNilCallback(t *testing.T) {
	s := New(nil, nil)
	a := chatWireEntry(s, session.New(&logg.Logger{}, 1), 2, "Alice")
	s.sendTeamAsk(2, a, "Bob", 0) // must not panic
	if s.onTeamAsk != nil {
		t.Fatalf("onTeamAsk must stay nil unless SetTeamAsk wires it")
	}
}

// TestRelayWorldChatGatesLocalFanout — onWorldChatIE (ORIG 0x96db40 +
// relayWorldChat 0x96e160): wired callback returning nil = handled upstream
// (no local fan-out); returning an error = local fan-out proceeds.
func TestRelayWorldChatGatesLocalFanout(t *testing.T) {
	t.Setenv("TX2_WIRE_GATE", "observe")
	s := New(nil, nil)
	a := chatWireEntry(s, session.New(&logg.Logger{}, 1), 2, "Alice")
	b := chatWireEntry(s, session.New(&logg.Logger{}, 2), 3, "Bob")
	rxB := udpSink(t, s, b.Sess)

	var fwd cluster.ChatFwd
	s.SetChatFwd(func(f cluster.ChatFwd) error {
		fwd = f
		return nil
	})
	s.onWorldChatIE(a.Sess, chatUpFrame(t, "大家好"))
	if fwd.SenderName != "Alice" || fwd.Text != "大家好" || fwd.Space != 1 {
		t.Fatalf("ChatFwd mismatch: %+v", fwd)
	}
	noFrame(t, rxB, "relayed world chat must not fan out locally")

	s.SetChatFwd(func(cluster.ChatFwd) error { return errRelayDown })
	s.onWorldChatIE(a.Sess, chatUpFrame(t, "大家好"))
	got := readFrame(t, rxB)
	gb, _ := textenc.EncodeGBK("大家好")
	if !bytes.Contains(got, gb) {
		t.Fatalf("fallback fan-out frame missing GBK text: %x", got)
	}
}

// errRelayDown mirrors a dead upstream relay (ORIG returns 0 -> local path).
var errRelayDown = &relayError{}

type relayError struct{}

func (*relayError) Error() string { return "relay down" }
