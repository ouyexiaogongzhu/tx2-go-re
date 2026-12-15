// cluster implements the tw2 service-mesh control plane: a registry
// (tw2ctl/registry host) plus per-node persistent connections with hello
// handshake, pings, service roster propagation and typed envelopes.
//
// Frame wire: u32 LE length + payload; payload = u8 envelope type + body.
// Body encoders are little-endian, strings = u16 len + bytes.
package cluster

import (
	"encoding/binary"
	"errors"
	"fmt"
	"io"
	"math"
	"net"
	"sync/atomic"
	"time"
)

// Envelope type ids (behavior-inferred: sequential registry of recovered
// As*/Encode symbol names).
const (
	TypeHello         uint8 = 1
	TypeHelloAck      uint8 = 2
	TypeProbe         uint8 = 3
	TypeProbeAck      uint8 = 4
	TypeSvcChange     uint8 = 5
	TypeShutdown      uint8 = 6
	TypeChatFwd       uint8 = 7
	TypeChatBcast     uint8 = 8
	TypeFriendTP      uint8 = 9
	TypeSessionGrant  uint8 = 10
	TypeSessionMig    uint8 = 11
	TypeSessionMigAck uint8 = 12
	TypeTeamAsk       uint8 = 13
	TypeTeamReq       uint8 = 14
	TypeTeamRoster    uint8 = 15
	TypeTeamRst       uint8 = 16
	TypeStats         uint8 = 17
	TypeCharOnline    uint8 = 18
	TypeWorldClockReq uint8 = 19
	TypeWorldClockAck uint8 = 20
	TypeQueryAck      uint8 = 21
)

// Kind names (behavior-inferred from tw2 service binaries).
const (
	KindUnknown  Kind = 0
	KindRegistry Kind = 1
	KindDBMgr    Kind = 2
	KindGate     Kind = 3
	KindMap      Kind = 4
	KindGame     Kind = 5
	KindChat     Kind = 6
	KindTeam     Kind = 7
	KindActCode  Kind = 8
	KindGM       Kind = 9
	KindMini     Kind = 10
	KindNative   Kind = 11
	KindServer   Kind = 12
	KindCtl      Kind = 13
)

func (k Kind) String() string {
	switch k {
	case KindRegistry:
		return "registry"
	case KindDBMgr:
		return "dbmgr"
	case KindGate:
		return "gate"
	case KindMap:
		return "map"
	case KindGame:
		return "game"
	case KindChat:
		return "chat"
	case KindTeam:
		return "team"
	case KindActCode:
		return "actcode"
	case KindGM:
		return "gm"
	case KindMini:
		return "mini"
	case KindNative:
		return "native"
	case KindServer:
		return "server"
	case KindCtl:
		return "ctl"
	}
	return "unknown"
}

func Kind_String(k Kind) string { return Kind(k).String() }

func (c ChatChannel) String() string {
	switch c {
	case 0:
		return "world"
	case 1:
		return "say"
	case 2:
		return "shout"
	case 3:
		return "team"
	case 4:
		return "guild"
	}
	return fmt.Sprintf("chan%d", uint8(c))
}

func ChatChannel_String(c ChatChannel) string { return c.String() }

// ------------------------------------------------------------ message types
// (missing from the GoReSym types.go reconstruction; fields inferred from
// the encoder symbol set and sibling structs.)

type HelloAck struct {
	ID     uint32
	BootMS int64
	Accept bool
}

type Probe struct {
	Seq    uint32
	BeatMS int64
}

type SvcChange struct {
	Up  bool
	Svc Service
}

type Shutdown struct {
	Reason string
	MS     int64
}

type Stats struct {
	Players int
	Spaces  []uint32
	BootMS  int64
	CPUPct  float64
}

type CharOnline struct {
	Account  string
	CharDBID int64
	EID      int32
	Space    uint32
	Online   bool
}

type WorldClockReq struct {
	RequestID uint32
	NowMS     int64
}

type WorldClockAck struct {
	RequestID uint32
	ServerMS  int64
	Rate      float64
}

type QueryAck struct {
	RequestID uint32
	Payload   []byte
}

type SessionGrant struct {
	Account   string
	LoginKey  uint32
	BaseKey   uint32
	ServerSeq uint32
	Space     uint32
	Address   string
}

type SessionMigrateAck struct {
	RequestID uint32
	OK        bool
	ToSpace   uint32
}

type TeamAsk struct {
	From   string
	To     string
	Op     uint8 // 0=invite 1=apply 2=accept 3=reject
	TeamID uint32
	Seq    uint32
}

type TeamRoster struct {
	TeamID  uint32
	Name    string
	Leader  string
	Assign  int
	Members []TeamPeer
}

type TeamRst struct {
	OK      bool
	TeamID  uint32
	Reason  string
	Members []TeamPeer
}

type ChatBcast struct {
	SenderEID  uint32
	SenderName string
	School     uint8
	Team       uint32
	Target     string
	Channel    ChatChannel
	Text       string
	Space      uint32
}

// ------------------------------------------------------------ reader/writer

func (r *reader) need(n int) {
	if r.err != nil {
		return
	}
	if len(r.b)-r.pos < n {
		r.err = io.ErrUnexpectedEOF
	}
}

func (r *reader) u8() uint8 {
	r.need(1)
	if r.err != nil {
		return 0
	}
	v := r.b[r.pos]
	r.pos++
	return v
}

func (r *reader) u16() uint16 {
	r.need(2)
	if r.err != nil {
		return 0
	}
	v := binary.LittleEndian.Uint16(r.b[r.pos:])
	r.pos += 2
	return v
}

