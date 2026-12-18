// Golden byte tests for the ported ORIG miniclient wire builders.
// References: zword decompiles 0x874fa0 (channelPacket), 0x875640
// (buildLoginRequest), 0x8778c0 (SendMove inline frame), 0x87df60
// (parseMonsterTagged), 0x878c40 (emitCharList).
package miniclient

import (
	"encoding/binary"
	"encoding/hex"
	"math"
	"net"
	"testing"
	"time"
)

func TestChannelPacketLayout(t *testing.T) {
	// [98 01][key LE][kind][payLen BE = len(payload)+3][payload][seq LE]
	got := channelPacket(0xC0, 0x11223344, []byte{0xaa, 0xbb}, 0x01020304)
	want := []byte{
		0x98, 0x01,
		0x44, 0x33, 0x22, 0x11,
		0xC0,
		0x00, 0x05, // payLen = 2+3
		0xaa, 0xbb,
		0x04, 0x03, 0x02, 0x01,
	}
	if len(got) != len(want) {
		t.Fatalf("len = %d, want %d (%x)", len(got), len(want), got)
	}
	for i := range want {
		if got[i] != want[i] {
			t.Fatalf("byte %d = %02x, want %02x — full: %x", i, got[i], want[i], got)
		}
	}
}

func TestBuildLoginRequest163B(t *testing.T) {
	got := buildLoginRequest("e2acctest", 0xDEADBEEF, 7)
	if len(got) != 163 {
		t.Fatalf("len = %d, want 163", len(got))
	}
	if got[0] != 0xa1 {
		t.Errorf("[0] = %02x, want a1", got[0])
	}
	if got[2] != 0x00 || got[3] != 0x93 {
		t.Errorf("[2:4] = %02x %02x, want 00 93", got[2], got[3])
	}
	if binary.LittleEndian.Uint32(got[4:8]) != 0xDEADBEEF {
		t.Errorf("[4:8] requestID mismatch")
	}
	if got[0x0a] != 0x22 {
		t.Errorf("[0xa] = %02x, want 22", got[0x0a])
	}
	if string(got[0x0b:0x0b+9]) != "e2acctest" {
		t.Errorf("account at 0xb = %q", got[0x0b:0x0b+9])
	}
	salt, _ := hex.DecodeString("10483e441b288b5cc2f6ec2ab083066b")
	if hex.EncodeToString(got[0x8b:0x9b]) != hex.EncodeToString(salt) {
		t.Errorf("salt at 0x8b = %x, want %x", got[0x8b:0x9b], salt)
	}
	if binary.LittleEndian.Uint16(got[0x9b:0x9d]) != 1 {
		t.Errorf("[0x9b:0x9d] != 1")
	}
	if binary.LittleEndian.Uint32(got[0x9f:0xa3]) != 7 {
		t.Errorf("seq mismatch")
	}
}

func TestSendMoveFrame(t *testing.T) {
	// Real UDP sink: point the session at a local listener and read the
	// actual datagram SendMove puts on the wire.
	sink, err := net.ListenUDP("udp4", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("listen: %v", err)
	}
	defer sink.Close()
	s := New("127.0.0.1", 32200, "e2acctest", "pw")
	s.baseKey = 0x51e55101
	s.ownEID = 4242
	s.inWorld = true
	s.basePort = sink.LocalAddr().(*net.UDPAddr).Port
	s.baseIP = net.ParseIP("127.0.0.1")
	if err := s.SendMove(1.5, 2.5, 3.5, math.Pi); err != nil {
		t.Fatalf("SendMove: %v", err)
	}
	_ = sink.SetReadDeadline(time.Now().Add(2 * time.Second))
	rbuf := make([]byte, 256)
	rn, _, rerr := sink.ReadFromUDP(rbuf)
	if rerr != nil {
		t.Fatalf("read sink: %v", rerr)
	}
	got := append([]byte(nil), rbuf[:rn]...)
	// Re-derive the expected 39B frame directly.
	yawDeg := (math.Pi / (2 * math.Pi)) * 256 // 128.0
	yawB := int8(int32(yawDeg))               // wraps to -128 like ORIG
	body := make([]byte, 29)
	body[0] = 0x03
	binary.LittleEndian.PutUint32(body[1:5], 4242)
	binary.LittleEndian.PutUint32(body[9:13], math.Float32bits(1.5))
	binary.LittleEndian.PutUint32(body[13:17], math.Float32bits(2.5))
	binary.LittleEndian.PutUint32(body[17:21], math.Float32bits(3.5))
	body[21] = byte(yawB)
	binary.LittleEndian.PutUint32(body[25:29], 1) // first poseTick
	want := append([]byte{0x98, 0x01}, func() []byte {
		var k [4]byte
		binary.LittleEndian.PutUint32(k[:], 0x51e55101)
		return k[:]
	}()...)
	want = append(want, body...)
	var q [4]byte
	binary.LittleEndian.PutUint32(q[:], 0) // first seq
	want = append(want, q[:]...)
	if len(want) != 39 {
		t.Fatalf("want len 39, got %d", len(want))
	}
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("SendMove frame mismatch:\n got %x\nwant %x", got, want)
	}
}

