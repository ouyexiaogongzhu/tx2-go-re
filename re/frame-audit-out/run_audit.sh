#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
OUT="$ROOT/re/frame-audit-out"
DIFFGATE_SRC="${DIFFGATE_SRC:-/home/vincent/rea-work/wt-diffgate}"
ORIG_PROBE="${ORIG_PROBE:-$DIFFGATE_SRC/capture/orig-live-20261218/go_replay_acctv2.log}"
GO_GATE="${GO_GATE:-/home/vincent/rea-work/tx2-go-re/log/gate.log}"

python3 "$ROOT/tools/frame_audit/probe_to_gate.py" "$ORIG_PROBE" \
  -o "$OUT/orig-gate-adapted.log" --window bookkeeping
python3 "$ROOT/tools/frame_audit/slice_gate_session.py" "$GO_GATE" \
  -o "$OUT/go-gate-slice.log" --account v --after-ts 2026-12-21T15:34:00
( cd "$DIFFGATE_SRC" && /home/vincent/go/bin/go build -o "$OUT/diffgate" ./tools/diffgate/cmd/diffgate )
"$OUT/diffgate" --orig "$OUT/orig-gate-adapted.log" --go "$OUT/go-gate-slice.log" \
  --out "$OUT/diffgate-raw.md" || true
python3 "$ROOT/tools/frame_audit/enrich_report.py" \
  --orig-gate "$OUT/orig-gate-adapted.log" \
  --go-gate "$OUT/go-gate-slice.log" \
  --diffgate-report "$OUT/diffgate-raw.md" \
  --out-report "$OUT/report.md" \
  --out-verdict "$OUT/verdict.md"
echo "OK: $OUT/report.md $OUT/verdict.md"