func (r *reader) u32() uint32 {
	r.need(4)
	if r.err != nil {
		return 0
	}
	v := binary.LittleEndian.Uint32(r.b[r.pos:])
	r.pos += 4
	return v
}

func (r *reader) u64() uint64 {
	r.need(8)
	if r.err != nil {
		return 0
	}
	v := binary.LittleEndian.Uint64(r.b[r.pos:])
	r.pos += 8
	return v
}

func (r *reader) f64() float64 { return math.Float64frombits(r.u64()) }

func (r *reader) str() string {
	n := int(r.u16())
	r.need(n)
	if r.err != nil {
		return ""
	}
	s := string(r.b[r.pos : r.pos+n])
	r.pos += n
	return s
}

func (r *reader) bytes() []byte {
	n := int(r.u32())
	r.need(n)
	if r.err != nil {
		return nil
	}
	b := append([]byte(nil), r.b[r.pos:r.pos+n]...)
	r.pos += n
	return b
}

func (r *reader) bool() bool { return r.u8() != 0 }

// ------------------------------------------------------------ framing

// WriteFrame writes u32 LE length + payload.
func WriteFrame(w io.Writer, payload []byte) error {
	var h [4]byte
	binary.LittleEndian.PutUint32(h[:], uint32(len(payload)))
	if _, err := w.Write(h[:]); err != nil {
		return err
	}
	_, err := w.Write(payload)
	return err
}

// ReadFrame reads one length-prefixed frame.
func ReadFrame(r io.Reader) ([]byte, error) {
	var h [4]byte
	if _, err := io.ReadFull(r, h[:]); err != nil {
		return nil, err
	}
	n := binary.LittleEndian.Uint32(h[:])
	if n == 0 || n > 16<<20 {
		return nil, fmt.Errorf("cluster: bad frame length %d", n)
	}
	buf := make([]byte, n)
	if _, err := io.ReadFull(r, buf); err != nil {
		return nil, err
	}
	return buf, nil
}

// Parse splits a frame payload into envelope type + body reader.
func Parse(payload []byte) (*Envelop, error) {
	if len(payload) < 1 {
		return nil, errors.New("cluster: empty envelope")
	}
	return &Envelop{Type: payload[0], body: &reader{b: payload[1:], pos: 0}}, nil
}

// ------------------------------------------------------------ envelopes

func (e *Envelop) Err() error {
	if e == nil || e.body == nil {
		return errors.New("cluster: nil envelope")
	}
	return e.body.err
}

func (e *Envelop) AsHello() (Hello, bool) {
	if e.Type != TypeHello {
		return Hello{}, false
	}
	r := e.body
	h := Hello{Kind: Kind(r.u8()), Name: r.str(), Addr: r.str()}
	n := int(r.u16())
	h.Spaces = make([]uint32, n)
	for i := 0; i < n; i++ {
		h.Spaces[i] = r.u32()
	}
	return h, e.Err() == nil
}

func (e *Envelop) AsHelloAck() (HelloAck, bool) {
	if e.Type != TypeHelloAck {
		return HelloAck{}, false
	}
	r := e.body
	a := HelloAck{ID: r.u32(), BootMS: int64(r.u64()), Accept: r.bool()}
	return a, e.Err() == nil
}

func (e *Envelop) AsProbe() (Probe, bool) {
	if e.Type != TypeProbe {
		return Probe{}, false
	}
	r := e.body
	p := Probe{Seq: r.u32(), BeatMS: int64(r.u64())}
	return p, e.Err() == nil
}

func (e *Envelop) AsProbeAck() (ProbeAck, bool) {
	if e.Type != TypeProbeAck {
		return ProbeAck{}, false
	}
	r := e.body
	p := ProbeAck{Target: r.u32(), Seq: r.u32(), BeatAgeMS: uint32(r.u64()), Flags: r.u8()}
	return p, e.Err() == nil
}

func (e *Envelop) AsSvcChange() (SvcChange, bool) {
	if e.Type != TypeSvcChange {
		return SvcChange{}, false
	}
	r := e.body
	c := SvcChange{Up: r.bool(), Svc: readSvc(r)}
	return c, e.Err() == nil
}

func (e *Envelop) AsShutdown() (Shutdown, bool) {
	if e.Type != TypeShutdown {
		return Shutdown{}, false
	}
	r := e.body
	s := Shutdown{Reason: r.str(), MS: int64(r.u64())}
	return s, e.Err() == nil
}

func (e *Envelop) AsChatFwd() (ChatFwd, bool) {
	if e.Type != TypeChatFwd {
		return ChatFwd{}, false
	}
	r := e.body
	c := ChatFwd{
		SenderEID: r.u32(), SenderName: r.str(), School: r.u8(), Team: r.u32(),
		Target: r.str(), Channel: ChatChannel(r.u8()), Text: r.str(), Space: r.u32(),
	}
	return c, e.Err() == nil
}

func (e *Envelop) AsChatBcast() (ChatBcast, bool) {
	if e.Type != TypeChatBcast {
		return ChatBcast{}, false
	}
	r := e.body
	c := ChatBcast{
		SenderEID: r.u32(), SenderName: r.str(), School: r.u8(), Team: r.u32(),
		Target: r.str(), Channel: ChatChannel(r.u8()), Text: r.str(), Space: r.u32(),
	}
	return c, e.Err() == nil
}