func TestParseMonsterTagged(t *testing.T) {
	// count=3: [0x15 alive=1][0x16 lv=7 u32][0x18 name len=2 "AB"]
	blob := []byte{
		0x03,
		0x15, 0x01,
		0x16, 0x07, 0x00, 0x00, 0x00,
		0x18, 0x02, 0x41, 0x42,
	}
	m := parseMonsterTagged(blob)
	if !m.OK {
		t.Fatalf("OK = false")
	}
	if m.Alive != 1 || m.Lv != 7 {
		t.Fatalf("alive=%d lv=%d", m.Alive, m.Lv)
	}
	if m.Name != "AB" {
		t.Fatalf("name = %q", m.Name)
	}
	// truncated blob → not OK
	if parseMonsterTagged([]byte{0x03, 0x15}).OK {
		t.Fatalf("truncated blob should fail")
	}
	// unknown tag → not OK
	if parseMonsterTagged([]byte{0x01, 0x7f, 0x00}).OK {
		t.Fatalf("unknown tag should fail")
	}
}

func TestEmitCharListShape(t *testing.T) {
	s := New("127.0.0.1", 32200, "e2acctest", "pw")
	s.mu.Lock()
	s.chars = []charBrief{{Name: "_hero", School: 2, Sex: 1, Birth: 3, Level: 9}}
	s.canCreate = 1
	s.mu.Unlock()
	s.emitCharList()
	select {
	case ev := <-s.events:
		if ev["a"] != "charlist" {
			t.Fatalf("a = %v", ev["a"])
		}
		chars, ok := ev["chars"].([]map[string]any)
		if !ok || len(chars) != 1 {
			t.Fatalf("chars = %v", ev["chars"])
		}
		c := chars[0]
		if c["name"] != "_hero" || c["level"] != 9 || c["canCreate"] != nil {
			t.Fatalf("char map = %v", c)
		}
		if ev["canCreate"] != 1 {
			t.Fatalf("canCreate = %v", ev["canCreate"])
		}
	default:
		t.Fatalf("no event emitted")
	}
}

func TestSendAccountLoginKind(t *testing.T) {
	// payload = [len][gbk account][len][digest 32][00]
	s := New("127.0.0.1", 32200, "acct", "pw")
	s.baseKey = 0x99
	s.basePort = 32201
	s.baseIP = net.ParseIP("127.0.0.1")
	dig := pwdDigestHex("pw")
	if len(dig) != 32 {
		t.Fatalf("digest len = %d", len(dig))
	}
	payload := accountLoginPayload("acct", dig)
	// [98 01][key][C0][payLen BE][payload][seq]
	got := channelPacket(0xC0, 0x99, payload, 0)
	if got[0] != 0x98 || got[1] != 0x01 || got[6] != 0xC0 {
		t.Fatalf("header = %x", got[:7])
	}
	payLen := int(binary.BigEndian.Uint16(got[7:9]))
	if payLen != len(payload)+3 {
		t.Fatalf("payLen = %d, want %d", payLen, len(payload)+3)
	}
}
