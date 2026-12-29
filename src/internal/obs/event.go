package obs

import (
	"crypto/sha256"
	"encoding/hex"
	"sync"
	"sync/atomic"
)

// charRefSalt: fixed domain separator — the ref must be stable across
// re-logins and restarts, so no per-process randomness may enter it.
const charRefSalt = "tx2-charref-v1"

// EventCtx: the obs-l1 correlation fields (stable JSON keys; L2/L3 read
// these). character_ref is a salted digest — never the raw name.
type EventCtx struct {
	SessionID    string `json:"session_id"`
	SessionEpoch int64  `json:"session_epoch"`
	CharacterRef string `json:"character_ref"`
	ActionID     string `json:"action_id"`
	AttemptID    string `json:"attempt_id"`
	EventSeq     uint64 `json:"event_seq"`
}

// Tracker issues session epochs, anonymous character refs and the
// process-wide event sequence. L2/L3 call it at the business boundaries;
// nothing here touches the wire or the store.
type Tracker struct {
	sessN atomic.Int64
	seq   atomic.Uint64
	mu    sync.Mutex
	refs  map[string]string
}

// NewTracker builds an empty tracker.
func NewTracker() *Tracker {
	return &Tracker{refs: map[string]string{}}
}

// BeginSession registers a session and returns (sessionID, epoch). The
// caller supplies the id key (e.g. the session tag); the epoch is a
// process-wide session ordinal so re-logins advance it monotonically.
func (t *Tracker) BeginSession(key string) (string, int64) {
	return key, t.sessN.Add(1)
}

// CharRef maps a character name to a stable anonymous ref (cached). The
// same character keeps the same ref across re-logins and processes.
func (t *Tracker) CharRef(name string) string {
	if name == "" {
		return ""
	}
	t.mu.Lock()
	defer t.mu.Unlock()
	if r, ok := t.refs[name]; ok {
		return r
	}
	h := sha256.Sum256([]byte(charRefSalt + "|" + name))
	r := hex.EncodeToString(h[:6])
	t.refs[name] = r
	return r
}

// NextSeq returns the next process-wide event sequence number.
func (t *Tracker) NextSeq() uint64 { return t.seq.Add(1) }

// Event fills the full correlation field set for one event.
func (t *Tracker) Event(sessionID string, epoch int64, charName, actionID, attemptID string) EventCtx {
	return EventCtx{
		SessionID:    sessionID,
		SessionEpoch: epoch,
		CharacterRef: t.CharRef(charName),
		ActionID:     actionID,
		AttemptID:    attemptID,
		EventSeq:     t.NextSeq(),
	}
}