func (e *Envelop) AsFriendTP() (FriendTP, bool) {
	if e.Type != TypeFriendTP {
		return FriendTP{}, false
	}
	r := e.body
	f := FriendTP{
		Target: r.u32(), From: r.u32(), Op: r.u8(), Seq: r.u32(), Name: r.str(),
		Space: r.u32(), X: r.f64(), Y: r.f64(), Z: r.f64(), Yaw: r.f64(), Peer: r.str(),
	}
	return f, e.Err() == nil
}

func (e *Envelop) AsSessionGrant() (SessionGrant, bool) {
	if e.Type != TypeSessionGrant {
		return SessionGrant{}, false
	}
	r := e.body
	g := SessionGrant{
		Account: r.str(), LoginKey: r.u32(), BaseKey: r.u32(), ServerSeq: r.u32(),
		Space: r.u32(), Address: r.str(),
	}
	return g, e.Err() == nil
}

func (e *Envelop) AsSessionMigrate() (SessionMigrate, bool) {
	if e.Type != TypeSessionMig {
		return SessionMigrate{}, false
	}
	r := e.body
	m := SessionMigrate{
		Target: r.u32(), From: r.u32(), Tag: r.str(), Account: r.str(),
		ToSpace: r.u32(), TX: r.f64(), TY: r.f64(), TZ: r.f64(),
		RequestID: r.u32(), LoginKey: r.u32(), BaseKey: r.u32(), ServerSeq: r.u32(),
		AvatarID: int32(r.u32()), CharDBID: int64(r.u64()), Selected: r.str(),
		PreEnter: r.u8(), FromSpace: r.u32(), HellSlot: int32(r.u32()),
	}
	return m, e.Err() == nil
}

func (e *Envelop) AsSessionMigrateAck() (SessionMigrateAck, bool) {
	if e.Type != TypeSessionMigAck {
		return SessionMigrateAck{}, false
	}
	r := e.body
	a := SessionMigrateAck{RequestID: r.u32(), OK: r.bool(), ToSpace: r.u32()}
	return a, e.Err() == nil
}

func (e *Envelop) AsTeamAsk() (TeamAsk, bool) {
	if e.Type != TypeTeamAsk {
		return TeamAsk{}, false
	}
	r := e.body
	t := TeamAsk{From: r.str(), To: r.str(), Op: r.u8(), TeamID: r.u32(), Seq: r.u32()}
	return t, e.Err() == nil
}

func (e *Envelop) AsTeamReq() (TeamAsk, bool) {
	if e.Type != TypeTeamReq {
		return TeamAsk{}, false
	}
	return e.AsTeamAsk()
}

func (e *Envelop) AsTeamRoster() (TeamRoster, bool) {
	if e.Type != TypeTeamRoster {
		return TeamRoster{}, false
	}
	r := e.body
	t := TeamRoster{TeamID: r.u32(), Name: r.str(), Leader: r.str(), Assign: int(r.u32())}
	t.Members = readTeamPeers(r)
	return t, e.Err() == nil
}

func (e *Envelop) AsTeamRst() (TeamRst, bool) {
	if e.Type != TypeTeamRst {
		return TeamRst{}, false
	}
	r := e.body
	t := TeamRst{OK: r.bool(), TeamID: r.u32(), Reason: r.str()}
	t.Members = readTeamPeers(r)
	return t, e.Err() == nil
}

func (e *Envelop) AsStats() (Stats, bool) {
	if e.Type != TypeStats {
		return Stats{}, false
	}
	r := e.body
	s := Stats{Players: int(r.u32()), BootMS: int64(r.u64()), CPUPct: r.f64()}
	n := int(r.u16())
	s.Spaces = make([]uint32, n)
	for i := 0; i < n; i++ {
		s.Spaces[i] = r.u32()
	}
	return s, e.Err() == nil
}

func (e *Envelop) AsCharOnline() (CharOnline, bool) {
	if e.Type != TypeCharOnline {
		return CharOnline{}, false
	}
	r := e.body
	c := CharOnline{Account: r.str(), CharDBID: int64(r.u64()), EID: int32(r.u32()), Space: r.u32(), Online: r.bool()}
	return c, e.Err() == nil
}

func (e *Envelop) AsWorldClockReq() (WorldClockReq, bool) {
	if e.Type != TypeWorldClockReq {
		return WorldClockReq{}, false
	}
	r := e.body
	w := WorldClockReq{RequestID: r.u32(), NowMS: int64(r.u64())}
	return w, e.Err() == nil
}

func (e *Envelop) AsWorldClockAck() (WorldClockAck, bool) {
	if e.Type != TypeWorldClockAck {
		return WorldClockAck{}, false
	}
	r := e.body
	w := WorldClockAck{RequestID: r.u32(), ServerMS: int64(r.u64()), Rate: r.f64()}
	return w, e.Err() == nil
}

func (e *Envelop) AsQueryAck() (QueryAck, bool) {
	if e.Type != TypeQueryAck {
		return QueryAck{}, false
	}
	r := e.body
	q := QueryAck{RequestID: r.u32(), Payload: r.bytes()}
	return q, e.Err() == nil
}

// ------------------------------------------------------------ encoders

func putU16(v uint16) []byte {
	var b [2]byte
	binary.LittleEndian.PutUint16(b[:], v)
	return b[:]
}

func putU32(v uint32) []byte {
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], v)
	return b[:]
}

func putU64(v uint64) []byte {
	var b [8]byte
	binary.LittleEndian.PutUint64(b[:], v)
	return b[:]
}

func putF64(v float64) []byte { return putU64(math.Float64bits(v)) }

func putStr(s string) []byte {
	out := putU16(uint16(len(s)))
	return append(out, s...)
}

func putBytes(b []byte) []byte {
	out := putU32(uint32(len(b)))
	return append(out, b...)
}

