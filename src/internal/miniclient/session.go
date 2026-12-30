// miniclient is a headless UDP client emulator (tw2mini/tw2native): it
// drives a session through login -> charlist -> select -> enter world ->
// move/attack.
//
// Bodies ported 1:1 from the ORIG tw2106serverc-v1.1 decompiles (zword
// binary 4f96ff56...): New 0x874680, StartLogin 0x87ed60, sendLoginRequest
// 0x875d00, channelKey 0x875360, emit 0x874960, isDead 0x874ca0, logf
// 0x874a20, sendTo 0x874de0, base 0x875590, onBaseApp 0x876780,
// onLoginReply 0x875ea0, onServerIE 0x8791c0, onPropPacket 0x87ca60,
// onChatIE 0x8783a0, emitCharList 0x878c40, Run 0x87ea40, dispatch
// 0x87ecc6, SendMove 0x8778c0, SendSelect 0x877895, SendCreate 0x877500,
// SendChat 0x878aaf, SendAttack 0x877f1a, SendRelive/SendGoToHell
// 0x8780c0/0x878222, SendAccountLogin 0x876eb4, startBusiness 0x876b40,
// nextSeq 0x875220, setStage 0x87e800, isInWorld 0x878b32, Stage 0x87e933.
package miniclient

import (
	"encoding/binary"
	"math/bits"
	"errors"
	"fmt"
	"math"
	"net"
	"strings"
	"time"

	"tx2/internal/protocol"
	"tx2/internal/textenc"
)

// New binds an ephemeral UDP socket and returns an unstarted session
// (ORIG 0x874680: ResolveUDPAddr("udp4","0.0.0.0:0") + ListenUDP; events
// chan cap 0x200; remote defaults to ::ffff:127.0.0.1 when the host does
// not parse).
func New(host string, port int, account, password string) *Session {
	ua, err := net.ResolveUDPAddr("udp4", "0.0.0.0:0")
	if err != nil {
		return nil
	}
	conn, err := net.ListenUDP("udp4", ua)
	if err != nil {
		return nil
	}
	s := &Session{
		host:    host,
		port:    port,
		account: account,
		pwd:     password,
		conn:    conn,
		monEIDs: map[uint32]bool{},
		events:  make(chan Event, 512),
		stopped: make(chan struct{}),
	}
	ip := net.ParseIP(host)
	if ip == nil {
		ip = net.ParseIP("127.0.0.1")
	}
	s.remote = &net.UDPAddr{IP: ip.To4(), Port: port}
	s.setStage("login")
	return s
}

// Stage returns the current stage under mu (ORIG 0x87e933).
func (s *Session) Stage() string {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.stage
}

// setStage writes the stage under mu (ORIG 0x87e800).
func (s *Session) setStage(st string) {
	s.mu.Lock()
	s.stage = st
	s.mu.Unlock()
}

// isDead reports the dead flag under mu (ORIG 0x874ca0).
func (s *Session) isDead() bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.dead
}

// isInWorld reports inWorld && baseKey != 0 under mu (ORIG 0x878b32:
// (*(s+0xa0) != 0) && (*(s+0x3c) != 0)).
func (s *Session) isInWorld() bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.inWorld && s.baseKey != 0
}

// logf emits {"a":"log","id":sprintf(format,args...)} (ORIG 0x874a20).
func (s *Session) logf(format string, args ...any) {
	s.emit(Event{"a": "log", "id": fmt.Sprintf(format, args...)})
}

// emit pushes ev on the events channel, dropping when full (ORIG 0x874960:
// non-blocking selectgo).
func (s *Session) emit(ev Event) {
	select {
	case s.events <- ev:
	default:
	}
}

// Events returns the event channel.
func (s *Session) Events() <-chan Event { return s.events }

// nextSeq returns the pre-increment sequence counter (ORIG 0x875220:
// v16 = *seq; *seq = v16+1; return v16).
func (s *Session) nextSeq() uint32 {
	s.mu.Lock()
	defer s.mu.Unlock()
	v := s.seq
	s.seq = v + 1
	return v
}

// channelKey returns the base channel key under mu (ORIG 0x875360:
// *(s+0x3c) = baseKey from the 15B 00ff baseapp claim).
func (s *Session) channelKey() uint32 {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.baseKey
}

// base returns the base-app UDP port (ORIG 0x875590: *(s+0x40) under mu).
func (s *Session) base() int {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.basePort
}

// sendTo writes pkt to the session remote via WriteToUDP (ORIG 0x874de0);
// on error emits the ORIG trace logf "发包失败 %s:%d %v".
func (s *Session) sendTo(pkt []byte) error {
	if s.conn == nil {
		return errors.New("miniclient: not connected")
	}
	s.mu.Lock()
	remote := s.remote
	s.mu.Unlock()
	if remote == nil {
		return errors.New("miniclient: no remote")
	}
	_, err := s.conn.WriteToUDP(pkt, remote)
	if err != nil {
		s.logf("发包失败 %s:%d %v", s.host, s.port, err)
	}
	return err
}

// sendToPort writes pkt to host:port on the same bound socket (ORIG
// sendTo variant taking an explicit UDPAddr — base-app traffic).
func (s *Session) sendToAddr(addr *net.UDPAddr, pkt []byte) error {
	if s.conn == nil {
		return errors.New("miniclient: not connected")
	}
	_, err := s.conn.WriteToUDP(pkt, addr)
	if err != nil {
		s.logf("发包失败 %s:%d %v", addr.IP, addr.Port, err)
	}
	return err
}

