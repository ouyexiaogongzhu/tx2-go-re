package server

import (
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"log"
	"math"
	"math/rand"
	"net"
	"net/http"
	"os"
	"path/filepath"
	"sort"
	"strconv"
	"strings"
	"sync"
	"sync/atomic"
	"time"
	"tx2/internal/aoi"
	"tx2/internal/blackbox"
	"tx2/internal/npcdata"

	"tx2/internal/cellmap"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/itemdata"
	"tx2/internal/logg"
	"tx2/internal/obs"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
	"tx2/internal/textenc"
)

var _ = binary.LittleEndian
var _ = hex.EncodeToString
var _ = rand.Float64
var _ = cellmap.Layout{}
var _ = cluster.ChatFwd{}
var _ = store.InvSlot{}
var _ = json.Marshal
var _ = filepath.Join
var _ = strconv.Itoa
var _ = sync.Mutex{}
var _ = math.Round

var slog = log.New(os.Stderr, "[server] ", log.LstdFlags|log.Lmicroseconds)

var goIDCounter atomic.Int64

func goID() int64 { return goIDCounter.Add(1) }

func sessTag(sess *session.Session) string {
	if sess == nil {
		return "-"
	}
	return sess.Tag
}

// New constructs the game server. sig-inferred: (store, logger).
// ORIG entity-eid bands (Task F, origF 697-frame decode): account=*** first
// player=2 (0006 frames); monsters wire fam 0x11 local 7252..22245, NPCs fam
// 0x21/0x20/0x30/0x40 local 1..4011. The Go world map keys entries by bare
// (space,eid), so bands keep players (playerEidSeq 2..4095), NPCs
// (avatarIDAlloc 4096..) and monsters/props/boats (nextGeoEntry 8192..)
// disjoint — no more player eid=2 vs NPC/monster collisions.
const (
	npcEidBase = 4096 // NPC band start; players own 2..4095
	geoEidBase = 8192 // monsters/world-props/boats/daks/quests band start
)

func New(st *store.Store, lg *logg.Logger) *Server {
	if lg == nil {
		lg = &logg.Logger{}
	}
	s := &Server{
		Log:                   lg,
		Store:                 st,
		actCodeLogFile:        config.EnvStr("TW2_ACTCODE_LOG", "actcodes.log"),
		sessions:              map[string]*session.Session{},
		recvClock:             recvClockT{m: map[string]int64{}},
		teamVitalFP:           map[string]teamVitalStamp{},
		friendPend:            map[string]map[string]friendAsk{},
		friendTPWaits:         map[uint32]*friendTPWait{},
		ownSpaces:             []uint32{1},
		cellLayouts:           map[uint32]cellmap.Layout{},
		grid:                  &playerGrid{},
		trades:                map[int32]*tradeSession{},
		world:                 map[string]*aoiEntry{},
		npcSpawned:            map[uint32]bool{},
		consigns:              map[string][]protocol.ConsignItemRec{},
		npcSeen:               map[string]map[int32]int32{},
		npcAliases:            map[int32]int{},
		npcAliasSpace:         map[int32]uint32{},
		npcAliasRefs:          map[int32]int{},
		npcAliasDist:          map[int32]float64{},
		npcRepush:             map[string]*npcRepushState{},
		stoneSeen:             map[string]map[int32]int32{},
		dakSeen:               map[string]map[int32]int32{},
		boatSeen:              map[string]map[int32]int32{},
		avatarIDsInUse:        map[int]bool{},
		avatarEIDSeen:         map[int]bool{},
		bots:                  map[string]*botRec{},
		ieCounts:              map[uint8]int{},
		routineCount:          map[string]int{},
		unknownIeLogAt:        map[string]time.Time{},
		unknownIeCount:        map[uint8]int{},
		unknownIeVariants:     map[string]*variantRec{},
		unknownIeVariantsByID: map[uint8]int{},
		unknownIeLastAt:       map[uint8]time.Time{},
		moveVariants:          map[uint8]int{},
		avup:                  map[string][3]float64{},
		tickStats:             tickStats{m: map[string]*tickStatCell{}, every: map[string]time.Duration{}},
		diagStat:              diagState{prev: map[string]int64{}},
		quitTimeout:           10 * time.Second,
		stopCh:                make(chan struct{}),
		geoEntry:              geoEntryTracker{bySpace: map[int32]uint32{}, seq: geoEidBase - 1},
		leaveWatch:            &leaveWatchState{},
		leaveScan:             &leaveScanState{},
		team:                  teamMirror{idx: map[string]int{}},
		avatarWireHigh:        0x10000,
	}
	// obs-l2: session epochs mint here even with facts off (log-only ids).
	s.tracker = obs.NewTracker()
	// frame-fields: TW2_FRAMELOG=1 splits the per-frame trace into a
	// dedicated frame log (default file framelog.log next to the other
	// run artifacts); nil keeps the byte-identical legacy main-log form.
	if frameLogOn {
		frameLogFile := os.Getenv("TW2_FRAMELOG_FILE")
		if frameLogFile == "" {
			frameLogFile = "framelog.log"
		}
		// obs-l1: the frame log is its own logger — echo follows
		// TW2_FRAMELOG_ECHO only, never TW2_LOG_ECHO.
		s.frameLog = logg.NewFrame(frameLogFile)
	}
	s.bootAgg = map[string]*bootCell{}
	// portal knobs (decompile-verified portalCheck/portalGo gating).
	s.portalTrigOn = config.EnvBool("TW2_PORTAL_TRIGGER", false)
	s.portalGapMS = config.EnvInt("TW2_PORTAL_GAP_MS", 3000)
	s.portals = map[uint32][]PortalDef{}
	// G12: per-zone gate processes (cluster supervisor zone-N spawn) own
	// their zone's space via TW2_ZONE_SPACE instead of the hardcoded [1].
	if zsp := config.EnvInt("TW2_ZONE_SPACE", 0); zsp > 0 {
		s.ownSpaces = []uint32{uint32(zsp)}
	}
	s.grid.s = s
	s.grid.byEID = map[uint32]*aoiEntry{}
	s.grid.spc = map[uint32]uint32{}
	s.grid.keep = map[uint32]*gridKeep{}
	s.grid.ghost = map[uint32]map[uint32]bool{}
	s.team.idx = map[string]int{}
	return s
}

// Start boots UDP listeners, HTTP/GM consoles and the ticker.
func (s *Server) Start() {
	s.bootAt = time.Now()
	// obs-l1: stamp the wire-gate mode onto frame prefix lines.
	if protocol.DefaultGate().Enabled() {
		s.wireMode = "gate"
	} else {
		s.wireMode = "off"
	}
	slog.Printf("Start: booting (store=%p)", s.Store)
	if config.EnvBool("TW2_UDP", true) {
		s.startUDP()
	}
	s.startHTTP()
	s.startGM()
	s.loadAoiRadius()
	LoadRateMul() // G10: data/rate_mul.xml exp/atk/hp/dodge/cha_atk multipliers
	s.startTicker()
	if config.EnvBool("TW2_DIAG", false) {
		s.startDiagTimer() // R351: was dead code (no caller); gated so default runs are untouched
	}
	s.StartActCodes()
	s.ZwordPortWiring() // G6/G7/G8/G9/G12: world clock, actcode gate, world props, zone roster, GM extras
	s.loadNPCsOnce()
	s.loadSpawnedOnce()
	s.loadNavGrid() // G3: terrain navgrid walkability from data/nav/*.navg
	// obs-l1: the boot window closes here — high-frequency init events
	// switch from aggregation back to per-line and the counts flush as
	// one line each.
	s.muBoot.Lock()
	s.booted = true
	s.muBoot.Unlock()
	s.flushBootAgg()
	slog.Printf("Start: done, spaces=%v", s.ownSpaces)
}

func (s *Server) startUDP() {
	mk := func(name string) *net.UDPConn {
		addr := config.EnvStr("TW2_"+name+"_ADDR", "0.0.0.0:0")
		ua, err := net.ResolveUDPAddr("udp", addr)
		if err != nil {
			s.logBindFail(name, addr, err)
			return nil
		}
		c, err := net.ListenUDP("udp", ua)
		if err != nil {
			s.logBindFail(name, addr, err)
			return nil
		}
		s.logBindOK(name, c)
		return c
	}
	loginAddr := config.EnvStr("TW2_LOGIN_ADDR", "0.0.0.0:0")
	baseAddr := config.EnvStr("TW2_BASE_ADDR", "0.0.0.0:0")
	// task5c: when login and base resolve to the same ip:port (the map case —
	// cluster.ini [env] exports the gate's 32200/32201 to every child), bind
	// ONE socket and serve both channels from it instead of dying with
	// EADDRINUSE on the second bind.
	if loginAddr == baseAddr && loginAddr != "0.0.0.0:0" && baseAddr != "0.0.0.0:0" {
		c := mk("BASE")
		s.baseSock = c
		s.loginSock = c
		if c != nil {
			s.wg.Add(1)
			go func() { defer s.wg.Done(); s.readLoopShared(c) }()
		}
		return
	}
	s.loginSock = mk("LOGIN")
	s.baseSock = mk("BASE")
	if s.loginSock != nil {
		s.wg.Add(1)
		go func() { defer s.wg.Done(); s.readLoop(s.loginSock, "login") }()
	}
	if s.baseSock != nil {
		s.wg.Add(1)
		go func() { defer s.wg.Done(); s.readLoop(s.baseSock, "base") }()
	}
}

// logBindOK logs a successful UDP bind with fd/interface/port (task5c: the
// old code only slog'd to stderr, which the supervisor pipes away, so a map
// that failed to bind looked "ready" in its log while ss showed no socket).
func (s *Server) logBindOK(name string, c *net.UDPConn) {
	fd := -1
	if sc, err := c.SyscallConn(); err == nil {
		_ = sc.Control(func(f uintptr) { fd = int(f) })
	}
	ifName := "-"
	if ipStr, _, err := net.SplitHostPort(c.LocalAddr().String()); err == nil {
		want := net.ParseIP(ipStr)
		if ifaces, err := net.Interfaces(); err == nil {
			for i := range ifaces {
				addrs, err := ifaces[i].Addrs()
				if err != nil {
					continue
				}
				for _, a := range addrs {
					if ipNet, ok := a.(*net.IPNet); ok && want != nil && ipNet.IP.Equal(want) {
						ifName = ifaces[i].Name
						break
					}
				}
				if ifName != "-" {
					break
				}
			}
		}
	}
	msg := fmt.Sprintf("UDP %s bound fd=%d iface=%s addr=%s", name, fd, ifName, c.LocalAddr())
	s.Log.Infof("%s", msg)
	slog.Printf("%s", msg)
}

// logBindFail logs a failed UDP bind at ERROR level into the service log so
// it survives the stderr pipe (task5c: silent bind failures were the map
// "ready port=32301 but ss shows nothing" bug).
func (s *Server) logBindFail(name, addr string, err error) {
	msg := fmt.Sprintf("UDP %s bind FAILED addr=%s: %v", name, addr, err)
	s.Log.Errorf("%s", msg)
	slog.Printf("%s", msg)
}

// UDPAddrs returns the bound local addresses by channel ("login"/"base");
// empty string when that channel has no socket.
func (s *Server) UDPAddrs() (login, base string) {
	if s.loginSock != nil {
		login = s.loginSock.LocalAddr().String()
	}
	if s.baseSock != nil {
		base = s.baseSock.LocalAddr().String()
	}
	return
}

// readLoopShared serves one socket bound for both the login and baseapp
// channels (map mode: single space port). Packets are dispatched by size/
// shape heuristics matching the wire: 163B 0xa1-prefixed frames are login,
// everything else is baseapp.
func (s *Server) readLoopShared(c *net.UDPConn) {
	buf := make([]byte, 65535)
	for {
		select {
		case <-s.stopCh:
			return
		default:
		}
		n, peer, err := c.ReadFromUDP(buf)
		if err != nil {
			if isClosedErr(err) {
				return
			}
			slog.Printf("readLoopShared: %v", err)
			continue
		}
		pkt := make([]byte, n)
		copy(pkt, buf[:n])
		which := "base"
		if n >= 4 && pkt[0] == 0xa1 && pkt[2] == 0x00 && pkt[3] == 0x93 {
			which = "login"
		}
		s.handleDatagram(which, peer, pkt)
	}
}

func (s *Server) readLoop(c *net.UDPConn, which string) {
	buf := make([]byte, 65535)
	for {
		select {
		case <-s.stopCh:
			return
		default:
		}
		n, peer, err := c.ReadFromUDP(buf)
		if err != nil {
			if isClosedErr(err) {
				return
			}
			slog.Printf("readLoop %s: %v", which, err)
			continue
		}
		pkt := make([]byte, n)
		copy(pkt, buf[:n])
		s.handleDatagram(which, peer, pkt)
	}
}