func envelope(t uint8, body []byte) []byte {
	out := make([]byte, 0, len(body)+1)
	out = append(out, t)
	return append(out, body...)
}

func (h Hello) Encode() []byte {
	body := []byte{byte(h.Kind)}
	body = append(body, putStr(h.Name)...)
	body = append(body, putStr(h.Addr)...)
	body = append(body, putU16(uint16(len(h.Spaces)))...)
	for _, s := range h.Spaces {
		body = append(body, putU32(s)...)
	}
	return envelope(TypeHello, body)
}

func Hello_Encode(h Hello) []byte { return h.Encode() }

func (h HelloAck) Encode() []byte {
	body := putU32(h.ID)
	body = append(body, putU64(uint64(h.BootMS))...)
	if h.Accept {
		body = append(body, 1)
	} else {
		body = append(body, 0)
	}
	return envelope(TypeHelloAck, body)
}

func HelloAck_Encode(h HelloAck) []byte { return h.Encode() }

func (p Probe) Encode() []byte {
	body := putU32(p.Seq)
	return append(body, putU64(uint64(p.BeatMS))...)
}

func Probe_Encode(p Probe) []byte { return p.Encode() }

func (p ProbeAck) Encode() []byte {
	body := putU32(p.Target)
	body = append(body, putU32(p.Seq)...)
	body = append(body, putU64(uint64(p.BeatAgeMS))...)
	return append(body, p.Flags)
}

func ProbeAck_Encode(p ProbeAck) []byte { return p.Encode() }

func (s SvcChange) Encode() []byte {
	body := []byte{}
	if s.Up {
		body = append(body, 1)
	} else {
		body = append(body, 0)
	}
	return append(body, writeSvc(s.Svc)...)
}

func SvcChange_Encode(s SvcChange) []byte { return s.Encode() }

func (s Shutdown) Encode() []byte {
	body := putStr(s.Reason)
	return append(body, putU64(uint64(s.MS))...)
}

func Shutdown_Encode(s Shutdown) []byte { return s.Encode() }

func (s Stats) Encode() []byte {
	body := putU32(uint32(s.Players))
	body = append(body, putU64(uint64(s.BootMS))...)
	body = append(body, putF64(s.CPUPct)...)
	body = append(body, putU16(uint16(len(s.Spaces)))...)
	for _, sp := range s.Spaces {
		body = append(body, putU32(sp)...)
	}
	return envelope(TypeStats, body)
}

func Stats_Encode(s Stats) []byte { return s.Encode() }

func (c ChatFwd) Encode() []byte {
	body := putU32(c.SenderEID)
	body = append(body, putStr(c.SenderName)...)
	body = append(body, c.School)
	body = append(body, putU32(c.Team)...)
	body = append(body, putStr(c.Target)...)
	body = append(body, byte(c.Channel))
	body = append(body, putStr(c.Text)...)
	return append(body, putU32(c.Space)...)
}

func ChatFwd_Encode(c ChatFwd) []byte { return c.Encode() }

func (c ChatBcast) Encode() []byte {
	body := putU32(c.SenderEID)
	body = append(body, putStr(c.SenderName)...)
	body = append(body, c.School)
	body = append(body, putU32(c.Team)...)
	body = append(body, putStr(c.Target)...)
	body = append(body, byte(c.Channel))
	body = append(body, putStr(c.Text)...)
	return append(body, putU32(c.Space)...)
}

func ChatBcast_Encode(c ChatBcast) []byte { return c.Encode() }

func (f FriendTP) Encode() []byte {
	body := putU32(f.Target)
	body = append(body, putU32(f.From)...)
	body = append(body, f.Op)
	body = append(body, putU32(f.Seq)...)
	body = append(body, putStr(f.Name)...)
	body = append(body, putU32(f.Space)...)
	body = append(body, putF64(f.X)...)
	body = append(body, putF64(f.Y)...)
	body = append(body, putF64(f.Z)...)
	body = append(body, putF64(f.Yaw)...)
	return append(body, putStr(f.Peer)...)
}

func FriendTP_Encode(f FriendTP) []byte { return f.Encode() }

func (g SessionGrant) Encode() []byte {
	body := putStr(g.Account)
	body = append(body, putU32(g.LoginKey)...)
	body = append(body, putU32(g.BaseKey)...)
	body = append(body, putU32(g.ServerSeq)...)
	body = append(body, putU32(g.Space)...)
	return append(body, putStr(g.Address)...)
}

func SessionGrant_Encode(g SessionGrant) []byte { return g.Encode() }

func (m SessionMigrate) Encode() []byte {
	body := putU32(m.Target)
	body = append(body, putU32(m.From)...)
	body = append(body, putStr(m.Tag)...)
	body = append(body, putStr(m.Account)...)
	body = append(body, putU32(m.ToSpace)...)
	body = append(body, putF64(m.TX)...)
	body = append(body, putF64(m.TY)...)
	body = append(body, putF64(m.TZ)...)
	body = append(body, putU32(m.RequestID)...)
	body = append(body, putU32(m.LoginKey)...)
	body = append(body, putU32(m.BaseKey)...)
	body = append(body, putU32(m.ServerSeq)...)
	body = append(body, putU32(uint32(m.AvatarID))...)
	body = append(body, putU64(uint64(m.CharDBID))...)
	body = append(body, putStr(m.Selected)...)
	body = append(body, m.PreEnter)
	body = append(body, putU32(m.FromSpace)...)
	return append(body, putU32(uint32(m.HellSlot))...)
}

func SessionMigrate_Encode(m SessionMigrate) []byte { return m.Encode() }

