package server

// fix/9c01-0082: byte-level login bookkeeping golden (verdict V4 + 0082 rows).
// Sequence mirrors capture/orig-live-20261218/go_replay_acctv2.log bookkeeping
// window (00ff..0080 flag=2) for passwordless enableEntities → charlist.

import (
	"encoding/hex"
	"net"
	"os"
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

func drainLoginWire(t *testing.T, rx *net.UDPConn) [][]byte {
	t.Helper()
	var out [][]byte
	buf := make([]byte, 65535)
	deadline := time.Now().Add(150 * time.Millisecond)
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(40 * time.Millisecond)
		pkt := append([]byte(nil), buf[:n]...)
		out = append(out, pkt)
	}
	return out
}

func opcodeOf(pkt []byte) (string, int) {
	if len(pkt) >= 2 && pkt[0] == 0x9c && pkt[1] == 0x01 {
		return "9c01", len(pkt)
	}
	if len(pkt) >= 2 && pkt[0] == 0x98 && pkt[1] == 0x01 {
		return "9801", len(pkt)
	}
	if len(pkt) >= 4 && pkt[0] == 0x00 {
		return hex.EncodeToString(pkt[1:2]), len(pkt)
	}
	return "?", len(pkt)
}

func mercBodies(pkts [][]byte, id byte) [][]byte {
	var bodies [][]byte
	for _, p := range pkts {
		if len(p) >= 4 && p[0] == 0x00 && p[1] == id {
			bodies = append(bodies, p[4:])
		}
	}
	return bodies
}

func countOpcode(pkts [][]byte, op string) int {
	n := 0
	for _, p := range pkts {
		if o, _ := opcodeOf(p); o == op {
			n++
		}
	}
	return n
}

func origAcctVChars(t *testing.T) []*store.Character {
	t.Helper()
	charlistGoldens(t)
	return []*store.Character{
		{
			Account: "v", Slot: 0, Name: "T10", NameHex: "543130",
			Level: 10, Appearance: "000000000000000000000000000000",
			Physique: "0802030000803f0003", Birthplace: 3, BirthBP: 1, School: 8,
		},
		{
			Account: "v", Slot: 1, Name: "T11", NameHex: "543131",
			Level: 66, Appearance: "000000000000000000000000000000",
			Physique: "0502010000803f0100", Birthplace: 2, BirthBP: 1, School: 5,
		},
		{
			Account: "v", Slot: 2, Name: "X1", NameHex: "5831",
			Level: 70, Appearance: "000000000000000000000000000000",
			Physique: "0602030000803f0201", Birthplace: 2, BirthBP: 1, School: 6,
			Equipment: []store.EquipSlot{
				{Part: 5, ID: 1092, Count: 1, Dur: 124, WearMilli: 600},
				{Part: 0, ID: 2205, Count: 1},
				{Part: 3, ID: 2207, Count: 1},
				{Part: 1, ID: 2206, Count: 1},
			},
		},
	}
}

func fix9c01LoginHarness(t *testing.T) (*Server, *session.Session, *net.UDPConn) {
	t.Helper()
	st, err := store.New(nil, filepath.Join(t.TempDir(), "fix9c01.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	t.Cleanup(func() { st.Close() })
	for _, c := range origAcctVChars(t) {
		if err := st.AddCharacter(c); err != nil {
			t.Fatalf("AddCharacter %q: %v", c.Name, err)
		}
		if len(c.Equipment) > 0 {
			if err := st.SaveCharacterEquipment(c); err != nil {
				t.Fatalf("SaveCharacterEquipment %q: %v", c.Name, err)
			}
		}
	}
	s := New(st, &logg.Logger{})
	rx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("rx: %v", err)
	}
	t.Cleanup(func() { rx.Close() })
	tx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("tx: %v", err)
	}
	t.Cleanup(func() { tx.Close() })
	s.loginSock = tx
	sess := session.New(&logg.Logger{}, 1)
	sess.Account = "v"
	sess.LoginPeer = rx.LocalAddr().(*net.UDPAddr)
	sess.ChannelKey = 0x84b106b1 // go_replay_acctv2 channel key (LE wire b1 06 b1 84)
	return s, sess, rx
}

