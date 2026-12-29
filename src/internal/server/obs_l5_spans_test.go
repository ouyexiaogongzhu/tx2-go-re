package server

// OBS-L5 span tests for the dispatchIE call site (fix-log-20261227): span
// name/attrs on the enabled path, root-ness + "the existing
// session.enter_world span is not reparented", and the freeze zero-side-effect
// constraint (TW2_OTEL_ENDPOINT unset → exporter never built, nothing drops).

import (
	"context"
	"sync"
	"testing"

	sdktrace "go.opentelemetry.io/otel/sdk/trace"

	"tx2/internal/logg"
	"tx2/internal/obstrace"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

// memSpans captures exported spans in place of OTLP (obstrace.ExporterForTest
// wires it in as the exporter factory).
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

// enableTestTracing points the process tracer at the in-memory exporter with
// deterministic ratio-1 sampling.
func enableTestTracing(t *testing.T) *memSpans {
	t.Helper()
	t.Setenv("TW2_OTEL_ENDPOINT", "127.0.0.1:4317")
	t.Setenv("TW2_OTEL_SAMPLING", "1")
	mem := &memSpans{}
	obstrace.ExporterForTest(mem.factory)
	t.Cleanup(func() { _ = obstrace.Shutdown() })
	return mem
}

// TestDispatchIESpanCaptured: the shared gate/map dispatch emits game.ie_op
// with tx2.ie + tx2.eid, as a root span (propagation off — recovered wire
// frames have no traceparent slot).
func TestDispatchIESpanCaptured(t *testing.T) {
	mem := enableTestTracing(t)

	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	d20WorldEntry(s, sess)
	s.dispatchIE(sess, &protocol.IE{ID: 0x03, Body: d20PoseBody(6.5, 8.25), Len: 28})
	if err := obstrace.Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}

	spans := mem.byName("game.ie_op")
	if len(spans) != 1 {
		t.Fatalf("exported %d game.ie_op spans, want 1", len(spans))
	}
	sp := spans[0]
	if sp.Parent().IsValid() {
		t.Fatal("game.ie_op must be a root span (no inbound traceparent)")
	}
	attrs := map[string]string{}
	for _, kv := range sp.Attributes() {
		attrs[string(kv.Key)] = kv.Value.Emit()
	}
	if got := attrs["tx2.ie"]; got != "3" {
		t.Fatalf("tx2.ie = %q, want 3", got)
	}
	if got := attrs["tx2.eid"]; got != "2" {
		t.Fatalf("tx2.eid = %q, want 2 (pose body leads with eid u32)", got)
	}
}

// TestDispatchIEDoesNotReparentEnterWorld: a 0xC3 select dispatches both
// game.ie_op and the pre-existing session.enter_world span; the latter must
// stay a root (existing spans are not rewired under the new one).
func TestDispatchIEDoesNotReparentEnterWorld(t *testing.T) {
	mem := enableTestTracing(t)

	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 2)
	body := append([]byte{4}, []byte("NOSP")...) // [nameLen][name]
	s.dispatchIE(sess, &protocol.IE{ID: 0xC3, Body: body, Len: len(body)})
	if err := obstrace.Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}

	for _, name := range []string{"game.ie_op", "session.enter_world"} {
		spans := mem.byName(name)
		if len(spans) != 1 {
			t.Fatalf("exported %d %q spans, want 1", len(spans), name)
		}
		if spans[0].Parent().IsValid() {
			t.Fatalf("%q must stay a root span (parent span context valid)", name)
		}
	}
}

// TestDispatchIENoopWithoutEndpoint: freeze constraint — with TW2_OTEL_ENDPOINT
// unset the new span call sites must have zero side effects (exporter never
// constructed, drop counter untouched).
func TestDispatchIENoopWithoutEndpoint(t *testing.T) {
	t.Setenv("TW2_OTEL_ENDPOINT", "")
	built := false
	obstrace.ExporterForTest(func(context.Context, string) (sdktrace.SpanExporter, error) {
		built = true
		return &memSpans{}, nil
	})
	t.Cleanup(func() { _ = obstrace.Shutdown() })

	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 3)
	d20WorldEntry(s, sess)
	s.dispatchIE(sess, &protocol.IE{ID: 0x03, Body: d20PoseBody(1, 2), Len: 28})

	if built {
		t.Fatal("exporter constructed while TW2_OTEL_ENDPOINT unset")
	}
	if got := obstrace.Dropped(); got != 0 {
		t.Fatalf("Dropped = %d, want 0 with tracing off", got)
	}
}