// baseAddr builds the base-app destination from the a4ff-granted IP/port.
func (s *Session) baseAddr() *net.UDPAddr {
	s.mu.Lock()
	ip, port := s.baseIP, s.basePort
	remote := s.remote
	s.mu.Unlock()
	if ip == nil || port == 0 {
		return remote
	}
	return &net.UDPAddr{IP: ip, Port: port}
}

// StartLogin drives the a1 login request (ORIG 0x87ed60: store account,
// stage="login", sendLoginRequest).
func (s *Session) StartLogin() error {
	s.setStage("login")
	return s.sendLoginRequest()
}

// sendLoginRequest (ORIG 0x875d00): requestID = (nano&0x3fffffff) +
// sec*1e9 (time.Now unixnano split), loginKey = (requestID mod 32767 via
// the 0x8001000200040009 magic + 0x3d1a0000) | 1 stored at s+0x80
// (requestID slot); seq = nextSeq; frame = buildLoginRequest(account,
// requestID, seq); sent to the login remote.
// magicReduce replicates the ORIG 0x875d00 requestID transform: v15 =
// int64(int32(nano&0x3fffffff)) + sec*1e9; d = v15 - 0x5e4dfc14c2e60000;
// v16 = signed-high64(M*d) with M = 0x8001000200040009; v17 =
// uint64((v16+d)>>14) - uint64(d>>63); v18 = v15 - ((v17<<15)-v17);
// result = uint32(v18+0x3d1a0000)|1.
func magicReduce(now time.Time) uint32 {
	sec := now.Unix()
	nano := int32(uint32(now.Nanosecond()) & 0x3fffffff)
	v15 := int64(nano) + sec*1000000000
	const bias = int64(0x5e4dfc14c2e60000)
	m64 := uint64(0x8001000200040009)
	magic := int64(m64) // wraps negative, as ORIG
	d := v15 - bias
	// signed 128-bit product high word
	hi, lo := bits.Mul64(uint64(magic), uint64(d))
	if magic < 0 {
		hi -= uint64(d)
	}
	if d < 0 {
		hi -= uint64(magic)
	}
	_ = lo
	v16 := int64(hi)
	v17 := uint64((v16+d) >> 14) - uint64(d>>63)
	v18 := uint64(v15) - ((v17 << 15) - v17)
	return uint32(v18+0x3d1a0000) | 1
}

func (s *Session) sendLoginRequest() error {
	loginKey := magicReduce(time.Now())
	s.mu.Lock()
	s.requestID = loginKey
	s.mu.Unlock()
	pkt := buildLoginRequest(s.account, loginKey, s.nextSeq())
	return s.sendTo(pkt)
}

// sendBaseAppLogin (ORIG 0x876440): fresh baseRequestID via the same magic,
// stored at s+0x84; 20B frame [01 00][00 08][rid u32 LE][0x51010000 u32]
// [0x51e5 u32][0x10000 u32] sent to the base app addr.
func (s *Session) sendBaseAppLogin() error {
	baseRequestID := magicReduce(time.Now())
	s.mu.Lock()
	s.baseRequestID = baseRequestID
	s.mu.Unlock()
	body := make([]byte, 20)
	binary.LittleEndian.PutUint16(body[0:], 1)
	binary.LittleEndian.PutUint16(body[2:], 0x800)
	binary.LittleEndian.PutUint32(body[4:], baseRequestID)
	binary.LittleEndian.PutUint32(body[8:], 0x51010000)
	binary.LittleEndian.PutUint32(body[12:], 0x51e5)
	binary.LittleEndian.PutUint32(body[16:], 0x10000)
	return s.sendToAddr(s.baseAddr(), body)
}

// startBusiness (ORIG 0x876b40): pkt1 = [00 01][channelKey LE] (6B) to the
// base app; pkt2 = 19B [98 01][key LE][00 00][08][d3*8][d3][seq LE]
// (kind 0x198, payload [08 d3 d3 d3 d3 d3 d3 d3 d3], 9 bytes).
func (s *Session) startBusiness() {
	key := s.channelKey()
	pkt1 := make([]byte, 6)
	binary.LittleEndian.PutUint16(pkt1[0:], 0x0100)
	binary.LittleEndian.PutUint32(pkt1[2:], key)
	_ = s.sendToAddr(s.baseAddr(), pkt1)

	// ORIG inline build (0x876b40): v20 = makeslice(0, 0x13):
	//   [0:4] = 0x00000198 LE -> 98 01 00 00
	//   [4:6] = key low u16
	//   [6:14] = 08 d3 d3 d3 d3 d3 d3 d3   (u64 from v12 block)
	//   [14] = d3 (v22 = 9th 0xd3 byte)
	//   [15:19] = seq u32 LE
	seq := s.nextSeq()
	pkt2 := make([]byte, 19)
	pkt2[0] = 0x98
	pkt2[1] = 0x01
	binary.LittleEndian.PutUint32(pkt2[2:6], key)
	pkt2[6] = 0x08
	for i := 7; i < 15; i++ {
		pkt2[i] = 0xd3
	}
	binary.LittleEndian.PutUint32(pkt2[15:19], seq)
	_ = s.sendToAddr(s.baseAddr(), pkt2)

	// b801 reliable channel frame: enableEntities (IE 0x08) is the charlist
	// trigger (ORIG live; server onB8Channel -> sendCharacterList). Wire form
	// pinned by fix9c01_bookkeeping_golden_test.go:
	//   [b8 01][key u32 LE][08][d3*8][seq u32 LE]  (19B, IE 0x08 has NO len byte)
	b801 := make([]byte, 19)
	b801[0] = 0xb8
	b801[1] = 0x01
	binary.LittleEndian.PutUint32(b801[2:6], key)
	b801[6] = 0x08
	for i := 7; i < 15; i++ {
		b801[i] = 0xd3
	}
	binary.LittleEndian.PutUint32(b801[15:19], s.nextSeq())
	_ = s.sendToAddr(s.baseAddr(), b801)
}

