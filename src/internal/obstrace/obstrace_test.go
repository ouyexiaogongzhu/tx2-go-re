package obstrace

import (
	"context"
	"errors"
	"fmt"
	"regexp"
	"sync"
	"testing"
	"time"

	"go.opentelemetry.io/otel/attribute"
	sdktrace "go.opentelemetry.io/otel/sdk/trace"
	"go.opentelemetry.io/otel/trace"
)

// startTestSpan mirrors StartSpan but on an explicit tracer, so provider-level
// tests exercise the same filter path without touching the global singleton.
func startTestSpan(tr trace.Tracer, ctx context.Context, name string, attrs ...attribute.KeyValue) (context.Context, trace.Span) {
	return tr.Start(ctx, name, trace.WithAttributes(filterAttrs(attrs)...))
}

// memExporter is the in-memory exporter used by every test: captures exported
// spans (optionally blocking inside ExportSpans to simulate a wedged collector).
type memExporter struct {
	mu      sync.Mutex
	spans   []sdktrace.ReadOnlySpan
	blocked chan struct{} // non-nil: ExportSpans waits until closed or ctx done
	calls   int
}

func (e *memExporter) ExportSpans(ctx context.Context, spans []sdktrace.ReadOnlySpan) error {
	e.mu.Lock()
	e.calls++
	e.mu.Unlock()
	if e.blocked != nil {
		select {
		case <-e.blocked:
		case <-ctx.Done():
			return ctx.Err()
		}
	}
	e.mu.Lock()
	defer e.mu.Unlock()
	e.spans = append(e.spans, spans...)
	return nil
}

func (e *memExporter) Shutdown(context.Context) error { return nil }

func (e *memExporter) count() int {
	e.mu.Lock()
	defer e.mu.Unlock()
	return len(e.spans)
}

func (e *memExporter) spanNames() []string {
	e.mu.Lock()
	defer e.mu.Unlock()
	names := make([]string, 0, len(e.spans))
	for _, s := range e.spans {
		names = append(names, s.Name())
	}
	return names
}

// resetForTest clears the lazy-init singleton between tests and swaps the
// exporter factory for a test seam (never dial real OTLP in unit tests).
func resetForTest(t *testing.T) {
	t.Helper()
	initOnce = sync.Once{}
	core = nil
	exporterFactory = func(context.Context, string) (sdktrace.SpanExporter, error) {
		return nil, errors.New("factory not set by this test")
	}
	t.Cleanup(func() {
		initOnce = sync.Once{}
		core = nil
	})
}

// waitFor polls cond until true or the deadline passes (polling instead of
// sleeps keeps queue/worker assertions deterministic).
func waitFor(t *testing.T, d time.Duration, cond func() bool) {
	t.Helper()
	deadline := time.Now().Add(d)
	for time.Now().Before(deadline) {
		if cond() {
			return
		}
		time.Sleep(5 * time.Millisecond)
	}
	t.Fatalf("condition not met within %v", d)
}

// newTestProvider wires a real sdk provider to a queueProcessor + memExporter,
// mirroring what initCore builds (same knobs, no network).
func newTestProvider(t *testing.T, mem *memExporter, queueSize, batchSize int, batchTTL, exportTTL time.Duration, ratio float64) (*queueProcessor, *sdktrace.TracerProvider) {
	t.Helper()
	proc := newQueueProcessor(mem, queueSize, batchSize, batchTTL, exportTTL)
	tp := sdktrace.NewTracerProvider(
		sdktrace.WithSpanProcessor(proc),
		sdktrace.WithSampler(sdktrace.ParentBased(sdktrace.TraceIDRatioBased(ratio))),
	)
	t.Cleanup(func() { _ = tp.Shutdown(context.Background()) })
	return proc, tp
}

// 1. TW2_OTEL_ENDPOINT unset (or blank): tracing stays off — the no-op tracer
// hands out non-recording spans, nothing is dialed, Dropped stays 0 and
// Shutdown is an instant no-op. Zero side effects is the freeze requirement.
func TestNoopWhenEndpointUnset(t *testing.T) {
	resetForTest(t)
	t.Setenv("TW2_OTEL_ENDPOINT", "")

	factoryCalled := false
	exporterFactory = func(context.Context, string) (sdktrace.SpanExporter, error) {
		factoryCalled = true
		return nil, nil
	}

	ctx, span := StartSpan(context.Background(), "session.auth")
	defer span.End()
	if span.IsRecording() {
		t.Fatal("no-op span must not record when endpoint unset")
	}
	if span.SpanContext().IsValid() {
		t.Fatal("no-op span must not carry a valid span context")
	}
	_ = ctx
	SetAttrs(span, attribute.String("tx2.op", "x"))
	if got := Dropped(); got != 0 {
		t.Fatalf("Dropped = %d, want 0", got)
	}
	if err := Shutdown(); err != nil {
		t.Fatalf("Shutdown with tracing off must be a no-op, got %v", err)
	}
	if factoryCalled {
		t.Fatal("exporter must not be constructed when endpoint unset")
	}
}

