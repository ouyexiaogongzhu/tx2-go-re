package cluster

// T10 (plan Task 10 Step 3) span coverage for the cluster-enrolled services.
// The plan named Beat/BeatAge as the hook point, but both are uncalled
// (impl.go:925/931; grep 2026-12-29) — a span there would never fire, so the
// reachable choke point is Node.pingLoop: every Dial/DialRetry connection
// already emits a Probe every pingMS (svclib.Enroll, tw2cluster supervisor,
// tw2ctl, worldclock sync), so one site makes chat/team/gm/server/mini/
// native/actcode/ctl/cluster each ≥1 trace. Source veto, contract rule 10.

import (
	"context"
	"net"
	"sync"
	"testing"
	"time"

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

func enableTestTracing(t *testing.T) *memSpans {
	t.Helper()
	t.Setenv("TW2_OTEL_ENDPOINT", "127.0.0.1:4317")
	t.Setenv("TW2_OTEL_SAMPLING", "1")
	mem := &memSpans{}
	obstrace.ExporterForTest(mem.factory)
	t.Cleanup(func() { _ = obstrace.Shutdown() })
	return mem
}

// TestPingLoopSpan: a live Node ping loop exports ≥1 cluster.ping span.
func TestPingLoopSpan(t *testing.T) {
	mem := enableTestTracing(t)

	client, server := net.Pipe()
	defer client.Close()
	defer server.Close()
	go func() { // drain pings so Send never blocks
		buf := make([]byte, 256)
		for {
			if _, err := server.Read(buf); err != nil {
				return
			}
		}
	}()

	n := &Node{pingMS: 5, conn: client, stopCh: make(chan struct{})}
	go n.pingLoop()
	time.Sleep(60 * time.Millisecond)
	close(n.stopCh)
	if err := obstrace.Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}
	if got := mem.byName("cluster.ping"); got == 0 {
		t.Fatalf("exported %d cluster.ping spans, want >=1", got)
	}
}

// TestPingLoopNoopWithoutEndpoint: freeze constraint — TW2_OTEL_ENDPOINT
// unset → the exporter is never built and nothing drops.
func TestPingLoopNoopWithoutEndpoint(t *testing.T) {
	t.Setenv("TW2_OTEL_ENDPOINT", "")
	built := false
	obstrace.ExporterForTest(func(context.Context, string) (sdktrace.SpanExporter, error) {
		built = true
		return &memSpans{}, nil
	})
	t.Cleanup(func() { _ = obstrace.Shutdown() })

	client, server := net.Pipe()
	defer client.Close()
	defer server.Close()
	go func() {
		buf := make([]byte, 256)
		for {
			if _, err := server.Read(buf); err != nil {
				return
			}
		}
	}()

	n := &Node{pingMS: 5, conn: client, stopCh: make(chan struct{})}
	go n.pingLoop()
	time.Sleep(60 * time.Millisecond)
	close(n.stopCh)
	if built {
		t.Fatal("exporter constructed while TW2_OTEL_ENDPOINT unset")
	}
}
