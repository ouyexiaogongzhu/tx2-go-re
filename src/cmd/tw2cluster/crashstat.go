package main

import (
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"time"

	"tx2/cmd/svclib"
)

// Lane crash-capture-stat (20261230): when the supervisor's running-dead path
// fires (Sup.decide restart / give-up), snapshot the service's last stdout
// tail to <crashDir>/YYYYMMDD-HHMMSS-<svc>.log and log a loud [CRASH-CAPTURE]
// line. Logging-only — backoff/breaker semantics untouched. statJSON is the
// machine-readable sibling of the ☑R386 stat text line, emitted every
// statJSONMS. shortcut: fixed 30s period (no env knob), add one if a lane
// needs to tune it.
const statJSONMS = 30 * time.Second

// captureCrash writes st's last output tail and returns the path ("" when
// nothing could be captured). Tail source: the in-memory stdout ring fed by
// svclib.Spawn; falls back to the service log file (the ring starts empty
// after a supervisor restart with adopted children).
func (s *Sup) captureCrash(st *svcState, now time.Time) string {
	lines := svclib.StdoutTail(st.Name, s.crashTailLines)
	if len(lines) == 0 {
		lines = tailFile(filepath.Join(svclib.EnsureDir("log"), st.Name+".log"), s.crashTailLines)
	}
	if len(lines) == 0 {
		return ""
	}
	dir := s.crashDir
	if dir == "" {
		home, err := os.UserHomeDir()
		if err != nil {
			return ""
		}
		dir = filepath.Join(home, "rea-work", "tx2", "crash")
	}
	if err := os.MkdirAll(dir, 0o755); err != nil {
		return ""
	}
	// shortcut: same-second double capture overwrites, add -<pid> if it bites.
	path := filepath.Join(dir, now.Format("20060102-150405")+"-"+st.Name+".log")
	if err := os.WriteFile(path, []byte(strings.Join(lines, "")), 0o644); err != nil {
		return ""
	}
	s.lg.Infof("[CRASH-CAPTURE] svc=%s path=%s lines=%d", st.Name, path, len(lines))
	return path
}

// tailFile returns the last n lines of path (each "\n"-terminated), nil on
// any read error.
func tailFile(path string, n int) []string {
	if n <= 0 {
		return nil
	}
	b, err := os.ReadFile(path)
	if err != nil {
		return nil
	}
	lines := strings.Split(string(b), "\n")
	if len(lines) > 0 && lines[len(lines)-1] == "" {
		lines = lines[:len(lines)-1] // drop the trailing empty after final \n
	}
	if len(lines) > n {
		lines = lines[len(lines)-n:]
	}
	for i := range lines {
		lines[i] += "\n"
	}
	return lines
}

// statSvc is one service's snapshot inside statJSON.
type statSvc struct {
	State    string  `json:"state"`
	PID      int     `json:"pid"`
	UpS      float64 `json:"up_s"`
	Restarts int     `json:"restarts"`
}

// statJSON renders the roster as {"svc":{state,pid,up_s,restarts}}.
func (s *Sup) statJSON() string {
	s.mu.Lock()
	defer s.mu.Unlock()
	m := make(map[string]statSvc, len(s.svcs))
	for _, st := range s.svcs {
		state := "stopped"
		if st.running() {
			state = "alive"
		} else if st.Dead {
			state = "dead"
		}
		m[st.Name] = statSvc{State: state, PID: st.PID, UpS: st.uptime().Seconds(), Restarts: st.Restarts}
	}
	b, _ := json.Marshal(m)
	return string(b)
}
