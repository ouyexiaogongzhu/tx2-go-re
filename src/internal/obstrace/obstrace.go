// Package obstrace is the minimal OpenTelemetry tracing bootstrap for tx2
// services (OBS-L5, reports/obs-v3.2/PLAN.md): OTel Go SDK → OTLP/gRPC → the
// local Jaeger. Rules it must keep (freeze/PLAN):
//   - TW2_OTEL_ENDPOINT unset → true no-op: no provider, no goroutine, no dial.
//   - Init failure → no-op tracer + stderr log, never a panic; Jaeger being
//     down must never block the business (Jaeger 不可用不阻塞業務).
//   - Root spans sampled parent-based + ratio (default 0.1, TW2_OTEL_SAMPLING);
//     no full sampling.
//   - Bounded async queue with observable drop count; bounded shutdown so a
//     wedged collector cannot stall process exit.
//   - Sensitive attribute keys never reach the exporter: the 235 Jaeger is
//     unauthenticated and LAN-exposed (freeze §3 R1), so any such attribute
//     would be a leak.
//
// Env (only env — no config files): TW2_TRACE_FILE (local JSONL span sink
// path; "1"/"true" → run/spans-<service>.jsonl — the sink that replaced the
// stopped Jaeger, lanes #16 2026-12-30; file sink wins over OTLP and samples
// fully by default), TW2_OTEL_ENDPOINT (OTLP/gRPC host:port,
// e.g. 127.0.0.1:4317), TW2_OTEL_SAMPLING (ratio 0..1, sink default:
// 1.0 file / 0.1 OTLP), TW2_OTEL_SERVICE (service.name override; default
// "tx2-"+argv0 basename). Both sink envs unset → true no-op.
package obstrace

import (
	"context"
	"encoding/json"
	"fmt"
	"log"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"sync"
	"sync/atomic"
	"time"

	"go.opentelemetry.io/otel/attribute"
	"go.opentelemetry.io/otel/codes"
	"go.opentelemetry.io/otel/exporters/otlp/otlptrace/otlptracegrpc"
	"go.opentelemetry.io/otel/propagation"
	sdktrace "go.opentelemetry.io/otel/sdk/trace"
	"go.opentelemetry.io/otel/sdk/resource"
	"go.opentelemetry.io/otel/trace"
	"go.opentelemetry.io/otel/trace/noop"
)

const (
	defaultSamplingRatio = 0.1
	defaultQueueSize     = 2048
	defaultBatchSize     = 512
	defaultBatchTTL      = 2 * time.Second
	defaultExportTTL     = 5 * time.Second
	shutdownBound        = 5 * time.Second
)

type providerCore struct {
	tp     *sdktrace.TracerProvider
	proc   *queueProcessor
	tracer trace.Tracer
}

var (
	initOnce sync.Once
	mu       sync.Mutex
	core     *providerCore
	noopTr   = noop.NewTracerProvider().Tracer("tx2/obstrace")
)

// exporterFactory is a test seam: unit tests swap in an in-memory exporter so
// no test ever dials OTLP.
var exporterFactory = defaultExporterFactory

func defaultExporterFactory(_ context.Context, endpoint string) (sdktrace.SpanExporter, error) {
	// Plaintext gRPC: the 235 Jaeger all-in-one exposes OTLP without TLS
	// (freeze §3); traffic stays on the local/LAN segment by design.
	return otlptracegrpc.New(context.Background(),
		otlptracegrpc.WithEndpoint(stripScheme(endpoint)),
		otlptracegrpc.WithInsecure())
}

func initCore() {
	// Sink selection: TW2_TRACE_FILE (local JSONL) wins over TW2_OTEL_ENDPOINT
	// (OTLP/gRPC); neither set → tracing off, zero side effects.
	file, defSamp, sinkDesc := "", defaultSamplingRatio, ""
	if v := strings.TrimSpace(os.Getenv("TW2_TRACE_FILE")); v != "" {
		file = v
		if file == "1" || file == "true" || file == "yes" {
			file = filepath.Join("run", "spans-"+serviceName()+".jsonl")
		}
		defSamp = 1.0 // local debug sink: full sampling unless overridden
		sinkDesc = "file=" + file
	} else {
		endpoint := stripScheme(os.Getenv("TW2_OTEL_ENDPOINT"))
		if endpoint == "" {
			return // tracing off — zero side effects
		}
		sinkDesc = "endpoint=" + endpoint
	}
	exp, err := newExporter(context.Background(), file)
	if err != nil {
		log.Printf("obstrace: init failed sink=%s: %v — tracing disabled (no-op)", sinkDesc, err)
		return
	}
	proc := newQueueProcessor(exp, defaultQueueSize, defaultBatchSize, defaultBatchTTL, defaultExportTTL)
	res, _ := resource.Merge(resource.Default(), resource.NewSchemaless(
		attribute.String("service.name", serviceName()),
		attribute.String("service.instance.id", instanceID()),
	))
	tp := sdktrace.NewTracerProvider(
		sdktrace.WithResource(res),
		sdktrace.WithSampler(sdktrace.ParentBased(sdktrace.TraceIDRatioBased(samplingRatio(defSamp)))),
		sdktrace.WithSpanProcessor(proc),
	)
	mu.Lock()
	core = &providerCore{tp: tp, proc: proc, tracer: tp.Tracer("tx2/obstrace")}
	mu.Unlock()
	log.Printf("obstrace: tracing enabled sink=%s sampling=%v service=%s", sinkDesc, samplingRatio(defSamp), serviceName())
}

