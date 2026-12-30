package main

import (
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"testing"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/logg"
)

// Lane crash-capture-stat 20261230: the running-dead capture must write
// <crashDir>/YYYYMMDD-HHMMSS-<svc>.log holding the recorded stdout tail.
func TestCaptureCrashWritesFile(t *testing.T) {
	dir := t.TempDir()
	s := &Sup{lg: logg.New("tw2cluster-test", false, "")}
	s.crashDir = dir
	s.crashTailLines = 200
	st := &svcState{Name: "dbmgr", Exe: "bin/tw2dbmgr"}
	svclib.NoteStdout("dbmgr", "panic: runtime error\n")
	svclib.NoteStdout("dbmgr", "[FATAL] dbmgr exit\n")

	path := s.captureCrash(st, time.Now())
	if path == "" {
		t.Fatal("captureCrash returned no path")
	}
	if _, err := os.Stat(path); err != nil {
		t.Fatalf("crash capture file missing: %v", err)
	}
	b, _ := os.ReadFile(path)
	if want := "panic: runtime error\n[FATAL] dbmgr exit\n"; string(b) != want {
		t.Fatalf("captured %q, want %q", b, want)
	}
	base := filepath.Base(path)
	if !strings.HasSuffix(base, "-dbmgr.log") {
		t.Fatalf("unexpected capture filename %q", base)
	}
}

// statJSON must render a parseable JSON object keyed by svc with
// state/pid/up_s/restarts (machine-readable sibling of the stat text line).
func TestStatJSONParses(t *testing.T) {
	s := &Sup{}
	// PID must be a live process: svcState.running() verifies it via
	// run/<name>.pid + signal 0, same as the status text line.
	s.svcs = []*svcState{{
		Name: "dbmgr", Running: true, PID: os.Getpid(),
		LastUp: time.Now().Add(-time.Minute), Restarts: 3,
	}}
	out := s.statJSON()
	var m map[string]struct {
		State    string  `json:"state"`
		PID      int     `json:"pid"`
		UpS      float64 `json:"up_s"`
		Restarts int     `json:"restarts"`
	}
	if err := json.Unmarshal([]byte(out), &m); err != nil {
		t.Fatalf("statJSON not parseable: %v (%q)", err, out)
	}
	got, ok := m["dbmgr"]
	if !ok {
		t.Fatalf("statJSON missing dbmgr: %q", out)
	}
	if got.State != "alive" || got.PID != os.Getpid() || got.Restarts != 3 || got.UpS < 59 {
		t.Fatalf("dbmgr stat = %+v", got)
	}
}
