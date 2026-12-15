// worldclock is the shared game-time clock (tw2game authoritative, others follow).
package worldclock

import (
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"sync"
	"time"
)

var (
	mu      sync.Mutex
	startMs int64
	authori bool
	rate    float64 = 1.0
	file    string
)

func nowMs() int64 { return time.Now().UnixMilli() }

func ClockFile() string {
	if file != "" {
		return file
	}
	root := os.Getenv("TX2_ROOT")
	if root == "" {
		root = "."
	}
	return filepath.Join(root, "data", "worldclock.json")
}

func effectiveRate() float64 {
	if rate <= 0 {
		return 1.0
	}
	return rate
}

func loadPersisted() {
	b, err := os.ReadFile(ClockFile())
	if err != nil {
		return
	}
	var doc struct {
		StartMs int64   `json:"startMs"`
		Rate    float64 `json:"rate"`
	}
	if json.Unmarshal(b, &doc) == nil {
		if doc.StartMs > 0 {
			startMs = doc.StartMs
		}
		if doc.Rate > 0 {
			rate = doc.Rate
		}
	}
}

func savePersisted() {
	doc := map[string]interface{}{"startMs": startMs, "rate": rate}
	b, err := json.Marshal(doc)
	if err != nil {
		return
	}
	_ = os.MkdirAll(filepath.Dir(ClockFile()), 0o755)
	_ = os.WriteFile(ClockFile(), b, 0o644)
}

func init() {
	loadPersisted()
	if startMs == 0 {
		startMs = nowMs()
	}
}

// Authoritative reports whether this process owns the clock (tw2game does).
func Authoritative() bool { return authori }

// SetAuthoritative marks this process as the clock owner.
func SetAuthoritative(on bool) {
	mu.Lock()
	authori = on
	mu.Unlock()
}

// StartMs returns the epoch (ms) the clock started at.
func StartMs() int64 {
	mu.Lock()
	defer mu.Unlock()
	return startMs
}

// SetStartMs overrides the start epoch and persists it.
func SetStartMs(ms int64) {
	mu.Lock()
	startMs = ms
	savePersisted()
	mu.Unlock()
}

// Reset restarts the clock at now.
func Reset() {
	mu.Lock()
	startMs = nowMs()
	savePersisted()
	mu.Unlock()
}

// ElapsedGameSeconds returns scaled game seconds since StartMs.
func ElapsedGameSeconds() float64 {
	mu.Lock()
	defer mu.Unlock()
	return float64(nowMs()-startMs) / 1000.0 * effectiveRate()
}

// Describe renders the clock state for logs.
func Describe() string {
	mu.Lock()
	defer mu.Unlock()
	// elapsed computed inline: ElapsedGameSeconds re-locks the non-reentrant mu.
	elapsed := float64(nowMs()-startMs) / 1000.0 * effectiveRate()
	return fmt.Sprintf("worldclock start=%d rate=%.2f authoritative=%v elapsed=%.0fs",
		startMs, effectiveRate(), authori, elapsed)
}

// LogLine returns a one-line clock status.
func LogLine() string { return Describe() }
