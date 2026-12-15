// session tracks one client through login -> charlist -> enter-world.
package session

import (
	"time"

	"tx2/internal/logg"
)

// TTL bounds how long a session may sit idle before Expired reports true.
const TTL = 10 * time.Minute

// New creates a session for requestID, stamping CreatedAt/LastSeen.
func New(log *logg.Logger, requestID uint32) *Session {
	now := time.Now()
	return &Session{
		Log:       log,
		RequestID: requestID,
		CreatedAt: now,
		LastSeen:  now,
		DPSentAt:  map[int]time.Time{},
	}
}

// Expired reports whether the session has been idle past TTL.
func (s *Session) Expired() bool {
	return time.Since(s.LastSeen) > TTL
}
