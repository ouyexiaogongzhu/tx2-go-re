// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package actcode
import (
	"crypto/cipher"
	"sync"
	"time"
)
import (
	"tx2/internal/store"
)
type Gen struct {
    mu         sync.Mutex
    block      cipher.Block
    seq        uint32
    key        [32]byte // AES key material (seeded gens; rand gens keep it too)
    det        bool      // deterministic sequence (NewGenSeed) vs crypto/rand (NewGen)
}

type Manager struct {
    db         *store.Db
    log        store.Logger
    gen        *Gen
    daily      int
    hour       int
    length     int
    logFile    string
    stopped    int32
    mu         sync.Mutex
    timer      *time.Timer
    lastBatch  string
}

// --- placeholders (defs lost in reconstruction) ---
type Block int // placeholder: actcode.Block def missing (empty reconstruction)
type Db int // placeholder: actcode.Db def missing (empty reconstruction)
type Logger int // placeholder: actcode.Logger def missing (empty reconstruction)
type Timer int // placeholder: actcode.Timer def missing (empty reconstruction)