func (s *Server) handleDatagram(which string, peer *net.UDPAddr, pkt []byte) {
	key := peer.String()
	s.mu.Lock()
	sess := s.sessions[key]
	if sess == nil {
		// loopback-session-merge: 真機 tw2.exe 與 gate 同機時，a1 走
		// 127.0.0.1 而後續 base 包源址是本機 LAN IP（同一 wildcard socket
		// 發往不同目標位址）→ 兩個 key 兩條 session，登入狀態（Account/
		// RequestID）留在 login session、tunnel session 是空的 ⇒ baseapp
		// login account=""、charlist 永不發出、客戶端卡登入界面。
		// 合併規則：同 port + 一端 loopback 一端本機位址 → 視為同一 client。
		if alias := findAliasSessionLocked(s.sessions, peer); alias != nil {
			prevTag := alias.Tag
			sess = alias
			s.sessions[key] = sess
			sess.Tag = key
			sess.LoginPeer = peer
			s.Log.Infof("會話合併 tag=%s ← login peer=%s (loopback alias)", key, prevTag)
		}
	}
	if sess == nil {
		sess = &session.Session{
			Log: s.Log, LoginPeer: peer, CreatedAt: time.Now(), Tag: key,
			DPSentAt: map[int]time.Time{}, RequestID: 1,
			// task5-D: ORIGINAL session magic (session--New.c decompile
			// v14[6]=0x52e5520251e55101 -> LoginSessionKey=***
			// golden frames.hex #000 a4ff [19:23]=0x51e55101). The go-re
			// counter (len(s.sessions)+1) made the field run-dependent.
			LoginSessionKey: 0x51e55101,
		}
		s.sessions[key] = sess
		if s.tracker != nil { // obs-l2: session epoch for fact correlation
			_, sess.ObsEpoch = s.tracker.BeginSession(key)
		}
		// task5c: 原版 gate.log 會話建立日誌（含 requestID 供 gate↔map 關聯）。
		s.Log.Infof("建立會話 tag=%s peer=%s loginKey=%d", sess.Tag, peer, sess.LoginSessionKey)
	}
	s.mu.Unlock()
	sess.LastSeen = time.Now()
	s.noteRecv(key)
	// lane #92 rx-hex-log: op 級收包觀測（B88 真機取證前置基建）。
	// handleDatagram 是 readLoop/readLoopShared 的唯一匯聚點 → 不漏包
	// 不重計；純日誌，去重見 rx_oplog.go。
	s.logRxOp(peer, pkt)
	dup := s.rxFrameAccount(sess, pkt)
	if s.Log.HexEnabled() || s.frameLog != nil {
		// D15: go.exe-style semantic receive log (title + 收包原文 hex block).
		// frame-fields: per-connection n/dup bookkeeping + field prefix;
		// under TW2_FRAMELOG=1 the trace goes to the dedicated frame log.
		whichCN := which
		if whichCN == "base" {
			whichCN = "BaseApp"
		} else if whichCN == "login" {
			whichCN = "Login"
		}
		s.emitRxFrame(sess, whichCN, peer.String(), pkt, dup)
	}
	if which == "base" && sess.BasePeer == nil {
		// task9: first baseapp packet from a peer binds the reply address so
		// rawSend can deliver (claimSessionForBaseAppLocked had no caller).
		sess.BasePeer = peer
		// task5c: 原版「隧道建立」日誌 — baseapp channel bound.
		s.Log.Infof("隧道建立 tag=%s base=%s loginKey=%d", sess.Tag, peer, sess.LoginSessionKey)
	}
	if which == "login" {
		// ORIG live (2026-12-18 VM capture): the login socket answers ONLY
		// the a1 frame. The client's 6B 040100000001 keepalive draws no
		// reply — go-re used to re-run onLoginPacketLocked on it and emit a
		// duplicate a4ff with reqID=0 (ORIG is silent).
		if len(pkt) >= 1 && pkt[0] == 0xa1 {
			s.onLoginPacket(sess, pkt)
		}
	} else {
		s.onBaseAppPacket(sess, pkt)
	}
}

// Stop shuts everything down.
func (s *Server) Stop() {
	s.stopOnce.Do(func() {
		slog.Printf("Stop: shutting down")
		close(s.stopCh)
		if s.loginSock != nil {
			s.loginSock.Close()
		}
		if s.baseSock != nil {
			s.baseSock.Close()
		}
		if s.httpSrv != nil {
			s.httpSrv.Close()
		}
		if s.gmSrv != nil {
			s.gmSrv.Close()
		}
		if s.frameLog != nil {
			// frame-fields: flush/close the split frame log.
			s.frameLog.Close()
		}
		s.wg.Wait()
		slog.Printf("Stop: done")
	})
}

// WaitForSignal blocks until Stop is invoked elsewhere.
func (s *Server) WaitForSignal() { <-s.stopCh; s.Stop() }

func isClosedErr(err error) bool {
	if err == nil {
		return false
	}
	if opErr, ok := err.(*net.OpError); ok {
		err = opErr.Err
	}
	return strings.Contains(err.Error(), "use of closed network connection")
}

// rawSend writes a packet to the session's base channel. Without a bound
// socket the packet is hex-logged (loopback/testing mode).
//
// 發幀前驗形閘（P3, wire-shape gate）：TX2_WIRE_GATE=observe（預設）只記錄
// 違規不擋；enforce 拒發（丟棄該幀並記 Errorf）；off 跳過。形庫＝
// data/wire/golden_shapes.json＋data/wire/*.json spec（protocol 包）。

// chanWrapB801 — ORIG chanWrap@0x978500（extract/decompiled/
// server--__*Server.chanWrap.c）：把客戶端方法幀改寫成 9c01 通道幀，
// sess 無 key（pseudo sess+0x34==0）時原樣返回；seq 讀 sess+0x58 後自增
// （= B801ChanCtr pre-inc 慣例）、echo 讀 sess+0x60（= B8EchoTail）。
// b8 形 [b8 01][key 槽][msgID][BE16 len][body][a6] 的頭 6B 換成
// [9c 01][sess.ChannelKey]、尾端 a6 u32 被捨棄。golden-1222 下行 40,967 幀
// 全為 9c01 信封、0 個 b8 01（frames.json 逐 byte 對照 f1/bd/b3，
// idx 4683→4685→4687 證 seq 跨 op 共用同一 counter）；live gate log
// 19:35:18.116 b8 直送真機不顯示對白。
func (s *Server) chanWrapB801(sess *session.Session, pkt []byte) []byte {
	if sess.ChannelKey == 0 || len(pkt) < 13 || pkt[0] != 0xb8 || pkt[1] != 0x01 ||
		binary.LittleEndian.Uint32(pkt[2:6]) == 0 {
		// 零槽 b8 不在此封裝：先走 rawSend keystamp（蓋章成 sess key），
		// 再由 rawSend 的 P0 信封族 choke point（crash-491533 round 2）
		// 回呼本函數封裝——keyless session 依既有 rawSend 規則原樣出街
		//（fix/keystamp 行為不變）。
		return pkt
	}
	out := make([]byte, 0, len(pkt)+10)
	out = append(out, 0x9c, 0x01)
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], sess.ChannelKey)
	out = append(out, k[:]...)
	out = append(out, pkt[6:len(pkt)-4]...)
	var sq [4]byte
	binary.LittleEndian.PutUint32(sq[:], sess.B801ChanCtr)
	out = append(out, sq[:]...)
	sess.B801ChanCtr++
	out = append(out, sess.B8EchoTail[:]...)
	out = append(out, 0x01)
	return out
}

func (s *Server) rawSend(sess *session.Session, pkt []byte) {
	if sess == nil || len(pkt) == 0 {
		return
	}
	// 封裝在 keystamp／KEY0 GATE 之前：wire-gate 與 gate log 看的是實際
	// 送出的 bytes；零槽 b8 不封裝，續走既有 keystamp／ghost 規則。
	pkt = s.chanWrapB801(sess, pkt)
	// KEY0 GATE 2026-12-26 (live sid=36145 08:03:48.675): a zero-key
	// envelope from a session that owns a real channel key is never
	// legitimate downlink — golden-1222 down frames carry key=00000000
	// in 0 of 40,967 — and the real-machine ghost push (session key
	// 5bec55ec, frame key 00000000) crashed the client C0000005@0x460CB3
	// ~2s later. Keyless sessions (pre-b801, direct-dispatch tests)
	// legitimately emit key0 clientInterface frames — rawSend counts
	// those (audit_c3r2_signal_test.go) — so the gate only arms once
	// ChannelKey is set.
	// 通道蓋章層 (fix/keystamp，Manager 裁定 2026-12-27「只蓋零槽」)：ORIG 在
	// 通道層蓋 key（server_sync.go:42-57 註記），不靠呼叫端參數。keyed session
	// 的 b8/9c/bc 信封僅在 key 槽 pkt[2..5] 全零時處理：ghost 黑名單
	// （14B op=0x05／18B op=0x0b）丟，其餘蓋 sess.ChannelKey（LE）；非零槽
	// 一律不動（ack 回顯／既有非零 key 行為，三個 golden 依此 PASS）。
	if sess.ChannelKey != 0 && dropKeyZeroEnvelope(pkt) {
		if isGhostBlacklistEnvelope(pkt) {
			s.Log.Infof("key0-drop tag=%s len=%d hex=%x", sessTag(sess), len(pkt), pkt)
			return
		}
		// 只蓋零槽 (Manager 裁定 2026-12-27)：非零 key 槽不動 — ack 回顯
		// 帶的是入帧自身的 key（bc01/9c01/b8 golden 斷言），蓋掉會破 golden。
		// 蓋章要改 bytes，先複製避免污染呼叫端共享 slice；蓋章在
		// CheckOutbound 之前，讓 wire-gate 看的是實際送出的 bytes。
		stamped := make([]byte, len(pkt))
		copy(stamped, pkt)
		binary.LittleEndian.PutUint32(stamped[2:6], sess.ChannelKey)
		pkt = stamped
	}
	if sess.ChannelKey != 0 && len(pkt) >= 13 && pkt[0] == 0xb8 && pkt[1] == 0x01 {
		// P0 信封族 choke point（crash-491533 round 2，Lane 91；87 報告
		// §4）：keystamp 後 keyed session 手上任何殘餘 b8 信封（零槽已蓋章
		// 成真 key）一律封裝成 9c01 通道形——golden-1222 keyed 下行 40,967
		// 幀 100% 9c01、0 條 raw b8；raw b8 直送（0xbd 18B／0xe5·0xe6 21B／
		// 0x0006 34-46B）令客端幀邊界 desync → C0000005@0x491533（session1
		// 10:56:40.8 死 23s 延遲、session2 11:04:18.758 raw leaveAoI burst
		// 即場死）。單一 choke point 覆蓋全族，不必逐個 builder 改。
		pkt = s.chanWrapB801(sess, pkt)
	}
	if sess.ChannelKey != 0 && len(pkt) >= 2 &&
		((pkt[0] == 0xb8 && pkt[1] == 0x01) || (pkt[0] == 0x00 && pkt[1] == 0x0f)) &&
		protocol.GateMode() == protocol.GateEnforce {
		// P1(a)(b) keyed-session 信封 enforce（87 報告 §4 P1）：keyed 下行
		// raw b8（P0 封裝後僅餘 len<13／畸形）與 raw headerless 0x0f00
		//（應為 22B 0x019c/0x000f 通道形；8B raw 屬 keyless phase2/proxy
		// flows）從不合法——enforce 丟棄、observe 只記錄（與形庫閘同模式
		// 語義；形庫無 session 概念，keyed 條件只能在 rawSend 層判）。
		s.Log.Infof("wire-gate enforce(擋=true) keyed raw downlink dropped op=%02x%02x len=%d hex=%x",
			pkt[1], pkt[0], len(pkt), pkt)
		return
	}
	if viols, mode := protocol.CheckOutbound(pkt); len(viols) > 0 {
		s.wgCountFamily(viols) // lane obs2 P2 家族計數
		s.Log.Infof("wire-gate %s(擋=%v) len=%d hex=%x %s",
			mode, mode == protocol.GateEnforce, len(pkt), pkt,
			protocol.FormatViolations(viols))
		if mode == protocol.GateEnforce {
			return
		}
	}
	sess.AvatarUpdates++
	dst := "-"
	if s.baseSock != nil && sess.BasePeer != nil {
		dst = sess.BasePeer.String()
		s.baseSock.WriteToUDP(pkt, sess.BasePeer)
	} else if s.loginSock != nil && sess.LoginPeer != nil {
		// task9: monolith/in-process fallback — before the baseapp channel is
		// bound, replies go back on the socket the login request arrived on.
		dst = sess.LoginPeer.String()
		s.loginSock.WriteToUDP(pkt, sess.LoginPeer)
	} else {
		// 無主客户端包：no socket and no bound peer — the packet goes nowhere.
		// Original gate.log rejects ownerless packets with the exact hex.
		s.Log.Errorf("無主客户端包 dropped tag=%s len=%d hex=%x", sessTag(sess), len(pkt), pkt)
		slog.Printf("send %s %d bytes hex=%x", sess.Tag, len(pkt), pkt)
		return
	}
	dup := s.txFrameAccount(sess, pkt)
	if s.Log.HexEnabled() || s.frameLog != nil {
		// D15: go.exe-style semantic send log (title + (NB) + hex block).
		// Pure logging — the wire bytes were already written above.
		// frame-fields: per-connection n/dup bookkeeping + field prefix;
		// under TW2_FRAMELOG=1 the trace goes to the dedicated frame log.
		s.emitTxFrame(sess, dst, pkt, dup)
	}
}

