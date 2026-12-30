// logg implements the shared rotating logger recovered from tw2 service symbols.
package logg

import (
	"fmt"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"time"

	"tx2/internal/config"
)

// New builds a Logger. prefix tags every line; echo mirrors to stdout.
// file "" disables file logging. maxMB/keep control rotation (env TW2_LOG_MAX_MB / TW2_LOG_KEEP).
// task5c: knobs now route through config.LogHex/LogEcho/LogMaxMB/LogKeep so
// the whole tree reads the same env semantics (原版: TW2_LOG_HEX=***
// TW2_LOG_ECHO=*** LOG_MAX_MB=24, LOG_KEEP=4).
func New(prefix string, echo bool, file string) *Logger {
	// TW2_LOG_ECHO wins over the caller default when set (task5c).
	if os.Getenv("TW2_LOG_ECHO") != "" {
		echo = config.LogEcho()
	}
	return newLogger(prefix, echo, file)
}

// NewFrame builds the dedicated frame logger (obs-l1). Its echo follows
// TW2_FRAMELOG_ECHO only — TW2_LOG_ECHO must not drag the per-frame stream
// back into the main log (run 5089628: the main log was 98.96% echo noise).
func NewFrame(file string) *Logger {
	echo := false
	if os.Getenv("TW2_FRAMELOG_ECHO") != "" {
		echo = config.EnvBool("TW2_FRAMELOG_ECHO", false)
	}
	return newLogger("framelog", echo, file)
}

func newLogger(prefix string, echo bool, file string) *Logger {
	l := &Logger{
		echo:   echo,
		prefix: prefix,
		maxB:   int64(config.LogMaxMB()) * 1024 * 1024,
	}
	if l.maxB <= 0 {
		l.maxB = 24 * 1024 * 1024
	}
	l.hexOn = config.LogHex()
	if file != "" {
		_ = os.MkdirAll(filepath.Dir(file), 0o755)
		f, err := os.OpenFile(file, os.O_CREATE|os.O_APPEND|os.O_WRONLY, 0o644)
		if err != nil {
			l.fileErr = err
		} else {
			l.f = f
			l.file = file
			l.fileOK = true
			if st, err := f.Stat(); err == nil {
				l.size = st.Size()
			}
		}
	}
	return l
}

// Prefix returns the logger's service tag (obs-l1 boot aggregation lines).
func (s *Logger) Prefix() string { return s.prefix }

// Info satisfies the cluster.Logger / store.Logger interface shape.
func (s *Logger) Info(msg string) { s.write("INFO", msg) }

// Error satisfies the cluster.Logger / store.Logger interface shape.
func (s *Logger) Error(msg string, err error) {
	if err != nil {
		s.write("ERROR", msg+": "+err.Error())
		return
	}
	s.write("ERROR", msg)
}

// Infof logs a formatted line.
func (s *Logger) Infof(format string, args ...interface{}) {
	s.write("INFO", fmt.Sprintf(format, args...))
}

// Errorf logs a formatted line.
func (s *Logger) Errorf(format string, args ...interface{}) {
	s.write("ERROR", fmt.Sprintf(format, args...))
}

// Warnf logs a WARN-level formatted line (lane obs2: wire-gate new-family).
func (s *Logger) Warnf(format string, args ...interface{}) {
	s.write("WARN", fmt.Sprintf(format, args...))
}

// Hex toggles hex-dump mode for write payloads.
func (s *Logger) Hex(on bool) {
	s.mu.Lock()
	s.hexOn = on
	s.mu.Unlock()
}

// HexEnabled reports whether hex-dump mode is on (TW2_LOG_HEX at New time).
func (s *Logger) HexEnabled() bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.hexOn
}

// Close flushes and closes the underlying log file.
func (s *Logger) Close() {
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.f != nil {
		_ = s.f.Close()
		s.f = nil
		s.fileOK = false
	}
}

func (s *Logger) write(level, msg string) {
	s.emitBlock(fmt.Sprintf("%s %s %s %s\n", time.Now().Format("2006-01-02T15:04:05.000"), level, s.prefix, msg))
}

// WriteBlock emits a multi-line record as ONE file Write under the mutex,
// every line keeping the usual timestamp/level/prefix header. Per-line Infof
// let concurrent frame records interleave mid-record, which family_parity
// then parsed into forged frames (fake 9c01|05|63, framelog-30b456d.log:41604).
func (s *Logger) WriteBlock(msgs []string) {
	now := time.Now().Format("2006-01-02T15:04:05.000")
	var b strings.Builder
	for _, m := range msgs {
		b.WriteString(now + " INFO " + s.prefix + " " + m + "\n")
	}
	s.emitBlock(b.String())
}

// emitBlock writes one pre-rendered block (echo + rotate + append) under the
// logger mutex.
func (s *Logger) emitBlock(block string) {
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.echo {
		fmt.Fprint(os.Stdout, block)
	}
	if !s.fileOK || s.f == nil {
		return
	}
	if s.size+s.maxB > 0 && s.size > s.maxB {
		s.rollLocked()
	}
	n, err := s.f.WriteString(block)
	if err != nil {
		s.fileErr = err
		s.fileOK = false
		return
	}
	s.size += int64(n)
}

// rollLocked renames the active log to .1 and starts a fresh file. keep = TW2_LOG_KEEP generations.
func (s *Logger) rollLocked() {
	keep := config.LogKeep()
	if keep < 1 {
		keep = 1
	}
	if s.f != nil {
		_ = s.f.Close()
		s.f = nil
	}
	// shift .N-1 -> .N
	for i := keep - 1; i >= 1; i-- {
		_ = os.Rename(fmt.Sprintf("%s.%d", s.file, i), fmt.Sprintf("%s.%d", s.file, i+1))
	}
	_ = os.Rename(s.file, s.file+".1")
	f, err := os.OpenFile(s.file, os.O_CREATE|os.O_APPEND|os.O_WRONLY, 0o644)
	if err != nil {
		s.fileErr = err
		return
	}
	s.f = f
	s.fileOK = true
	s.size = 0
}

// rotate forces a rotation (exported for admin commands).
func (s *Logger) rotate() {
	s.mu.Lock()
	defer s.mu.Unlock()
	if s.fileOK {
		s.rollLocked()
	}
}

func envIntDefault(key string, def int) int {
	v := strings.TrimSpace(os.Getenv(key))
	if v == "" {
		return def
	}
	n, err := strconv.Atoi(v)
	if err != nil {
		return def
	}
	return n
}

func envBoolDefault(key string, def bool) bool {
	v := strings.ToLower(strings.TrimSpace(os.Getenv(key)))
	switch v {
	case "1", "true", "yes", "on":
		return true
	case "0", "false", "no", "off":
		return false
	}
	return def
}

func parseInt(s string) (int, error) { return strconv.Atoi(strings.TrimSpace(s)) }