// Run blocks reading datagrams until dead or the socket dies (ORIG
// 0x87ea40: 64KB buf, SetReadDeadline(now+2s) implied by the ORIG
// time_Time_Add, dispatch per datagram; returns errors.New("session
// closed") — g_8fa780 len 14 — when the read loop exits).
func (s *Session) Run() error {
	_ = s.StartLogin()
	buf := make([]byte, 65536)
	for {
		if s.isDead() {
			break
		}
		if s.conn == nil {
			break
		}
		_ = s.conn.SetReadDeadline(time.Now().Add(2 * time.Second))
		n, _, err := s.conn.ReadFromUDP(buf)
		if err != nil {
			if ne, ok := err.(net.Error); ok && ne.Timeout() {
				continue
			}
			if s.isDead() {
				break
			}
			return err
		}
		if n > 0 {
			pkt := make([]byte, n)
			copy(pkt, buf[:n])
			s.dispatch(pkt)
		}
	}
	return errors.New("session closed")
}

// dispatch routes one datagram (ORIG 0x87ecc6): [a4 ff] -> onLoginReply,
// everything else -> onBaseApp.
func (s *Session) dispatch(pkt []byte) {
	if len(pkt) < 2 {
		return
	}
	if pkt[0] == 0xa4 && pkt[1] == 0xff {
		s.onLoginReply(pkt)
		return
	}
	s.onBaseApp(pkt)
}

// Close shuts the session down (ORIG 0x874bd6: stopOnce around close).
func (s *Session) Close() {
	s.stopOnce.Do(func() { close(s.stopped) })
	if s.conn != nil {
		_ = s.conn.Close()
	}
}

func (s *Session) markDead() {
	s.mu.Lock()
	s.dead = true
	s.mu.Unlock()
	s.stopOnce.Do(func() { close(s.stopped) })
}

// onLoginReply (ORIG 0x875ea0): requires len>=0x17 && [0]==0xa4 &&
// [1]==0xff. reply[6:10] (LE u32) must equal s.requestID; reply[0xa] is the
// status byte (1 = ok). On ok: basePort = rotl16(reply[0xf:0x11],8) (BE
// u16), loginKey = reply[0x13:0x17] LE, baseIP = reply[0xb:0xf] when not
// unspecified; then sendBaseAppLogin. Errors emit {"a":"error","id":...}
// with the ORIG Chinese strings.
func (s *Session) onLoginReply(pkt []byte) {
	if len(pkt) >= 0x17 && pkt[0] == 0xa4 && pkt[1] == 0xff {
		s.mu.Lock()
		reqID := s.requestID
		s.mu.Unlock()
		if binary.LittleEndian.Uint32(pkt[6:10]) != reqID {
			s.emit(Event{"a": "error", "id": "登录应答 requestId 对不上"})
			return
		}
		if pkt[0xa] != 1 {
			s.emit(Event{"a": "error", "id": fmt.Sprintf("登录服拒绝：status=0x%02X（账号不存在或服务器未开）", pkt[0xa])})
			return
		}
		basePort := int(binary.BigEndian.Uint16(pkt[0xf:0x11]))
		loginKey := binary.LittleEndian.Uint32(pkt[0x13:0x17])
		ip4 := net.IP(append([]byte(nil), pkt[0xb:0xf]...))
		s.mu.Lock()
		s.basePort = basePort
		s.loginKey = loginKey
		if ip4 != nil && !ip4.Equal(net.IPv4zero) && !ip4.IsUnspecified() {
			s.baseIP = ip4
		} else if s.remote != nil {
			s.baseIP = s.remote.IP
		}
		s.mu.Unlock()
		_ = s.sendBaseAppLogin()
		return
	}
	s.emit(Event{"a": "error", "id": "登录应答格式不对（不是 0xA4/0xFF）"})
}