func (s *Server) rawSendQuiet(sess *session.Session, pkt []byte) { s.rawSend(sess, pkt) }

// sessKeyOf — b8-frame key-slot value for sess: the session channel key, or
// 0 when nil/keyless (rawSend keystamp stamps zero slots per viewer; a
// non-zero wrong slot was the key0-audit §4-G gate blind spot).
func sessKeyOf(sess *session.Session) uint64 {
	if sess == nil {
		return 0
	}
	return uint64(sess.ChannelKey)
}

// dropKeyZeroEnvelope reports whether pkt is a key0 reliable-channel
// envelope ([b8|9c|bc] 01 with the key slot pkt[2..5] all zero). Kept as
// the pure predicate (TestDropKeyZeroEnvelope pins it); rawSend stamps
// those slots instead of dropping (fix/keystamp「只蓋零槽」), except the
// ghost blacklist below.
func dropKeyZeroEnvelope(pkt []byte) bool {
	return len(pkt) >= 6 && pkt[1] == 0x01 &&
		(pkt[0] == 0xb8 || pkt[0] == 0x9c || pkt[0] == 0xbc) &&
		pkt[2] == 0 && pkt[3] == 0 && pkt[4] == 0 && pkt[5] == 0
}

// isGhostBlacklistEnvelope reports the ghost-IE split's synthetic pushes
// (14B op=0x05 sid=36145 framelog n=1449; 18B op=0x0b sid=57190 n=1449):
// the client dies parsing them (C0000005@0x460CB3), so these stay dropped
// even though other zero-key envelopes are channel-stamped (fix/keystamp).
func isGhostBlacklistEnvelope(pkt []byte) bool {
	return (len(pkt) == 14 && pkt[6] == 0x05) || (len(pkt) == 18 && pkt[6] == 0x0b)
}

// sendClientInterface wraps a body in the client-interface envelope
// (A4 ordered envelope, pk-e60ec2d5).
func (s *Server) sendClientInterface(sess *session.Session, msgID uint32, body []byte) {
	s.rawSend(sess, protocol.BuildClientInterface(msgID, body, len(body), len(body), 0, 0))
}

func (s *Server) sendClientInterfaceFixed(sess *session.Session, msgID uint32, body []byte) {
	s.rawSend(sess, protocol.BuildClientInterfaceFixed(msgID, body, len(body), len(body), 0, 0))
}

// sendLeaveAoIFrame — crash-491533 round 2 P0b（Lane 91，87 報告 §4）：
// keyed session 下行以 22B 0x019c/0x000f 通道形出（golden count 78，
// sample `9c01ba853d8a 0f0004 …` 同構）；keyless／phase2+proxy 保持 8B
// headerless raw（golden 0x0f00 [8] flows=phase2,proxy）。a5=0x0f 令
// BuildLeaveAoI 出 b8 信封形（非零槽），rawSend 的 keystamp＋chanWrapB801
// choke point 會把它蓋章封裝成 22B 通道形——與 RED-2 golden parity 對齊。
func (s *Server) sendLeaveAoIFrame(sess *session.Session, eid uint32) {
	if sess != nil && sess.ChannelKey != 0 {
		s.rawSend(sess, protocol.BuildLeaveAoI(eid, 0x0f, 0))
		return
	}
	s.rawSend(sess, protocol.BuildLeaveAoI(eid, 0, 0))
}

// ---------------------------------------------------------------- world map

func worldKey(eid int, space uint32) string { return fmt.Sprintf("%d/%d", space, eid) }

func (s *Server) worldSet(key string, e *aoiEntry) {
	s.worldMu.Lock()
	if _, ok := s.world[key]; !ok {
		s.worldOrder = append(s.worldOrder, key)
		e.Order = len(s.worldOrder)
	}
	if old := s.world[key]; old != nil && old.Sess != nil && s.spacePlayers != nil {
		s.spacePlayers[old.SpaceID]--
	}
	if e.Sess != nil {
		if s.spacePlayers == nil {
			s.spacePlayers = map[uint32]int{}
		}
		s.spacePlayers[e.SpaceID]++
	}
	s.world[key] = e
	s.worldMu.Unlock()
}

func (s *Server) worldGet(key string) *aoiEntry {
	s.worldMu.RLock()
	e := s.world[key]
	s.worldMu.RUnlock()
	return e
}

func (s *Server) worldGet2(eid int, space uint32) *aoiEntry { return s.worldGet(worldKey(eid, space)) }

func (s *Server) worldDelete(key string) {
	s.worldMu.Lock()
	if old := s.world[key]; old != nil && old.Sess != nil && s.spacePlayers != nil {
		s.spacePlayers[old.SpaceID]--
	}
	delete(s.world, key)
	s.worldMu.Unlock()
}

func (s *Server) worldHas(key string) bool { return s.worldGet(key) != nil }

func (s *Server) worldLen() int {
	s.worldMu.RLock()
	n := len(s.world)
	s.worldMu.RUnlock()
	return n
}

func (s *Server) worldValues() []*aoiEntry {
	s.worldMu.RLock()
	out := make([]*aoiEntry, 0, len(s.world))
	for _, e := range s.world {
		out = append(out, e)
	}
	s.worldMu.RUnlock()
	sort.Slice(out, func(i, j int) bool { return out[i].Order < out[j].Order })
	return out
}

func (s *Server) worldValuesExcluding(key string) []*aoiEntry {
	all := s.worldValues()
	out := make([]*aoiEntry, 0, len(all))
	for _, e := range all {
		if e.Key != key {
			out = append(out, e)
		}
	}
	return out
}

func (s *Server) worldReset() {
	s.worldMu.Lock()
	s.world = map[string]*aoiEntry{}
	s.worldOrder = nil
	s.worldMu.Unlock()
}

// ---------------------------------------------------------------- sessions

func (s *Server) getSession(key string) *session.Session {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.sessions[key]
}

func (s *Server) sessionsSnapshot() []*session.Session {
	s.mu.Lock()
	out := make([]*session.Session, 0, len(s.sessions))
	for _, ss := range s.sessions {
		out = append(out, ss)
	}
	s.mu.Unlock()
	sort.Slice(out, func(i, j int) bool { return out[i].Tag < out[j].Tag })
	return out
}

func (s *Server) dropSessionLocked(key, reason string) {
	s.mu.Lock()
	ss := s.sessions[key]
	delete(s.sessions, key)
	keys := []string{key}
	if ss != nil {
		// fix2-rework (r8 FAIL): loopback-session-merge leaves >1 key on the
		// same session object (login peer + LAN alias). Deleting only `key`
		// stranded the sibling forever — the reaper re-found the object each
		// sweep, dropped the already-gone Tag key (no-op) and the leaked key
		// kept synth heartbeats climbing. Drop every alias key of the object.
		for k, v := range s.sessions {
			if v == ss {
				delete(s.sessions, k)
				keys = append(keys, k)
			}
		}
	}
	s.mu.Unlock()
	for _, k := range keys {
		s.recvClockForget(k)
	}
	if ss != nil {
		// L6 (audit-l1-l4-reaudit): free the blackbox ring at session end;
		// with zero call sites the ring only died via the idleTTL sweep.
		blackbox.Release(bbID(ss))
	}
	// udp-session-drop-log (20261230): 統一斷線欄位供監控按原因歸類——
	// 舊輸出只有 `斷線 frameSummary`／`session dropped`，掃 disconnect/
	// 掉线/斷開/close 全零命中（T01 session 盲區）。
	idleSec := 0
	if ss != nil && !ss.LastSeen.IsZero() {
		idleSec = int(time.Since(ss.LastSeen).Seconds())
	}
	char := ""
	if ss != nil {
		char = ss.Selected
	}
	s.Log.Infof("session-drop conn=%s char=%s reason=%s idle_s=%d", key, char, reason, idleSec)
	// frame-fields: disconnect line, same shape as the 5s summary loop.
	s.Log.Infof("斷線 frameSummary %s", frameSummaryLine(ss))
	// lane obs2 P1: dump the last-200-frame ring to logs/blackbox/ —
	// crash forensics without hand-grepping the death window; dump
	// failure is log-only, disconnect handling is unaffected.
	s.bbDump(ss, key, char, reason, idleSec)
	for _, k := range keys {
		slog.Printf("session dropped %s", k)
	}
}

func (s *Server) sweepSessions() {
	idle := time.Duration(config.EnvInt("TW2_SESSION_IDLE_SEC", 900)) * time.Second
	s.ReapIdleSessions(idle)
}

// ReapIdleSessions drops sessions with no rx past maxIdle (onDisconnect +
// dropSessionLocked: 表刪除＋斷線清理日誌). Gate-side zombie reap (ticket
// zombie-gate-session-ticket-20261228): a dead client leaves a gate session
// whose synth-heartbeat tx keeps climbing; the generic sweep default
// (TW2_SESSION_IDLE_SEC=900) is too slow, so tw2gate calls this with a fixed
// 300s constant. LastSeen is stamped per rx packet (handleDatagram choke).
func (s *Server) ReapIdleSessions(maxIdle time.Duration) {
	now := time.Now()
	reaped := map[*session.Session]bool{}
	for _, ss := range s.sessionsSnapshot() {
		if ss.LastSeen.IsZero() || now.Sub(ss.LastSeen) <= maxIdle {
			continue
		}
		// fix2-rework: a merged session appears once per map key in the
		// snapshot; onDisconnect (persistRoleData + C0LogoutAt stamp) must
		// fire once per object, not once per key — repeated stamping
		// restarts the logout grace forever (in-world zombie).
		if reaped[ss] {
			continue
		}
		reaped[ss] = true
		s.onDisconnect(ss)
		s.dropSessionLocked(ss.Tag, "timeout")
	}
}

// sessDead — dead-client guard (parity-audit 2026-12-22, deviation #2):
// the golden-1222 real client's max uplink silence is 4.14s (frames.json
// phase1/phase2 uplink gaps). A session with no uplink for
// TW2_DEAD_CLIENT_SEC (default 30s) is a crashed client; server tickers
// must stop writing to it instead of leaking 26B/25B/10B frames until the
// 900s idle sweep (gate.log session :60120 kept ticking 18:46→18:59 after
// the client died).
func (s *Server) sessDead(sess *session.Session) bool {
	if sess == nil {
		return true
	}
	deadSec := config.EnvInt("TW2_DEAD_CLIENT_SEC", 30)
	if deadSec <= 0 {
		return false
	}
	if sess.LastSeen.IsZero() {
		return false // fresh/test-built session: no timestamp yet, not dead
	}
	return time.Since(sess.LastSeen) > time.Duration(deadSec)*time.Second
}

func (s *Server) onDisconnect(sess *session.Session) {
	if sess == nil {
		return
	}
	slog.Printf("disconnect %s account=%q selected=%q", sess.Tag, sess.Account, sess.Selected)
	if e := s.entryOfSession(sess); e != nil {
		// D1 (w4-d1-20261221): ORIG keeps the avatar in-world after
		// disconnect and c0LogoutTick tears it down after the
		// TW2_C0_LOGOUT_MS grace (ORIG logout stamp +0xad0; sweep does
		// teamForget + aoiLeave). Role data is persisted immediately here
		// (the durable-save point); only the world teardown moves to the
		// sweep via Sess.C0LogoutAt.
		s.persistRoleData(e, "logout")
		sess.C0LogoutAt = time.Now()
	}
}

func (s *Server) entryOfSession(sess *session.Session) *aoiEntry {
	if sess == nil {
		return nil
	}
	for _, e := range s.worldValues() {
		if e.Sess == sess {
			return e
		}
	}
	return nil
}