// 2. Init failure (e.g. bad exporter construction) must degrade to the no-op
// tracer with a log — never panic, never take the process down (OBS-L5: Jaeger
// 不可用不阻塞業務).
func TestInitFailureFallsBackToNoop(t *testing.T) {
	resetForTest(t)
	t.Setenv("TW2_OTEL_ENDPOINT", "127.0.0.1:4317")
	exporterFactory = func(context.Context, string) (sdktrace.SpanExporter, error) {
		return nil, errors.New("boom")
	}

	defer func() {
		if r := recover(); r != nil {
			t.Fatalf("init failure panicked: %v", r)
		}
	}()
	_, span := StartSpan(context.Background(), "session.auth")
	defer span.End()
	if span.IsRecording() {
		t.Fatal("after init failure spans must be non-recording (no-op)")
	}
	if err := Shutdown(); err != nil {
		t.Fatalf("Shutdown after failed init must stay a no-op, got %v", err)
	}
}

// 3. Enabled path: spans flow through the queue processor to the in-memory
// exporter with names and attributes intact.
func TestSpansExportedToInMemoryExporter(t *testing.T) {
	resetForTest(t)
	mem := &memExporter{}
	proc, tp := newTestProvider(t, mem, 64, 16, time.Hour, 2*time.Second, 1)

	pctx, _ := tp.Tracer("test").Start(context.Background(), "session.enter_world")
	_, span := startTestSpan(tp.Tracer("test"), pctx, "session.enter_world",
		attribute.Int("tx2.space_id", 3),
		attribute.Bool("tx2.dedupe", true))
	SetAttrs(span, attribute.Int("tx2.eid", 42))
	span.End()

	if err := proc.ForceFlush(context.Background()); err != nil {
		t.Fatalf("ForceFlush: %v", err)
	}
	if got := mem.count(); got != 1 {
		t.Fatalf("exported %d spans, want 1", got)
	}
	names := mem.spanNames()
	if len(names) == 1 && names[0] != "session.enter_world" {
		t.Fatalf("span name = %q, want session.enter_world", names[0])
	}
	// The parent (inner) span ends first; only our span reaches the exporter.
	_ = pctx
}

// 4. Sampling is deterministic at the extremes and parent-based in between:
// ratio 0 drops every root, ratio 1 keeps every root, an unsampled parent
// suppresses children even at ratio 1, a sampled parent keeps children even
// at ratio 0.
func TestSamplingDeterministicAndParentBased(t *testing.T) {
	resetForTest(t)

	dropped := &memExporter{}
	_, tp0 := newTestProvider(t, dropped, 64, 16, time.Hour, 2*time.Second, 0)
	for i := 0; i < 5; i++ {
		_, s := tp0.Tracer("test").Start(context.Background(), fmt.Sprintf("r%d", i))
		s.End()
	}
	if err := tp0.ForceFlush(context.Background()); err != nil {
		t.Fatalf("ForceFlush: %v", err)
	}
	if got := dropped.count(); got != 0 {
		t.Fatalf("ratio 0 exported %d spans, want 0", got)
	}

	kept := &memExporter{}
	_, tp1 := newTestProvider(t, kept, 64, 16, time.Hour, 2*time.Second, 1)
	for i := 0; i < 5; i++ {
		_, s := tp1.Tracer("test").Start(context.Background(), fmt.Sprintf("k%d", i))
		s.End()
	}
	if err := tp1.ForceFlush(context.Background()); err != nil {
		t.Fatalf("ForceFlush: %v", err)
	}
	if got := kept.count(); got != 5 {
		t.Fatalf("ratio 1 exported %d spans, want 5", got)
	}

	// parent-based: child inherits the parent decision regardless of ratio
	pctx0, span0 := tp0.Tracer("test").Start(context.Background(), "parent0") // dropped
	_, childOf0 := tp1.Tracer("test").Start(pctx0, "child_of_0")
	childOf0.End()
	span0.End()

	pctx1, span1 := tp1.Tracer("test").Start(context.Background(), "parent1") // kept
	_, childOf1 := tp0.Tracer("test").Start(pctx1, "child_of_1")
	childOf1.End()
	span1.End()

	if err := tp1.ForceFlush(context.Background()); err != nil {
		t.Fatalf("ForceFlush: %v", err)
	}
	if err := tp0.ForceFlush(context.Background()); err != nil {
		t.Fatalf("ForceFlush: %v", err)
	}
	// tp1 (ratio 1): 5 roots + parent1 = 6. child_of_0 is NOT here: its
	// parent0 was dropped by ratio 0, so ParentBased drops the child even at
	// ratio 1 (unsampled parent suppresses).
	if got := kept.count(); got != 6 {
		t.Fatalf("parent-based kept exporter has %d spans, want 6", got)
	}
	// tp0 (ratio 0): only child_of_1 — its parent1 was sampled, and a sampled
	// parent keeps the child even at ratio 0. All 5 roots + parent0 dropped.
	if got := dropped.count(); got != 1 {
		t.Fatalf("parent-based dropped exporter has %d spans, want 1", got)
	}
}