func (a SessionMigrateAck) Encode() []byte {
	body := putU32(a.RequestID)
	if a.OK {
		body = append(body, 1)
	} else {
		body = append(body, 0)
	}
	return append(body, putU32(a.ToSpace)...)
}

func SessionMigrateAck_Encode(a SessionMigrateAck) []byte { return a.Encode() }

func (t TeamAsk) Encode() []byte {
	body := putStr(t.From)
	body = append(body, putStr(t.To)...)
	body = append(body, t.Op)
	body = append(body, putU32(t.TeamID)...)
	return append(body, putU32(t.Seq)...)
}

func TeamAsk_Encode(t TeamAsk) []byte { return t.Encode() }

func (t TeamRoster) Encode() []byte {
	body := putU32(t.TeamID)
	body = append(body, putStr(t.Name)...)
	body = append(body, putStr(t.Leader)...)
	body = append(body, putU32(uint32(t.Assign))...)
	return append(body, writeTeamPeers(t.Members)...)
}

func TeamRoster_Encode(t TeamRoster) []byte { return t.Encode() }

func (t TeamRst) Encode() []byte {
	body := []byte{}
	if t.OK {
		body = append(body, 1)
	} else {
		body = append(body, 0)
	}
	body = append(body, putU32(t.TeamID)...)
	body = append(body, putStr(t.Reason)...)
	return append(body, writeTeamPeers(t.Members)...)
}

func TeamRst_Encode(t TeamRst) []byte { return t.Encode() }

func (c CharOnline) Encode() []byte {
	body := putStr(c.Account)
	body = append(body, putU64(uint64(c.CharDBID))...)
	body = append(body, putU32(uint32(c.EID))...)
	body = append(body, putU32(c.Space)...)
	if c.Online {
		body = append(body, 1)
	} else {
		body = append(body, 0)
	}
	return envelope(TypeCharOnline, body)
}

func CharOnline_Encode(c CharOnline) []byte { return c.Encode() }

func (w WorldClockReq) Encode() []byte {
	return envelope(TypeWorldClockReq, append(putU32(w.RequestID), putU64(uint64(w.NowMS))...))
}

func WorldClockReq_Encode(w WorldClockReq) []byte { return w.Encode() }

func (w WorldClockAck) Encode() []byte {
	body := putU32(w.RequestID)
	body = append(body, putU64(uint64(w.ServerMS))...)
	return append(body, putF64(w.Rate)...)
}

func WorldClockAck_Encode(w WorldClockAck) []byte { return w.Encode() }

func (q QueryAck) Encode() []byte {
	return envelope(TypeQueryAck, append(putU32(q.RequestID), putBytes(q.Payload)...))
}

func QueryAck_Encode(q QueryAck) []byte { return q.Encode() }

// Beat returns the ping payload (server ms timestamp).
func Beat(nowMS int64) []byte { return envelope(TypeProbe, putU64(uint64(nowMS))) }

// BeatAge returns the age in ms of a boot timestamp.
func BeatAge(bootMS int64) int64 {
	if bootMS <= 0 {
		return 0
	}
	return time.Now().UnixMilli() - bootMS
}

// ------------------------------------------------------------ service codec

func writeSvc(s Service) []byte {
	body := putU32(s.ID)
	body = append(body, byte(s.Kind))
	body = append(body, putStr(s.Name)...)
	body = append(body, putStr(s.Addr)...)
	body = append(body, putU64(uint64(s.BootMS))...)
	body = append(body, putU32(uint32(s.Players))...)
	body = append(body, putU16(uint16(len(s.Spaces)))...)
	for _, sp := range s.Spaces {
		body = append(body, putU32(sp)...)
	}
	return body
}

func readSvc(r *reader) Service {
	var s Service
	s.ID = r.u32()
	s.Kind = Kind(r.u8())
	s.Name = r.str()
	s.Addr = r.str()
	s.BootMS = int64(r.u64())
	s.Players = int(r.u32())
	n := int(r.u16())
	s.Spaces = make([]uint32, n)
	for i := 0; i < n; i++ {
		s.Spaces[i] = r.u32()
	}
	return s
}

func writeSvcs(svcs []Service) []byte {
	body := putU16(uint16(len(svcs)))
	for _, s := range svcs {
		body = append(body, writeSvc(s)...)
	}
	return body
}

func readSvcs(r *reader) []Service {
	n := int(r.u16())
	svcs := make([]Service, 0, n)
	for i := 0; i < n; i++ {
		svcs = append(svcs, readSvc(r))
	}
	return svcs
}

func writeTeamPeer(p TeamPeer) []byte {
	body := putStr(p.Name)
	body = append(body, putU64(uint64(p.CharDBID))...)
	body = append(body, putU32(uint32(p.EID))...)
	body = append(body, putU32(uint32(p.Level))...)
	body = append(body, putU32(uint32(p.School))...)
	body = append(body, putU32(uint32(p.Sex))...)
	body = append(body, putU32(uint32(p.Head))...)
	body = append(body, putU32(uint32(p.HeadStar))...)
	body = append(body, putU32(uint32(p.Face))...)
	body = append(body, putU32(uint32(p.Hair))...)
	body = append(body, putU32(uint32(p.HairColor))...)
	body = append(body, putU32(p.Space)...)
	for _, v := range p.Pos {
		body = append(body, putF64(v)...)
	}
	return body
}

