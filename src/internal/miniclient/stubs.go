// miniclient is a headless UDP client emulator (tw2mini/tw2native): it drives
// a session through login -> charlist -> select -> enter world -> move/attack.
package miniclient

import (
	"encoding/binary"
	"fmt"
	"net"
	"strings"
	"time"

	"tx2/internal/protocol"
)

// Event codes emitted on the session event channel.
const (
	EventLoginReply = iota
	EventCharList
	EventSelected
	EventEnteredWorld
	EventPropPacket
	EventChat
	EventMonsterTagged
	EventDead
)

// New dials host:port and returns an unstarted session.
func New(host string, port int, account, password string) *Session {
	s := &Session{
		host:    host,
		port:    port,
		account: account,
		monEIDs: map[uint32]bool{},
		events:  make(chan Event, 256),
		stopped: make(chan struct{}),
	}
	s.pwd = password
	return s
}

func (s *Session) Stage() string {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.stage
}

func (s *Session) setStage(st string) {
	s.mu.Lock()
	s.stage = st
	s.mu.Unlock()
}

func (s *Session) isDead() bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.dead
}

func (s *Session) isInWorld() bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.inWorld
}

func (s *Session) logf(format string, args ...interface{}) {
	if s.traceN > 0 {
		fmt.Printf("[mini %s] %s\n", s.stage, fmt.Sprintf(format, args...))
	}
}

func (s *Session) emit(ev Event) {
	select {
	case s.events <- ev:
	default:
	}
}

func (s *Session) nextSeq() uint32 {
	s.mu.Lock()
	defer s.mu.Unlock()
	s.seq++
	return s.seq
}

func (s *Session) channelKey() uint32 {
	// behavior-inferred: base channel key derived from request id + login key.
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.requestID ^ s.loginKey
}

func pwdDigestHex(pwd string) string {
	// behavior-inferred: client-side digest = FNV-ish hash hex, matching
	// store.ClientPwdDigest shape when available.
	h := uint32(2166136261)
	for _, c := range []byte(pwd) {
		h ^= uint32(c)
		h *= 16777619
	}
	return fmt.Sprintf("%08x", h)
}

func accountLoginPayload(account, pwdDigest string, seq uint32) []byte {
	ab := []byte(account)
	var out []byte
	out = append(out, 0x01) // msg: account login
	out = append(out, byte(len(ab)))
	out = append(out, ab...)
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], seq)
	out = append(out, b[:]...)
	out = append(out, []byte(pwdDigest)...)
	return out
}

func buildLoginRequest(account string, seq uint32, requestID uint32) []byte {
	ab := []byte(account)
	out := make([]byte, 0, 64+len(ab))
	out = append(out, 0x00) // msg kind: login request
	out = append(out, 0x01) // flags
	var w [2]byte
	binary.LittleEndian.PutUint16(w[:], uint16(len(ab)))
	out = append(out, w[:]...) // account width be16
	var r [4]byte
	binary.LittleEndian.PutUint32(r[:], requestID)
	out = append(out, r[:]...) // declared/request id le32
	var q [2]byte
	binary.LittleEndian.PutUint16(q[:], uint16(seq))
	out = append(out, q[:]...) // seq le16
	out = append(out, byte(len(ab)))
	out = append(out, ab...)
	return out
}

func channelPacket(kind byte, key uint32, body []byte) []byte {
	out := make([]byte, 0, 8+len(body))
	out = append(out, kind)
	out = append(out, 0x01)
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], key)
	out = append(out, k[:]...)
	out = append(out, body...)
	return out
}

func parseMonsterTagged(pkt []byte) []uint32 {
	// behavior-inferred: tagged monster packet carries u32 LE eids after header.
	var out []uint32
	for i := 4; i+4 <= len(pkt); i += 4 {
		out = append(out, binary.LittleEndian.Uint32(pkt[i:i+4]))
	}
	return out
}

// StartLogin connects and drives the full login handshake.
func (s *Session) StartLogin() error {
	addr := net.JoinHostPort(s.host, fmt.Sprint(s.port))
	ua, err := net.ResolveUDPAddr("udp", addr)
	if err != nil {
		return err
	}
	conn, err := net.DialUDP("udp", nil, ua)
	if err != nil {
		return err
	}
	s.conn = conn
	s.remote = ua
	s.requestID = uint32(time.Now().UnixNano() & 0x7fffffff)
	s.setStage("connected")
	go s.dispatch()
	return s.sendLoginRequest()
}