func (s *Server) entryByPlayerEID(eid int) *aoiEntry {
	// Unsorted scan under RLock: the old worldValues() copy+sort ran per
	// monster per tick once players were online (same defect class as
	// monsterWorldEntry / monsterAggroScan, fix-log 2026-12-28).
	s.worldMu.RLock()
	defer s.worldMu.RUnlock()
	for _, e := range s.world {
		if e.EID == eid && e.Sess != nil {
			return e
		}
	}
	return nil
}

func (s *Server) entryByCharDBIDLocked(dbid int64) *aoiEntry {
	for _, e := range s.worldValues() {
		if e.Sess != nil && e.Sess.CharDBID == dbid {
			return e
		}
	}
	return nil
}

func (s *Server) entryByClientRef(ref int) *aoiEntry {
	for _, e := range s.worldValues() {
		if e.WireEID == ref {
			return e
		}
	}
	return nil
}

func (s *Server) entryByOIDLocked(oid int) *aoiEntry {
	for _, e := range s.worldValues() {
		if e.Order == oid {
			return e
		}
	}
	return nil
}

func (s *Server) findActiveSessionByAccountLocked(account string) *session.Session {
	for _, ss := range s.sessionsSnapshot() {
		if ss.Account == account && !ss.Rejected {
			return ss
		}
	}
	return nil
}

func (s *Server) claimSessionForBaseAppLocked(key string, basePeer *net.UDPAddr) *session.Session {
	s.mu.Lock()
	sess := s.sessions[key]
	s.mu.Unlock()
	if sess != nil {
		sess.BasePeer = basePeer
		sess.BaseSessionKey = sess.LoginSessionKey + 0x1000
	}
	return sess
}

func (s *Server) releaseSessionStateLocked(key string) { s.dropSessionLocked(key, "closed") }

func (s *Server) sendAccountDisconnectLocked(key string) {
	if ss := s.getSession(key); ss != nil {
		s.sendClientInterface(ss, 0x02, []byte{0})
	}
}

func (s *Server) InjectSession(key string, sess *session.Session) {
	s.mu.Lock()
	s.sessions[key] = sess
	s.mu.Unlock()
	slog.Printf("InjectSession %s account=%q", key, sess.Account)
}

func (s *Server) AdoptMigratedSession(m cluster.SessionMigrate) {
	key := fmt.Sprintf("migrated/%s", m.Tag)
	sess := &session.Session{
		Log: s.Log, Tag: key, Account: m.Account, Selected: m.Selected,
		CharDBID: m.CharDBID, AvatarID: int(m.AvatarID),
		BaseSessionKey: m.BaseKey, LoginSessionKey: m.LoginKey,
		ServerSeq: m.ServerSeq, CreatedAt: time.Now(), LastSeen: time.Now(),
		EnterPos: [3]float64{m.TX, m.TY, m.TZ}, HasEnterPos: true, PreEntryDone: m.PreEnter != 0,
	}
	if s.tracker != nil { // obs-l2: session epoch for fact correlation
		_, sess.ObsEpoch = s.tracker.BeginSession(key)
	}
	s.InjectSession(key, sess)
	if s.onSessionMigrate != nil {
		if err := s.onSessionMigrate(m); err != nil {
			slog.Printf("AdoptMigratedSession fwd: %v", err)
		}
	}
}

func (s *Server) MigrateDone(tag string) { slog.Printf("MigrateDone %s", tag) }

func (s *Server) kickCharsLocked(pred func(*session.Session) bool, reason string) ([]GmKickRow, int) {
	var rows []GmKickRow
	n := 0
	for _, ss := range s.sessionsSnapshot() {
		if !pred(ss) {
			continue
		}
		e := s.entryOfSession(ss)
		eid := 0
		if e != nil {
			eid = e.EID
		}
		rows = append(rows, GmKickRow{Name: ss.Selected, CharDB: ss.CharDBID, EID: eid, InWorld: e != nil, TagIP: ss.Tag})
		if e != nil {
			// D4 FIX 2026-12-28: freeEntry already runs aoiLeave (broadcast
			// + persist + teardown); the extra aoiLeave double-sent LeaveAoI
			// and double-persisted the role.
			s.freeEntry(e)
		}
		s.dropSessionLocked(ss.Tag, "closed")
		n++
	}
	slog.Printf("kickChars: %d (%s)", n, reason)
	return rows, n
}

func (s *Server) kickChars(reason string) {
	s.kickCharsLocked(func(*session.Session) bool { return true }, reason)
}

// ---------------------------------------------------------------- recv clock

func (s *Server) noteRecv(key string) {
	s.recvClock.mu.Lock()
	s.recvClock.m[key] = time.Now().UnixNano()
	s.recvClock.mu.Unlock()
}

func (s *Server) noteReturnTarget(eid int32) { slog.Printf("noteReturnTarget eid=%d", eid) }

func (s *Server) recvClockForget(key string) {
	s.recvClock.mu.Lock()
	delete(s.recvClock.m, key)
	s.recvClock.mu.Unlock()
}

func (s *Server) recvIdleFor(key string) time.Duration {
	s.recvClock.mu.Lock()
	t, ok := s.recvClock.m[key]
	s.recvClock.mu.Unlock()
	if !ok {
		return 0
	}
	return time.Since(time.Unix(0, t))
}

// ---------------------------------------------------------------- traced mutex

func (m *tracedMutex) Lock() {
	m.holdSince = time.Now().UnixMicro()
	m.holds++
	m.holderGoid = goID()
	waitStart := time.Now()
	m.mu.Lock()
	if w := time.Since(waitStart); w > 50*time.Millisecond {
		m.slowWaits++
		if us := w.Microseconds(); us > m.maxWaitUs {
			m.maxWaitUs = us
		}
	}
}

func (m *tracedMutex) Unlock() {
	if m.holdSince != 0 {
		if held := time.Since(time.UnixMicro(m.holdSince)); held > 100*time.Millisecond {
			m.slowHolds++
			if us := held.Microseconds(); us > m.maxHoldUs {
				m.maxHoldUs = us
			}
		}
	}
	m.holdSince = 0
	m.holderGoid = 0
	m.mu.Unlock()
}

func (m *tracedMutex) begin(site string) { m.holdSite.Store(site) }

func (m *tracedMutex) checkSelfDeadlock() {
	if m.holderGoid != 0 && m.holderGoid == goID() {
		if atomic.CompareAndSwapInt32(&m.selfDeadlockFired, 0, 1) {
			slog.Printf("tracedMutex: self-deadlock at %v holds=%d", m.holdSite.Load(), m.holds)
		}
	}
}

func (m *tracedMutex) reportSelfDeadlock() {
	slog.Printf("tracedMutex: self deadlock report site=%v", m.holdSite.Load())
}

func (m *tracedMutex) snapshot() string {
	return fmt.Sprintf("holds=%d slowWaits=%d maxWaitUs=%d slowHolds=%d maxHoldUs=%d",
		m.holds, m.slowWaits, m.maxWaitUs, m.slowHolds, m.maxHoldUs)
}

// ---------------------------------------------------------------- tick stats

func (t *tickStats) record(label string, dur time.Duration) {
	defer t.mu.Unlock() // poison-proof: a panic inside must not wedge the mutex (GoldennpcTick_test 15m hang root cause)
	t.mu.Lock()
	if t.m == nil {
		return // zero Server (golden unit tests): no stats to record
	}
	c := t.m[label]
	if c == nil {
		c = &tickStatCell{}
		t.m[label] = c
	}
	c.Last = dur
	c.Total += dur
	c.N++
	if dur > c.Max {
		c.Max = dur
	}
}

func (t *tickStats) setEvery(label string, every time.Duration) {
	t.mu.Lock()
	t.every[label] = every
	t.mu.Unlock()
}

func (t *tickStats) snapshot() []TickStatRow {
	t.mu.Lock()
	defer t.mu.Unlock()
	var out []TickStatRow
	for k, c := range t.m {
		out = append(out, TickStatRow{Label: k, Every: t.every[k], Last: c.Last, Max: c.Max, Total: c.Total, N: c.N})
	}
	sort.Slice(out, func(i, j int) bool { return out[i].Label < out[j].Label })
	return out
}

// ---------------------------------------------------------------- diag

func (s *Server) diagTick() {
	cur := map[string]int64{"sessions": int64(len(s.sessionsSnapshot())), "world": int64(s.worldLen()), "bots": int64(len(s.bots))}
	s.diagStat.mu.Lock()
	var diffs []string
	for k, v := range cur {
		if p, ok := s.diagStat.prev[k]; ok && p != v {
			diffs = append(diffs, fmt.Sprintf("%s %d->%d", k, p, v))
		}
		s.diagStat.prev[k] = v
	}
	s.diagStat.mu.Unlock()
	if len(diffs) > 0 {
		slog.Printf("diag: %s", strings.Join(diffs, " "))
	}
}

func (s *Server) diagCounts() string {
	return fmt.Sprintf("sessions=%d world=%d bots=%d", len(s.sessionsSnapshot()), s.worldLen(), len(s.bots))
}

// StatsLine exposes diagCounts for the silent-log lane #17 map heartbeat:
// spawnedTick is slog-side; the topology page counts logg `INFO map-N`
// lines, which stop after startup — this line keeps the process visible.
func (s *Server) StatsLine() string { return s.diagCounts() }

func (s *Server) diagSessionsCount() int { return len(s.sessionsSnapshot()) }
func (s *Server) diagBotsLen() int       { return len(s.bots) }
func (s *Server) diagRoutineLen() int    { return len(s.routineCount) }

func (s *Server) diagDakBootedLen() int {
	n := 0
	s.dakBooted.Range(func(_, _ any) bool { n++; return true })
	return n
}

func (s *Server) diagMonstersCount() int { return s.worldLen() }

func (s *Server) diagSeenLens() string {
	return fmt.Sprintf("npc=%d stone=%d dak=%d boat=%d",
		seenMapTotal(s.npcSeen), seenMapTotal(s.stoneSeen), seenMapTotal(s.dakSeen), seenMapTotal(s.boatSeen))
}

func seenMapTotal(m map[string]map[int32]int32) int {
	n := 0
	for _, inner := range m {
		n += len(inner)
	}
	return n
}

func (s *Server) diagAvupLen() int {
	s.avupMu.Lock()
	n := len(s.avup)
	s.avupMu.Unlock()
	return n
}

// ---------------------------------------------------------------- console/http/gm

func (s *Server) consoleLinef(format string, args ...any) {
	slog.Print(strings.TrimRight(fmt.Sprintf(format, args...), "\n"))
}

func (s *Server) gmNoteWrite(w http.ResponseWriter, code int, body []byte) {
	w.Header().Set("Content-Type", "application/json")
	w.WriteHeader(code)
	w.Write(body)
}

func gmWriteJSON(w http.ResponseWriter, v any) {
	b, _ := json.Marshal(v)
	w.Header().Set("Content-Type", "application/json")
	w.Write(b)
}

