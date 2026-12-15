// miniclient is a headless UDP client emulator (tw2mini/tw2native): it drives
// a session through login -> charlist -> select -> enter world -> move/attack.
package miniclient

import (
	"crypto/md5"
	"encoding/binary"
	"encoding/hex"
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

// miniclientSalt is the 32-hex salt constant recovered at VA 0xcfb095
// (hex.Decode -> 16 bytes embedded in the 163B login frame at 0x8b).
// salt-candidate-unconfirmed
const miniclientSaltHex = "28421709430404007434844970703125"

func pwdDigestHex(pwd string) string {
	// recovered: lowercase hex(md5(GbkEscape(pwd)))
	sum := md5sum(gbkEscape([]byte(pwd)))
	return hex.EncodeToString(sum)
}

// gbkEscape prefixes a backslash (0x5c) before every 0x27 (') and 0x5c (\)
// byte (recovered GbkEscape).
func gbkEscape(b []byte) []byte {
	var out []byte
	for _, c := range b {
		if c == 0x27 || c == 0x5c {
			out = append(out, 0x5c)
		}
		out = append(out, c)
	}
	return out
}

func md5sum(b []byte) []byte {
	h := md5.New()
	h.Write(b)
	return h.Sum(nil)
}

// gbkField encodes one [len][gbk bytes] field (cap 0xff; empty -> 0x00).
func gbkField(s string) []byte {
	ab := gbkEscape([]byte(s))
	if len(ab) > 0xff {
		ab = ab[:0xff]
	}
	out := []byte{byte(len(ab))}
	return append(out, ab...)
}

// accountLoginPayload (recovered): [len][gbk field] x3 (account, pwd digest,
// trailing empty field; cap 0xff, empty -> 0x00) + trailing seq u32 LE.
func accountLoginPayload(account, pwdDigest string, seq uint32) []byte {
	var out []byte
	out = append(out, gbkField(account)...)
	out = append(out, gbkField(pwdDigest)...)
	out = append(out, gbkField("")...)
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], seq)
	out = append(out, b[:]...)
	return out
}

// buildLoginRequest (recovered, FIXED 163B frame):
//
//	[0]=0xa1 kind
//	[2:4]=0x9300 LE
//	[4:8]=requestID u32 LE (3rd arg)
//	[8:0x10]=0
//	[0xa]=account length byte (cap 34)
//	[0xb..]=GBK account bytes
//	[0x8b..]=hex.Decode(salt) -> 16 bytes
//	[0x9b:0x9d]=u16 1
//	[0x9f:0xa3]=seq u32 LE (4th arg)
func buildLoginRequest(account string, seq uint32, requestID uint32) []byte {
	ab := gbkEscape([]byte(account))
	if len(ab) > 34 {
		ab = ab[:34]
	}
	out := make([]byte, 163)
	out[0] = 0xa1
	out[2] = 0x00
	out[3] = 0x93 // [2:4] = 0x9300 LE
	binary.LittleEndian.PutUint32(out[4:8], requestID)
	// [8:0x10] stays zero
	out[0x0a] = byte(len(ab))
	copy(out[0x0b:], ab)
	if salt, err := hex.DecodeString(miniclientSaltHex); err == nil {
		copy(out[0x8b:], salt)
	}
	binary.LittleEndian.PutUint16(out[0x9b:0x9d], 1)
	binary.LittleEndian.PutUint32(out[0x9f:0xa3], seq)
	return out
}

// channelPacket (recovered): [kind][flags=0x01][key u32 LE][seq u32 LE][payload].
// kind 0xffffffc0 truncates to the 0xC0 wire byte for the account-login channel.
func channelPacket(kind byte, key uint32, payload []byte, seq uint32) []byte {
	out := make([]byte, 0, 14+len(payload))
	out = append(out, kind)
	out = append(out, 0x01)
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], key)
	out = append(out, k[:]...)
	var q [4]byte
	binary.LittleEndian.PutUint32(q[:], seq)
	out = append(out, q[:]...)
	out = append(out, payload...)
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
	s.setStage("connected")
	go s.dispatch()
	return s.sendLoginRequest()
}

func (s *Session) sendLoginRequest() error {
	// recovered: requestID = (unixnano & 0x3fffffff) + sec*1e9, then
	// (v18 + 0x3d1a0000) | 1 stored at session+0x80 (loginKey); seq = nextSeq.
	now := time.Now()
	sec := now.Unix()
	nano := now.UnixNano()
	requestID := uint32((nano & 0x3fffffff) + sec*1000000000)
	s.mu.Lock()
	s.loginKey = (requestID + 0x3d1a0000) | 1
	s.mu.Unlock()
	s.requestID = requestID
	pkt := buildLoginRequest(s.account, s.nextSeq(), requestID)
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
	seq := s.nextSeq()
	payload := accountLoginPayload(s.account, dig, seq)
	// recovered: kind 0xffffffc0 truncates to the 0xC0 wire byte.
	return s.sendTo(channelPacket(0xC0, s.channelKey(), payload, seq))
}

// SendSelect picks character index i from the charlist.
func (s *Session) SendSelect(index int) error {
	body := []byte{byte(index)}
	var r [4]byte
	binary.LittleEndian.PutUint32(r[:], s.requestID)
	body = append(body, r[:]...)
	return s.sendTo(channelPacket(0x23, s.channelKey(), body, s.nextSeq()))
}

// SendCreate creates a character.
func (s *Session) SendCreate(name string, school, sex int) error {
	nb := []byte(name)
	body := []byte{byte(sex), byte(school), byte(len(nb))}
	body = append(body, nb...)
	return s.sendTo(channelPacket(0x0A, s.channelKey(), body, s.nextSeq()))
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
	return s.sendTo(channelPacket(0x09, s.channelKey(), body, s.nextSeq()))
}

// SendAttack fires at a target eid.
func (s *Session) SendAttack(targetEID uint32, skillID uint16) error {
	body := make([]byte, 8)
	binary.LittleEndian.PutUint32(body[0:], targetEID)
	binary.LittleEndian.PutUint16(body[4:], skillID)
	return s.sendTo(channelPacket(0x0C, s.channelKey(), body, s.nextSeq()))
}

// SendChat sends a chat line on a channel.
func (s *Session) SendChat(channel byte, text string) error {
	body := []byte{channel, byte(len(text))}
	body = append(body, []byte(text)...)
	return s.sendTo(channelPacket(0x25, s.channelKey(), body, s.nextSeq()))
}

// SendAvatarUpdate pushes an appearance update.
func (s *Session) SendAvatarUpdate(payload []byte) error {
	return s.sendTo(channelPacket(0x03, s.channelKey(), payload, s.nextSeq()))
}

// SendRelive revives after death.
func (s *Session) SendRelive() error {
	return s.sendTo(channelPacket(0x21, s.channelKey(), nil, s.nextSeq()))
}

// SendGoToHell triggers the hell-space transition.
func (s *Session) SendGoToHell(space uint32) error {
	body := make([]byte, 4)
	binary.LittleEndian.PutUint32(body, space)
	return s.sendTo(channelPacket(0x22, s.channelKey(), body, s.nextSeq()))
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
	return s.base(channelPacket(0x02, s.channelKey(), body, s.nextSeq()))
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