// TestFix9c01BookkeepingGolden passwordless enableEntities → charlist: two
// 9c01 acks (ctr0 + enableEnt), three 0082 rows byte-identical to ORIG probe.
func TestFix9c01BookkeepingGolden(t *testing.T) {
	os.Setenv("TW2_PWD_GATE_MS", "0")
	os.Setenv("TW2_ACTCODE", "0")
	t.Cleanup(func() {
		os.Unsetenv("TW2_PWD_GATE_MS")
		os.Unsetenv("TW2_ACTCODE")
	})
	charlistGoldens(t)
	s, sess, rx := fix9c01LoginHarness(t)
	sess.ActCodeOK = true
	sess.PwdOK = true

	ctr0, _ := hex.DecodeString("b80184b106b100000000")
	enableEnt, _ := hex.DecodeString("b80184b106b108d3d3d3d3d3d3d3d301000000")

	s.onB8Channel(sess, ctr0)
	s.onB8Channel(sess, enableEnt)
	pkts := drainLoginWire(t, rx)

	if countOpcode(pkts, "9c01") != 2 {
		t.Fatalf("passwordless bookkeeping want 2x 9c01, got %d", countOpcode(pkts, "9c01"))
	}
	if countOpcode(pkts, "9801") != 1 {
		t.Fatalf("want one 9801 kind=03 after enableEntities, got %d", countOpcode(pkts, "9801"))
	}
	want82 := []string{origRowT10, origRowT11, origRowX1}
	got82 := mercBodies(pkts, 0x82)
	if len(got82) != len(want82) {
		t.Fatalf("0082 row count: got %d want %d", len(got82), len(want82))
	}
	for i, body := range got82 {
		if hex.EncodeToString(body) != want82[i] {
			t.Errorf("0082 row %d:\n got  %s\n want %s", i, hex.EncodeToString(body), want82[i])
		}
	}
	if bodies := mercBodies(pkts, 0x81); len(bodies) != 1 || hex.EncodeToString(bodies[0]) != orig81 {
		t.Fatalf("0081 body: got %x want %s", bodies, orig81)
	}
	if bodies := mercBodies(pkts, 0x80); len(bodies) != 1 || hex.EncodeToString(bodies[0]) != orig80 {
		t.Fatalf("0080 body: got %x want %s", bodies, orig80)
	}
	if out := os.Getenv("FIX9C01_GATE_OUT"); out != "" {
		if err := writeSyntheticGateLog(out, pkts); err != nil {
			t.Fatalf("write gate log: %v", err)
		}
	}
}

// TestFix9c01C0TokenNoExtra9c01 R195 pwd-gate: enableEntities defers charlist;
// varlen 0xC0 token must run onAccountLogin without an extra 9c01 ack (verdict V4).
func TestFix9c01C0TokenNoExtra9c01(t *testing.T) {
	os.Setenv("TW2_PWD_GATE_MS", "400")
	os.Setenv("TW2_ACTCODE", "0")
	t.Cleanup(func() {
		os.Unsetenv("TW2_PWD_GATE_MS")
		os.Unsetenv("TW2_ACTCODE")
	})
	charlistGoldens(t)

	s, sess, rx := fix9c01LoginHarness(t)
	// Seed a password so sendCharacterList defers until 0xC0 (live gate.log path).
	if err := s.Store.ProvisionAccountPassword("v", "testpw"); err != nil {
		t.Fatalf("ProvisionAccountPassword: %v", err)
	}

	enableEnt, _ := hex.DecodeString("b80184b106b108d3d3d3d3d3d3d3d301000000")
	s.onB8Channel(sess, enableEnt)
	mid := drainLoginWire(t, rx)
	if countOpcode(mid, "82") != 0 {
		t.Fatalf("pwd-gate: charlist must not run before 0xC0, got 0082 x%d", countOpcode(mid, "82"))
	}
	n9cBefore := countOpcode(mid, "9c01")

	body := append([]byte{0xb8, 0x01, 0xcd, 0x67, 0xd3, 0x64}, d18Inner()...)
	s.onB8Channel(sess, body)
	after := drainLoginWire(t, rx)

	if countOpcode(after, "9c01") != 0 {
		t.Fatalf("varlen 0xC0 token must not emit 9c01 ack (V4); got %d", countOpcode(after, "9c01"))
	}
	if !sess.SentCharList {
		t.Fatalf("0xC0 token did not release charlist")
	}
	_ = n9cBefore
	got82 := mercBodies(after, 0x82)
	if len(got82) != 3 {
		t.Fatalf("want 3 0082 after C0, got %d", len(got82))
	}
	for i, body := range got82 {
		want := []string{origRowT10, origRowT11, origRowX1}[i]
		if hex.EncodeToString(body) != want {
			t.Errorf("0082 row %d after C0:\n got  %s\n want %s", i, hex.EncodeToString(body), want)
		}
	}
}