// onBaseApp (ORIG 0x876780):
//   - [00][ff] 15B claim: baseKey = LE32(pkt[0xa:0xe]) under mu, then
//     startBusiness. Other lengths: error emit with Sprintf
//     "BaseApp 应答长度 %d ≠ 15".
//   - kind byte pkt[0] without 0x80 flag: IE-mode — pkt[1] must be 1 and
//     len>=4; onServerIE(pkt[1], pkt[4 : 4+rotl16(pkt[2:4],8)]).
//   - 0x80-flagged: ParseBaseAppPacketWith; the packet struct must carry
//     the 7B "channel" marker; loop its IE list calling onServerIE per IE.
func (s *Session) onBaseApp(pkt []byte) {
	if len(pkt) < 2 {
		return
	}
	kind := pkt[0]
	if kind == 0x00 && pkt[1] == 0xff {
		if len(pkt) != 0xf {
			s.emit(Event{"a": "error", "id": fmt.Sprintf("BaseApp 应答长度 %d ≠ 15", len(pkt))})
			return
		}
		baseKey := binary.LittleEndian.Uint32(pkt[0xa:0xe])
		s.mu.Lock()
		s.baseKey = baseKey
		s.mu.Unlock()
		s.startBusiness()
		return
	}
	if kind&0x80 == 0 {
		ieID := pkt[1]
		if ieID == 0x01 || len(pkt) < 4 {
			return
		}
		// mercury [00][id] frame: payLen is a BE u16 at pkt[2:4]
		// (server mercFrame: [00][id][len>>8][len&0xff]; ORIG golden
		// 0082002501000000 → 37B row). The old rotl16 swap read it
		// little-endian and silently dropped every IE-mode frame.
		bodyLen := int(binary.BigEndian.Uint16(pkt[2:4]))
		if len(pkt) < bodyLen+4 {
			return
		}
		s.onServerIE(ieID, pkt[4:4+bodyLen])
		return
	}
	// 0x80-flagged mercury channel packet.
	if pkt[1] != 0x01 || len(pkt) < 6 {
		// falls back to IE-mode in ORIG when the shape does not match
		ieID := pkt[1]
		if ieID == 0x01 || len(pkt) < 4 {
			return
		}
		// BE u16 payLen at pkt[2:4] — same mercFrame wire as IE-mode above.
		bodyLen := int(binary.BigEndian.Uint16(pkt[2:4]))
		if len(pkt) < bodyLen+4 {
			return
		}
		s.onServerIE(ieID, pkt[4:4+bodyLen])
		return
	}
	bp := protocol.ParseBaseAppPacketWith(pkt, 0, nil)
	if bp == nil {
		return
	}
	// ORIG checks the parsed struct for the 7-byte "channel" marker
	// (0x6e616863 "chan" + 0x656e "ne" + 0x6c "l"); the Go parser exposes
	// IE list directly — iterate it.
	for _, ie := range bp.IEs {
		s.onServerIE(ie.ID, ie.Body)
	}
}

// onServerIE (ORIG 0x8791c0) — full opcode tree:
//
//	0x80 status byte data[4]: 2=charlist (setStage+notice loop),
//	     6=enterworld (inWorld=1, setStage("world"), emit enterworld),
//	     else error notice with DecodeGBK(data[5:]) trimmed.
//	0x81: canCreate=data[5], emitCharList.
//	0x82 len==4: kicked (emit + setStage("kicked"));
//	     len>=6: chardetail row → s.chars upsert + emit.
//	0x83 len==4: kicked variant; else hexdump trace.
//	0x05: emit {"a":"reset"}.
//	0x06: len>=6 && u16@4==4: ownEID=data[0:4], emit selfeid.
//	0x07: len>=0x20 spawnself: lastPose=data[8]/[0xc]/[0x10] f64-widened
//	     u32s, emit spawnself.
//	0x0a: len>=0x15 spawn: fixed header + parseMonsterTagged(data[0x15:]).
//	0x0b: len>=0x10 move (other eid): sanity gates, emit move.
//	0x33/0x34: move variants with yaw.
//	0x99/0x9e/0xa0/0xa3/0xa4/0xa5: chat → onChatIE.
//	>=0xc0: onPropPacket(id&0x3f, data).
//	default: diag hexdump (diagN < 0x28).
func (s *Session) onServerIE(ieID byte, data []byte) {
	v8 := len(data)
	switch {
	case ieID == 0x80:
		if v8 < 5 {
			return
		}
		status := data[4]
		switch status {
		case 0x02: // charlist
			wasCharlist := s.Stage() == "charlist"
			s.setStage("charlist")
			if !wasCharlist {
				s.emit(Event{"a": "stage", "stage": "charlist"})
			}
			if v8 > 5 {
				msg := textenc.DecodeGBK(data[5:])
				// ORIG strips trailing NUL/0x20 then TrimSpace.
				msg = strings.TrimRight(msg, "\x00 ")
				msg = strings.TrimSpace(msg)
				if msg != "" {
					s.emit(Event{"a": "error", "id": msg})
				}
			}
			s.emitCharList()
		case 0x06: // enterworld
			s.mu.Lock()
			s.inWorld = true
			s.mu.Unlock()
			s.setStage("world")
			s.emit(Event{"a": "enterworld"})
		default:
			msg := "登录被拒绝"
			if v8 > 5 {
				msg = textenc.DecodeGBK(data[5:])
			}
			s.emit(Event{"a": "error", "id": strings.TrimSpace(msg)})
		}
	case ieID == 0x81:
		if v8 < 6 {
			return
		}
		s.mu.Lock()
		s.canCreate = int(data[5])
		s.mu.Unlock()
		s.emitCharList()
	case ieID == 0x82:
		if v8 == 4 {
			s.emit(Event{"a": "kicked", "id": "服务端断开了连接（强制下线 / 顶号）"})
			s.setStage("kicked")
			return
		}
		if v8 < 6 {
			return
		}
		n := int(data[4])
		if v8 < n+6 {
			return
		}
		name := textenc.DecodeGBK(data[5 : 5+n])
		level := int(data[n+5])
		school, sex, birth := 0, 0, -1
		if v8 >= n+0x17 {
			school = int(data[n+0x15])
			sex = int(data[n+0x16])
			if v8 >= n+0x1f {
				birth = int(data[n+0x1e])
			} else {
				birth = 0
			}
		}
		s.mu.Lock()
		found := -1
		for i := range s.chars {
			if s.chars[i].Name == name {
				found = i
				break
			}
		}
		if found >= 0 {
			s.chars[found].Level = level
			s.chars[found].School = school
			if sex >= 0 {
				s.chars[found].Sex = sex
			}
			s.chars[found].Birth = birth
		} else {
			s.chars = append(s.chars, charBrief{Name: name, School: school, Sex: sex, Birth: birth, Level: level})
		}
		s.mu.Unlock()
		s.emit(Event{"a": "chardetail", "name": name, "school": school, "sex": sex, "level": level, "birth": birth})
	case ieID == 0x83:
		if v8 == 4 {
			s.emit(Event{"a": "kicked", "id": "服务端断开了连接（强制下线 / 顶号）"})
			s.setStage("kicked")
			return
		}
		// ORIG: hexdump trace of the misplaced 0x83 payload.
		if s.traceN < 0x78 {
			s.traceN++
			n := v8
			if n > 0x20 {
				n = 0x20
			}
			s.logf("☛忽略疑似错位的 0x83（载荷 %d B ≠ 4）：%x", n, data[:n])
		}
	case ieID == 0x05:
		s.emit(Event{"a": "reset"})
	case ieID == 0x06:
		if v8 < 6 {
			return
		}
		if binary.LittleEndian.Uint16(data[4:6]) != 4 {
			return
		}
		eid := binary.LittleEndian.Uint32(data[0:4])
		s.mu.Lock()
		s.ownEID = eid
		s.mu.Unlock()
		s.emit(Event{"a": "selfeid", "eid": float64(eid)})
	case ieID == 0x07:
		if v8 < 0x20 {
			return
		}
		eid := binary.LittleEndian.Uint32(data[0:4])
		px := math.Float64frombits(uint64(binary.LittleEndian.Uint32(data[8:12])))
		py := math.Float64frombits(uint64(binary.LittleEndian.Uint32(data[12:16])))
		pz := math.Float64frombits(uint64(binary.LittleEndian.Uint32(data[16:20])))
		s.mu.Lock()
		s.lastPose = [3]float64{px, py, pz}
		s.mu.Unlock()
		s.emit(Event{"a": "spawnself", "eid": float64(eid), "space": float64(eid),
			"x": math.Float32frombits(binary.LittleEndian.Uint32(data[8:12])),
			"y": math.Float32frombits(binary.LittleEndian.Uint32(data[12:16])),
			"z": math.Float32frombits(binary.LittleEndian.Uint32(data[16:20]))})
	case ieID == 0x0a:
		s.onSpawnIE(data)
	case ieID == 0x0b:
		s.onMoveIE(data, false)
	case ieID == 0x33:
		s.onMoveIE(data, true)
	case ieID == 0x34:
		s.onMove34IE(data)
	case ieID == 0x99, ieID == 0x9e, ieID == 0xa0, ieID == 0xa3, ieID == 0xa4, ieID == 0xa5:
		s.onChatIE(ieID, data)
	case ieID >= 0xc0:
		s.onPropPacket(ieID&0x3f, data)
	default:
		// ORIG diag hexdump, capped at 0x28 lines.
		s.mu.Lock()
		diag := s.diagN
		s.diagN++
		s.mu.Unlock()
		if diag < 0x28 {
			n := v8
			if n > 0x18 {
				n = 0x18
			}
			s.logf("IE 0x%02x len=%d: %x", ieID, v8, data[:n])
		}
	}
}

