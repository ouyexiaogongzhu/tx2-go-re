// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package logg
import (
	"os"
	"sync"
)
type Logger struct {
    mu         sync.Mutex
    echo       bool
    file       string
    f          *os.File
    prefix     string
    size       int64
    maxB       int64
    hexOn      bool
    fileOK     bool
    fileErr    error
}

// --- placeholders (defs lost in reconstruction) ---
type File int // placeholder: logg.File def missing (empty reconstruction)