// newExporter picks the span sink: the local JSONL file when path is
// non-empty, else the OTLP exporter factory (test seam). Never dials when a
// file sink is selected.
func newExporter(ctx context.Context, file string) (sdktrace.SpanExporter, error) {
	if file != "" {
		return newFileExporter(file)
	}
	endpoint := stripScheme(os.Getenv("TW2_OTEL_ENDPOINT"))
	return exporterFactory(ctx, endpoint)
}

func tracer() trace.Tracer {
	initOnce.Do(initCore)
	mu.Lock()
	c := core
	mu.Unlock()
	if c == nil {
		return noopTr
	}
	return c.tracer
}

// StartSpan starts a span on the process tracer; a non-recording no-op span
// when tracing is off. Attributes pass the sensitive-key denylist first.
func StartSpan(ctx context.Context, name string, attrs ...attribute.KeyValue) (context.Context, trace.Span) {
	return tracer().Start(ctx, name, trace.WithAttributes(filterAttrs(attrs)...))
}

// SetAttrs adds filtered attributes to a running span.
func SetAttrs(span trace.Span, attrs ...attribute.KeyValue) {
	span.SetAttributes(filterAttrs(attrs)...)
}

// Shutdown flushes and stops tracing, bounded by shutdownBound so a wedged
// collector cannot block process exit. No-op (nil) when tracing never started.
func Shutdown() error {
	initOnce.Do(initCore)
	mu.Lock()
	c := core
	core = nil
	mu.Unlock()
	if c == nil {
		return nil
	}
	ctx, cancel := context.WithTimeout(context.Background(), shutdownBound)
	defer cancel()
	err := c.tp.Shutdown(ctx)
	log.Printf("obstrace: shutdown exported=%d dropped=%d err=%v",
		c.proc.exportedCount(), c.proc.droppedCount(), err)
	return err
}

// Dropped returns the cumulative count of spans lost (queue overflow, export
// failure, shutdown give-up) — the observable loss signal for ops.
func Dropped() uint64 {
	mu.Lock()
	c := core
	mu.Unlock()
	if c == nil {
		return 0
	}
	return c.proc.droppedCount()
}

// samplingRatio resolves TW2_OTEL_SAMPLING over the sink-specific default
// (1.0 for the local file sink, 0.1 for OTLP — see initCore).
func samplingRatio(def float64) float64 {
	s := strings.TrimSpace(os.Getenv("TW2_OTEL_SAMPLING"))
	if s == "" {
		return def
	}
	r, err := strconv.ParseFloat(s, 64)
	if err != nil || r < 0 || r > 1 {
		log.Printf("obstrace: TW2_OTEL_SAMPLING=%q invalid, using %v", s, def)
		return def
	}
	return r
}

func serviceName() string {
	if s := strings.TrimSpace(os.Getenv("TW2_OTEL_SERVICE")); s != "" {
		return s
	}
	return "tx2-" + strings.TrimSuffix(filepath.Base(os.Args[0]), ".exe")
}

func instanceID() string {
	host, _ := os.Hostname()
	return fmt.Sprintf("%s:%d", host, os.Getpid())
}

// stripScheme tolerates "http://host:port" values: otlptracegrpc wants bare
// host:port and would silently mis-parse a scheme.
func stripScheme(ep string) string {
	ep = strings.TrimSpace(ep)
	// https:// first: longer prefix, and TrimPrefix strips only one exact one.
	ep = strings.TrimPrefix(ep, "https://")
	ep = strings.TrimPrefix(ep, "http://")
	return strings.TrimSuffix(ep, "/")
}

// Jaeger on 235 is unauthenticated and LAN-exposed (freeze §3 R1); any
// attribute key containing one of these substrings is treated as a leak risk
// and stripped before it reaches the exporter. Callers only ever add ids and
// opcodes, so the denylist never bites on legitimate attrs.
var sensitiveKeyParts = []string{
	"account", "password", "pwd", "digest", "secret", "token",
	"session", "name", "sql", "packet", "body", "key",
}

