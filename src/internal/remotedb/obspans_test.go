package remotedb

// OBS-L5 span tests for the dbmgr query/exec entry (fix-log-20261227):
// db.query / db.exec names + tx2.table from the stmt frame path
// (handleFrame → exec), root-ness, error status, and zero side effects with
// TW2_OTEL_ENDPOINT unset.

import (
	"context"
	"database/sql"
	"sync"
	"testing"

	"go.opentelemetry.io/otel/codes"
	sdktrace "go.opentelemetry.io/otel/sdk/trace"

	_ "modernc.org/sqlite"

	"tx2/internal/obstrace"
)

type nopLogger struct{}

func (nopLogger) Error(string, error) {}
func (nopLogger) Info(string)         {}

// memSpans captures exported spans in place of OTLP.
type memSpans struct {
	mu    sync.Mutex
	spans []sdktrace.ReadOnlySpan
}

func (m *memSpans) factory(context.Context, string) (sdktrace.SpanExporter, error) {
	return m, nil
}

func (m *memSpans) ExportSpans(_ context.Context, spans []sdktrace.ReadOnlySpan) error {
	m.mu.Lock()
	defer m.mu.Unlock()
	m.spans = append(m.spans, spans...)
	return nil
}

func (m *memSpans) Shutdown(context.Context) error { return nil }

func (m *memSpans) byName(name string) []sdktrace.ReadOnlySpan {
	m.mu.Lock()
	defer m.mu.Unlock()
	var out []sdktrace.ReadOnlySpan
	for _, s := range m.spans {
		if s.Name() == name {
			out = append(out, s)
		}
	}
	return out
}

func (m *memSpans) count() int {
	m.mu.Lock()
	defer m.mu.Unlock()
	return len(m.spans)
}

func enableTestTracing(t *testing.T) *memSpans {
	t.Helper()
	t.Setenv("TW2_OTEL_ENDPOINT", "127.0.0.1:4317")
	t.Setenv("TW2_OTEL_SAMPLING", "1")
	mem := &memSpans{}
	obstrace.ExporterForTest(mem.factory)
	t.Cleanup(func() { _ = obstrace.Shutdown() })
	return mem
}

func openTestDB(t *testing.T) *sql.DB {
	t.Helper()
	db, err := sql.Open("sqlite", "file::memory:")
	if err != nil {
		t.Fatalf("open sqlite: %v", err)
	}
	db.SetMaxOpenConns(1) // one conn keeps the :memory: schema alive
	t.Cleanup(func() { _ = db.Close() })
	if _, err := db.Exec("CREATE TABLE chars (id INTEGER PRIMARY KEY, a INTEGER)"); err != nil {
		t.Fatalf("create table: %v", err)
	}
	return db
}

// TestExecSpanNamesAndTable: the write stmt lands as db.exec, the read as
// db.query; tx2.table carries the table token; both are root spans.
func TestExecSpanNamesAndTable(t *testing.T) {
	mem := enableTestTracing(t)

	s := NewServer(openTestDB(t), nopLogger{}, 50)
	if resp := s.exec(1, "INSERT INTO chars (a) VALUES (7)", nil); resp[0] != 0x01 {
		t.Fatalf("insert failed: %v", resp)
	}
	stmt := encodeStmt("SELECT a FROM chars", nil)
	resp := s.handleFrame(1, stmt)
	if len(resp) == 0 || resp[0] != frameResp || stripResp(resp)[0] != 0x02 {
		t.Fatalf("select via handleFrame failed: %v", resp)
	}
	if err := obstrace.Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}

	execSpans := mem.byName("db.exec")
	querySpans := mem.byName("db.query")
	if len(execSpans) != 1 || len(querySpans) != 1 {
		t.Fatalf("exported db.exec=%d db.query=%d, want 1 and 1", len(execSpans), len(querySpans))
	}
	for _, tc := range []struct {
		name  string
		span  sdktrace.ReadOnlySpan
		rowsW string
	}{
		{"db.exec", execSpans[0], ""},
		{"db.query", querySpans[0], "1"},
	} {
		if tc.span.Parent().IsValid() {
			t.Fatalf("%s must be a root span", tc.name)
		}
		attrs := map[string]string{}
		for _, kv := range tc.span.Attributes() {
			attrs[string(kv.Key)] = kv.Value.Emit()
		}
		if got := attrs["tx2.table"]; got != "chars" {
			t.Fatalf("%s tx2.table = %q, want chars", tc.name, got)
		}
		if tc.rowsW != "" && attrs["tx2.rows"] != tc.rowsW {
			t.Fatalf("db.query tx2.rows = %q, want %s", attrs["tx2.rows"], tc.rowsW)
		}
	}
}

// TestExecSpanErrorStatus: a bad stmt still reaches the span with an error
// status (and the recovered error frame reply is untouched).
func TestExecSpanErrorStatus(t *testing.T) {
	mem := enableTestTracing(t)

	s := NewServer(openTestDB(t), nopLogger{}, 50)
	resp := s.handleFrame(1, encodeStmt("SELEKT nope FROM chars", nil))
	if len(resp) == 0 || resp[0] != frameResp || stripResp(resp)[0] != 0x03 {
		t.Fatalf("bad stmt must yield the 0x03 error frame, got %v", resp)
	}
	if err := obstrace.Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}

	spans := mem.byName("db.query")
	if len(spans) != 1 {
		t.Fatalf("exported %d db.query spans, want 1", len(spans))
	}
	if got := spans[0].Status().Code; got != codes.Error {
		t.Fatalf("status code = %v, want Error", got)
	}
}

// TestExecNoopWithoutEndpoint: freeze constraint — endpoint unset means the
// exec path keeps zero tracing side effects.
func TestExecNoopWithoutEndpoint(t *testing.T) {
	t.Setenv("TW2_OTEL_ENDPOINT", "")
	built := false
	obstrace.ExporterForTest(func(context.Context, string) (sdktrace.SpanExporter, error) {
		built = true
		return &memSpans{}, nil
	})
	t.Cleanup(func() { _ = obstrace.Shutdown() })

	s := NewServer(openTestDB(t), nopLogger{}, 50)
	if resp := s.exec(1, "SELECT a FROM chars", nil); resp[0] != 0x02 {
		t.Fatalf("select failed: %v", resp)
	}
	if built {
		t.Fatal("exporter constructed while TW2_OTEL_ENDPOINT unset")
	}
	if got := obstrace.Dropped(); got != 0 {
		t.Fatalf("Dropped = %d, want 0 with tracing off", got)
	}
}

// TestTableOf: the attribute extractor sees the table token for the four
// statement shapes the write routing distinguishes, and "" on odd shapes.
func TestTableOf(t *testing.T) {
	cases := map[string]string{
		"SELECT A FROM CHARACTERS WHERE ID=?": "characters",
		"INSERT INTO CHARS (A) VALUES (7)":    "chars",
		"UPDATE CHARS SET A=1":                "chars",
		"DELETE FROM CHARS":                   "chars",
		"REPLACE INTO ITEMS VALUES (1)":       "items",
		"BEGIN":                               "",
		"SELECT * FROM (SELECT 1)":            "",
	}
	for q, want := range cases {
		if got := tableOf(q); got != want {
			t.Fatalf("tableOf(%q) = %q, want %q", q, got, want)
		}
	}
}
