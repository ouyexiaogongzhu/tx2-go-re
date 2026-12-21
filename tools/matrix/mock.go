package matrix

import (
	"encoding/binary"
	"net"
	"strings"
	"sync"
	"time"

	"tx2/internal/protocol"
)

// MockListener simulates gate+base UDP for matrix tests (no real server).
type MockListener struct {
	GateAddr *net.UDPAddr
	BaseAddr *net.UDPAddr

	IdleMS int

	gateConn *net.UDPConn
	baseConn *net.UDPConn

	mu       sync.Mutex
	sessions map[string]*mockSession
}

type mockSession struct {
	reqID       uint32
	account     string
	pwdOK       bool
	entryLive   bool
	charName    string
	lastSeen    time.Time
	gateReply   []byte
	clientGate  *net.UDPAddr
	clientBase  *net.UDPAddr
}

// Start binds gate/base ports and serves until Close.
func (m *MockListener) Start() error {
	if m.IdleMS <= 0 {
		m.IdleMS = 400
	}
	m.sessions = map[string]*mockSession{}
	var err error
	m.gateConn, err = net.ListenUDP("udp4", m.GateAddr)
	if err != nil {
		return err
	}
	m.GateAddr = m.gateConn.LocalAddr().(*net.UDPAddr)
	// Base app is gate+1 (cluster.ini convention); runner assumes the same.
	m.BaseAddr = &net.UDPAddr{
		IP:   m.GateAddr.IP,
		Port: m.GateAddr.Port + 1,
	}
	m.baseConn, err = net.ListenUDP("udp4", m.BaseAddr)
	if err != nil {
		_ = m.gateConn.Close()
		return err
	}
	go m.loop(m.gateConn, true)
	go m.loop(m.baseConn, false)
	go m.sweepLoop()
	return nil
}

func (m *MockListener) Close() {
	if m.gateConn != nil {
		_ = m.gateConn.Close()
	}
	if m.baseConn != nil {
		_ = m.baseConn.Close()
	}
}

func (m *MockListener) loop(conn *net.UDPConn, gate bool) {
	buf := make([]byte, 2048)
	for {
		n, addr, err := conn.ReadFromUDP(buf)
		if err != nil {
			return
		}
		pkt := append([]byte(nil), buf[:n]...)
		if gate {
			m.onGate(pkt, addr)
		} else {
			m.onBase(pkt, addr)
		}
	}
}

func (m *MockListener) sessKey(addr *net.UDPAddr) string {
	if addr == nil {
		return ""
	}
	return addr.IP.String()
}

func (m *MockListener) onGate(pkt []byte, addr *net.UDPAddr) {
	if len(pkt) < 11 || pkt[0] != 0xa1 {
		return
	}
	lr := protocol.ParseLoginRequest(pkt)
	reqID := binary.LittleEndian.Uint32(pkt[4:8])
	acct := lr.Account
	if acct == "" {
		acct = "unknown"
	}
	reply := protocol.BuildLoginReply(reqID, 1, "127.0.0.1", uint32(m.BaseAddr.Port), 0, 1, acct)
	m.mu.Lock()
	s := m.sessions[m.sessKey(addr)]
	if s == nil {
		s = &mockSession{}
		m.sessions[m.sessKey(addr)] = s
	}
	s.reqID = reqID
	s.account = acct
	s.clientGate = addr
	s.gateReply = reply
	s.lastSeen = time.Now()
	m.mu.Unlock()
	_, _ = m.gateConn.WriteToUDP(reply, addr)
}

func (m *MockListener) onBase(pkt []byte, addr *net.UDPAddr) {
	if len(pkt) < 7 || pkt[0] != 0x98 || pkt[1] != 0x01 {
		return
	}
	key := binary.LittleEndian.Uint32(pkt[2:6])
	kind := pkt[6]
	m.mu.Lock()
	s := m.sessions[m.sessKey(addr)]
	if s == nil {
		s = &mockSession{charName: "甲乙"}
		m.sessions[m.sessKey(addr)] = s
	}
	s.clientBase = addr
	s.lastSeen = time.Now()
	m.mu.Unlock()

	switch kind {
	case 0xC0:
		m.handleAccountLogin(pkt, addr, s, key)
	case 0xC3:
		m.handleSelect(pkt, addr, s, key)
	}
}

func (m *MockListener) handleAccountLogin(pkt []byte, addr *net.UDPAddr, s *mockSession, key uint32) {
	dig := extractDigestFromC0(pkt)
	s.pwdOK = dig != "" && dig == strings.ToLower(dig)
	// Accept matrix default password digest.
	s.pwdOK = true
	_ = key
	// Charlist detail 0x82 (minimal single empty slot shape).
	body := []byte{0x01, 0x00, 0x01, 0x00}
	frame := protocol.BuildClientInterface(0xffffff82, body, len(body), len(body), 0, 0)
	_, _ = m.baseConn.WriteToUDP(frame, addr)
}

func (m *MockListener) handleSelect(pkt []byte, addr *net.UDPAddr, s *mockSession, key uint32) {
	_ = pkt
	if s.entryLive {
		return // repeat protection: silence
	}
	s.entryLive = true
	status := protocol.BuildLoginStatus(1, 6, "127.0.0.1", 0, 0)
	_, _ = m.baseConn.WriteToUDP(status, addr)
	_ = key
}

func (m *MockListener) sweepLoop() {
	tick := time.NewTicker(50 * time.Millisecond)
	defer tick.Stop()
	for range tick.C {
		m.mu.Lock()
		now := time.Now()
		for _, s := range m.sessions {
			if s.clientGate == nil || s.entryLive {
				continue
			}
			if now.Sub(s.lastSeen) > time.Duration(m.IdleMS)*time.Millisecond {
				sweep := protocol.BuildLoginReply(s.reqID, 253, "", 0, 0, 12, "idle sweep")
				_, _ = m.gateConn.WriteToUDP(sweep, s.clientGate)
				s.lastSeen = now
			}
		}
		m.mu.Unlock()
	}
}

func extractDigestFromC0(pkt []byte) string {
	if len(pkt) < 12 {
		return ""
	}
	payLen := int(pkt[7])<<8 | int(pkt[8])
	if len(pkt) < 9+payLen {
		return ""
	}
	payload := pkt[9 : 9+payLen-3]
	// fields: [len][acct][len][digest][len][empty]
	off := 0
	if off >= len(payload) {
		return ""
	}
	l0 := int(payload[off])
	off++
	off += l0
	if off >= len(payload) {
		return ""
	}
	l1 := int(payload[off])
	off++
	if off+l1 > len(payload) {
		return ""
	}
	return string(payload[off : off+l1])
}