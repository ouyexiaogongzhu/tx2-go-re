package main

// T10 (plan Task 10 Step 4): tw2actcodeq doesn't go through svclib, so it has
// no trace bootstrap — the binary is invisible in Jaeger even with
// TW2_OTEL_ENDPOINT set. bootTrace() emits the one process-lifetime span
// (lazy obstrace init, same as svclib services) and main defers
// obstrace.Shutdown for the bounded flush.

import (
	"context"
	"sync"
	"testing"

	sdktrace "go.opentelemetry.io/otel/sdk/trace"

	"tx2/internal/obstrace"
)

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

func (m *memSpans) byName(name string) int {
	m.mu.Lock()
	defer m.mu.Unlock()
	n := 0
	for _, s := range m.spans {
		if s.Name() == name {
			n++
		}
	}
	return n
}

// TestActcodeqTrace: the client emits exactly one svc.boot span when tracing
// is enabled.
func TestActcodeqTrace(t *testing.T) {
	t.Setenv("TW2_OTEL_ENDPOINT", "127.0.0.1:4317")
	t.Setenv("TW2_OTEL_SAMPLING", "1")
	mem := &memSpans{}
	obstrace.ExporterForTest(mem.factory)
	t.Cleanup(func() { _ = obstrace.Shutdown() })

	bootTrace()
	if err := obstrace.Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}
	if got := mem.byName("svc.boot"); got != 1 {
		t.Fatalf("exported %d svc.boot spans, want 1", got)
	}
}

// TestActcodeqNoopWithoutEndpoint: freeze constraint — endpoint unset → no
// exporter, zero side effects.
func TestActcodeqNoopWithoutEndpoint(t *testing.T) {
	t.Setenv("TW2_OTEL_ENDPOINT", "")
	built := false
	obstrace.ExporterForTest(func(context.Context, string) (sdktrace.SpanExporter, error) {
		built = true
		return &memSpans{}, nil
	})
	t.Cleanup(func() { _ = obstrace.Shutdown() })

	bootTrace()
	if built {
		t.Fatal("exporter constructed while TW2_OTEL_ENDPOINT unset")
	}
}