func readTeamPeer(r *reader) TeamPeer {
	var p TeamPeer
	p.Name = r.str()
	p.CharDBID = int64(r.u64())
	p.EID = int32(r.u32())
	p.Level = int(r.u32())
	p.School = int(r.u32())
	p.Sex = int(r.u32())
	p.Head = int(r.u32())
	p.HeadStar = int(r.u32())
	p.Face = int(r.u32())
	p.Hair = int(r.u32())
	p.HairColor = int(r.u32())
	p.Space = r.u32()
	for i := 0; i < 3; i++ {
		p.Pos[i] = r.f64()
	}
	return p
}

func readTeamPeers(r *reader) []TeamPeer {
	n := int(r.u16())
	out := make([]TeamPeer, 0, n)
	for i := 0; i < n; i++ {
		out = append(out, readTeamPeer(r))
	}
	return out
}

func writeTeamPeers(ps []TeamPeer) []byte {
	body := putU16(uint16(len(ps)))
	for _, p := range ps {
		body = append(body, writeTeamPeer(p)...)
	}
	return body
}

func writeTeamSnapshot(t TeamSnapshot) []byte {
	body := putU32(t.ID)
	body = append(body, putStr(t.Name)...)
	body = append(body, putU32(uint32(t.Assign))...)
	body = append(body, putStr(t.Leader)...)
	return append(body, writeTeamPeers(t.Members)...)
}

func readTeamSnapshot(r *reader) TeamSnapshot {
	var t TeamSnapshot
	t.ID = r.u32()
	t.Name = r.str()
	t.Assign = int(r.u32())
	t.Leader = r.str()
	t.Members = readTeamPeers(r)
	return t
}

// ------------------------------------------------------------ node

func init() {}

// Dial connects to a registry/node and performs the hello handshake.
func Dial(addr string, hello Hello, log Logger, pingMS int, onMsg func(*Envelop), onSvc func(Service, bool), onConn func(bool)) (*Node, error) {
	nc, err := net.DialTimeout("tcp", addr, 5*time.Second)
	if err != nil {
		return nil, err
	}
	if log == nil {
		log = nopLogger{}
	}
	if pingMS <= 0 {
		pingMS = 2000
	}
	n := &Node{
		log:    log,
		addr:   addr,
		hello:  hello,
		pingMS: pingMS,
		conn:   nc,
		svcs:   []Service{},
		stopCh: make(chan struct{}),
		onMsg:  onMsg,
		onSvc:  onSvc,
		onConn: onConn,
		bootMS: time.Now().UnixMilli(),
	}
	if err := n.handshake(); err != nil {
		_ = nc.Close()
		return nil, err
	}
	go n.readLoop()
	go n.pingLoop()
	go n.reconnectLoop()
	return n, nil
}

// DialRetry keeps dialing until success or stop.
func DialRetry(addr string, hello Hello, log Logger, pingMS int, onMsg func(*Envelop), onSvc func(Service, bool), onConn func(bool), stop <-chan struct{}) (*Node, error) {
	for {
		n, err := Dial(addr, hello, log, pingMS, onMsg, onSvc, onConn)
		if err == nil {
			return n, nil
		}
		select {
		case <-stop:
			return nil, err
		case <-time.After(time.Second):
		}
	}
}

type nopLogger struct{}

func (nopLogger) Error(string, error) {}
func (nopLogger) Info(string)         {}

func (s *Node) handshake() error {
	payload := s.hello.Encode()
	if err := WriteFrame(s.conn, payload); err != nil {
		return err
	}
	frame, err := ReadFrame(s.conn)
	if err != nil {
		return err
	}
	env, err := Parse(frame)
	if err != nil {
		return err
	}
	if _, ok := env.AsHelloAck(); !ok {
		return fmt.Errorf("cluster: unexpected handshake reply type %d", env.Type)
	}
	if ack, ok := env.AsHelloAck(); ok {
		s.id = ack.ID
	}
	return nil
}

// ID returns the registry-assigned node id.
func (s *Node) ID() uint32 {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.id
}

// Send writes one envelope frame.
func (s *Node) Send(payload []byte) error {
	s.wmu.Lock()
	defer s.wmu.Unlock()
	s.mu.Lock()
	nc := s.conn
	s.mu.Unlock()
	if nc == nil {
		return errors.New("cluster: node closed")
	}
	return WriteFrame(nc, payload)
}

// SendEnvelop frames and sends a pre-encoded envelope.
func (s *Node) SendEnvelop(env []byte) error { return s.Send(env) }

// ServiceOf returns the registered service by name.
func (s *Node) ServiceOf(name string) (Service, bool) {
	s.mu.Lock()
	defer s.mu.Unlock()
	for _, sv := range s.svcs {
		if sv.Name == name {
			return sv, true
		}
	}
	return Service{}, false
}

// Services returns the current roster.
func (s *Node) Services() []Service {
	s.mu.Lock()
	defer s.mu.Unlock()
	return append([]Service(nil), s.svcs...)
}

// Probe sends a probe and waits for the ack.
func (s *Node) Probe() (ProbeAck, error) {
	s.probeSeq++
	seq := s.probeSeq
	p := Probe{Seq: seq, BeatMS: time.Now().UnixMilli()}
	if err := s.Send(p.Encode()); err != nil {
		return ProbeAck{}, err
	}
	deadline := time.Now().Add(3 * time.Second)
	for time.Now().Before(deadline) {
		frame, err := ReadFrame(s.conn)
		if err != nil {
			return ProbeAck{}, err
		}
		env, err := Parse(frame)
		if err != nil {
			continue
		}
		if ack, ok := env.AsProbeAck(); ok && ack.Seq == seq {
			return ack, nil
		}
		if s.onMsg != nil {
			s.onMsg(env)
		}
	}
	return ProbeAck{}, errors.New("cluster: probe timeout")
}

