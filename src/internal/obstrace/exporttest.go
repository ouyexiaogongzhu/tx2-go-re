package obstrace

import (
	"context"
	"sync"

	sdktrace "go.opentelemetry.io/otel/sdk/trace"
)

// ExporterForTest installs f as the exporter factory and resets the lazy
// init, so span call-site tests in other packages (server, remotedb) can
// capture spans without a collector — the exported twin of the unexported
// exporterFactory seam. Production code never calls it.
func ExporterForTest(f func(context.Context, string) (sdktrace.SpanExporter, error)) {
	initOnce = sync.Once{}
	core = nil
	exporterFactory = f
}
