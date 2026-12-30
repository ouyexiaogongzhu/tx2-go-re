// cluster implements the tw2 service-mesh control plane: a registry
// (tw2ctl/registry host) plus per-node persistent connections with hello
// handshake, pings, service roster propagation and typed envelopes.
//
// Frame wire: u32 BIG-ENDIAN length + payload; payload = u8 envelope type + body.
// Body encoders are big-endian (decompile-verified round 5A: WriteFrame/ReadFrame
// bswap32 the length; every putU16/putU32/putU64 in the binary is byteswapped),
// strings = u16 BE len + bytes. Max frame 0x400000 (4 MiB), length 0 = error.
package cluster

import (
	"context"
	"encoding/binary"
	"errors"
	"fmt"
	"io"
	"math"
	"net"
	"sync/atomic"
	"time"

	"go.opentelemetry.io/otel/attribute"

	"tx2/internal/obstrace"
)

// Envelope type ids — decompile-verified round 5A from the binary encoders
// (cluster/*.Encode first bytes) and As* decoders (type != N guards):
// Hello=0x01 HelloAck=0x02 SvcChange down=0x10 up=0x11 QueryAck=0x13
// SessionGrant=0x14 SessionMigrate=0x15 SessionMigrateAck=0x16 ChatFwd=0x20
// ChatBcast=0x21 Shutdown=0x30 Stats=0x32 Probe=0x33 ProbeAck=0x34
// WorldClockReq=0x40 WorldClockAck=0x41 TeamAsk=0x42 TeamReq=0x43 TeamRst=0x44
// TeamRoster=0x45 CharOnline=0x47 FriendTP=0x48. Legacy raw keepalive ping
// uses bare byte 0x03 / ack 0x04 (Node.pingLoop / Registry.serve).
const (
	TypeHello         uint8 = 0x01
	TypeHelloAck      uint8 = 0x02
	TypePingLegacy    uint8 = 0x03
	TypePongLegacy    uint8 = 0x04
	TypeSvcChangeDown uint8 = 0x10
	TypeSvcChangeUp   uint8 = 0x11
	TypeQueryAck      uint8 = 0x13
	TypeSessionGrant  uint8 = 0x14
	TypeSessionMig    uint8 = 0x15
	TypeSessionMigAck uint8 = 0x16
	TypeChatFwd       uint8 = 0x20
	TypeChatBcast     uint8 = 0x21
	TypeShutdown      uint8 = 0x30
	TypeStats         uint8 = 0x32
	TypeProbe         uint8 = 0x33
	TypeProbeAck      uint8 = 0x34
	TypeWorldClockReq uint8 = 0x40
	TypeWorldClockAck uint8 = 0x41
	TypeTeamAsk       uint8 = 0x42
	TypeTeamReq       uint8 = 0x43
	TypeTeamRst       uint8 = 0x44
	TypeTeamRoster    uint8 = 0x45
	TypeCharOnline    uint8 = 0x47
	TypeFriendTP      uint8 = 0x48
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

// HelloAck — decompile-verified round 5A: wire = u32 BE id + writeSvcs.
type HelloAck struct {
	ID   uint32
	Svcs []Service
}

// Probe — decompile-verified round 5A: wire = 3x u32 BE (target, seq, beat).
type Probe struct {
	Target uint32
	Seq    uint32
	Beat   uint32
}

type SvcChange struct {
	Up  bool
	Svc Service
}

type Shutdown struct {
	Reason string
	MS     int64
}

// Stats — decompile-verified round 6A: wire = u8 Flag, str Name (u16BE len),
// u32BE F1, u32BE F2, u32BE F3 (Stats.Encode 0x502280). ReportStats(node,
// flag, name, F1, F2, F3) — tw2map passes F1=*(u32*)sess-ish, F2=worldLen,
// F3=g_16c5ef0; tw2dbmgr passes F1=0, F2=count, F3=0. Registry.setStats
// (0x50d100) stores r9 = Stats.F2 into regEntry+0x48 = Service.Players
// (Service layout: ID@0,Kind@4,Name@8,Addr@0x18,Spaces@0x28,BootMS@0x40,
// Players@0x48). BootMS is NOT touched by setStats — it is set at register
// time from Registry.boot (reg+0x50) in Registry.register.
type Stats struct {
	Flag    uint8
	Name    string
	Players uint32
	Spaces  uint32
	BootMS  uint32
}

// CharOnline — decompile-verified round 6A: wire = str Account, u16BE count +
// count×u64BE CharDBIDs (decode caps count at 64), str Name, str Extra.
type CharOnline struct {
	Account   string
	CharDBIDs []int64
	Name      string
	Extra     string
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

// SessionGrant — decompile-verified round 6A: 23-field wire, exact order from
// cluster.__Envelop.AsSessionGrant (0x508c8e) + SessionGrant.Encode (0x5034c0).
// Receiver layout (tw2gate migrateSession builds it at v1-0xc8): Tag u32@0x00,
// Account str@0x08, FromAddr str@0x18, ToSpace u32@0x28, ToAddr str@0x30,
// RequestID u32@0x40, LoginKey u32@0x44, BaseKey u32@0x48, PreEnter u8@0x4c,
// FromSpace u32@0x50, CharDBID u64@0x58, TX f64@0x60, TY f64@0x68,
// then u32@0x70 + u32@0x74 + u32@0x78 + u64@0x80 (migrateSession copies
// m+0x50/0x54/0x58/0x60 = LoginKey/BaseKey/ServerSeq/CharDBID-ish from the
// inbound SessionMigrate), Selected str@0x88, FromEID u32@0x98, ToEID str@0xa0,
// OK u8@0xb0, Code u32@0xb4, Reserved u32@0xb8.
// NOTE: binary has NO TZ and NO ServerSeq field here (TZ is SessionMigrate-only).
type SessionGrant struct {
	Tag       uint32
	Account   string
	FromAddr  string
	ToSpace   uint32
	ToAddr    string
	RequestID uint32
	LoginKey  uint32
	BaseKey   uint32
	PreEnter  uint8
	FromSpace uint32
	CharDBID  int64
	TX        float64
	TY        float64
	GLoginKey uint32
	GBaseKey  uint32
	GServerSeq uint32
	GCharDBID uint64
	Selected  string
	FromEID   uint32
	ToEID     string
	OK        uint8
	Code      uint32
	Reserved  uint32
}

// SessionMigrateAck — decompile-verified round 5A: wire = u32 BE RequestID,
// str Addr, u8 OK, str Reason (two strings, no ToSpace u32).
type SessionMigrateAck struct {
	RequestID uint32
	Addr      string
	OK        bool
	Reason    string
}

// TeamAsk — decompile-verified round 6A (type 0x42, alias 0x43 TeamReq):
// wire = u32BE FromEID, u32BE ToEID, u8 Op, TeamPeer From (inline, no
// count), str ToName, u32BE Seq. Op: 0=invite 1=apply 2=accept 3=reject.
type TeamAsk struct {
	FromEID uint32
	ToEID   uint32
	Op      uint8
	From    TeamPeer
	ToName  string
	Seq     uint32
}

// TeamRoster — decompile-verified round 6A (type 0x45): wire = u32BE
// TeamID, u32BE Assign, u16BE count + count×TeamSnapshot (each: u32BE ID,
// str Name, u32BE Assign, str Leader, u16BE peerCount + TeamPeer each).
type TeamRoster struct {
	TeamID uint32
	Assign uint32
	Teams  []TeamSnapshot
}

// TeamRst — decompile-verified round 6A (type 0x44): wire = u32BE TeamID,
// str Reason, u8 OK, u8 Result, str Detail, TeamPeer Member (inline, no
// count). Built by team.Registry per invite/apply/kick outcome.
type TeamRst struct {
	TeamID uint32
	Reason string
	OK     uint8
	Result uint8
	Detail string
	Member TeamPeer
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
	v := binary.BigEndian.Uint16(r.b[r.pos:])
	r.pos += 2
	return v
}

func (r *reader) u32() uint32 {
	r.need(4)
	if r.err != nil {
		return 0
	}
	v := binary.BigEndian.Uint32(r.b[r.pos:])
	r.pos += 4
	return v
}

func (r *reader) u64() uint64 {
	r.need(8)
	if r.err != nil {
		return 0
	}
	v := binary.BigEndian.Uint64(r.b[r.pos:])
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

// WriteFrame writes u32 BE length + payload (decompile-verified: bswap32).
func WriteFrame(w io.Writer, payload []byte) error {
	if int64(len(payload)) > 0x400000 {
		return fmt.Errorf("cluster: frame too large %d", len(payload))
	}
	var h [4]byte
	binary.BigEndian.PutUint32(h[:], uint32(len(payload)))
	if _, err := w.Write(h[:]); err != nil {
		return err
	}
	_, err := w.Write(payload)
	return err
}

// ReadFrame reads one length-prefixed frame (BE u32, cap 0x400000).
func ReadFrame(r io.Reader) ([]byte, error) {
	var h [4]byte
	if _, err := io.ReadFull(r, h[:]); err != nil {
		return nil, err
	}
	n := binary.BigEndian.Uint32(h[:])
	if n == 0 || n > 0x400000 {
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
	a := HelloAck{ID: r.u32(), Svcs: readSvcs(r)}
	return a, e.Err() == nil
}

func (e *Envelop) AsProbe() (Probe, bool) {
	if e.Type != TypeProbe {
		return Probe{}, false
	}
	r := e.body
	p := Probe{Target: r.u32(), Seq: r.u32(), Beat: r.u32()}
	return p, e.Err() == nil
}

func (e *Envelop) AsProbeAck() (ProbeAck, bool) {
	if e.Type != TypeProbeAck {
		return ProbeAck{}, false
	}
	r := e.body
	p := ProbeAck{Target: r.u32(), Seq: r.u32(), BeatAgeMS: r.u32(), Flags: r.u8()}
	return p, e.Err() == nil
}

func (e *Envelop) AsSvcChange() (SvcChange, bool) {
	if e.Type != TypeSvcChangeUp && e.Type != TypeSvcChangeDown {
		return SvcChange{}, false
	}
	r := e.body
	c := SvcChange{Up: e.Type == TypeSvcChangeUp, Svc: readSvc(r)}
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
		Tag: r.u32(), Account: r.str(), FromAddr: r.str(), ToSpace: r.u32(),
		ToAddr: r.str(), RequestID: r.u32(), LoginKey: r.u32(), BaseKey: r.u32(),
		PreEnter: r.u8(), FromSpace: r.u32(), CharDBID: int64(r.u64()),
		TX: r.f64(), TY: r.f64(), GLoginKey: r.u32(), GBaseKey: r.u32(),
		GServerSeq: r.u32(), GCharDBID: r.u64(), Selected: r.str(),
		FromEID: r.u32(), ToEID: r.str(), OK: r.u8(), Code: r.u32(), Reserved: r.u32(),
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
	a := SessionMigrateAck{RequestID: r.u32(), Addr: r.str(), OK: r.bool(), Reason: r.str()}
	return a, e.Err() == nil
}

func (e *Envelop) AsTeamAsk() (TeamAsk, bool) {
	if e.Type != TypeTeamAsk {
		return TeamAsk{}, false
	}
	r := e.body
	t := TeamAsk{FromEID: r.u32(), ToEID: r.u32(), Op: r.u8()}
	t.From = readTeamPeer(r)
	t.ToName = r.str()
	t.Seq = r.u32()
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
	t := TeamRoster{TeamID: r.u32(), Assign: r.u32()}
	t.Teams = readTeamSnapshots(r)
	return t, e.Err() == nil
}

func (e *Envelop) AsTeamRst() (TeamRst, bool) {
	if e.Type != TypeTeamRst {
		return TeamRst{}, false
	}
	r := e.body
	t := TeamRst{TeamID: r.u32(), Reason: r.str(), OK: r.u8(), Result: r.u8(), Detail: r.str()}
	t.Member = readTeamPeer(r)
	return t, e.Err() == nil
}

func (e *Envelop) AsStats() (Stats, bool) {
	if e.Type != TypeStats {
		return Stats{}, false
	}
	r := e.body
	s := Stats{Flag: r.u8(), Name: r.str(), Players: r.u32(), Spaces: r.u32(), BootMS: r.u32()}
	return s, e.Err() == nil
}

func (e *Envelop) AsCharOnline() (CharOnline, bool) {
	if e.Type != TypeCharOnline {
		return CharOnline{}, false
	}
	r := e.body
	c := CharOnline{Account: r.str()}
	n := int(r.u16())
	if n > 64 {
		n = 64
	}
	c.CharDBIDs = make([]int64, n)
	for i := 0; i < n; i++ {
		c.CharDBIDs[i] = int64(r.u64())
	}
	c.Name = r.str()
	c.Extra = r.str()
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
	binary.BigEndian.PutUint16(b[:], v)
	return b[:]
}

func putU32(v uint32) []byte {
	var b [4]byte
	binary.BigEndian.PutUint32(b[:], v)
	return b[:]
}

func putU64(v uint64) []byte {
	var b [8]byte
	binary.BigEndian.PutUint64(b[:], v)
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
	body = append(body, writeSvcs(h.Svcs)...)
	return envelope(TypeHelloAck, body)
}

func HelloAck_Encode(h HelloAck) []byte { return h.Encode() }

func (p Probe) Encode() []byte {
	body := putU32(p.Target)
	body = append(body, putU32(p.Seq)...)
	return envelope(TypeProbe, append(body, putU32(p.Beat)...))
}

func Probe_Encode(p Probe) []byte { return p.Encode() }

func (p ProbeAck) Encode() []byte {
	body := putU32(p.Target)
	body = append(body, putU32(p.Seq)...)
	body = append(body, putU32(p.BeatAgeMS)...)
	return envelope(TypeProbeAck, append(body, p.Flags))
}

func ProbeAck_Encode(p ProbeAck) []byte { return p.Encode() }

func (s SvcChange) Encode() []byte {
	t := TypeSvcChangeDown
	if s.Up {
		t = TypeSvcChangeUp
	}
	return envelope(t, writeSvc(s.Svc))
}

func SvcChange_Encode(s SvcChange) []byte { return s.Encode() }

func (s Shutdown) Encode() []byte {
	body := putStr(s.Reason)
	return envelope(TypeShutdown, append(body, putU64(uint64(s.MS))...))
}

func Shutdown_Encode(s Shutdown) []byte { return s.Encode() }

func (s Stats) Encode() []byte {
	body := []byte{s.Flag}
	body = append(body, putStr(s.Name)...)
	body = append(body, putU32(s.Players)...)
	body = append(body, putU32(s.Spaces)...)
	body = append(body, putU32(s.BootMS)...)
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
	return envelope(TypeChatFwd, append(body, putU32(c.Space)...))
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
	return envelope(TypeChatBcast, append(body, putU32(c.Space)...))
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
	return envelope(TypeFriendTP, append(body, putStr(f.Peer)...))
}

func FriendTP_Encode(f FriendTP) []byte { return f.Encode() }

func (g SessionGrant) Encode() []byte {
	body := putU32(g.Tag)
	body = append(body, putStr(g.Account)...)
	body = append(body, putStr(g.FromAddr)...)
	body = append(body, putU32(g.ToSpace)...)
	body = append(body, putStr(g.ToAddr)...)
	body = append(body, putU32(g.RequestID)...)
	body = append(body, putU32(g.LoginKey)...)
	body = append(body, putU32(g.BaseKey)...)
	body = append(body, g.PreEnter)
	body = append(body, putU32(g.FromSpace)...)
	body = append(body, putU64(uint64(g.CharDBID))...)
	body = append(body, putF64(g.TX)...)
	body = append(body, putF64(g.TY)...)
	body = append(body, putU32(g.GLoginKey)...)
	body = append(body, putU32(g.GBaseKey)...)
	body = append(body, putU32(g.GServerSeq)...)
	body = append(body, putU64(g.GCharDBID)...)
	body = append(body, putStr(g.Selected)...)
	body = append(body, putU32(g.FromEID)...)
	body = append(body, putStr(g.ToEID)...)
	body = append(body, g.OK)
	body = append(body, putU32(g.Code)...)
	return envelope(TypeSessionGrant, append(body, putU32(g.Reserved)...))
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
	return envelope(TypeSessionMig, append(body, putU32(uint32(m.HellSlot))...))
}

func SessionMigrate_Encode(m SessionMigrate) []byte { return m.Encode() }

func (a SessionMigrateAck) Encode() []byte {
	body := putU32(a.RequestID)
	body = append(body, putStr(a.Addr)...)
	if a.OK {
		body = append(body, 1)
	} else {
		body = append(body, 0)
	}
	return envelope(TypeSessionMigAck, append(body, putStr(a.Reason)...))
}

func SessionMigrateAck_Encode(a SessionMigrateAck) []byte { return a.Encode() }

func (t TeamAsk) Encode() []byte {
	body := putU32(t.FromEID)
	body = append(body, putU32(t.ToEID)...)
	body = append(body, t.Op)
	body = append(body, writeTeamPeer(t.From)...)
	body = append(body, putStr(t.ToName)...)
	return envelope(TypeTeamAsk, append(body, putU32(t.Seq)...))
}

func TeamAsk_Encode(t TeamAsk) []byte { return t.Encode() }

func (t TeamRoster) Encode() []byte {
	body := putU32(t.TeamID)
	body = append(body, putU32(t.Assign)...)
	body = append(body, putU16(uint16(len(t.Teams)))...)
	for i := range t.Teams {
		body = append(body, writeTeamSnapshot(t.Teams[i])...)
	}
	return envelope(TypeTeamRoster, body)
}

func TeamRoster_Encode(t TeamRoster) []byte { return t.Encode() }

func (t TeamRst) Encode() []byte {
	body := putU32(t.TeamID)
	body = append(body, putStr(t.Reason)...)
	body = append(body, t.OK, t.Result)
	body = append(body, putStr(t.Detail)...)
	return envelope(TypeTeamRst, append(body, writeTeamPeer(t.Member)...))
}

func TeamRst_Encode(t TeamRst) []byte { return t.Encode() }

func (c CharOnline) Encode() []byte {
	body := putStr(c.Account)
	body = append(body, putU16(uint16(len(c.CharDBIDs)))...)
	for _, id := range c.CharDBIDs {
		body = append(body, putU64(uint64(id))...)
	}
	body = append(body, putStr(c.Name)...)
	return envelope(TypeCharOnline, append(body, putStr(c.Extra)...))
}

func CharOnline_Encode(c CharOnline) []byte { return c.Encode() }

func (w WorldClockReq) Encode() []byte {
	return envelope(TypeWorldClockReq, append(putU32(w.RequestID), putU64(uint64(w.NowMS))...))
}

func WorldClockReq_Encode(w WorldClockReq) []byte { return w.Encode() }

func (w WorldClockAck) Encode() []byte {
	body := putU32(w.RequestID)
	body = append(body, putU64(uint64(w.ServerMS))...)
	return envelope(TypeWorldClockAck, append(body, putF64(w.Rate)...))
}

func WorldClockAck_Encode(w WorldClockAck) []byte { return w.Encode() }

func (q QueryAck) Encode() []byte {
	return envelope(TypeQueryAck, append(putU32(q.RequestID), putBytes(q.Payload)...))
}

func QueryAck_Encode(q QueryAck) []byte { return q.Encode() }

// Beat mirrors ORIG cluster.Beat 0x5789c0 (complete 26-line pseudo): store
// time.Now().UnixNano() into the package global and return the PREVIOUS
// value (v9 = g; g = unixnano; return v9). The pseudo contains no
// makeslice/bswap — ORIG Beat never encodes a frame; the old Go
// envelope(TypeProbe, putU64(nowMS)) body was un-ORIG glue (and its 8B body
// contradicted AsProbe 3xu32 on the wire). Only ORIG caller: server.beat
// 0xb5fb60, same timestamp-bookkeeping shape.
var lastBeatNano int64

func Beat() int64 {
	now := time.Now().UnixNano()
	return atomic.SwapInt64(&lastBeatNano, now)
}

// BeatAge returns the age in ms of a boot timestamp.
func BeatAge(bootMS int64) int64 {
	if bootMS <= 0 {
		return 0
	}
	return time.Now().UnixMilli() - bootMS
}

// ------------------------------------------------------------ service codec

// writeSvc — decompile-verified round 5A binary field order:
// ID u32BE, Kind u8, Name str, Addr str, Spaces u16BE count + u32BE each,
// BootMS u32BE (low 32 bits). Players is runtime-only, not on the wire.
func writeSvc(s Service) []byte {
	body := putU32(s.ID)
	body = append(body, byte(s.Kind))
	body = append(body, putStr(s.Name)...)
	body = append(body, putStr(s.Addr)...)
	body = append(body, putU16(uint16(len(s.Spaces)))...)
	for _, sp := range s.Spaces {
		body = append(body, putU32(sp)...)
	}
	return append(body, putU32(uint32(s.BootMS))...)
}

func readSvc(r *reader) Service {
	var s Service
	s.ID = r.u32()
	s.Kind = Kind(r.u8())
	s.Name = r.str()
	s.Addr = r.str()
	n := int(r.u16())
	s.Spaces = make([]uint32, n)
	for i := 0; i < n; i++ {
		s.Spaces[i] = r.u32()
	}
	s.BootMS = int64(r.u32())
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

func readTeamSnapshots(r *reader) []TeamSnapshot {
	n := int(r.u16())
	out := make([]TeamSnapshot, 0, n)
	for i := 0; i < n; i++ {
		out = append(out, readTeamSnapshot(r))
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
	// C5 audit: ORIG Dial pseudo calls net.DialTimeout with a 3s timeout
	// (was 5s in the port).
	nc, err := net.DialTimeout("tcp", addr, 3*time.Second)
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
	// ORIG 0x4dfa80 (handshake) sets a read deadline (time.Now().Add(D) ->
	// SetReadDeadline) before ReadFrame and clears it (zero value) after the
	// frame arrives - ported here; ORIG duration arg not visible in the
	// pseudo (inferred call), 5s matches the ORIG cluster 5s constant
	// 0x12a05f200 (reconnectLoop DialTimeout / backoff cap).
	if err := s.conn.SetReadDeadline(time.Now().Add(5 * time.Second)); err != nil {
		return err
	}
	frame, err := ReadFrame(s.conn)
	if err == nil {
		_ = s.conn.SetReadDeadline(time.Time{})
	}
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
// Probe sends one probe frame and returns the assigned seq. ORIG 0x506280:
// zero target errors; seq = node.probeSeq post-increment; body =
// Probe.Encode(target, ID, seq); Send; return seq — fire-and-forget. The
// old Go 3s ReadFrame ack-wait loop was un-ORIG (ORIG Probe returns seq
// immediately) and raced readLoop by consuming frames; ProbeAck matching
// happens on the receive side (onMsg/AsProbeAck).
func (s *Node) Probe(target uint32) (uint32, error) {
	if target == 0 {
		return 0, errors.New("cluster: probe: zero target")
	}
	seq := atomic.AddUint32(&s.probeSeq, 1)
	p := Probe{Target: target, Seq: s.ID(), Beat: seq}
	if err := s.Send(p.Encode()); err != nil {
		return 0, err
	}
	return seq, nil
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
		if env.Type == TypeSvcChangeDown || env.Type == TypeSvcChangeUp {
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
			// OBS-L5 (T10): heartbeat span at the one choke point every
			// enrolled service already exercises (Beat/BeatAge: no callers).
			p := Probe{Target: 0, Seq: atomic.AddUint32(&s.probeSeq, 1), Beat: uint32(time.Now().UnixMilli())}
			_, span := obstrace.StartSpan(context.Background(), "cluster.ping",
				attribute.Int("tx2.seq", int(p.Seq)))
			if err := s.Send(p.Encode()); err != nil {
				span.End()
				return
			}
			span.End()
		}
	}
}

func (s *Node) reconnectLoop() {
	// ORIG 0x4e1080: initial retry timer 0xbebc200 (200ms), doubling each
	// round while < 0x12a05f200 (5s), then capped at 5s; DialTimeout 5s.
	backoff := 200 * time.Millisecond
	for {
		select {
		case <-s.stopCh:
			return
		case <-time.After(backoff):
		}
		if backoff < 5*time.Second {
			backoff *= 2
		}
		s.mu.Lock()
		dead := s.conn == nil || s.closed
		s.mu.Unlock()
		if !dead {
			continue
		}
		nc, err := net.DialTimeout("tcp", s.addr, 5*time.Second)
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
// Counts returns registered services and live subscriber conns (silent-log
// lane #17: dbmgr heartbeat field — the registry side was log-silent too).
func (r *Registry) Counts() (svcs, subs int) {
	r.mu.Lock()
	svcs, subs = len(r.svcs), len(r.subs)
	r.mu.Unlock()
	return
}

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
	go r.acceptLoop()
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
	go s.acceptLoop()
	go s.sweepLoop()
	return nil
}

// OnChange registers a roster-change callback.
func (s *Registry) OnChange(fn func(Service, bool)) {
	s.mu.Lock()
	s.onChange = append(s.onChange, fn)
	s.mu.Unlock()
}

// acceptLoop = ORIG cluster.(*Registry).acceptLoop 0x50ac20: Accept loop;
// on accept error check stopCh then return; per connection spawn serve(nc).
func (s *Registry) acceptLoop() {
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
		go s.serve(nc)
	}
}

// serve = ORIG cluster.(*Registry).serve 0x50af20: per-connection hello
// register (was register() in the reconstruction).
func (s *Registry) serve(nc net.Conn) {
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
			Spaces: h.Spaces, BootMS: s.boot,
		},
		conn:     nc,
		lastSeen: time.Now(),
	}
	s.svcs[id] = ent
	s.mu.Unlock()

	// ack
	ack := HelloAck{ID: id, Svcs: []Service{ent.svc}}
	var h4 [4]byte
	binary.LittleEndian.PutUint32(h4[:], uint32(len(ack.Encode())))
	_ = h4
	if err := WriteFrame(nc, ack.Encode()); err != nil {
		s.dropByID(id)
		return
	}
	s.broadcastExcept(id, envelope(TypeSvcChangeUp, writeSvc(ent.svc)))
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
		s.broadcastAll(envelope(TypeSvcChangeDown, writeSvc(e.svc)))
		s.fireChange(e.svc, false)
	}
}

// setStats — decompile-verified round 6A: binary (0x50d100) stores Stats
// field-2 (r9, the second u32 after name — "Spaces" in Go naming) into
// regEntry+0x48 = Service.Players under the registry mutex. F1/F3 are not
// persisted; BootMS is untouched (set once at register from Registry.boot).
func (s *Registry) setStats(id uint32, st Stats) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if e, ok := s.svcs[id]; ok {
		e.svc.Players = int(st.Spaces)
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