// decompile-verified: tx2/internal/server.(*Server).gmMux @ 0xa029a0 (round-4B).
// Binary registers 36 routes: /gm and /gm/ (GMUI page), /gm/mapimg/ (map image
// proxy), and 33 /gm/api/* endpoints: catalog online chars character give
// skillcatalog skills skill scenes monsters spawned spawn spawned/delete
// spawned/persist spawned/patrol spawned/rest spawned/batch spawned/route
// spawned/snap_y scenemap spawn_area bots bot/spawn bot/clear ratemul npcs
// npc/models npc/apply stacks actcode actcode/grant notice kick.
// The old Go flat /gm/* namespace was wrong; /diag kept as go-re addition.
func (s *Server) gmMux() *http.ServeMux {
	m := http.NewServeMux()
	// ORIG parity (gmMux.func2 + GMUIHTML embed): /gm and /gm/ serve the
	// byte-exact ORIG gm_ui.html embed (Content-Type text/html;
	// charset=utf-8 + Cache-Control no-store). The Go console stays
	// reachable at /gm/console (go-re addition, kept — ORIG has no such
	// route; the ORIG "/" catch-all does not exist either, "/" serves the
	// restored page as before).
	m.HandleFunc("/", gmOrigPageHandler)
	m.HandleFunc("/gm", gmOrigPageHandler)
	m.HandleFunc("/gm/", gmOrigPageHandler)
	m.HandleFunc("/gm/console", func(w http.ResponseWriter, r *http.Request) {
		w.Header().Set("Content-Type", "text/html; charset=utf-8")
		fmt.Fprint(w, GMConsoleHTML())
	})
	m.HandleFunc("/gm/mapimg/", s.gmMapImgHandler)
	m.HandleFunc("/gm/api/catalog", s.gmMonsterCatalogHandler)
	m.HandleFunc("/gm/api/online", s.gmOnlineCharsHandler)
	m.HandleFunc("/gm/api/chars", s.gmCharsHandler)
	m.HandleFunc("/gm/api/character", s.gmSetCharacterHandler)
	m.HandleFunc("/gm/api/give", s.gmGiveHandler)
	m.HandleFunc("/gm/api/skillcatalog", s.gmSkillCatalogHandler)
	m.HandleFunc("/gm/api/skills", s.gmSkillsHandler)
	m.HandleFunc("/gm/api/skill", s.gmSetSkillStateHandler)
	m.HandleFunc("/gm/api/scenes", s.gmScenesHandler)
	m.HandleFunc("/gm/api/monsters", s.gmMonstersHandler)
	m.HandleFunc("/gm/api/spawned", s.gmSpawnedHandler)
	m.HandleFunc("/gm/api/spawn", s.gmSpawnHandler)
	m.HandleFunc("/gm/api/spawned/delete", s.gmSpawnedDeleteHandler)
	m.HandleFunc("/gm/api/spawned/persist", s.gmSpawnedPersistHandler)
	m.HandleFunc("/gm/api/spawned/patrol", s.gmSpawnedPatrolHandler)
	m.HandleFunc("/gm/api/spawned/rest", s.gmSpawnedRestHandler)
	m.HandleFunc("/gm/api/spawned/batch", s.gmSpawnedBatchHandler)
	m.HandleFunc("/gm/api/spawned/route", s.gmSpawnedRouteHandler)
	m.HandleFunc("/gm/api/spawned/snap_y", s.gmSpawnedSnapYHandler)
	m.HandleFunc("/gm/api/scenemap", s.gmSceneMapHandler)
	m.HandleFunc("/gm/api/spawn_area", s.gmSpawnAreaHandler)
	m.HandleFunc("/gm/api/bots", s.gmBotHandler)
	m.HandleFunc("/gm/api/bot/spawn", s.gmBotSpawnHandler)
	m.HandleFunc("/gm/api/bot/clear", s.gmBotClearHandler)
	m.HandleFunc("/gm/api/ratemul", s.gmRateMulHandler)
	m.HandleFunc("/gm/api/npcs", s.gmNpcListHandler)
	m.HandleFunc("/gm/api/npc/models", s.gmNpcModelsHandler)
	m.HandleFunc("/gm/api/npc/apply", s.gmNpcApplyHandler)
	m.HandleFunc("/gm/api/stacks", s.gmStacksHandler)
	m.HandleFunc("/gm/api/actcode", s.gmActCodeHandler)
	m.HandleFunc("/gm/api/actcode/grant", s.gmActCodeGrantHandler)
	m.HandleFunc("/gm/api/notice", s.gmNoticeHandler)
	m.HandleFunc("/gm/api/kick", s.gmKickHandler)
	m.HandleFunc("/gm/api/audit", s.gmAuditHandler) // GM console: gm_audit.jsonl tail
	m.HandleFunc("/diag", func(w http.ResponseWriter, r *http.Request) {
		gmWriteJSON(w, map[string]any{"counts": s.diagCounts(), "avup": s.diagAvupLen(), "seen": s.diagSeenLens()})
	})
	s.GMExtraRoutes(m) // G9: teleport/ban/mail/zones/worldclock/npc-refresh/notice/selfcheck
	return m
}

func (s *Server) startHTTP() {
	addr := config.EnvStr("TW2_HTTP_ADDR", "127.0.0.1:18081")
	s.httpSrv = &http.Server{Addr: addr, Handler: gmTokenAuth(s.gmMux())}
	ln, err := net.Listen("tcp", addr)
	if err != nil {
		slog.Printf("http listen %s: %v", addr, err)
		return
	}
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		if err := s.httpSrv.Serve(ln); err != nil && err != http.ErrServerClosed {
			slog.Printf("http: %v", err)
		}
	}()
	slog.Printf("http listening on %s", addr)
}

func (s *Server) startGM() {
	addr := config.EnvStr("TW2_GM_ADDR", "127.0.0.1:18082")
	// GM console port: the full API surface (gmMux already serves the
	// console at / and /gm) so the page can call /gm/api/* same-origin.
	mux := s.gmMux()
	s.gmSrv = &http.Server{Addr: addr, Handler: gmTokenAuth(mux)}
	ln, err := net.Listen("tcp", addr)
	if err != nil {
		slog.Printf("gm listen %s: %v", addr, err)
		return
	}
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		if err := s.gmSrv.Serve(ln); err != nil && err != http.ErrServerClosed {
			slog.Printf("gm: %v", err)
		}
	}()
	slog.Printf("gm ui listening on %s", addr)
}

func (s *Server) startTicker() {
	every := time.Duration(config.EnvInt("TW2_TICK_MS", 200)) * time.Millisecond
	s.tickStats.setEvery("tick", every)
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(every)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case now := <-t.C:
				s.aoiSyncTick()
				// G2: drain the aoi.Space event grid (OnEnter/OnLeave hooks fired by
				// noteCreated/gridSyncPos/gridRemove -> evtAppend). Was dead code (zero callers);
				// 1s dedup via grid.direct prevents double-send with aoiEnter's direct scan.
				if s.grid != nil {
					ts0 := time.Now()
					s.grid.dispatch()
					s.tickStats.record("gridDispatch", time.Since(ts0))
				}
				s.monsterAITick()
				s.petTick()
				s.trapTick()
				ts0 := time.Now()
				s.spawnedTick()
				s.tickStats.record("spawnedTick", time.Since(ts0))
				s.botTick()
				s.tradeTick()
				s.dakTick()
				s.boatTick()
				s.stoneTick()
				s.foodTick()
				s.vitalsRegenTick()
				s.ppRegenTick()
				s.soulTick()
				s.stateFxTick()
				s.roleSaveTick()
				ts0 = time.Now()
				s.keepaliveScan()
				s.tickStats.record("keepaliveScan", time.Since(ts0))
				ts0 = time.Now()
				s.sweepSessions()
				s.tickStats.record("sweepSessions", time.Since(ts0))
				s.teamPanelTick()
				ts0 = time.Now()
				s.friendTPTimeout()
				s.tickStats.record("friendTPTimeout", time.Since(ts0))
				s.leaveScanTick()
				s.fposScanStep()
				s.aoiFixTick()
				s.aoiEnterResendTick()
				s.enterProbeTick()
				s.c0LogoutTick()
				s.readProbeTick()
				s.npcStatTick()
				ts0 = time.Now()
				s.spawnedGroundFixTick()
				s.tickStats.record("spawnedGroundFixTick", time.Since(ts0))
				ts0 = time.Now()
				s.muWatchdogTick()
				s.tickStats.record("muWatchdogTick", time.Since(ts0))
				s.memWatchTick()
				s.diagTick()
				s.tickStats.record("tick", time.Since(now))
			}
		}
	}()
}

func (s *Server) startAoiScanTimer() { slog.Printf("startAoiScanTimer") }

// decompile-verified: tx2/internal/server.(*Server).startDiagTimer @ 0x9d410e.
// Binary: enabled flag (TW2_DIAG) AND config.EnvInt("TW2_DIAG_MS", 5000) > 0,
// else logg.Info("(运行时诊断未开启：TW2_DIAG=1 打开；周期 TW2_DIAG_MS 默认 5000）").
// Enabled: logg.Info("☁☁☁☁☁R351 运行时健康诊断已开启：每 %dms 一行 ☁诊断（含各账本
// 条目数与**相比上一次的 Δ**、各定时器最大耗时降序）") then periodic diagTick.
func (s *Server) startDiagTimer() {
	const disabledMsg = "（运行时诊断未开启：TW2_DIAG=1 打开；周期 TW2_DIAG_MS 默认 5000）"
	ms := config.EnvInt("TW2_DIAG_MS", 5000)
	if !config.EnvBool("TW2_DIAG", false) || ms <= 0 {
		slog.Print(disabledMsg)
		return
	}
	slog.Printf("☁☁☁☁☁R351 运行时健康诊断已开启：每 %dms 一行 ☁诊断（含各账本条目数与**相比上一次的 Δ**、各定时器最大耗时降序）", ms)
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(time.Duration(ms) * time.Millisecond)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.diagTick()
				rows := s.tickStats.snapshot()
				sort.Slice(rows, func(i, j int) bool { return rows[i].Total > rows[j].Total })
				parts := make([]string, 0, len(rows))
				for _, r := range rows {
					parts = append(parts, fmt.Sprintf("%s{n=%d last=%v max=%v total=%v}", r.Label, r.N, r.Last, r.Max, r.Total))
				}
				slog.Printf("☁☁☁☁☁R351 tickstats: %s", strings.Join(parts, " "))
			}
		}
	}()
}

func (s *Server) startMemWatch() {
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(30 * time.Second)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.memWatchTick()
			}
		}
	}()
}

func (s *Server) startMuWatchdog() {
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(5 * time.Second)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.muWatchdogTick()
			}
		}
	}()
}

func (s *Server) muWatchdogTick() {
	if s.mu.holds > 0 && s.mu.holdSince != 0 {
		if held := time.Since(time.UnixMicro(s.mu.holdSince)); held > 2*time.Second {
			if atomic.CompareAndSwapInt32(&s.mu.alarmFired, 0, 1) {
				slog.Printf("muWatchdog: lock held %s site=%v", held, s.mu.holdSite.Load())
			}
		}
	}
}

func (s *Server) muGraceActive() bool {
	return time.Now().UnixNano() < atomic.LoadInt64(&s.mu.graceUntil)
}

func (s *Server) muGraceRemain() time.Duration {
	d := time.Duration(atomic.LoadInt64(&s.mu.graceUntil) - time.Now().UnixNano())
	if d < 0 {
		return 0
	}
	return d
}

func (s *Server) muSlowHoldReport() string { return s.mu.snapshot() }

func (s *Server) startStallWatchdog() {
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(10 * time.Second)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				for _, ss := range s.sessionsSnapshot() {
					if s.recvIdleFor(ss.Tag) > stallLimit() {
						s.dumpReadStall(ss.Tag, ss)
					}
				}
			}
		}
	}()
}

func stallLimit() time.Duration {
	return time.Duration(config.EnvInt("TW2_STALL_SEC", 120)) * time.Second
}

func (s *Server) dumpReadStall(key string, sess *session.Session) {
	slog.Printf("stall: %s idle=%s", key, s.recvIdleFor(key))
}

func (s *Server) dumpStallStack() { slog.Printf("stall stack dump requested") }

func (s *Server) startReadProbe() {
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(readProbeEvery())
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.readProbeTick()
			}
		}
	}()
}

func readProbeEvery() time.Duration {
	return time.Duration(config.EnvInt("TW2_READ_PROBE_MS", 5000)) * time.Millisecond
}

func (s *Server) readProbeTick() {
	// ORIG live (capture/orig-live-20261218/orig_replay.log): every
	// readProbeEvery (TW2_READ_PROBE_MS, default 5000ms) the map pushes ONE
	// 98-channel heartbeat [98 01][key LE][ctr][00 00] on each established
	// b801 channel. The ctr byte is the SHARED per-session channel counter
	// (B801ChanCtr): the capture shows one contiguous sequence 0x00
	// (post-claim push) .. 0x0f (ctr12 ack) .. 0x10/0x13/0x14 (heartbeats)
	// interleaved with the 9c01 acks -- the heartbeat consumes the counter
	// exactly like every other channel frame. The 18.042 -> 23.047 pair is
	// 5.005s apart with ZERO client TX in between: server-initiated.
	//
	// go-re's readProbeTick used to be a no-op claiming "ORIG sends NO
	// unsolicited baseApp keepalive" -- fabricated. The 2B 00 00 empty
	// bundle that crashed the client (C0000005@0x460CB3, marker 0x00 on the
	// b801 socket) was the WRONG frame, not no frame: the real keepalive is
	// a 10B 9801 channel push. The client's own 6B 040100000001 keepalive
	// still draws no server response (ORIG capture: RX after-0401 = none).
	//
	// readProbeTick runs off the 200ms main tick loop (startTicker), so the
	// push is throttled to readProbeEvery via s.chanHBAt.
	now := time.Now()
	if now.Sub(s.chanHBAt) < readProbeEvery() {
		return
	}
	s.chanHBAt = now
	for _, sess := range s.sessionsSnapshot() {
		// D12 subtract (rule: no S>C frame ORIG does not send): in-world
		// sessions are owned by the autoEnter paced schedule + maintenance
		// goroutines; the ORIG live 51s capture (probe_d11) shows no
		// ~22s read-probe 9801 stream in-world, so skip paced sessions.
		if sess.ChannelKey == 0 || sess.Rejected || sess.PreEntryDone {
			continue
		}
		s.chanSeqSend(sess, chan98Frame(sess.ChannelKey, byte(sess.B801ChanCtr), 0x00))
	}
}

func (s *Server) startSwing() {
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(150 * time.Millisecond)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.runSwing()
			}
		}
	}()
}

