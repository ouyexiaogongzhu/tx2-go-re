package remotedb

import (
	"strings"
	"testing"
)

// silent-log lane #17: verb counting must be first-seen-once, cumulative and
// verb-normalised; Stats must reflect counters without a live DB.
func TestVerbCountFirstSeenAndStats(t *testing.T) {
	s := &Server{}
	if v, n, first := s.verbCount("SELECT a FROM t"); !first || v != "SELECT" || n != 1 {
		t.Fatalf("first select: verb=%q n=%d first=%v", v, n, first)
	}
	if v, n, first := s.verbCount("SELECT b FROM t"); first || v != "SELECT" || n != 2 {
		t.Fatalf("second select: verb=%q n=%d first=%v", v, n, first)
	}
	if v, n, first := s.verbCount("INSERT INTO t VALUES(1)"); !first || v != "INSERT" || n != 1 {
		t.Fatalf("first insert: verb=%q n=%d first=%v", v, n, first)
	}
	if v := verbOf("BEGIN"); v != "BEGIN" {
		t.Fatalf("verbOf bare verb: %q", v)
	}
	st := s.Stats()
	if st.Verbs != "INSERT:1,SELECT:2" {
		t.Fatalf("stats verbs: %q", st.Verbs)
	}
	if st.Conns != 0 || st.Exec != 0 || st.Query != 0 || st.Err != 0 {
		t.Fatalf("stats counters: %+v", st)
	}
	if strings.Contains(st.Verbs, " ") {
		t.Fatalf("verbs must be comma-separated (heartbeat field): %q", st.Verbs)
	}
}