// onSpawnIE handles IE 0x0a (ORIG 0x8791c0 0x0a branch): fixed header
// [eid u32][typ u16][x u32][y u32][z u32][yaw i8 @0x12], len>=0x15; skip
// when eid==ownEID; emit spawn + tagged monster fields when the blob after
// 0x15 parses and mhp>0.
func (s *Session) onSpawnIE(data []byte) {
	if len(data) < 0x15 {
		return
	}
	eid := binary.LittleEndian.Uint32(data[0:4])
	typ := binary.LittleEndian.Uint16(data[4:6])
	x := math.Float32frombits(binary.LittleEndian.Uint32(data[6:10]))
	y := math.Float32frombits(binary.LittleEndian.Uint32(data[10:14]))
	z := math.Float32frombits(binary.LittleEndian.Uint32(data[14:18]))
	yawB := int8(data[0x12])
	s.mu.Lock()
	own := s.ownEID
	s.mu.Unlock()
	if eid == own {
		return
	}
	yaw := float64(yawB) * 0.0078125 * math.Pi
	ev := Event{"a": "spawn", "eid": float64(eid), "typ": int(typ),
		"x": float64(x), "y": float64(y), "z": float64(z), "yaw": yaw}
	if len(data) > 0x15 {
		s.mu.Lock()
		s.monEIDs[eid] = true
		s.mu.Unlock()
		m := parseMonsterTagged(data[0x15:])
		if m.OK && m.MHP > 0 {
			s.mu.Lock()
			s.monEIDs[eid] = true
			s.mu.Unlock()
			ev["lv"] = m.Lv
			ev["hp"] = m.HP
			ev["mhp"] = m.MHP
			ev["sp"] = m.SP
			ev["msp"] = m.MSP
			ev["charType"] = m.CharType
			ev["proto"] = m.Proto
			ev["alive"] = m.Alive
			if m.Name != "" {
				ev["name"] = m.Name
			}
		}
	}
	s.emit(ev)
}