// ReportStats pushes service stats to the registry.
func (s *Node) ReportStats(st Stats) error {
	return s.Send(st.Encode())
}

// Close shuts the node down.
func (s *Node) Close() {
	s.once.Do(func() {
		s.mu.Lock()
		s.closed = true
		nc := s.conn
		s.conn = nil
		s.mu.Unlock()
		close(s.stopCh)
		if nc != nil {
			_ = nc.Close()
		}
		if s.onConn != nil {
			s.onConn(false)
		}
	})
	s.wg.Wait()
}

func (s *Node) readLoop() {
	for {
		select {
		case <-s.stopCh:
			return
		default:
		}
		s.mu.Lock()
		nc := s.conn
		s.mu.Unlock()
		if nc == nil {
			return
		}
		frame, err := ReadFrame(nc)
		if err != nil {
			s.handleDown()
			return
		}
		env, err := Parse(frame)
		if err != nil {
			continue
		}
		if env.Type == TypeSvcChange {
			if sc, ok := env.AsSvcChange(); ok {
				s.mu.Lock()
				if sc.Up {
					s.svcs = append(s.svcs, sc.Svc)
				} else {
					var out []Service
					for _, sv := range s.svcs {
						if sv.ID != sc.Svc.ID {
							out = append(out, sv)
						}
					}
					s.svcs = out
				}
				s.mu.Unlock()
				if s.onSvc != nil {
					s.onSvc(sc.Svc, sc.Up)
				}
				continue
			}
		}
		if s.onMsg != nil {
			s.onMsg(env)
		}
	}
}

func (s *Node) pingLoop() {
	t := time.NewTicker(time.Duration(s.pingMS) * time.Millisecond)
	defer t.Stop()
	for {
		select {
		case <-s.stopCh:
			return
		case <-t.C:
			p := Probe{Seq: atomic.AddUint32(&s.probeSeq, 1), BeatMS: time.Now().UnixMilli()}
			if err := s.Send(p.Encode()); err != nil {
				return
			}
		}
	}
}

func (s *Node) reconnectLoop() {
	for {
		select {
		case <-s.stopCh:
			return
		case <-time.After(3 * time.Second):
		}
		s.mu.Lock()
		dead := s.conn == nil || s.closed
		s.mu.Unlock()
		if !dead {
			continue
		}
		nc, err := net.DialTimeout("tcp", s.addr, 3*time.Second)
		if err != nil {
			continue
		}
		s.mu.Lock()
		s.conn = nc
		s.closed = false
		s.mu.Unlock()
		if err := s.handshake(); err == nil {
			if s.onConn != nil {
				s.onConn(true)
			}
			go s.readLoop()
		}
	}
}

func (s *Node) handleDown() {
	s.mu.Lock()
	s.lastErr = errors.New("cluster: connection down")
	s.conn = nil
	s.mu.Unlock()
	if s.onConn != nil {
		s.onConn(false)
	}
}

// ------------------------------------------------------------ registry

// NewRegistry builds a registry listening on addr.
func NewRegistry(log Logger, addr string, timeoutMS, failN int) (*Registry, error) {
	if log == nil {
		log = nopLogger{}
	}
	if timeoutMS <= 0 {
		timeoutMS = 10000
	}
	if failN <= 0 {
		failN = 3
	}
	ln, err := net.Listen("tcp", addr)
	if err != nil {
		return nil, err
	}
	r := &Registry{
		log:       log,
		TimeoutMS: timeoutMS,
		FailN:     failN,
		ln:        ln,
		svcs:      map[uint32]*regEntry{},
		subs:      map[uint32]net.Conn{},
		boot:      time.Now().UnixMilli(),
		stopCh:    make(chan struct{}),
	}
	go r.serve()
	go r.sweepLoop()
	return r, nil
}

// Listen binds the registry listener (used when constructed manually).
func (s *Registry) Listen(addr string) error {
	ln, err := net.Listen("tcp", addr)
	if err != nil {
		return err
	}
	s.ln = ln
	go s.serve()
	go s.sweepLoop()
	return nil
}

// OnChange registers a roster-change callback.
func (s *Registry) OnChange(fn func(Service, bool)) {
	s.mu.Lock()
	s.onChange = append(s.onChange, fn)
	s.mu.Unlock()
}

func (s *Registry) serve() {
	for {
		nc, err := s.ln.Accept()
		if err != nil {
			select {
			case <-s.stopCh:
				return
			default:
				continue
			}
		}
		go s.register(nc)
	}
}

