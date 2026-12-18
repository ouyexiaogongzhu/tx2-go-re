// worldclock is the shared game-time clock (tw2game authoritative, others follow).
//
// Core clock ported from zword worldclock--*.c (tw2server.exe, binary
// be8c7450…). Addresses are the ORIG PE virtual addresses:
//
//	ClockFile     @0x820b40  TW2_WORLD_CLOCK_FILE (TrimSpace) -> else Join(root,"worldclock.json")
//	loadPersisted @0x820e60  read worldStartMs from ClockFile()
//	savePersisted @0x820f80  JSON {worldStartMs,startedAtLocal,note} MarshalIndent -> ClockFile()
//	Reset         @0x821540  mu.Lock; defer unlock (Reset.func1 @0x821600); startMs = 0
//	SetStartMs    @0x821660  mu.Lock; startMs = ms; defer unlock
//	nowMs         @0x8217a0  force>0 -> force; else TW2_WORLD_NOW_MS env; else wall ms
//	ElapsedGameSeconds @0x821960  rate*max(0,(now-start)/1000) reduced mod 86400
//
// Persistent file shape (savePersisted): indented JSON (prefix "", indent " ")
// with keys worldStartMs (int64 epoch ms), startedAtLocal (the start epoch in
// local time, layout "2006-01-02 15:04:05"), note (reserved, empty). Rate is
// runtime-only — the original does not persist it.
package worldclock

import (
	"encoding/json"
	"fmt"
	"math"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"sync"
	"time"
)

var (
	mu      sync.Mutex
	startMs int64
	authori bool
	rate    float64 = 1.0
	// root is the ClockFile join root. The original keeps it in a package
	// global (g_197f5e0/g_197f5e8) initialised at startup; we seed it from
	// TW2_ROOT (default ".") in init.
	root string
)

func init() {
	root = os.Getenv("TW2_ROOT")
	if root == "" {
		root = "."
	}
	loadPersisted()
	if startMs == 0 {
		startMs = nowMs(0)
	}
}

// nowMs @0x8217a0 returns the clock's "now" in epoch milliseconds.
//
// Precedence (decompile-verified): a positive force argument wins outright
// (used to freeze the clock for deterministic vectors); otherwise the
// TW2_WORLD_NOW_MS environment override (TrimSpace, strconv.ParseInt base 10
// bits 64, accepted only when > 0); otherwise the wall clock.
func nowMs(force int64) int64 {
	if force > 0 {
		return force
	}
	if v := strings.TrimSpace(os.Getenv("TW2_WORLD_NOW_MS")); v != "" {
		if ms, err := strconv.ParseInt(v, 10, 64); err == nil && ms > 0 {
			return ms
		}
	}
	return time.Now().UnixMilli()
}

// ClockFile @0x820b40 returns the persistence path. TW2_WORLD_CLOCK_FILE
// (TrimSpace) when set and non-empty, else filepath.Join(root, "worldclock.json").
func ClockFile() string {
	if v := strings.TrimSpace(os.Getenv("TW2_WORLD_CLOCK_FILE")); v != "" {
		return v
	}
	return filepath.Join(root, "worldclock.json")
}

func effectiveRate() float64 {
	if rate <= 0 {
		return 1.0
	}
	return rate
}

// loadPersisted @0x820e60 reads the persisted start epoch. Only worldStartMs
// is restored (and only when > 0); startedAtLocal/note are informational.
func loadPersisted() {
	b, err := os.ReadFile(ClockFile())
	if err != nil {
		return
	}
	var doc struct {
		WorldStartMs   int64  `json:"worldStartMs"`
		StartedAtLocal string `json:"startedAtLocal"`
		Note           string `json:"note"`
	}
	if json.Unmarshal(b, &doc) == nil && doc.WorldStartMs > 0 {
		startMs = doc.WorldStartMs
	}
}

// savePersisted @0x820f80 writes the clock state to ClockFile() as indented
// JSON. startedAtLocal renders the start epoch (ms) in local time using the
// layout "2006-01-02 15:04:05"; note is reserved (empty).
func savePersisted(ms int64) {
	sec := ms / 1000
	nsec := (ms % 1000) * 1_000_000
	doc := map[string]interface{}{
		"worldStartMs":   ms,
		"startedAtLocal": time.Unix(sec, nsec).Format("2006-01-02 15:04:05"),
		"note":           "",
	}
	b, err := json.MarshalIndent(doc, "", " ")
	if err != nil {
		return
	}
	_ = os.MkdirAll(filepath.Dir(ClockFile()), 0o755)
	_ = os.WriteFile(ClockFile(), b, 0o644)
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

// SetStartMs @0x821660 overrides the start epoch under the clock lock.
func SetStartMs(ms int64) {
	mu.Lock()
	startMs = ms
	mu.Unlock()
}

// Reset @0x821540 zeroes the start epoch (the original simply clears
// startMs to 0 under the lock; the deferred unlock is Reset.func1 @0x821600).
func Reset() {
	mu.Lock()
	defer func() { mu.Unlock() }() // Reset.func1
	startMs = 0
}

// ElapsedGameSeconds @0x821960 — seconds elapsed at the configured rate,
// reduced modulo one day (86400s, const @0x100f7d0).
func ElapsedGameSeconds() float64 {
	mu.Lock()
	defer mu.Unlock()
	secs := float64(nowMs(0)-startMs) / 1000.0 * effectiveRate()
	if secs < 0 {
		secs = 0
	}
	d := math.Trunc(secs / 86400.0)
	return secs - d*86400.0
}

// Describe renders the clock state for logs.
func Describe() string {
	mu.Lock()
	defer mu.Unlock()
	// elapsed computed inline: ElapsedGameSeconds re-locks the non-reentrant mu.
	elapsed := float64(nowMs(0)-startMs) / 1000.0 * effectiveRate()
	if elapsed < 0 {
		elapsed = 0
	}
	if d := math.Trunc(elapsed / 86400.0); d != 0 {
		elapsed -= d * 86400.0
	}
	return fmt.Sprintf("worldclock start=%d rate=%.2f authoritative=%v elapsed=%.0fs",
		startMs, effectiveRate(), authori, elapsed)
}

// LogLine returns a one-line clock status.
func LogLine() string { return Describe() }