func (s *Server) runSwing() {
	// behavior-inferred: melee swing cadence lives in the combat push path
	for range s.worldValues() {
	}
}

// decompile-verified: tx2/internal/server.(*Server).stopSwing @ 0x9a4fa0
// (pseudo 51L): global mutex g_19d7798 + map g_197e530 eid->swing-cancel chan;
// close + delete the entry's swing chan (the swing goroutine exits on close).
var (
	swingMu    sync.Mutex
	swingChans = map[uint32]chan struct{}{}
)

func (s *Server) stopSwing(eid uint32) {
	swingMu.Lock()
	if ch, ok := swingChans[eid]; ok {
		close(ch)
		delete(swingChans, eid)
	}
	swingMu.Unlock()
}

func (s *Server) stopped() bool { return false }

func (s *Server) startPet() {
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(500 * time.Millisecond)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.petTick()
			}
		}
	}()
}

func (s *Server) startTrap() {
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(500 * time.Millisecond)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.trapTick()
			}
		}
	}()
}

func (s *Server) startMagicField() {
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(500 * time.Millisecond)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.mfTick()
			}
		}
	}()
}

func (s *Server) StartActCodes() {
	if !config.EnvNotOff("TW2_ACTCODE") {
		slog.Printf("actcode disabled")
		return
	}
	slog.Printf("StartActCodes: log file %s", s.actCodeLogFile)
}

func (s *Server) actCodeBind(code string) bool {
	code = strings.TrimSpace(code)
	if code == "" {
		return false
	}
	s.mu.Lock()
	defer s.mu.Unlock()
	for _, ss := range s.sessions {
		if !ss.ActCodeOK && ss.PwdOK {
			ss.ActCodeOK = true
			return true
		}
	}
	return false
}

func (s *Server) actCodeConsumeFor(sess *session.Session) bool { return sess != nil && sess.ActCodeOK }

func (s *Server) actCodeGate(sess *session.Session) bool {
	if !config.EnvBool("TW2_ACTCODE_GATE", false) {
		return true
	}
	return sess != nil && sess.ActCodeOK
}

func (s *Server) actCodeReject(sess *session.Session) {
	if sess != nil {
		sess.ActCodeRejected = true
		s.sendLoginFail(sess, "actcode rejected")
	}
}

func (s *Server) actCodeRelease(code string) { slog.Printf("actCodeRelease %s", code) }

// gatePwdAfter is the ORIG pwd-gate fallback timer (baseapp.go:3699-3734,
// v1.1 0x957d20; called from sendCharacterList baseapp.go:3546 with
// TW2_PWD_GATE_MS, default 400). ORIG arms afterFunc(ms*1e6 ns, closure);
// the closure (baseapp.go:3701-3733) re-checks on fire:
//
//   - PwdGateDeferred@0xdc already cleared (0xC0 arrived) → no-op (3702)
//   - PwdOK@0xdb / Rejected@0xd8 set → no-op (those paths own charlist)
//   - actcode off-or-OK → release: clear deferred, log ★R195,
//     sendCharacterListNow (baseapp.go:3726-3732)
//   - actcode still unsatisfied → clear deferred, log ★R446 hold, NO
//     charlist — the client must re-request (baseapp.go:3718-3724)
//
// Returns true (ORIG tail-calls it from sendCharacterList; callers ignore).
func (s *Server) gatePwdAfter(sess *session.Session, ms int64) bool {
	if sess == nil {
		return false
	}
	d := time.Duration(ms) * time.Millisecond
	s.wg.Add(1)
	time.AfterFunc(d, func() {
		defer s.wg.Done()
		s.pwdGateFire(sess, ms)
	})
	return true
}

// pwdGateFire is gatePwdAfter.func1 (ORIG baseapp.go:3701-3733).
func (s *Server) pwdGateFire(sess *session.Session, ms int64) {
	if !sess.PwdGateDeferred {
		return
	}
	if sess.PwdOK || sess.Rejected {
		return
	}
	// ORIG: actCodeForceOff || !actCodeOn || ActCodeOK → release. Go maps
	// the two ORIG knobs to EnvNotOff("TW2_ACTCODE") (see sendCharacterList).
	actcodeUnsatisfied := config.EnvNotOff("TW2_ACTCODE") && !sess.ActCodeOK
	if !actcodeUnsatisfied {
		// baseapp.go:3726-3732 release path.
		sess.PwdGateDeferred = false
		s.Log.Info(fmt.Sprintf("★R195 門檻兜底：會話 %s（帳號 %q）扣住 %dms 內始終冇 0xC0 → 判定客戶端**依赖角色列表響應**才發口令，按 R193 行為整組照發（本次門檻失效，**绝不是鎖死**；正常登記不受影響）。⚠ 真機若反复出現此行，見 docs/PASSWORD-AUTH.md §11「下一輪」", sess.Tag, sess.Account, ms))
		s.sendCharacterListNow(sess)
		return
	}
	// baseapp.go:3718-3724 hold path: actcode unsatisfied, no charlist.
	sess.PwdGateDeferred = false
	s.Log.Info(fmt.Sprintf("★R446 門檻兜底：會話 %s（帳號 %q）扣住 %dms 內始終冇 0xC0 → 激活碼未確定，**不发角色列表**（宁停登入框，也不放冇碼嘅人入角色）。⚠ 真機若反复出現此行，說明呢台客戶端唔发 0xC0", sess.Tag, sess.Account, ms))
}

func (s *Server) accountHasPassword(account string) bool {
	if s.Store == nil {
		return false
	}
	st, err := s.Store.AccountState(account)
	return err == nil && st != ""
}

func (s *Server) accountCharIDsLocked(account string) []int64 {
	if s.Store == nil {
		return nil
	}
	ids, err := s.Store.ListCharacterIDs(account)
	if err != nil {
		slog.Printf("accountCharIDs %s: %v", account, err)
		return nil
	}
	return ids
}

func (s *Server) afterFunc(fn func()) {
	if fn == nil {
		return
	}
	s.wg.Add(1)
	go func() { defer s.wg.Done(); fn() }()
}

func (s *Server) afterEnterForcedPosition(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	// pk-9aade2be: forced position anchors the client after world entry.
	// Binary sendForcedPositionSelf (tw2server 0x989cb4): methodID from the
	// server forcedPosID knob (default glob 0x34 = dial2 op), body 36B
	// u32 eid|u32 x|u32 y|f32 z|f32 dir3 — pos scaled x100 like the old
	// dial, dir zero (dial2 pk-c77bb8f5 dir0).
	method := int64(s.forcedPosID)
	if method <= 0 {
		method = -1 // ciID("forcedPosition", glob.forcedPosDef=0x34)
	}
	pkt := protocol.BuildForcedPosition(uint32(e.WireEID),
		uint32(e.Pos[0]*100), uint32(e.Pos[2]*100), float32(e.Pos[1]),
		0, 0, 0, 0, 0, sessKeyOf(e.Sess), 0, uint64(method))
	s.rawSend(e.Sess, pkt)
}

func (s *Server) handoffBeforeEnter(e *aoiEntry) {
	if e != nil {
		e.PortalAt = time.Now()
	}
}

func (s *Server) routineKind(name string) string {
	switch {
	case strings.HasPrefix(name, "tick"):
		return "ticker"
	case strings.HasPrefix(name, "on"):
		return "handler"
	case strings.HasPrefix(name, "push"):
		return "push"
	default:
		return "worker"
	}
}

func (s *Server) emitGeoCross(from, to uint32, eid int) {
	slog.Printf("geo cross: eid=%d %d->%d", eid, from, to)
}

func (s *Server) setGeoEntry(eid int32, space uint32) {
	s.geoEntry.mu.Lock()
	s.geoEntry.seq++
	s.geoEntry.bySpace[eid] = s.geoEntry.seq
	s.geoEntry.mu.Unlock()
}

func (s *Server) geoEntryFor(eid int32) uint32 {
	s.geoEntry.mu.Lock()
	v := s.geoEntry.bySpace[eid]
	s.geoEntry.mu.Unlock()
	return v
}

func (s *Server) nextGeoEntry() uint32 {
	s.geoEntry.mu.Lock()
	s.geoEntry.seq++
	v := s.geoEntry.seq
	s.geoEntry.mu.Unlock()
	return v
}

// keepaliveScan - ORIG keepalive.c:315-378: the keepalive ticker walks the
// world and aoiLeaves entries whose session has been silent past the idle
// timeout (ORIG default 0x1d4c0 = 120s; no unsolicited baseApp keepalive is
// sent - the client's own 6B 040100000001 refreshes the NAT mapping).
// aoiLeave persists the role (persistRoleData @aoiLeave.c:290), so a dead
// client's last position reaches the store here instead of never
// (roleSaveTick fingerprint-skips movement; sweepSessions runs from the
// 200ms ticker — the old "no caller" comment was stale).
func (s *Server) keepaliveScan() {
	idle := time.Duration(config.EnvInt("TW2_KEEPALIVE_IDLE_SEC", 120)) * time.Second
	now := time.Now()
	for _, e := range s.worldValues() {
		if e.Sess == nil || e.Sess.LastSeen.IsZero() || now.Sub(e.Sess.LastSeen) <= idle {
			continue
		}
		if now.Sub(e.idleSavedAt) < idle {
			continue // one leave+save per idle window; teardown stays with c0LogoutTick
		}
		e.idleSavedAt = now
		s.aoiLeave(e)
		// zombie-reap: aoiLeave persists but leaves the entry in s.world, so
		// tickers keep writing to a dead client. Set C0LogoutAt so the already
		// wired c0LogoutTick runs freeEntry (worldDelete) and stops the leak.
		if e.Sess != nil && e.Sess.C0LogoutAt.IsZero() {
			e.Sess.C0LogoutAt = now
		}
	}
}

func (s *Server) worldAllocAlias() int {
	s.fixMu.Lock()
	defer s.fixMu.Unlock()
	s.aliasReclaimLocked()
	n := int32(len(s.world)) + 1
	for s.npcAliases[n] > 0 {
		n++
	}
	return int(n)
}

func (s *Server) unlockAllocAlias(alias int) {
	s.fixMu.Lock()
	delete(s.npcAliases, int32(alias))
	s.fixMu.Unlock()
}

func (s *Server) aliasReclaimLocked() {
	now := time.Now()
	for a, last := range s.npcAliasLastSeen {
		if now.Sub(last) > 10*time.Minute {
			delete(s.npcAliases, a)
			delete(s.npcAliasSpace, a)
			delete(s.npcAliasRefs, a)
			delete(s.npcAliasDist, a)
		}
	}
}

func (s *Server) allocAvatarID() int {
	for i := s.avatarIDNext; i < s.avatarIDNext+4096; i++ {
		if !s.avatarIDsInUse[i] {
			s.avatarIDNext = i + 1
			s.avatarIDsInUse[i] = true
			return i
		}
	}
	return s.avatarIDAlloc()
}

func (s *Server) avatarIDAlloc() int {
	for i := npcEidBase; i < npcEidBase+65536; i++ {
		if !s.avatarIDsInUse[i] {
			s.avatarIDsInUse[i] = true
			return i
		}
	}
	return npcEidBase
}

func (s *Server) avatarIDClaim(id int) bool {
	if s.avatarIDsInUse[id] {
		return false
	}
	s.avatarIDsInUse[id] = true
	return true
}

func (s *Server) avatarIDFree(id int) { delete(s.avatarIDsInUse, id) }

func (s *Server) avatarIDRange() (int, int) { return s.avatarIDNext, len(s.avatarIDsInUse) }

func (s *Server) avatarWireIDAlloc() int { id := s.avatarWireNext; s.avatarWireNext++; return id }

func (s *Server) avatarWireIDFree(id int) {
	if id < s.avatarWireNext {
		s.avatarWireNext = id
	}
}

func (s *Server) eidRotateAllowed() bool { return s.worldLen() > 0 }

func (s *Server) ensureGrid() {
	if s.grid == nil {
		s.grid = &playerGrid{s: s, byEID: map[uint32]*aoiEntry{}, spc: map[uint32]uint32{}, keep: map[uint32]*gridKeep{}, ghost: map[uint32]map[uint32]bool{}}
	}
}

func (s *Server) ensureCellLayout(space uint32) cellmap.Layout {
	if l, ok := s.cellLayouts[space]; ok {
		return l
	}
	l := cellmap.Layout{Space: space, Splits: []float64{0.5}}
	s.cellLayouts[space] = l
	return l
}

func cellOf(x float64, layout cellmap.Layout) int {
	if len(layout.Splits) == 0 {
		return 0
	}
	for i, sp := range layout.Splits {
		if x < sp {
			return i
		}
	}
	return len(layout.Splits)
}

