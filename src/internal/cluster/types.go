// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package cluster
import (
	"net"
	"sync"
	"time"
)
type ChatChannel uint8;

type ChatFwd struct {
    SenderEID  uint32
    SenderName string
    School     uint8
    Team       uint32
    Target     string
    Channel    ChatChannel
    Text       string
    Space      uint32
}

type Envelop struct {
    Type       uint8
    body       *reader
}

type FriendTP struct {
    Target     uint32
    From       uint32
    Op         uint8
    Seq        uint32
    Name       string
    Space      uint32
    X          float64
    Y          float64
    Z          float64
    Yaw        float64
    Peer       string
}

type Hello struct {
    Kind       Kind
    Name       string
    Addr       string
    Spaces     []uint32
}

type Kind uint8;

type Logger interface {Error(string, error)
Info(string)

}

type Node struct {
    log        Logger
    addr       string
    hello      Hello
    pingMS     int
    mu         sync.Mutex
    conn       net.Conn
    id         uint32
    svcs       []Service
    closed     bool
    lastErr    error
    bootMS     int64
    wmu        sync.Mutex
    onMsg      func(*Envelop)
    onSvc      func(Service, bool)
    onConn     func(bool)
    stopCh     chan(struct {})
    once       sync.Once
    wg         sync.WaitGroup
    probeSeq   uint32
}

type ProbeAck struct {
    Target     uint32
    Seq        uint32
    BeatAgeMS  uint32
    Flags      uint8
}

type Registry struct {
    log        Logger
    TimeoutMS  int
    FailN      int
    mu         sync.Mutex
    ln         net.Listener
    svcs       map[uint32]*regEntry
    next       uint32
    subs       map[uint32]net.Conn
    boot       int64
    onChange   []func(Service, bool)
    stopCh     chan(struct {})
    stopOnce   sync.Once
    wg         sync.WaitGroup
}

type Service struct {
    ID         uint32
    Kind       Kind
    Name       string
    Addr       string
    Spaces     []uint32
    BootMS     int64
    Players    int
}

type SessionMigrate struct {
    Target     uint32
    From       uint32
    Tag        string
    Account    string
    ToSpace    uint32
    TX         float64
    TY         float64
    TZ         float64
    RequestID  uint32
    LoginKey   uint32
    BaseKey    uint32
    ServerSeq  uint32
    AvatarID   int32
    CharDBID   int64
    Selected   string
    PreEnter   uint8
    FromSpace  uint32
    HellSlot   int32
}

type TeamPeer struct {
    Name       string
    CharDBID   int64
    EID        int32
    Level      int
    School     int
    Sex        int
    Head       int
    HeadStar   int
    Face       int
    Hair       int
    HairColor  int
    Space      uint32
    Pos        [3]float64
}

type TeamSnapshot struct {
    ID         uint32
    Name       string
    Assign     int
    Leader     string
    Members    []TeamPeer
}

type reader struct {
    b          []uint8
    err        error
}

type regEntry struct {
    svc        Service
    conn       net.Conn
    lastSeen   time.Time
    missStreak int
}

// --- placeholders (defs lost in reconstruction) ---
type Account int // placeholder: cluster.Account def missing (empty reconstruction)
type Assign int // placeholder: cluster.Assign def missing (empty reconstruction)
type AvatarID int // placeholder: cluster.AvatarID def missing (empty reconstruction)
type BaseKey int // placeholder: cluster.BaseKey def missing (empty reconstruction)
type BeatAgeMS int // placeholder: cluster.BeatAgeMS def missing (empty reconstruction)
type BootMS int // placeholder: cluster.BootMS def missing (empty reconstruction)
type Channel int // placeholder: cluster.Channel def missing (empty reconstruction)
type CharDBID int // placeholder: cluster.CharDBID def missing (empty reconstruction)
type EID int // placeholder: cluster.EID def missing (empty reconstruction)
type Face int // placeholder: cluster.Face def missing (empty reconstruction)
type FailN int // placeholder: cluster.FailN def missing (empty reconstruction)
type Flags int // placeholder: cluster.Flags def missing (empty reconstruction)
type From int // placeholder: cluster.From def missing (empty reconstruction)
type FromSpace int // placeholder: cluster.FromSpace def missing (empty reconstruction)
type Hair int // placeholder: cluster.Hair def missing (empty reconstruction)
type HairColor int // placeholder: cluster.HairColor def missing (empty reconstruction)
type Head int // placeholder: cluster.Head def missing (empty reconstruction)
type HeadStar int // placeholder: cluster.HeadStar def missing (empty reconstruction)
type HellSlot int // placeholder: cluster.HellSlot def missing (empty reconstruction)
type ID int // placeholder: cluster.ID def missing (empty reconstruction)
type Info int // placeholder: cluster.Info def missing (empty reconstruction)
type Leader int // placeholder: cluster.Leader def missing (empty reconstruction)
type Level int // placeholder: cluster.Level def missing (empty reconstruction)
type LoginKey int // placeholder: cluster.LoginKey def missing (empty reconstruction)
type Members int // placeholder: cluster.Members def missing (empty reconstruction)
type Name int // placeholder: cluster.Name def missing (empty reconstruction)
type Op int // placeholder: cluster.Op def missing (empty reconstruction)
type Peer int // placeholder: cluster.Peer def missing (empty reconstruction)
type Players int // placeholder: cluster.Players def missing (empty reconstruction)
type Pos int // placeholder: cluster.Pos def missing (empty reconstruction)
type PreEnter int // placeholder: cluster.PreEnter def missing (empty reconstruction)
type RequestID int // placeholder: cluster.RequestID def missing (empty reconstruction)
type School int // placeholder: cluster.School def missing (empty reconstruction)
type Selected int // placeholder: cluster.Selected def missing (empty reconstruction)
type SenderEID int // placeholder: cluster.SenderEID def missing (empty reconstruction)
type SenderName int // placeholder: cluster.SenderName def missing (empty reconstruction)
type Seq int // placeholder: cluster.Seq def missing (empty reconstruction)
type ServerSeq int // placeholder: cluster.ServerSeq def missing (empty reconstruction)
type Sex int // placeholder: cluster.Sex def missing (empty reconstruction)
type Space int // placeholder: cluster.Space def missing (empty reconstruction)
type Spaces int // placeholder: cluster.Spaces def missing (empty reconstruction)
type TX int // placeholder: cluster.TX def missing (empty reconstruction)
type TY int // placeholder: cluster.TY def missing (empty reconstruction)
type TZ int // placeholder: cluster.TZ def missing (empty reconstruction)
type Tag int // placeholder: cluster.Tag def missing (empty reconstruction)
type Target int // placeholder: cluster.Target def missing (empty reconstruction)
type Team int // placeholder: cluster.Team def missing (empty reconstruction)
type Text int // placeholder: cluster.Text def missing (empty reconstruction)
type TimeoutMS int // placeholder: cluster.TimeoutMS def missing (empty reconstruction)
type ToSpace int // placeholder: cluster.ToSpace def missing (empty reconstruction)
type Type int // placeholder: cluster.Type def missing (empty reconstruction)
type X int // placeholder: cluster.X def missing (empty reconstruction)
type Y int // placeholder: cluster.Y def missing (empty reconstruction)
type Yaw int // placeholder: cluster.Yaw def missing (empty reconstruction)
type Z int // placeholder: cluster.Z def missing (empty reconstruction)
