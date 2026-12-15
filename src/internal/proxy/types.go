// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package proxy
import (
	"net"
	"sync"
)
import (
	"tx2/internal/logg"
)
type Manager struct {
    log        *logg.Logger
    sock       *net.UDPConn
    mu         sync.Mutex
    byClient   map[string]*Tunnel
    byReq      map[uint32]*Tunnel
    all        map[*Tunnel]struct {}
    closed     uint32
    done       chan(struct {})
    pktsIn     int64
    pktsOut    int64
    orphan     int64
    tunnelUp   int64
    tunnelDn   int64
}

type Tunnel struct {
    mgr        *Manager
    conn       *net.UDPConn
    mapAddr    *net.UDPAddr
    tag        string
    space      uint32
    mu         sync.Mutex
    client     *net.UDPAddr
    reqID      uint32
    lastAt     int64
    created    int64
    heard      int64
    closed     uint32
}

// --- placeholders (defs lost in reconstruction) ---
type Logger int // placeholder: proxy.Logger def missing (empty reconstruction)
type UDPConn int // placeholder: proxy.UDPConn def missing (empty reconstruction)