func (s *Server) cellBuckets(e *aoiEntry) []int {
	return []int{cellOf(e.Pos[0], s.ensureCellLayout(e.SpaceID))}
}

func (s *Server) gridDrop(e *aoiEntry) {
	if e == nil || s.grid == nil {
		return
	}
	s.grid.mu.Lock()
	delete(s.grid.byEID, uint32(e.EID))
	delete(s.grid.spc, uint32(e.EID))
	s.grid.mu.Unlock()
}

func (s *Server) gridAfterTeleportLocked(e *aoiEntry) {
	if s.grid == nil || e == nil {
		return
	}
	s.grid.mu.Lock()
	s.grid.spc[uint32(e.EID)] = e.SpaceID
	s.grid.byEID[uint32(e.EID)] = e
	s.grid.mu.Unlock()
}

func (s *Server) migrateSpaceNumberingOnce() {
	if s.Store == nil {
		return
	}
	if err := s.Store.MigrateSpaceNumbering(); err != nil {
		slog.Printf("migrateSpaceNumbering: %v", err)
	}
}

func (s *Server) loadNPCsOnce() {
	// G12: the monolith gate serves every space that has spawn data, not just
	// ownSpaces — zword loads NPCs per space from the npc table (data/npc/*.json
	// covers spaces 1-6 + 16). Own spaces first (order-stable), then the rest.
	seen := map[uint32]bool{}
	for _, sp := range s.ownSpaces {
		if seen[sp] {
			continue
		}
		seen[sp] = true
		s.ensureNPCsSpawned(sp)
	}
	for sp := range npcdata.Spaces() {
		if seen[sp] {
			continue
		}
		seen[sp] = true
		s.ensureNPCsSpawned(sp)
	}
	slog.Printf("loadNPCsOnce: guide npc table preloaded spaces=%v total=%d", s.ownSpaces, npcdata.Total())
}

// loadSpawnedOnce — G12: zword truth. spawnedPersistLoad@0xb31120 globs EVERY
// spawned_*.json in the persist dir (spawnedPersistGlob = filepath.Join(dir,
// "spawned_*.json")) and loadSpawnedOnce@0xb31140 spawns each row into its own
// row.Space. The old Go port deviated: it only read spawned_<space>.json for
// ownSpaces=[1], so spaces 2-5 (spawned_2..5.json: 798/1004/510/569 rows)
// never loaded and zones 2+ were empty. Now: glob all files; per-row space =
// row.Space, fallback doc.Space, fallback space parsed from the filename
// (spawnedPersistSpaceOfFile@0xb2ff70 semantics).
func (s *Server) loadSpawnedOnce() {
	total := 0
	perSpace := map[uint32]int{}
	files, _ := filepath.Glob(filepath.Join(spawnedPersistDir(), "spawned_*.json"))
	sort.Strings(files)
	for _, f := range files {
		raw, err := os.ReadFile(f)
		if err != nil {
			continue
		}
		var doc spawnedPersistDoc
		if err := json.Unmarshal(raw, &doc); err != nil {
			slog.Printf("loadSpawned: bad doc %s: %v", f, err)
			continue
		}
		fileSpace := spawnedPersistSpaceOfFile(f)
		for i := range doc.Monsters {
			row := &doc.Monsters[i]
			sp := row.Space
			if sp == 0 {
				sp = doc.Space
			}
			if sp == 0 {
				sp = fileSpace
			}
			eid := int(s.nextGeoEntry())
			m := &monsterRec{
				EID: int32(eid), Space: sp, Name: row.Name, Lv: max1(row.Lv, 1),
				MonsterNo: row.MonsterNo,
				// k14 prototype (model family) ≠ k13 monsterNo — golden
				// 蜜蜂 corpse: k13=10021, k14=3178. Sending the monsterNo as
				// the prototype gives the client an unresolvable model id and
				// the entity renders invisible (inworld test 2026-12-31).
				Prototype: uint16(row.Prototype),
				Star: 0, Expf: 1.0, Dropf: 1.0,
				Hp: monHpBase(row.Lv), Mhp: monHpBase(row.Lv), HpBase: monHpBase(row.Lv),
				Sp: 100, Msp: 100, Spawned: true, CombatOn: false,
				// auditgmfollow finding 3: restore what the row saved, so
				// patrol/rest/route changes survive a restart; Persist=true
				// because a row in the persist file is by definition persisted.
				HomeX: row.AnchorX, HomeZ: row.AnchorZ, LeashM: row.Patrol,
				RestWindow: row.RestWindow, RestFrom: row.RestFrom, RestTo: row.RestTo,
				Route: row.Route, Persist: true,
			}
			if row.Prototype == 0 {
				m.Prototype = uint16(row.MonsterNo)
			}
			m.Pos = [3]float64{row.X, row.Y, row.Z}
			// auditgmstub: restore createdAt/creator so boot-loaded rows stay
			// distinguishable from pristine world monsters; rows written before
			// the fields existed just leave the zero values (no error).
			m.Creator = row.Creator
			if t, err := time.Parse("2006-01-02 15:04:05", row.CreatedAt); err == nil {
				m.CreatedAt = t
			}
			monApplyMonsterData(m)
			// G10: HpBase scaled by rate_mul hp tier mul (hp/hp_normal/hp_elite/hp_boss),
			// then Hp/Mhp follow the materialized HpBase (spawnedEnsureCombatRec).
			m.HpBase = monHpBaseTier(row.Lv, m)
			m.Hp, m.Mhp = m.HpBase, m.HpBase
			s.registerMonster(m)
			// world entry so aoiEnter delivers monsters to players like NPCs.
			// Props payload restored 2026-12-31 (crash-0x7f2298): the hollow
			// entity abort came from the missing ORIG tagged-props rows, now
			// implemented in protocol.BuildMonsterTaggedPropsFull.
			e := &aoiEntry{
				Key: worldKey(eid, sp), EID: eid, WireEID: eid,
				Name: row.Name, SpaceID: sp,
				Pos:  [3]float64{row.X, row.Y, row.Z},
				Home: [3]float64{row.X, row.Y, row.Z},
				Type: protocol.MonsterClientType(), Level: max1(row.Lv, 1),
			}
			s.worldSet(e.Key, e)
			if s.grid != nil {
				s.grid.noteCreated(e)
			}
			total++
			perSpace[sp]++
			// D2 2026-12-26: seed the live ledger — the boot path never
			// reached spawnedEnsureCombatRec, so spawnedTick logged
			// live=0/pushed=0 forever (reports/inworld-triage-monsters.md §2).
			s.spawnedEnsureCombatRec(m)
		}
	}
	slog.Printf("loadSpawned: %d monsters spawned per-space=%v (own spaces=%v)", total, perSpace, s.ownSpaces)
}

func (s *Server) diffOnePlayer(a, b *aoiEntry) string {
	if a == nil || b == nil {
		return "nil"
	}
	var dd []string
	if a.EID != b.EID {
		dd = append(dd, fmt.Sprintf("eid %d!=%d", a.EID, b.EID))
	}
	if a.SpaceID != b.SpaceID {
		dd = append(dd, fmt.Sprintf("space %d!=%d", a.SpaceID, b.SpaceID))
	}
	if a.Pos != b.Pos {
		dd = append(dd, fmt.Sprintf("pos %v!=%v", a.Pos, b.Pos))
	}
	return strings.Join(dd, ",")
}

func (s *Server) sendDelayedOwnProps(sess *session.Session) {
	if e := s.entryOfSession(sess); e != nil {
		s.sendAvatarAttributes(e)
	}
}

func (s *Server) freeEntry(e *aoiEntry) {
	if e == nil {
		return
	}
	s.aoiLeave(e)
	s.worldDelete(e.Key)
	s.gridDrop(e)
}

func (s *Server) sessionSeq(sess *session.Session) uint32 {
	sess.ServerSeq++
	return sess.ServerSeq
}

// clientSeqAcks acks the client's reliable stream; first seq=0 must be acked
// (pk-fdd15921).
func clientSeqAcks(sess *session.Session) []uint32 {
	if sess.LastAckedClientSeq >= 0 {
		return []uint32{uint32(sess.LastAckedClientSeq)}
	}
	return nil
}

func clampPatrolR(r float64) float64 {
	if r < 0 {
		return 0
	}
	if r > 200 {
		return 200
	}
	return r
}

func trimFloat(f float64) float64 { return math.Round(f*1000) / 1000 }

func twoDigits(n int) string {
	if n < 10 {
		return "0" + strconv.Itoa(n)
	}
	return strconv.Itoa(n)
}

func posStr(p [3]float64) string   { return fmt.Sprintf("(%.1f,%.1f,%.1f)", p[0], p[1], p[2]) }
func posStrSp(p [3]float64) string { return posStr(p) }

func u32ListText(ids []uint32) string {
	parts := make([]string, len(ids))
	for i, v := range ids {
		parts[i] = strconv.Itoa(int(v))
	}
	return strings.Join(parts, ",")
}

// gbkHexOf hex-encodes the GBK wire bytes of s. Names are stored as UTF-8
// since the GBK-decode fix, so NameHex must be the GBK encoding, not raw
// UTF-8 bytes (NameBytes prefers the hex form on the wire).
func gbkHexOf(s string) string {
	if b, err := textenc.EncodeGBK(s); err == nil {
		return fmt.Sprintf("%x", b)
	}
	return fmt.Sprintf("%x", []byte(s))
}

func benignUnknownIEDropConsole(id uint8) string { return fmt.Sprintf("unknown IE 0x%02x dropped", id) }

// unknownIeShouldLog — gate-2 anti-silence: the FIRST occurrence of an id
// is always loud. The npcAliasWarnAt window is shared with npc-alias
// warnings, which under live traffic kept it closed for hours, so unknown
// IEs vanished without a trace (the D16/D17/D18 onion amplifier: an
// unheard-of shape produced zero evidence in the framelog).
func (s *Server) unknownIeShouldLog(id uint8) bool {
	// called after increment inside logUnknownIe: count==1 is the first
	// occurrence; count==0 (never seen) must also log.
	return s.unknownIeCount[id] <= 1 || time.Since(s.npcAliasWarnAt) > time.Minute
}

func (s *Server) logUnknownIe(id uint8, pktLen int) {
	s.unknownIeCount[id]++
	s.unknownIeSeen++
	s.unknownIeLastAt[id] = time.Now()
	if s.unknownIeShouldLog(id) {
		s.npcAliasWarnAt = time.Now()
		slog.Printf("unknown IE 0x%02x len=%d count=%d", id, pktLen, s.unknownIeCount[id])
	}
	s.ieCounts[id]++
}

func (s *Server) logAggroMiss(eid int32, why string) {
	slog.Printf("aggro miss eid=%d why=%s", eid, why)
}
func (s *Server) logAtkVertBlocked(eid int32) { slog.Printf("atk vert blocked eid=%d", eid) }

func (s *Server) logStaticCapacity() {
	slog.Printf("static capacity: spaces=%d aliases=%d", len(s.ownSpaces), len(s.npcAliases))
}

// logUnimplementedConsumable — decompile-verified (tw2server 0xae6180): ORIG
// caller onUseCommonItem (0xb01a60) routes every non-skillbook / non-mount /
// non-restorative 0x95 use here — pure logging, no state change, item not
// consumed. Three ORIG format variants keyed on the item row: cure-disease
// (Dst != 0), food (Hp > 0 || Sp > 0), default. A nil row keeps the default
// format with zeros (ORIG dereferences the row unconditionally there —
// call-site invariant; decompiler ambiguity, nil-guarded here).
func (s *Server) logUnimplementedConsumable(e *aoiEntry, it *itemdata.Item, page, pos, id int) {
	name := itemdata.NameCN(id)
	switch {
	case it != nil && it.Dst != 0:
		slog.Printf("★[使用道具] %s 使用 page=%d pos=%d 物品 %d(%s) **解状态药**（dst=%d）—— 本轮未实现（需要状态系统的逆操作），不扣道具",
			e.Name, page, pos, id, name, it.Dst)
	case it != nil && (it.Hp > 0 || it.Sp > 0):
		slog.Printf("★[使用道具] %s 使用 page=%d pos=%d 物品 %d(%s) **食物**（hp=%d/秒 sp=%d/秒 × %d 秒）—— TW2_FOOD=0 ⇒ 进食分支已关（R328 之前的行为），不扣道具",
			e.Name, page, pos, id, name, it.Hp, it.Sp, it.FoodTime)
	default:
		ty, st := 0, 0
		if it != nil {
			ty, st = it.Type, it.Stype
		}
		slog.Printf("★[使用道具] %s 使用 page=%d pos=%d 物品 %d(%s) type=%d stype=%d —— **非技能书/非坐骑/非恢复药，本轮未实现**这类小的使用效果（已登记 0x95，不静默丢包）",
			e.Name, page, pos, id, name, ty, st)
	}
}