// onMoveIE handles IE 0x0b (len>=0x10: [eid u32][x u32][y u32][z u32]) and
// 0x33 (len>=0x1c: adds [? u32 @0x10][yaw u32 @0x18]). Sanity gates
// recovered from ORIG: |x|,|z| <= 100000 (f64 widen), all-zero position
// dropped, eid==ownEID dropped.
func (s *Session) onMoveIE(data []byte, withYaw bool) {
	need := 0x10
	if withYaw {
		need = 0x1c
	}
	if len(data) < need {
		return
	}
	eid := binary.LittleEndian.Uint32(data[0:4])
	xb := binary.LittleEndian.Uint32(data[4:8])
	yb := binary.LittleEndian.Uint32(data[8:12])
	zb := binary.LittleEndian.Uint32(data[12:16])
	x := math.Float64frombits(uint64(xb))
	y := math.Float64frombits(uint64(yb))
	z := math.Float64frombits(uint64(zb))
	_ = y
	s.mu.Lock()
	own := s.ownEID
	s.mu.Unlock()
	if eid == own {
		return
	}
	if math.Abs(x) > 100000 || math.Abs(z) > 100000 {
		return
	}
	if xb == 0 && yb == 0 && zb == 0 {
		return
	}
	ev := Event{"a": "move", "eid": float64(eid),
		"x": math.Float32frombits(xb), "y": math.Float32frombits(yb), "z": math.Float32frombits(zb)}
	if withYaw && len(data) >= 0x1c {
		yawBits := binary.LittleEndian.Uint32(data[0x18:0x1c])
		ev["yaw"] = math.Float64frombits(uint64(yawBits))
	}
	s.emit(ev)
}

// onMove34IE handles IE 0x34 (len>=0x18: [eid u32][? @4][? @8][x u32@0xc]
// [y u32@0x10][z u32@0x14]).
func (s *Session) onMove34IE(data []byte) {
	if len(data) < 0x18 {
		return
	}
	eid := binary.LittleEndian.Uint32(data[0:4])
	xb := binary.LittleEndian.Uint32(data[0xc:0x10])
	yb := binary.LittleEndian.Uint32(data[0x10:0x14])
	zb := binary.LittleEndian.Uint32(data[0x14:0x18])
	x := math.Float64frombits(uint64(xb))
	z := math.Float64frombits(uint64(zb))
	_ = yb
	s.mu.Lock()
	own := s.ownEID
	s.mu.Unlock()
	if eid == own {
		return
	}
	if math.Abs(x) > 100000 || math.Abs(z) > 100000 {
		return
	}
	s.emit(Event{"a": "move", "eid": float64(eid),
		"x": math.Float32frombits(xb), "y": math.Float32frombits(yb), "z": math.Float32frombits(zb)})
}

// onChatIE (ORIG 0x8783a0): len>=5; sender eid = LE32(data[0:4]); channel
// name from the recovered map 0x99系统/0x9e地区/0xa0GM/0xa3世界/0xa4当前/
// 0xa5门派; text = DecodeGBK(data[4:]) trimmed (ToValidUTF8+TrimSpace in
// ORIG); empty text drops. Emit {"a":"chat","eid":float64,"ch","speaker",
// "text"}.
func (s *Session) onChatIE(ieID byte, data []byte) {
	if len(data) < 5 {
		return
	}
	eid := binary.LittleEndian.Uint32(data[0:4])
	ch := map[byte]string{
		0x99: "系统",
		0x9e: "地区",
		0xa0: "GM",
		0xa3: "世界",
		0xa4: "当前",
		0xa5: "门派",
	}[ieID]
	text := strings.TrimSpace(textenc.DecodeGBK(data[4:]))
	if text == "" {
		return
	}
	speaker := ""
	s.emit(Event{"a": "chat", "eid": float64(eid), "ch": ch, "speaker": speaker, "text": text})
}