// 5. Queue bound: with the exporter wedged and the queue full, extra spans
// are counted dropped — the drop counter must stay exact.
func TestQueueFullCountsDrops(t *testing.T) {
	resetForTest(t)
	mem := &memExporter{blocked: make(chan struct{})}
	proc, tp := newTestProvider(t, mem, 2, 1, time.Hour, 5*time.Second, 1)

	tr := tp.Tracer("test")
	_, s1 := tr.Start(context.Background(), "first")
	s1.End() // worker picks this up and blocks inside ExportSpans
	waitFor(t, 2*time.Second, func() bool { return mem.calls == 1 })

	for i := 0; i < 4; i++ {
		_, s := tr.Start(context.Background(), fmt.Sprintf("q%d", i))
		s.End() // 2 fit the queue, 2 must drop
	}
	if got := proc.droppedCount(); got != 2 {
		t.Fatalf("dropped = %d, want 2 (queue cap 2 overflowed by 2)", got)
	}

	close(mem.blocked) // let the export finish
	if err := proc.ForceFlush(context.Background()); err != nil {
		t.Fatalf("ForceFlush: %v", err)
	}
	if got := mem.count(); got != 3 {
		t.Fatalf("exported %d spans, want 3 (1 in flight + 2 queued)", got)
	}
	if got := proc.droppedCount(); got != 2 {
		t.Fatalf("dropped after flush = %d, want 2", got)
	}
}

// 6. Shutdown is bounded: an exporter that ignores its context cannot hang
// process exit beyond the caller's deadline.
func TestShutdownBounded(t *testing.T) {
	resetForTest(t)
	mem := &memExporter{blocked: make(chan struct{})} // never closed: wedged collector
	proc, tp := newTestProvider(t, mem, 8, 1, time.Hour, 30*time.Second, 1)
	_, s := tp.Tracer("test").Start(context.Background(), "wedge")
	s.End()
	waitFor(t, 2*time.Second, func() bool { return mem.calls == 1 })

	start := time.Now()
	bctx, bcancel := context.WithTimeout(context.Background(), 300*time.Millisecond)
	err := proc.Shutdown(bctx)
	bcancel()
	elapsed := time.Since(start)
	if err == nil {
		t.Fatal("Shutdown against a wedged exporter must report the deadline, got nil")
	}
	if elapsed > 2*time.Second {
		t.Fatalf("Shutdown took %v, must stay bounded near the 300ms deadline", elapsed)
	}
	// worker exited (done closed) — accounting must not lose the wedged batch
	if got := proc.droppedCount(); got < 1 {
		t.Fatalf("dropped = %d, the wedged in-flight batch must be counted dropped", got)
	}
	close(mem.blocked)
}

