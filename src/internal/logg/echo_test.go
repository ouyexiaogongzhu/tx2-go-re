package logg

import (
	"bytes"
	"os"
	"path/filepath"
	"testing"
)

// captureStdout runs fn with os.Stdout swapped for a pipe and returns what
// was written. logg echoes via fmt.Fprint(os.Stdout, ...) at write time.
func captureStdout(t *testing.T, fn func()) string {
	t.Helper()
	old := os.Stdout
	r, w, err := os.Pipe()
	if err != nil {
		t.Fatal(err)
	}
	os.Stdout = w
	defer func() { os.Stdout = old }()
	fn()
	_ = w.Close()
	var buf bytes.Buffer
	_, _ = buf.ReadFrom(r)
	return buf.String()
}

// obs-l1: TW2_LOG_ECHO must not flip the frame logger's echo — the frame
// stream stays in its own file (which exists independently) unless
// TW2_FRAMELOG_ECHO is set. Run 5089628: the main log was 98.96% echo noise.
func TestNewFrameEchoIndependentOfLogEcho(t *testing.T) {
	dir := t.TempDir()
	file := filepath.Join(dir, "framelog.log")

	t.Setenv("TW2_LOG_ECHO", "1")
	out := captureStdout(t, func() {
		l := NewFrame(file)
		l.Info("frame-line-no-echo")
		l.Close()
	})
	if bytes.Contains([]byte(out), []byte("frame-line-no-echo")) {
		t.Fatalf("TW2_LOG_ECHO=1 echoed a frame line to stdout: %q", out)
	}
	b, err := os.ReadFile(file)
	if err != nil || !bytes.Contains(b, []byte("frame-line-no-echo")) {
		t.Fatalf("frame line missing from frame file (err=%v): %q", err, b)
	}
}

func TestNewFrameEchoEnvOn(t *testing.T) {
	dir := t.TempDir()
	file := filepath.Join(dir, "framelog.log")
	t.Setenv("TW2_FRAMELOG_ECHO", "1")
	out := captureStdout(t, func() {
		l := NewFrame(file)
		l.Info("frame-line-echo-on")
		l.Close()
	})
	if !bytes.Contains([]byte(out), []byte("frame-line-echo-on")) {
		t.Fatalf("TW2_FRAMELOG_ECHO=1 did not echo: %q", out)
	}
}

// Main logger keeps the task5c semantics: TW2_LOG_ECHO wins over the caller
// default when set.
func TestNewMainEchoEnvStillApplies(t *testing.T) {
	t.Setenv("TW2_LOG_ECHO", "1")
	out := captureStdout(t, func() {
		l := New("map-1", false, "")
		l.Info("main-line-echo")
	})
	if !bytes.Contains([]byte(out), []byte("main-line-echo")) {
		t.Fatalf("TW2_LOG_ECHO=1 lost for main logger: %q", out)
	}
}

func TestPrefixAccessor(t *testing.T) {
	l := New("map-7", false, "")
	if l.Prefix() != "map-7" {
		t.Fatalf("Prefix() = %q; want map-7", l.Prefix())
	}
}