func filterAttrs(attrs []attribute.KeyValue) []attribute.KeyValue {
	out := make([]attribute.KeyValue, 0, len(attrs))
	for _, kv := range attrs {
		lk := strings.ToLower(string(kv.Key))
		skip := false
		for _, p := range sensitiveKeyParts {
			if strings.Contains(lk, p) {
				skip = true
				break
			}
		}
		if !skip {
			out = append(out, kv)
		}
	}
	return out
}

// InjectW3C renders ctx's span as a W3C traceparent header value ("" when the
// context carries no valid span context). Kept for future cross-service
// attach: today's wire frames have no header slot to carry it (see
// docs/fix-log-20261226-obs-l5.md), so propagation stays local for now.
func InjectW3C(ctx context.Context) string {
	mc := propagation.MapCarrier{}
	propagation.TraceContext{}.Inject(ctx, mc)
	return mc.Get("traceparent")
}

// ExtractW3C parses a W3C traceparent header value back into a context;
// garbage input yields a context with no remote span (next span roots a new
// trace) rather than an error.
func ExtractW3C(tp string) context.Context {
	mc := propagation.MapCarrier{"traceparent": tp}
	return propagation.TraceContext{}.Extract(context.Background(), mc)
}

// queueProcessor is the bounded asynchronous batch processor (PLAN §OBS-L5:
// 非同步批次、有界佇列). The stock BatchSpanProcessor tracks queue drops in an
// unexported field, so this small processor keeps the drop counter observable
// and testable instead.
type queueProcessor struct {
	queue    chan sdktrace.ReadOnlySpan
	exp      sdktrace.SpanExporter
	batchCap int
	batchTTL time.Duration
	expTTL   time.Duration

	stopOnce sync.Once
	stop     chan struct{}
	done     chan struct{}
	flushReq chan chan struct{}

	stopped  atomic.Bool
	inFlight atomic.Int64
	dropped  atomic.Uint64
	exported atomic.Uint64
}

func newQueueProcessor(exp sdktrace.SpanExporter, queueSize, batchSize int, batchTTL, exportTTL time.Duration) *queueProcessor {
	p := &queueProcessor{
		queue:    make(chan sdktrace.ReadOnlySpan, queueSize),
		exp:      exp,
		batchCap: batchSize,
		batchTTL: batchTTL,
		expTTL:   exportTTL,
		stop:     make(chan struct{}),
		done:     make(chan struct{}),
		flushReq: make(chan chan struct{}, 1),
	}
	go p.work()
	return p
}

func (p *queueProcessor) OnStart(context.Context, sdktrace.ReadWriteSpan) {}

func (p *queueProcessor) OnEnd(s sdktrace.ReadOnlySpan) {
	if p.stopped.Load() {
		p.dropped.Add(1)
		return
	}
	select {
	case p.queue <- s:
	default:
		p.dropped.Add(1) // queue full — counted, never blocked
	}
}

func (p *queueProcessor) work() {
	defer close(p.done)
	batch := make([]sdktrace.ReadOnlySpan, 0, p.batchCap)
	ticker := time.NewTicker(p.batchTTL)
	defer ticker.Stop()
	for {
		select {
		case s := <-p.queue:
			batch = append(batch, s)
			if len(batch) >= p.batchCap {
				p.export(&batch)
			}
		case <-ticker.C:
			p.export(&batch)
		case reply := <-p.flushReq:
			p.drain(&batch)
			p.export(&batch)
			close(reply)
		case <-p.stop:
			p.drain(&batch)
			p.export(&batch)
			return
		}
	}
}

func (p *queueProcessor) drain(batch *[]sdktrace.ReadOnlySpan) {
	for {
		select {
		case s := <-p.queue:
			*batch = append(*batch, s)
		default:
			return
		}
	}
}

func (p *queueProcessor) export(batch *[]sdktrace.ReadOnlySpan) {
	if len(*batch) == 0 {
		return
	}
	ctx, cancel := context.WithTimeout(context.Background(), p.expTTL)
	p.inFlight.Add(int64(len(*batch)))
	err := p.exp.ExportSpans(ctx, *batch)
	p.inFlight.Add(-int64(len(*batch)))
	cancel()
	if err != nil {
		p.dropped.Add(uint64(len(*batch)))
		log.Printf("obstrace: export %d spans failed: %v", len(*batch), err)
	} else {
		p.exported.Add(uint64(len(*batch)))
	}
	*batch = (*batch)[:0]
}

func (p *queueProcessor) ForceFlush(ctx context.Context) error {
	reply := make(chan struct{})
	select {
	case p.flushReq <- reply:
	case <-ctx.Done():
		return ctx.Err()
	}
	select {
	case <-reply:
		return nil
	case <-ctx.Done():
		return ctx.Err()
	}
}

