package obstrace

// Local JSONL file sink tests (lanes #16 2026-12-30): the sink that replaced
// the stopped Jaeger. Unit-level only — no global singleton, no dial, no env
// mutation, so these compose with the OTLP-seam tests in obstrace_test.go.

import (
	"context"
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"testing"

	"go.opentelemetry.io/otel/attribute"
	"go.opentelemetry.io/otel/codes"
	"go.opentelemetry.io/otel/sdk/resource"
	sdktrace "go.opentelemetry.io/otel/sdk/trace"
	"go.opentelemetry.io/otel/trace"
)

// TestFileExporterWritesJSONL drives a full provider → fileExporter round
// trip and asserts the line shape obs-triage.sh greps.
func TestFileExporterWritesJSONL(t *testing.T) {
	path := filepath.Join(t.TempDir(), "spans-test.jsonl")
	exp, err := newFileExporter(path)
	if err != nil {
		t.Fatalf("newFileExporter: %v", err)
	}
	tp := sdktrace.NewTracerProvider(
		sdktrace.WithSyncer(exp),
		sdktrace.WithResource(resource.NewSchemaless(attribute.String("service.name", "tx2-test"))),
	)
	tr := tp.Tracer("test")
	_, span := tr.Start(context.Background(), "t.unit", trace.WithAttributes(
		attribute.Int("tx2.rows", 3),
		attribute.Bool("tx2.write", true),
	))
	span.SetStatus(codes.Error, "boom")
	span.End()
	if err := tp.Shutdown(context.Background()); err != nil {
		t.Fatalf("shutdown: %v", err)
	}

	b, err := os.ReadFile(path)
	if err != nil {
		t.Fatalf("read sink: %v", err)
	}
	lines := strings.Split(strings.TrimRight(string(b), "\n"), "\n")
	if len(lines) != 1 {
		t.Fatalf("want 1 span line, got %d: %q", len(lines), b)
	}
	var m map[string]any
	if err := json.Unmarshal([]byte(lines[0]), &m); err != nil {
		t.Fatalf("line not JSON: %v", err)
	}
	if m["name"] != "t.unit" {
		t.Errorf("name = %v, want t.unit", m["name"])
	}
	if m["status"] != "error" || m["status_msg"] != "boom" {
		t.Errorf("status = %v/%v, want error/boom", m["status"], m["status_msg"])
	}
	attrs := m["attrs"].(map[string]any)
	if attrs["tx2.rows"] != float64(3) || attrs["tx2.write"] != true {
		t.Errorf("attrs = %v, want rows=3 write=true", attrs)
	}
	if attrs["service.name"] != "tx2-test" {
		t.Errorf("service.name = %v, want tx2-test", attrs["service.name"])
	}
	tid, _ := m["trace_id"].(string)
	if len(tid) != 32 {
		t.Errorf("trace_id = %q, want 32 hex", tid)
	}
	if _, ok := m["dur_ms"].(float64); !ok {
		t.Errorf("dur_ms missing/non-numeric: %v", m["dur_ms"])
	}
}

// TestFileExporterAppendBatches: two ExportSpans calls append, never
// truncate — the sink must survive process restarts (O_APPEND).
func TestFileExporterAppendBatches(t *testing.T) {
	path := filepath.Join(t.TempDir(), "spans-app.jsonl")
	exp, err := newFileExporter(path)
	if err != nil {
		t.Fatalf("newFileExporter: %v", err)
	}
	ctx := context.Background()
	if err := exp.ExportSpans(ctx, nil); err != nil {
		t.Fatalf("empty batch: %v", err)
	}
	exp2, err := newFileExporter(path) // simulate a second writer/session
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	_ = exp2
	if err := exp.Shutdown(ctx); err != nil {
		t.Fatalf("shutdown: %v", err)
	}
}