func (s *Session) sendLoginRequest() error {
	pkt := buildLoginRequest(s.account, s.nextSeq(), s.requestID)
	return s.sendTo(pkt)
}

func (s *Session) sendTo(pkt []byte) error {
	if s.conn == nil {
		return fmt.Errorf("miniclient: not connected")
	}
	_, err := s.conn.Write(pkt)
	return err
}

func (s *Session) SendAccountLogin() error {
	dig := pwdDigestHex(s.pwd)
	return s.sendTo(accountLoginPayload(s.account, dig, s.nextSeq()))
}

// SendSelect picks character index i from the charlist.
func (s *Session) SendSelect(index int) error {
	body := []byte{byte(index)}
	var r [4]byte
	binary.LittleEndian.PutUint32(r[:], s.requestID)
	body = append(body, r[:]...)
	return s.sendTo(channelPacket(0x23, s.channelKey(), body))
}

// SendCreate creates a character.
func (s *Session) SendCreate(name string, school, sex int) error {
	nb := []byte(name)
	body := []byte{byte(sex), byte(school), byte(len(nb))}
	body = append(body, nb...)
	return s.sendTo(channelPacket(0x0A, s.channelKey(), body))
}

// SendMove pushes a position update.
func (s *Session) SendMove(x, y, z float64, yaw float64) error {
	body := make([]byte, 28)
	binary.LittleEndian.PutUint32(body[0:], uint32(x*100))
	binary.LittleEndian.PutUint32(body[4:], uint32(y*100))
	binary.LittleEndian.PutUint32(body[8:], uint32(z*100))
	binary.LittleEndian.PutUint32(body[12:], uint32(yaw*100))
	s.mu.Lock()
	s.lastPose = [3]float64{x, y, z}
	s.lastYaw = yaw
	s.mu.Unlock()
	return s.sendTo(channelPacket(0x09, s.channelKey(), body))
}

// SendAttack fires at a target eid.
func (s *Session) SendAttack(targetEID uint32, skillID uint16) error {
	body := make([]byte, 8)
	binary.LittleEndian.PutUint32(body[0:], targetEID)
	binary.LittleEndian.PutUint16(body[4:], skillID)
	return s.sendTo(channelPacket(0x0C, s.channelKey(), body))
}

// SendChat sends a chat line on a channel.
func (s *Session) SendChat(channel byte, text string) error {
	body := []byte{channel, byte(len(text))}
	body = append(body, []byte(text)...)
	return s.sendTo(channelPacket(0x25, s.channelKey(), body))
}

// SendAvatarUpdate pushes an appearance update.
func (s *Session) SendAvatarUpdate(payload []byte) error {
	return s.sendTo(channelPacket(0x03, s.channelKey(), payload))
}

// SendRelive revives after death.
func (s *Session) SendRelive() error {
	return s.sendTo(channelPacket(0x21, s.channelKey(), nil))
}

// SendGoToHell triggers the hell-space transition.
func (s *Session) SendGoToHell(space uint32) error {
	body := make([]byte, 4)
	binary.LittleEndian.PutUint32(body, space)
	return s.sendTo(channelPacket(0x22, s.channelKey(), body))
}

// base sends a packet on the base-app channel after login grant.
func (s *Session) base(pkt []byte) error {
	s.mu.Lock()
	port := s.basePort
	ip := s.baseIP
	s.mu.Unlock()
	if ip == nil || port == 0 {
		return s.sendTo(pkt) // not granted yet; fall back to login socket
	}
	addr := &net.UDPAddr{IP: ip, Port: port}
	conn, err := net.DialUDP("udp", nil, addr)
	if err != nil {
		return err
	}
	s.mu.Lock()
	s.conn = conn
	s.mu.Unlock()
	_, err = conn.Write(pkt)
	return err
}

func (s *Session) sendBaseAppLogin() error {
	body := make([]byte, 8)
	binary.LittleEndian.PutUint32(body[0:], s.baseRequestID)
	binary.LittleEndian.PutUint32(body[4:], s.baseKey)
	return s.base(channelPacket(0x02, s.channelKey(), body))
}

