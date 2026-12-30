// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package remotedb
import (
	"net"
	"database/sql"
	"sync"
	"time"
)
import (
	"tx2/internal/cluster"
)
type Server struct {
    db         *sql.DB
    log        cluster.Logger
    mu         sync.Mutex
    cond       *sync.Cond
    owner      uint64
    connsMu    sync.Mutex
    conns      map[uint64]net.Conn
    ln         net.Listener
    wg         sync.WaitGroup
    closed     chan(struct {})
    once       sync.Once
    nextConn   uint64
    wb         *writeBuffer
    flushMu    sync.Mutex
    flushCh    chan(struct {})
    flushMS    int
    statClients int64
    statExec   int64
    statQuery  int64
    statErr    int64
    statWait   int64
    // silent-log lane #17: per-verb statement counters (Stats/heartbeat).
    verbMu     sync.Mutex
    verbs      map[string]int64
}

type frameRW interface {Read([]uint8) (int, error)
Write([]uint8) (int, error)

}

type tConn struct {
    nc         net.Conn
    timeout    time.Duration
    inTx       bool
}

type tDriver struct {
}

type tResult struct {
    lastID     int64
    affected   int64
}

type tRows struct {
    cols       []string
    data       [][]interface {}
    i          int
}

type tStmt struct {
    c          *tConn
    q          string
}

type tTx struct {
    c          *tConn
}

type wbItem struct {
    q          string
    args       []interface {}
}

type wbResult struct {
}

type writeBuffer struct {
    mu         sync.Mutex
    items      map[string]*wbItem
    order      []string
    max        int
    accepted   int64
    coalesced  int64
    batches    int64
    written    int64
    lastErr    string
}

// --- placeholders (defs lost in reconstruction) ---
type Cond int // placeholder: remotedb.Cond def missing (empty reconstruction)
type DB int // placeholder: remotedb.DB def missing (empty reconstruction)
type Logger int // placeholder: remotedb.Logger def missing (empty reconstruction)
type Read int // placeholder: remotedb.Read def missing (empty reconstruction)
type Write int // placeholder: remotedb.Write def missing (empty reconstruction)
// br struct declared in stubs.go
