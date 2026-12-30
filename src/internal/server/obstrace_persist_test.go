package server

// T10 (plan Task 10 Step 2): the persistRoleData save path (Store → dbmgr
// :32220) must export a persist.role_save span. Today only the dbmgr-side
// db.query/db.exec spans exist (remotedb/wire.go:547) — the save *decision*
// on the server side (skip / store-unavailable / saved / partial) was
// invisible in Jaeger.

import (
	"path/filepath"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/obstrace"
	"tx2/internal/store"
)

// TestDbmgrSaveSpan: a full persistRoleData save round exports exactly one
// persist.role_save span with a non-sensitive outcome/errors attr pair.
func TestDbmgrSaveSpan(t *testing.T) {
	mem := enableTestTracing(t)

	db := filepath.Join(t.TempDir(), "t10span.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "T10Span", 4)

	if errs := s.persistRoleData(e, "test"); errs != 0 {
		t.Fatalf("persistRoleData returned %d errors, want 0", errs)
	}
	if err := obstrace.Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}

	spans := mem.byName("persist.role_save")
	if len(spans) != 1 {
		t.Fatalf("exported %d persist.role_save spans, want 1", len(spans))
	}
	attrs := map[string]string{}
	for _, kv := range spans[0].Attributes() {
		attrs[string(kv.Key)] = kv.Value.Emit()
	}
	if got := attrs["tx2.outcome"]; got != "saved" {
		t.Fatalf("tx2.outcome = %q, want saved", got)
	}
	if got := attrs["tx2.errors"]; got != "0" {
		t.Fatalf("tx2.errors = %q, want 0", got)
	}
}