func (s *Registry) register(nc net.Conn) {
	frame, err := ReadFrame(nc)
	if err != nil {
		_ = nc.Close()
		return
	}
	env, err := Parse(frame)
	if err != nil {
		_ = nc.Close()
		return
	}
	h, ok := env.AsHello()
	if !ok {
		_ = nc.Close()
		return
	}
	s.mu.Lock()
	s.next++
	id := s.next
	ent := &regEntry{
		svc: Service{
			ID: id, Kind: Kind(h.Kind), Name: h.Name, Addr: h.Addr,
			Spaces: h.Spaces, BootMS: time.Now().UnixMilli(),
		},
		conn:     nc,
		lastSeen: time.Now(),
	}
	s.svcs[id] = ent
	s.mu.Unlock()

	// ack
	ack := HelloAck{ID: id, BootMS: time.Now().UnixMilli(), Accept: true}
	var h4 [4]byte
	binary.LittleEndian.PutUint32(h4[:], uint32(len(ack.Encode())))
	_ = h4
	if err := WriteFrame(nc, ack.Encode()); err != nil {
		s.dropByID(id)
		return
	}
	s.broadcastExcept(id, envelope(TypeSvcChange, append([]byte{1}, writeSvc(ent.svc)...)))
	s.fireChange(ent.svc, true)

	// read loop: pings + stats
	buf := make([]byte, 0)
	_ = buf
	for {
		frame, err := ReadFrame(nc)
		if err != nil {
			s.dropByID(id)
			return
		}
		env, err := Parse(frame)
		if err != nil {
			continue
		}
		s.mu.Lock()
		if e, ok := s.svcs[id]; ok {
			e.lastSeen = time.Now()
			e.missStreak = 0
		}
		s.mu.Unlock()
		switch env.Type {
		case TypeProbe:
			p, _ := env.AsProbe()
			_ = WriteFrame(nc, ProbeAck{Target: id, Seq: p.Seq, BeatAgeMS: 0}.Encode())
		case TypeStats:
			if st, ok := env.AsStats(); ok {
				s.setStats(id, st)
			}
		}
	}
}

func (s *Registry) dropByID(id uint32) {
	s.mu.Lock()
	e, ok := s.svcs[id]
	delete(s.svcs, id)
	if c, ok := s.subs[id]; ok {
		delete(s.subs, id)
		_ = c.Close()
	}
	s.mu.Unlock()
	if ok {
		if e.conn != nil {
			_ = e.conn.Close()
		}
		s.broadcastAll(envelope(TypeSvcChange, append([]byte{0}, writeSvc(e.svc)...)))
		s.fireChange(e.svc, false)
	}
}

func (s *Registry) setStats(id uint32, st Stats) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if e, ok := s.svcs[id]; ok {
		e.svc.Players = st.Players
		if len(st.Spaces) > 0 {
			e.svc.Spaces = st.Spaces
		}
	}
}

func (s *Registry) touch(id uint32) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if e, ok := s.svcs[id]; ok {
		e.lastSeen = time.Now()
	}
}

func (s *Registry) sweepLoop() {
	t := time.NewTicker(2 * time.Second)
	defer t.Stop()
	for {
		select {
		case <-s.stopCh:
			return
		case <-t.C:
			limit := time.Duration(s.TimeoutMS) * time.Millisecond
			s.mu.Lock()
			var stale []uint32
			for id, e := range s.svcs {
				if time.Since(e.lastSeen) > limit {
					e.missStreak++
					if e.missStreak >= s.FailN {
						stale = append(stale, id)
					}
				}
			}
			s.mu.Unlock()
			for _, id := range stale {
				s.dropByID(id)
			}
		}
	}
}

func (s *Registry) fireChange(sv Service, up bool) {
	s.mu.Lock()
	fns := append(make([]func(Service, bool), 0, len(s.onChange)), s.onChange...)
	s.mu.Unlock()
	for _, fn := range fns {
		fn(sv, up)
	}
}

// Broadcast sends a payload to every subscriber connection.
func (s *Registry) Broadcast(payload []byte) { s.broadcastAll(payload) }

func (s *Registry) broadcastAll(payload []byte) {
	s.mu.Lock()
	conns := make([]net.Conn, 0, len(s.svcs))
	for _, e := range s.svcs {
		if e.conn != nil {
			conns = append(conns, e.conn)
		}
	}
	s.mu.Unlock()
	for _, c := range conns {
		_ = WriteFrame(c, payload)
	}
}

func (s *Registry) broadcastExcept(id uint32, payload []byte) {
	s.mu.Lock()
	var conns []net.Conn
	for k, e := range s.svcs {
		if k != id && e.conn != nil {
			conns = append(conns, e.conn)
		}
	}
	s.mu.Unlock()
	for _, c := range conns {
		_ = WriteFrame(c, payload)
	}
}

// ForwardTo sends a payload to one service's connection.
func (s *Registry) ForwardTo(id uint32, payload []byte) error {
	s.mu.Lock()
	e, ok := s.svcs[id]
	s.mu.Unlock()
	if !ok || e.conn == nil {
		return fmt.Errorf("cluster: service %d not connected", id)
	}
	return WriteFrame(e.conn, payload)
}

// Pick chooses a live service of a kind (optionally hosting a space).
func (s *Registry) Pick(kind Kind, space uint32) (Service, bool) {
	s.mu.Lock()
	defer s.mu.Unlock()
	var best *regEntry
	for _, e := range s.svcs {
		if e.svc.Kind != kind {
			continue
		}
		if space != 0 {
			hosting := false
			for _, sp := range e.svc.Spaces {
				if sp == space {
					hosting = true
					break
				}
			}
			if !hosting {
				continue
			}
		}
		if best == nil || e.svc.BootMS < best.svc.BootMS {
			best = e
		}
	}
	if best == nil {
		return Service{}, false
	}
	return best.svc, true
}

// SnapshotLocked returns the current roster copy.
func (s *Registry) SnapshotLocked() []Service {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.snapshotLocked()
}

func (s *Registry) snapshotLocked() []Service {
	out := make([]Service, 0, len(s.svcs))
	for _, e := range s.svcs {
		out = append(out, e.svc)
	}
	return out
}

// Close shuts the registry down.
func (s *Registry) Close() {
	s.stopOnce.Do(func() {
		close(s.stopCh)
		if s.ln != nil {
			_ = s.ln.Close()
		}
		s.mu.Lock()
		for _, e := range s.svcs {
			if e.conn != nil {
				_ = e.conn.Close()
			}
		}
		s.mu.Unlock()
	})
	s.wg.Wait()
}
