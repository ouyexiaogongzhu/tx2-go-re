package worldclock

import (
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"testing"
	"time"
)

// TestClockFileEnvOverride: TW2_WORLD_CLOCK_FILE (TrimSpace) wins when set.
func TestClockFileEnvOverride(t *testing.T) {
	t.Setenv("TW2_WORLD_CLOCK_FILE", "  /tmp/custom-clock.json  ")
	if got := ClockFile(); got != "/tmp/custom-clock.json" {
		t.Fatalf("ClockFile() = %q, want /tmp/custom-clock.json", got)
	}
}

// TestClockFileJoinRoot: with no override, ClockFile = Join(root, "worldclock.json").
func TestClockFileJoinRoot(t *testing.T) {
	t.Setenv("TW2_WORLD_CLOCK_FILE", "")
	old := root
	root = "/var/lib/tw2"
	t.Cleanup(func() { root = old })
	want := filepath.Join("/var/lib/tw2", "worldclock.json")
	if got := ClockFile(); got != want {
		t.Fatalf("ClockFile() = %q, want %q", got, want)
	}
}

// TestSavePersistedFormat pins the on-disk shape from savePersisted @0x820f80:
// indented JSON with worldStartMs / startedAtLocal / note.
func TestSavePersistedFormat(t *testing.T) {
	dir := t.TempDir()
	path := filepath.Join(dir, "worldclock.json")
	t.Setenv("TW2_WORLD_CLOCK_FILE", path)

	const ms int64 = 1700000000123 // 2023-11-14T22:13:20.123Z
	savePersisted(ms)

	b, err := os.ReadFile(path)
	if err != nil {
		t.Fatalf("read: %v", err)
	}
	// indented (prefix "", indent " ") -> starts "{\n \"note\""
	head := string(b)
	if len(head) > 20 {
		head = head[:20]
	}
	if !strings.HasPrefix(string(b), "{\n \"note\"") {
		t.Fatalf("not MarshalIndent(space) output: %q", head)
	}
	var doc map[string]any
	if err := json.Unmarshal(b, &doc); err != nil {
		t.Fatalf("unmarshal: %v\n%s", err, b)
	}
	if v, _ := doc["worldStartMs"].(float64); int64(v) != ms {
		t.Fatalf("worldStartMs = %v, want %d", doc["worldStartMs"], ms)
	}
	if n, _ := doc["note"].(string); n != "" {
		t.Fatalf("note = %q, want empty", n)
	}
	// startedAtLocal = local rendering of the epoch ms.
	want := time.Unix(ms/1000, (ms%1000)*1_000_000).Format("2006-01-02 15:04:05")
	if s, _ := doc["startedAtLocal"].(string); s != want {
		t.Fatalf("startedAtLocal = %q, want %q", s, want)
	}
}

// TestLoadPersistedRoundtrip: savePersisted then loadPersisted restores startMs.
func TestLoadPersistedRoundtrip(t *testing.T) {
	dir := t.TempDir()
	path := filepath.Join(dir, "wc.json")
	t.Setenv("TW2_WORLD_CLOCK_FILE", path)

	const ms int64 = 1234567890123
	savePersisted(ms)

	old := startMs
	t.Cleanup(func() { startMs = old })
	startMs = 0
	loadPersisted()
	if got := StartMs(); got != ms {
		t.Fatalf("StartMs() after load = %d, want %d", got, ms)
	}
}

// TestResetZeroesStart: Reset @0x821540 clears startMs to 0 under the lock.
func TestResetZeroesStart(t *testing.T) {
	SetStartMs(987654)
	if StartMs() != 987654 {
		t.Fatalf("precondition StartMs() = %d", StartMs())
	}
	Reset()
	if got := StartMs(); got != 0 {
		t.Fatalf("StartMs() after Reset = %d, want 0", got)
	}
}

// TestNowMsPrecedence: force>0 wins; else TW2_WORLD_NOW_MS; else wall clock.
func TestNowMsPrecedence(t *testing.T) {
	if got := nowMs(4242); got != 4242 {
		t.Fatalf("nowMs(4242) = %d, want 4242", got)
	}
	t.Setenv("TW2_WORLD_NOW_MS", "  555000  ")
	if got := nowMs(0); got != 555000 {
		t.Fatalf("nowMs(0) with env = %d, want 555000", got)
	}
	// invalid env -> falls through to wall clock (>= a recent epoch).
	t.Setenv("TW2_WORLD_NOW_MS", "not-a-number")
	if got := nowMs(0); got < 1_600_000_000_000 {
		t.Fatalf("nowMs(0) fallback = %d, expected wall ms", got)
	}
	// no env -> wall clock.
	t.Setenv("TW2_WORLD_NOW_MS", "")
	wall := time.Now().UnixMilli()
	got := nowMs(0)
	if got < wall-5000 || got > wall+60_000 {
		t.Fatalf("nowMs(0) = %d, not near wall %d", got, wall)
	}
}