// silent-log lane #17 (feat/silent-log-heartbeat): remotedb activity stats
// for the tw2dbmgr heartbeat — v8 measured dbmgr's log as 2874 conn-class
// lines with zero business rows; these counters make the DB owner's
// read/write mix visible without polling the DB itself.
package remotedb

import (
	"fmt"
	"sort"
	"strings"
	"sync/atomic"
)

// Stats is one remotedb activity snapshot (cumulative counters + live conns).
type Stats struct {
	Clients int64  // accepts since boot (acceptLoop)
	Conns   int    // live connections
	Exec    int64  // write statements executed
	Query   int64  // read statements executed
	Err     int64  // failed statements
	Verbs   string // per-verb totals "SELECT:12,INSERT:3,..." (sorted)
}

// Stats snapshots the server counters. Cheap (locks + atomics only).
func (s *Server) Stats() Stats {
	st := Stats{
		Clients: atomic.LoadInt64(&s.statClients),
		Exec:    atomic.LoadInt64(&s.statExec),
		Query:   atomic.LoadInt64(&s.statQuery),
		Err:     atomic.LoadInt64(&s.statErr),
	}
	s.connsMu.Lock()
	st.Conns = len(s.conns)
	s.connsMu.Unlock()
	s.verbMu.Lock()
	verbs := make([]string, 0, len(s.verbs))
	for k, v := range s.verbs {
		verbs = append(verbs, fmt.Sprintf("%s:%d", k, v))
	}
	s.verbMu.Unlock()
	sort.Strings(verbs)
	st.Verbs = strings.Join(verbs, ",")
	return st
}

// verbOf extracts the leading SQL verb of an uppercased statement.
func verbOf(upperQ string) string {
	if i := strings.IndexAny(upperQ, " \t\r\n("); i >= 0 {
		return upperQ[:i]
	}
	return upperQ
}

// verbCount bumps the per-verb counter and reports whether this verb is new
// to the process (first-seen → one bounded db-op event line; per-statement
// noise stays off the wire — totals ride the 60s heartbeat via Stats).
func (s *Server) verbCount(upperQ string) (verb string, total int64, first bool) {
	verb = verbOf(upperQ)
	s.verbMu.Lock()
	if s.verbs == nil {
		s.verbs = map[string]int64{}
	}
	s.verbs[verb]++
	total = s.verbs[verb]
	first = total == 1
	s.verbMu.Unlock()
	return
}