// onPropPacket (ORIG 0x87ca60): data = [eid u32][op u8? no — op is the IE
// id&0x3f passed in][body]. Body layout per op:
//
//	1  hp u8 @4        (self: {"a":"self","lv":hp}; other: entprop+eid)
//	3  mhp u32 @4      (self: mhp; other: entprop eid mhp, needs len>=8)
//	4  msp u32 @4      (self: msp; other: entprop eid msp, needs len>=8)
//	0x13 name: [len u8 @4][GBK], self sets ownName + emits self/name
//	0x15 entalive: alive u8 @4 (monEIDs gate in ORIG)
//	0x16 entprop hp u32 @4 (len==8)
//	0x23 alive u8 @4 (self) / entalive+eid (other)
//	0x25 hp u32 @4 self / entprop (len>=8)
//	0x26 sp u32 @4 self only
func (s *Session) onPropPacket(op byte, data []byte) {
	if len(data) < 4 {
		return
	}
	eid := binary.LittleEndian.Uint32(data[0:4])
	body := data[4:]
	s.mu.Lock()
	own := s.ownEID
	isMon := s.monEIDs[eid]
	s.mu.Unlock()
	self := eid == own

	switch op {
	case 0x01:
		if len(body) < 1 {
			return
		}
		hp := int(body[0])
		if self {
			s.emit(Event{"a": "self", "lv": hp})
		} else {
			s.emit(Event{"a": "entprop", "eid": float64(eid), "lv": hp})
		}
	case 0x03:
		if self {
			if len(body) < 4 {
				return
			}
			s.emit(Event{"a": "self", "mhp": int(binary.LittleEndian.Uint32(body[:4]))})
		} else {
			if len(body) < 4 {
				return
			}
			s.emit(Event{"a": "entprop", "eid": float64(eid), "mhp": int(binary.LittleEndian.Uint32(body[:4]))})
		}
	case 0x04:
		if self {
			if len(body) < 4 {
				return
			}
			s.emit(Event{"a": "self", "msp": int(binary.LittleEndian.Uint32(body[:4]))})
		} else {
			if len(body) < 4 {
				return
			}
			s.emit(Event{"a": "entprop", "eid": float64(eid), "msp": int(binary.LittleEndian.Uint32(body[:4]))})
		}
	case 0x13:
		if len(body) < 1 {
			return
		}
		n := int(body[0])
		if n+1 > len(body) {
			return
		}
		name := textenc.DecodeGBK(body[1 : 1+n])
		if !self {
			s.emit(Event{"a": "entprop", "eid": float64(eid), "name": name})
			return
		}
		s.mu.Lock()
		s.ownName = name
		s.mu.Unlock()
		s.emit(Event{"a": "self", "name": name})
	case 0x15:
		if len(body) < 1 {
			return
		}
		if !isMon {
			return
		}
		s.emit(Event{"a": "entalive", "eid": float64(eid), "vx": int(body[0])})
	case 0x16:
		if len(body) < 4 {
			return
		}
		s.emit(Event{"a": "entprop", "eid": float64(eid), "hp": int(binary.LittleEndian.Uint32(body[:4]))})
	case 0x23:
		if len(body) < 1 {
			return
		}
		if self {
			s.emit(Event{"a": "alive", "vx": int(body[0])})
		} else {
			s.emit(Event{"a": "entalive", "eid": float64(eid), "vx": int(body[0])})
		}
	case 0x25:
		if len(body) < 4 {
			return
		}
		hp := int(binary.LittleEndian.Uint32(body[:4]))
		if self {
			s.emit(Event{"a": "self", "hp": hp})
		} else {
			s.emit(Event{"a": "entprop", "eid": float64(eid), "hp": hp})
		}
	case 0x26:
		if len(body) < 4 {
			return
		}
		if !self {
			return
		}
		s.emit(Event{"a": "self", "sp": int(binary.LittleEndian.Uint32(body[:4]))})
	}
}

// emitCharList (ORIG 0x878c40): snapshot s.chars under mu into
// []map{name,school,sex,level,birth}, then emit
// {"a":"charlist","chars":[...],"canCreate":s.canCreate}.
func (s *Session) emitCharList() {
	s.mu.Lock()
	chars := make([]map[string]any, 0, len(s.chars))
	for _, c := range s.chars {
		chars = append(chars, map[string]any{
			"name":   c.Name,
			"school": c.School,
			"sex":    c.Sex,
			"level":  c.Level,
			"birth":  c.Birth,
		})
	}
	canCreate := s.canCreate
	s.mu.Unlock()
	s.emit(Event{"a": "charlist", "chars": chars, "canCreate": canCreate})
}

// SendAccountLogin (ORIG 0x876eb4): digest = pwdDigestHex(pwd); payload =
// accountLoginPayload(account, digest); kind 0xC0 (0xffffffc0 truncated);
// sent to the base app.
func (s *Session) SendAccountLogin() error {
	dig := pwdDigestHex(s.pwd)
	payload := accountLoginPayload(s.account, dig)
	seq := s.nextSeq()
	pkt := channelPacket(0xC0, s.channelKey(), payload, seq)
	return s.sendToAddr(s.baseAddr(), pkt)
}

// SendSelect (ORIG 0x877895): kind 0xC3 (0xffffff8d... recovered call
// constant), payload = [nameLen u8][GBK name].
func (s *Session) SendSelect(name string) error {
	nb, err := textenc.EncodeGBK(name)
	if err != nil {
		nb = []byte(name)
	}
	body := make([]byte, 0, len(nb)+1)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	seq := s.nextSeq()
	pkt := channelPacket(0xC3, s.channelKey(), body, seq)
	return s.sendToAddr(s.baseAddr(), pkt)
}

// SendCreate (ORIG 0x877500): payload = [sex u8][school u8][0x09?]...
// recovered layout: [nameLen u8][GBK name capped][sex][school] with total
// cap gbklen+0xa; sex normalized to 0/1, school capped.
func (s *Session) SendCreate(name string, school, sex int) error {
	nb, err := textenc.EncodeGBK(name)
	if err != nil {
		nb = []byte(name)
	}
	if school > 2 {
		school = 1
	}
	if sex != 0 && sex != 1 {
		sex = 0
	}
	body := make([]byte, 0, len(nb)+0xa)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	body = append(body, byte(sex), byte(school))
	seq := s.nextSeq()
	// ORIG 0x877500: channelPacket(0xffffffc2 → kind byte 0xC2).
	pkt := channelPacket(0xC2, s.channelKey(), body, seq)
	return s.sendToAddr(s.baseAddr(), pkt)
}