func (p *queueProcessor) Shutdown(ctx context.Context) error {
	p.stopped.Store(true)
	p.stopOnce.Do(func() { close(p.stop) })
	select {
	case <-p.done:
	case <-ctx.Done():
		// bounded: unflushed queue entries and the stuck in-flight batch are
		// lost — count them dropped and give up.
		p.dropped.Add(uint64(len(p.queue)) + uint64(p.inFlight.Load()))
		return ctx.Err()
	}
	err := p.exp.Shutdown(ctx)
	log.Printf("obstrace: processor stopped exported=%d dropped=%d", p.exported.Load(), p.dropped.Load())
	return err
}

func (p *queueProcessor) droppedCount() uint64  { return p.dropped.Load() }
func (p *queueProcessor) exportedCount() uint64 { return p.exported.Load() }

// ---------------------------------------------------------------------------
// local JSONL file sink (lanes #16 2026-12-30): the Jaeger container is
// stopped and stays stopped, so TW2_TRACE_FILE replaces OTLP as the span
// sink — one JSON object per line, greppable by scripts/obs-triage.sh.
// Attributes are already denylist-filtered at StartSpan; the exporter adds
// none. Batches flush on ExportSpans (bounded queueProcessor cadence), so a
// crash loses at most one in-flight batch, same loss shape as OTLP.
// ---------------------------------------------------------------------------

type fileExporter struct {
	mu sync.Mutex
	f  *os.File
}

func newFileExporter(path string) (*fileExporter, error) {
	if err := os.MkdirAll(filepath.Dir(path), 0o755); err != nil {
		return nil, err
	}
	f, err := os.OpenFile(path, os.O_CREATE|os.O_WRONLY|os.O_APPEND, 0o644)
	if err != nil {
		return nil, err
	}
	return &fileExporter{f: f}, nil
}

func (e *fileExporter) ExportSpans(_ context.Context, spans []sdktrace.ReadOnlySpan) error {
	if len(spans) == 0 {
		return nil
	}
	lines := make([][]byte, 0, len(spans))
	for _, s := range spans {
		b, err := json.Marshal(spanLine(s))
		if err != nil { // one bad span must not sink the batch
			continue
		}
		lines = append(lines, append(b, '\n'))
	}
	e.mu.Lock()
	defer e.mu.Unlock()
	for _, l := range lines {
		if _, err := e.f.Write(l); err != nil {
			return err
		}
	}
	return nil
}

func (e *fileExporter) Shutdown(context.Context) error {
	e.mu.Lock()
	defer e.mu.Unlock()
	return e.f.Close()
}

// spanLine renders one ReadOnlySpan as a JSONL-friendly map. Keys follow the
// facts/framelog conventions so triage greps stay uniform.
func spanLine(s sdktrace.ReadOnlySpan) map[string]any {
	sc := s.SpanContext()
	status, statusMsg := "unset", ""
	if st := s.Status(); st.Code == codes.Error {
		status, statusMsg = "error", st.Description
	} else if st.Code == codes.Ok {
		status = "ok"
	}
	attrs := map[string]any{}
	for _, kv := range s.Attributes() {
		attrs[string(kv.Key)] = attrValue(kv.Value)
	}
	if s.Resource() != nil { // resource attrs flatten into the same map
		for _, kv := range s.Resource().Attributes() {
			if _, dup := attrs[string(kv.Key)]; !dup {
				attrs[string(kv.Key)] = attrValue(kv.Value)
			}
		}
	}
	line := map[string]any{
		"ts":       s.StartTime().UTC().Format(time.RFC3339Nano),
		"end":      s.EndTime().UTC().Format(time.RFC3339Nano),
		"dur_ms":   float64(s.EndTime().Sub(s.StartTime()).Microseconds()) / 1000.0,
		"name":     s.Name(),
		"trace_id": sc.TraceID().String(),
		"span_id":  sc.SpanID().String(),
		"status":   status,
		"attrs":    attrs,
	}
	if p := s.Parent().SpanID(); p.IsValid() {
		line["parent"] = p.String()
	}
	if statusMsg != "" {
		line["status_msg"] = statusMsg
	}
	return line
}

// attrValue lowers an attribute.Value to a JSON-encodable scalar; slice kinds
// fall back to AsString's canonical text form.
func attrValue(v attribute.Value) any {
	switch v.Type() {
	case attribute.BOOL:
		return v.AsBool()
	case attribute.INT64:
		return v.AsInt64()
	case attribute.FLOAT64:
		return v.AsFloat64()
	case attribute.STRING:
		return v.AsString()
	default:
		return v.AsString()
	}
}