func (s *Server) idleForR508() time.Duration { return 0 }

func (s *Server) tickT0() time.Time { return time.Now() }

// ---------------------------------------------------------------- byte helpers

func u32le(v uint32) []byte {
	b := make([]byte, 4)
	binary.LittleEndian.PutUint32(b, v)
	return b
}

func u16le(v uint16) []byte {
	b := make([]byte, 2)
	binary.LittleEndian.PutUint16(b, v)
	return b
}

func f64le(v float64) []byte {
	b := make([]byte, 8)
	binary.LittleEndian.PutUint64(b, math.Float64bits(v))
	return b
}

func f32le(v float32) []byte {
	b := make([]byte, 4)
	binary.LittleEndian.PutUint32(b, math.Float32bits(v))
	return b
}

func u32at(b []byte, off int) uint32 {
	if off+4 > len(b) {
		return 0
	}
	return binary.LittleEndian.Uint32(b[off:])
}

func u16at(b []byte, off int) uint16 {
	if off+2 > len(b) {
		return 0
	}
	return binary.LittleEndian.Uint16(b[off:])
}

func f64at(b []byte, off int) float64 {
	if off+8 > len(b) {
		return 0
	}
	return math.Float64frombits(binary.LittleEndian.Uint64(b[off:]))
}

func hexBytes(h string) ([]byte, error) { return hex.DecodeString(strings.TrimSpace(h)) }

func dist2(a, b [3]float64) float64 {
	dx, dz := a[0]-b[0], a[2]-b[2]
	return dx*dx + dz*dz
}

func distOf(a, b [3]float64) float64 { return math.Sqrt(dist2(a, b)) }

func int64ToU32(v int64) uint32 {
	if v < 0 {
		return 0
	}
	return uint32(v)
}

func max1(a, b int) int {
	if a > b {
		return a
	}
	return b
}

func min2(a, b int) int {
	if a < b {
		return a
	}
	return b
}

func clamp01(f float64) float64 {
	if f < 0 {
		return 0
	}
	if f > 1 {
		return 1
	}
	return f
}

func nowMS() int64 { return time.Now().UnixMilli() }

func yawToward(from, to [3]float64) float64 {
	dx, dz := to[0]-from[0], to[2]-from[2]
	if dx == 0 && dz == 0 {
		return 0
	}
	return math.Atan2(dx, dz)
}

func schoolNameCN(school int) string { return config.SchoolNameOf(school) }

func aoiKeyOf(eid int, space uint32) string { return worldKey(eid, space) }

func botChatDelay() time.Duration {
	return time.Duration(config.EnvInt("TW2_BOT_CHAT_MS", 8000)) * time.Millisecond
}

// ---------------------------------------------------------------- exp/drop curves

// decompile-verified: tx2/internal/server.ExpNOfLv @ 0xa262c0.
// Binary: base = max(cfg.ExpN, 1); if cfg.ExpNGrowth <= 0 return base;
// return max(base, int64(float64(base) * pow(min(max(lv,1),100)-1, growth))).
// Defaults base=40, growth=2.0 (rate_mul.xml <exp>2</exp>; table A @ 0x13f5380
// bakes A[2]=40=base*1^g). Config overrides via TW2_EXP_N / TW2_EXP_GROWTH.
func ExpNOfLv(lv int) int {
	base := config.EnvIntMin("TW2_EXP_N", 40, 1)
	growth := config.EnvFloat("TW2_EXP_GROWTH", 0)
	if growth <= 0 {
		growth = rateMulExpGrowth() // G10: rate_mul <exp> (default 2.0 when no file)
	}
	if lv < 1 {
		lv = 1
	}
	if lv > 100 {
		lv = 100
	}
	if growth <= 0 {
		return base
	}
	v := float64(base) * math.Pow(float64(lv-1), growth)
	r := int64(v)
	if r < int64(base) {
		return base
	}
	return int(r)
}

// decompile-verified: tx2/internal/server.KillMonsterExp @ 0xa26420.
// Binary: if lv<=0 or expf<=0 -> 0; need=ExpNOfLv(lv); mult=ExpMultiplier();
// if mult<=0 -> 1; ldf=levelDeltaFactor(lv,lv);
// v = float64(lv)*expf/float64(need)*mult*ldf + 0.5; r=truncate(v);
// if r>0 return r; if expf>0 return 1 (min 1).
func KillMonsterExp(lv int, expf float64) int {
	if lv <= 0 || expf <= 0 {
		return 0
	}
	need := float64(ExpNOfLv(lv))
	if need <= 0 {
		return 1
	}
	mult := ExpMultiplier()
	if mult <= 0 {
		return 1
	}
	ldf := levelDeltaFactor(lv, lv)
	v := float64(lv)*expf/need*mult*ldf + 0.5
	r := int64(v)
	if r > 0 {
		return int(r)
	}
	return 1
}

// decompile-verified: tx2/internal/server.dropChanceBpsWithDropf @ 0xa2a8a0.
// Binary: if bps<=0 or dropf<=0 -> 0; chance = bps/10000 * dropf * DropMultiplier();
// cap 0.8 (g_100f0e8); if chance<=0 -> float64(bps).
func dropChanceBpsWithDropf(bps int, dropf float64) float64 {
	if bps <= 0 || dropf <= 0 {
		return 0
	}
	chance := float64(bps) / 10000.0 * dropf * DropMultiplier()
	if chance > 0.8 {
		return 0.8
	}
	if chance <= 0 {
		return float64(bps)
	}
	return chance
}

// decompile-verified structure: tx2/internal/server.levelDeltaFactor @ 0xa26580.
// Binary: if pl<=0||ml<=0 -> 1.0; if ml-pl>=0 -> 1.0; if pl-ml >= threshold -> 0;
// else table[pl-ml-1]/100.0 (runtime table g_19817e8; default linear decay).
func levelDeltaFactor(playerLv, monLv int) float64 {
	if playerLv <= 0 || monLv <= 0 {
		return 1.0
	}
	if monLv-playerLv >= 0 {
		return 1.0
	}
	d := playerLv - monLv
	if d >= levelDeltaThreshold() {
		return 0
	}
	if d <= 0 {
		return 1.0
	}
	f := float64(levelDeltaThreshold()-d) / 100.0
	if f < 0 {
		f = 0
	}
	if f > 1 {
		f = 1
	}
	return f
}

// levelDeltaThreshold mirrors g_1981800 (runtime config; default 10 inferred).
func levelDeltaThreshold() int {
	return config.EnvInt("TW2_LEVEL_DELTA_THRESHOLD", 10)
}

func rollMiscDrop(dropf float64) bool {
	if dropf <= 0 {
		return false
	}
	return rand.Float64() < 0.35*dropf
}

func rollEquipDrop(dropf float64, star int) bool {
	if dropf <= 0 {
		return false
	}
	chance := 0.12 * dropf
	if star > 0 {
		chance *= 1.0 + 0.1*float64(star)
	}
	return rand.Float64() < chance
}

// ---------------------------------------------------------------- GM UI

func GMUIHTML() string {
	return `<!doctype html><html><head><meta charset="utf-8"><title>tx2 GM</title></head><body>` +
		`<h1>tx2 GM</h1><ul>` +
		`<li><a href="/gm/api/online">online chars</a></li>` +
		`<li><a href="/gm/api/kick">kick</a></li>` +
		`<li><a href="/gm/api/give">give</a></li>` +
		`<li><a href="/gm/api/spawn">spawn</a></li>` +
		`<li><a href="/gm/api/npcs">npc list</a></li>` +
		`<li><a href="/gm/api/bots">bots</a></li>` +
		`<li><a href="/diag">diag</a></li>` +
		`</ul></body></html>`
}

// ---------------------------------------------------------------- spawned persistence

func spawnedPersistDir() string { return config.EnvStr("TW2_SPAWNED_DIR", "data/spawned") }

func spawnedPersistPathOf(space uint32) string {
	return filepath.Join(spawnedPersistDir(), fmt.Sprintf("spawned_%d.json", space))
}

func spawnedPersistLoad(space uint32) *spawnedPersistDoc {
	data, err := os.ReadFile(spawnedPersistPathOf(space))
	if err != nil {
		return nil
	}
	var doc spawnedPersistDoc
	if err := json.Unmarshal(data, &doc); err != nil {
		return nil
	}
	return &doc
}

// spawnedPersistMu serializes the load-modify-save sequences on the
// spawned_<space>.json files (auditgmfollow finding 5: concurrent patrol/rest
// on one space used to be last-saver-wins). RMW callers hold it; the boot
// reader does not need it.
var spawnedPersistMu sync.Mutex

func spawnedPersistSave(doc *spawnedPersistDoc) error {
	if doc == nil {
		return fmt.Errorf("nil doc")
	}
	if err := os.MkdirAll(spawnedPersistDir(), 0o755); err != nil {
		return err
	}
	data, err := json.MarshalIndent(doc, "", "  ")
	if err != nil {
		return err
	}
	// auditgmfollow finding 5: temp+rename so a mid-write crash cannot leave a
	// truncated spawned_<space>.json (boot skips docs that fail to parse).
	path := spawnedPersistPathOf(doc.Space)
	tmp := path + ".tmp"
	if err := os.WriteFile(tmp, data, 0o644); err != nil {
		os.Remove(tmp)
		return err
	}
	if err := os.Rename(tmp, path); err != nil {
		os.Remove(tmp)
		return err
	}
	return nil
}

// loadAoiRadius reads data/aoi.xml (original: player=150 monster=60) and sets
// the squared AoI range used by aoiEnter/aoiBroadcastPos. Falls back to 150^2.
func (s *Server) loadAoiRadius() {
	p := config.EnvStr("TW2_AOI_XML", "data/aoi.xml")
	s.aoiR2 = 22500.0
	if f, err := config.LoadAoiRadius(p); err == nil && f != nil && f.Player != nil && *f.Player > 0 {
		s.aoiR2 = float64(*f.Player * *f.Player)
	}
	slog.Printf("aoi radius: r2=%.0f (%s)", s.aoiR2, p)
	// G2: the original runs a real aoi.Space interest grid (Add/Move/Remove
	// + reconcileLocked with seen/observers/forced maps, aoi--__*Space.*
	// @0x7d6520..0x7d9fe0). Mirror every world entry into it; player cells
	// use radius 150 (aoi.xml player=150), non-session entries (NPC/monster)
	// 60 (aoi.xml monster=60). inRange semantics (aoi--__*Space.inRange
	// @0x7d88a0): XZ squared distance <= (RangeXZ+margin)^2, plus a Y band
	// |dy| <= RangeY when RangeY > 0 (0 = unlimited).
	if s.grid != nil {
		s.grid.ents = map[uint32]*aoi.Entity{}
		s.grid.sp = aoi.NewSpace(1, aoi.Options{
			RadiusXZ: math.Sqrt(s.aoiR2),
			MarginXZ: 0,
			Hooks:    s.grid,
		})
	}
}

// peerPort: UDP port of a peer address (0 on nil).
func peerPort(a *net.UDPAddr) int {
	if a == nil {
		return 0
	}
	return a.Port
}

// sameHostAlias: 兩個位址是否可視為同一 client——完全相同，或一端 loopback
// 而另一端是本機任一網卡位址（tw2.exe 同機測試：socket 綁 wildcard，
// 目標位址決定源址 → 127.0.0.1 ↔ 192.168.100.x 兩種 key 並存）。
func sameHostAlias(a, b net.IP) bool {
	if a == nil || b == nil || a.Equal(b) {
		return a != nil && b != nil
	}
	if !(a.IsLoopback() || b.IsLoopback()) {
		return false
	}
	other := b
	if b.IsLoopback() {
		other = a
	}
	addrs, err := net.InterfaceAddrs()
	if err != nil {
		return false
	}
	for _, ad := range addrs {
		if ipn, ok := ad.(*net.IPNet); ok && ipn.IP.Equal(other) {
			return true
		}
	}
	return false
}

// findAliasSessionLocked: 找可合併的既有 login session（同 port、同機
// 別名位址、30 秒內活躍）。帶登入狀態（Account 非空）者優先。
func findAliasSessionLocked(sessions map[string]*session.Session, peer *net.UDPAddr) *session.Session {
	var best *session.Session
	var bestSeen time.Time
	for _, cand := range sessions {
		if cand == nil || peerPort(cand.LoginPeer) != peer.Port {
			continue
		}
		if !sameHostAlias(cand.LoginPeer.IP, peer.IP) {
			continue
		}
		if time.Since(cand.LastSeen) > 30*time.Second {
			continue
		}
		if cand.LastSeen.After(bestSeen) {
			best, bestSeen = cand, cand.LastSeen
		}
	}
	return best
}