// SendMove (ORIG 0x8778c0): requires isInWorld; stores lastPose/lastYaw/
// poseTick++ under mu; 29B payload
// [0x03][ownEID u32][00 00 00 00][x f32][y f32][z f32][yaw i8|0<<24]
// [poseTick u32]; channelPacket kind 0x98 (0x198 wire: kind byte 0x98 +
// payLen region), sent to the base app.
func (s *Session) SendMove(x, y, z, yaw float64) error {
	if !s.isInWorld() {
		return nil
	}
	key := s.channelKey()
	s.mu.Lock()
	s.lastPose = [3]float64{x, y, z}
	s.lastYaw = yaw
	s.poseTick++
	own := s.ownEID
	tick := s.poseTick
	s.mu.Unlock()
	yawB := protocol.AngleToInt8(math.Float64bits(yaw))
	// ORIG 0x8778c0 builds the frame inline (NOT via channelPacket):
	// [98 01][key u32 LE][payload 29B][seq u32 LE] = 39B total.
	// payload = [03][ownEID u32][00*4][x f32][y f32][z f32]
	//           [yaw i8][00][00][flag=0][poseTick u32]
	body := make([]byte, 29)
	body[0] = 0x03
	binary.LittleEndian.PutUint32(body[1:5], own)
	// body[5:9] stays zero (ORIG *(u32*)(v1-0x38)=0)
	binary.LittleEndian.PutUint32(body[9:13], math.Float32bits(float32(x)))
	binary.LittleEndian.PutUint32(body[13:17], math.Float32bits(float32(y)))
	binary.LittleEndian.PutUint32(body[17:21], math.Float32bits(float32(z)))
	body[21] = byte(yawB)
	body[22] = 0
	body[23] = 0
	body[24] = 0 // flag byte (ORIG rbx arg << 24)
	binary.LittleEndian.PutUint32(body[25:29], tick)
	seq := s.nextSeq()
	pkt := make([]byte, 0, 39)
	pkt = append(pkt, 0x98, 0x01)
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], key)
	pkt = append(pkt, k[:]...)
	pkt = append(pkt, body...)
	var q [4]byte
	binary.LittleEndian.PutUint32(q[:], seq)
	pkt = append(pkt, q[:]...)
	return s.sendToAddr(s.baseAddr(), pkt)
}

// SendAttack (ORIG 0x877f1a): requires isInWorld; 8B payload
// [00 00 00 00][targetEID u32]; kind 0x82 (0xffffff82 truncated).
func (s *Session) SendAttack(targetEID uint32) error {
	if !s.isInWorld() {
		return nil
	}
	body := make([]byte, 8)
	binary.LittleEndian.PutUint32(body[4:8], targetEID)
	seq := s.nextSeq()
	pkt := channelPacket(0x82, s.channelKey(), body, seq)
	return s.sendToAddr(s.baseAddr(), pkt)
}

// SendChat (ORIG 0x878aaf): GBK text capped at 0xc8; payload
// [00 00 00 00][len u8][gbk text]; kind 0x8c (0xffffff8c truncated).
func (s *Session) SendChat(text string) error {
	nb, err := textenc.EncodeGBK(text)
	if err != nil {
		nb = []byte(text)
	}
	if len(nb) > 0xc8 {
		nb = nb[:0xc8]
	}
	body := make([]byte, 0, len(nb)+5)
	body = append(body, 0, 0, 0, 0, byte(len(nb)))
	body = append(body, nb...)
	seq := s.nextSeq()
	pkt := channelPacket(0x8c, s.channelKey(), body, seq)
	return s.sendToAddr(s.baseAddr(), pkt)
}

// SendAvatarUpdate (ORIG 0x877e4a): requires isInWorld; refNum++ under mu;
// inline 31B frame [98 01][key LE][02][20B pose block][seq LE] where the
// pose block = lastPose f32×3 + lastYaw f64 (ORIG memmove 0x14 from the
// session pose area, prefix byte 0x02).
func (s *Session) SendAvatarUpdate() error {
	if !s.isInWorld() {
		return nil
	}
	key := s.channelKey()
	s.mu.Lock()
	s.refNum++
	pose := s.lastPose
	yaw := s.lastYaw
	s.mu.Unlock()
	block := make([]byte, 20)
	binary.LittleEndian.PutUint32(block[0:4], math.Float32bits(float32(pose[0])))
	binary.LittleEndian.PutUint32(block[4:8], math.Float32bits(float32(pose[1])))
	binary.LittleEndian.PutUint32(block[8:12], math.Float32bits(float32(pose[2])))
	binary.LittleEndian.PutUint64(block[12:20], math.Float64bits(yaw))
	payload := append([]byte{0x02}, block...)
	seq := s.nextSeq()
	pkt := make([]byte, 0, 31)
	pkt = append(pkt, 0x98, 0x01)
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], key)
	pkt = append(pkt, k[:]...)
	pkt = append(pkt, payload...)
	var q [4]byte
	binary.LittleEndian.PutUint32(q[:], seq)
	pkt = append(pkt, q[:]...)
	return s.sendToAddr(s.baseAddr(), pkt)
}

// SendRelive (ORIG 0x8780c0): 6B payload [ownEID u32][81 01]; kind 0xbd
// (0xffffffbd truncated).
func (s *Session) SendRelive() error {
	s.mu.Lock()
	own := s.ownEID
	s.mu.Unlock()
	body := make([]byte, 6)
	binary.LittleEndian.PutUint32(body[0:4], own)
	body[4] = 0x81
	body[5] = 0x01
	seq := s.nextSeq()
	pkt := channelPacket(0xbd, s.channelKey(), body, seq)
	return s.sendToAddr(s.baseAddr(), pkt)
}

// SendGoToHell (ORIG 0x878222): 5B payload [ownEID u32][0x7d]; kind 0xbd.
func (s *Session) SendGoToHell(space uint32) error {
	s.mu.Lock()
	own := s.ownEID
	s.mu.Unlock()
	body := make([]byte, 5)
	binary.LittleEndian.PutUint32(body[0:4], own)
	body[4] = 0x7d
	seq := s.nextSeq()
	pkt := channelPacket(0xbd, s.channelKey(), body, seq)
	return s.sendToAddr(s.baseAddr(), pkt)
}