// 7. Sensitive attributes never reach the exporter (Jaeger is unauthenticated
// on the LAN — freeze §3 R1): the filter must strip them at StartSpan/SetAttrs.
func TestSensitiveAttrsFiltered(t *testing.T) {
	resetForTest(t)
	mem := &memExporter{}
	proc, tp := newTestProvider(t, mem, 16, 16, time.Hour, 2*time.Second, 1)

	pctx, _ := tp.Tracer("test").Start(context.Background(), "session.auth")
	_, span := startTestSpan(tp.Tracer("test"), pctx, "session.auth",
		attribute.String("tx2.account", "alice"),
		attribute.String("tx2.pwd_digest", "deadbeef"),
		attribute.String("tx2.session.key", "sess-123"),
		attribute.String("tx2.char_name", " bigboss "),
		attribute.Int("tx2.req_id", 7),
		attribute.Int("tx2.eid", 42),
	)
	SetAttrs(span, attribute.String("tx2.password", "hunter2"))
	span.End()
	if err := proc.ForceFlush(context.Background()); err != nil {
		t.Fatalf("ForceFlush: %v", err)
	}
	if got := mem.count(); got != 1 {
		t.Fatalf("exported %d spans, want 1", got)
	}
	mem.mu.Lock()
	defer mem.mu.Unlock()
	for _, kv := range mem.spans[0].Attributes() {
		k := string(kv.Key)
		switch k {
		case "tx2.req_id", "tx2.eid":
			// expected survivors
		default:
			t.Fatalf("sensitive attribute %q leaked into span", k)
		}
	}
}

// 8. W3C traceparent: inject must emit the canonical format and extract must
// restore the trace so cross-process continuation stays on one trace.
func TestW3CTraceparentRoundTrip(t *testing.T) {
	resetForTest(t)
	_, tp := newTestProvider(t, &memExporter{}, 16, 16, time.Hour, 2*time.Second, 1)
	tr := tp.Tracer("test")

	pctx, parent := tr.Start(context.Background(), "parent")
	tpHeader := InjectW3C(pctx)
	parent.End()
	re := regexp.MustCompile(`^00-[0-9a-f]{32}-[0-9a-f]{16}-0[13]$`)
	if !re.MatchString(tpHeader) {
		t.Fatalf("traceparent %q does not match W3C format", tpHeader)
	}

	childCtx := ExtractW3C(tpHeader)
	_, child := tr.Start(childCtx, "child")
	childTrace := child.SpanContext().TraceID()
	parentTrace := parent.SpanContext().TraceID()
	child.End()
	if childTrace != parentTrace {
		t.Fatalf("child trace %v != parent trace %v", childTrace, parentTrace)
	}

	// garbage/empty traceparent: extraction yields no valid span context and
	// must not panic — the next span simply starts a new trace.
	badCtx := ExtractW3C("not-a-traceparent")
	if _, s := tr.Start(badCtx, "after_bad"); s.SpanContext().IsValid() && s.SpanContext().IsRemote() {
		t.Fatal("garbage traceparent must not yield a remote span context")
	}
	emptyCtx := ExtractW3C("")
	_, s2 := tr.Start(emptyCtx, "after_empty")
	s2.End()
}

// 9. env-driven enable path end to end (no network): endpoint + sampling=1
// must produce a recording tracer whose Shutdown flushes to the exporter.
func TestEnvEnabledFlushesOnShutdown(t *testing.T) {
	resetForTest(t)
	t.Setenv("TW2_OTEL_ENDPOINT", "127.0.0.1:4317")
	t.Setenv("TW2_OTEL_SAMPLING", "1")
	mem := &memExporter{}
	exporterFactory = func(context.Context, string) (sdktrace.SpanExporter, error) {
		return mem, nil
	}

	_, span := StartSpan(context.Background(), "game.stall_op", attribute.Int("tx2.mid", 0x83))
	if !span.IsRecording() {
		t.Fatal("span must record when endpoint is set")
	}
	SetAttrs(span, attribute.String("tx2.op", "buy"))
	span.End()
	if err := Shutdown(); err != nil {
		t.Fatalf("Shutdown: %v", err)
	}
	if got := mem.count(); got != 1 {
		t.Fatalf("exported %d spans after Shutdown, want 1", got)
	}
	if got := Dropped(); got != 0 {
		t.Fatalf("Dropped = %d, want 0", got)
	}
	// second Shutdown is idempotent
	if err := Shutdown(); err != nil {
		t.Fatalf("second Shutdown: %v", err)
	}
}

// 10. sampling env parsing: valid values pass through, everything else falls
// back to the 0.1 default.
func TestSamplingEnvParsing(t *testing.T) {
	cases := []struct {
		env  string
		want float64
	}{
		{"", 0.1},
		{"0.25", 0.25},
		{"1", 1},
		{"0", 0},
		{"abc", 0.1},
		{"5", 0.1},
		{"-1", 0.1},
	}
	for _, c := range cases {
		t.Setenv("TW2_OTEL_SAMPLING", c.env)
		if got := samplingRatio(defaultSamplingRatio); got != c.want {
			t.Fatalf("TW2_OTEL_SAMPLING=%q: ratio = %v, want %v", c.env, got, c.want)
		}
	}
}