func (s *Session) startBusiness() {
	// behavior-inferred: post-enter-world idle loop — periodic pose ticks.
	t := time.NewTicker(200 * time.Millisecond)
	defer t.Stop()
	for range t.C {
		if s.isDead() {
			return
		}
		s.mu.Lock()
		inWorld := s.inWorld
		pose := s.lastPose
		yaw := s.lastYaw
		s.poseTick++
		s.mu.Unlock()
		if !inWorld {
			return
		}
		_ = s.SendMove(pose[0], pose[1], pose[2], yaw)
	}
}

// dispatch reads packets and routes them to handlers until the socket dies.
func (s *Session) dispatch() {
	buf := make([]byte, 65536)
	for {
		select {
		case <-s.stopped:
			return
		default:
		}
		if s.conn == nil {
			return
		}
		s.conn.SetReadDeadline(time.Now().Add(2 * time.Second))
		n, _, err := s.conn.ReadFromUDP(buf)
		if err != nil {
			if ne, ok := err.(net.Error); ok && ne.Timeout() {
				continue
			}
			s.markDead()
			return
		}
		pkt := append([]byte(nil), buf[:n]...)
		s.diagN++
		s.handle(pkt)
	}
}

func (s *Session) markDead() {
	s.mu.Lock()
	s.dead = true
	s.mu.Unlock()
	s.emit(EventDead)
	s.stopOnce.Do(func() { close(s.stopped) })
}

func (s *Session) handle(pkt []byte) {
	if len(pkt) < 2 {
		return
	}
	switch pkt[0] {
	case 0x01: // login reply
		s.onLoginReply(pkt)
	case 0x02: // base app packet
		s.onBaseApp(pkt)
	case 0x03: // avatar update / prop packet
		s.onPropPacket(pkt)
	case 0x25: // chat IE
		s.onChatIE(pkt)
	case 0x24: // server IE
		s.onServerIE(pkt)
	default:
		if s.diagN <= 8 {
			s.logf("unhandled pkt kind=0x%02x len=%d", pkt[0], len(pkt))
		}
	}
}

func (s *Session) onLoginReply(pkt []byte) {
	// behavior-inferred: status u32 LE at +2; base ip/port block when status ok.
	if len(pkt) < 6 {
		return
	}
	status := binary.LittleEndian.Uint32(pkt[2:6])
	if status != 0 {
		s.logf("login rejected status=%d", status)
		s.markDead()
		return
	}
	s.setStage("logged-in")
	s.emit(EventLoginReply)
	_ = s.sendBaseAppLogin()
}

func (s *Session) onBaseApp(pkt []byte) {
	bp := protocol.ParseBaseAppPacket(pkt)
	if bp == nil {
		return
	}
	s.mu.Lock()
	if bp.RequestID != 0 {
		s.baseRequestID = bp.RequestID
	}
	if bp.Key != 0 {
		s.baseKey = bp.Key
	}
	s.mu.Unlock()
	// charlist IE detection: A4 envelope per pk-e60ec2d5.
	if len(pkt) > 1 && pkt[1] == 0xA4 {
		s.emitCharList()
	}
	s.setStage("baseapp")
}

func (s *Session) emitCharList() {
	s.mu.Lock()
	s.chars = nil // real parse lands with charlist IE decoder
	n := len(s.chars)
	s.mu.Unlock()
	s.logf("charlist n=%d", n)
	s.emit(EventCharList)
}

func (s *Session) onPropPacket(pkt []byte) {
	s.mu.Lock()
	s.inWorld = true
	s.mu.Unlock()
	s.emit(EventPropPacket)
	if s.tagFail == 0 {
		for _, eid := range parseMonsterTagged(pkt) {
			s.mu.Lock()
			s.monEIDs[eid] = true
			s.mu.Unlock()
		}
	}
}

func (s *Session) onChatIE(pkt []byte) {
	s.emit(EventChat)
}

func (s *Session) onServerIE(pkt []byte) {
	// behavior-inferred: server IE 0x24 carries enter-world grant.
	s.setStage("in-world")
	s.emit(EventEnteredWorld)
	go s.startBusiness()
}

// Run drives the full login flow and blocks until the session dies or ctx ends.
func (s *Session) Run() error {
	if err := s.StartLogin(); err != nil {
		return err
	}
	<-s.stopped
	if s.isDead() {
		return fmt.Errorf("miniclient: session dead at stage %s", s.Stage())
	}
	return nil
}

func init() {}

// Close shuts the session down.
func (s *Session) Close() {
	s.stopOnce.Do(func() { close(s.stopped) })
	if s.conn != nil {
		_ = s.conn.Close()
	}
}

var _ = strings.TrimSpace
