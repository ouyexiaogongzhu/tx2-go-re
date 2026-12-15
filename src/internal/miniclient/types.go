// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package miniclient
import (
	"net"
	"sync"
)
type Session struct {
    host       string
    port       int
    conn       *net.UDPConn
    remote     *net.UDPAddr
    mu         sync.Mutex
    seq        uint32
    dead       bool
    loginKey   uint32
    baseKey    uint32
    basePort   int
    baseIP     net.IP
    account    string
    stage      string
    requestID  uint32
    baseRequestID uint32
    ownEID     uint32
    ownName    string
    inWorld    bool
    lastPose   [3]float64
    lastYaw    float64
    poseTick   uint32
    refNum     uint8
    monEIDs    map[uint32]bool
    tagFail    int
    pwd        string
    diagN      int
    traceN     int
    chars      []charBrief
    canCreate  int
    events     chan(Event)
    stopOnce   sync.Once
    stopped    chan(struct {})
}

type charBrief struct {
    Name       string `json:"name"`
    School     int `json:"school"`
    Sex        int `json:"sex"`
    Birth      int `json:"birth"`
    Level      int `json:"level"`
}

// --- placeholders (defs lost in reconstruction) ---
type Birth int // placeholder: miniclient.Birth def missing (empty reconstruction)
type Event int // placeholder: miniclient.Event def missing (empty reconstruction)
type Level int // placeholder: miniclient.Level def missing (empty reconstruction)
type Name int // placeholder: miniclient.Name def missing (empty reconstruction)
type School int // placeholder: miniclient.School def missing (empty reconstruction)
type Sex int // placeholder: miniclient.Sex def missing (empty reconstruction)
type UDPConn int // placeholder: miniclient.UDPConn def missing (empty reconstruction)
