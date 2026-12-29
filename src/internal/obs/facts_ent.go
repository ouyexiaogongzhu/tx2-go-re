package obs

// facts_ent.go — OBS-L2 pilot-B entry/AOI fact writer (structured JSON
// lines; records only, never changes behavior). Kept as one new file so
// the parallel L2 axis (obs/l2-facts) and this pilot stay merge-clean.

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sync"
)

// FactsPathFromEnv resolves the facts sink: strictly opt-in — only an
// explicit TW2_FACTS_B_FILE path enables it. Unset/empty and "off" all
// disable. F5: the old run/facts-ent.jsonl default wrote ~17MB of
// monster-AI facts in ~20s on the live server.
func FactsPathFromEnv() string {
	p := os.Getenv("TW2_FACTS_B_FILE")
	if p == "" || p == "off" {
		return ""
	}
	return p
}

// FactsWriter appends one JSON line per Emit carrying the full obs-l1
// correlation key set (EventCtx) plus event-specific fields. Best-effort:
// open/write failures are swallowed — observation must never take the
// game process down.
type FactsWriter struct {
	mu     sync.Mutex
	tr     *Tracker
	path   string
	f      *os.File
	epochs map[string]int64
}

// NewFactsWriter builds a writer for FactsPathFromEnv().
func NewFactsWriter() *FactsWriter {
	return &FactsWriter{tr: NewTracker(), path: FactsPathFromEnv(), epochs: map[string]int64{}}
}

// Emit writes one fact line. sessKey is an opaque connection tag (not an
// account) and doubles as action_id so one session's entry chain groups
// under R-ENT-02; charName is hashed to the salted CharRef — raw names
// never reach the file. attempt_id stays empty: the server has no
// attempt allocation yet; attempts are ordered by event_seq.
func (fw *FactsWriter) Emit(event, sessKey, charName string, fields map[string]any) {
	// F5: only real player sessions reach the sink — monster-AI pairs
	// (nil sess -> tag "-") and blank-name events fired 100k+ lines live.
	if fw == nil || fw.path == "" || sessKey == "" || sessKey == "-" || charName == "" {
		return
	}
	fw.mu.Lock()
	defer fw.mu.Unlock()
	epoch, ok := fw.epochs[sessKey]
	if !ok {
		_, epoch = fw.tr.BeginSession(sessKey)
		fw.epochs[sessKey] = epoch
	}
	ctx := fw.tr.Event(sessKey, epoch, charName, sessKey, "")
	line := map[string]any{
		"event":         event,
		"session_id":    ctx.SessionID,
		"session_epoch": ctx.SessionEpoch,
		"character_ref": ctx.CharacterRef,
		"action_id":     ctx.ActionID,
		"attempt_id":    ctx.AttemptID,
		"event_seq":     ctx.EventSeq,
	}
	for k, v := range fields {
		line[k] = v
	}
	buf, err := json.Marshal(line)
	if err != nil {
		return
	}
	if fw.f == nil {
		if err := os.MkdirAll(filepath.Dir(fw.path), 0o755); err != nil {
			fw.path = "" // unwritable sink: give up for this process
			return
		}
		f, err := os.OpenFile(fw.path, os.O_CREATE|os.O_APPEND|os.O_WRONLY, 0o644)
		if err != nil {
			fw.path = ""
			return
		}
		fw.f = f
	}
	_, _ = fw.f.Write(append(buf, '\n'))
}
