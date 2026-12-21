#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
OUT="$(cd "$(dirname "$0")" && pwd)"
GO="${GO:-/home/vincent/go/bin/go}"
ORIG_PROBE="${ORIG_PROBE:-$ROOT/capture/orig-live-20261218/go_replay_acctv2.log}"

python3 "$ROOT/tools/frame_audit/probe_to_gate.py" "$ORIG_PROBE" \
  -o "$OUT/orig-gate-adapted.log" --window bookkeeping

mkdir -p "$OUT"
export FIX9C01_GATE_OUT="$OUT/go-bookkeeping-synthetic.log"
(cd "$ROOT/src" && TW2_ROOT="$ROOT" FIX9C01_GATE_OUT="$FIX9C01_GATE_OUT" \
  "$GO" test ./internal/server -run TestFix9c01BookkeepingGolden -count=1 -v >/dev/null)

(cd "$ROOT" && "$GO" build -o "$OUT/diffgate" ./tools/diffgate/cmd/diffgate)
set +e
"$OUT/diffgate" --orig "$OUT/orig-gate-adapted.log" --go "$FIX9C01_GATE_OUT" \
  --out "$OUT/diffgate-report.md"
DG_EC=$?
set -e

{
  echo "# fix9c01 diffgate summary"
  echo
  echo "- exit: $DG_EC (0=all OK, 1=diffs remain)"
  echo "- orig: \`orig-gate-adapted.log\` (probe bookkeeping 00ff..0080)"
  echo "- go: \`go-bookkeeping-synthetic.log\` (TestFix9c01BookkeepingGolden wire)"
  echo
  echo "## Expected remaining diffs (if exit 1)"
  echo
  echo "1. **Prefix alignment**: synthetic Go log starts at b801 burst (9c01/0006/…); ORIG adapter includes **00ff + auth 9801** — diffgate pairs from frame 0, so early slots show key/timing skew."
  echo "2. **9c01/9801 channel key**: session keys differ (ORIG \`84b106b1\` vs synthetic harness key) — payload shape matches, bytes 2–5 differ."
  echo "3. **Live gate.log (2026-12-21T15:34)**: 0082/0081 char rows still DIFF vs ORIG probe because DB rows are **G2P/ProbeChar/B86A** vs ORIG **T10/T11/X1** — fixed by \`charlistDetailRow\` + golden tests, not by re-slicing old gate.log."
  echo "4. **V4 fixed**: varlen **0xC0 pwd-token** no longer emits extra **9c01 ctr=4** (\`onB8Channel\` ack only on bare 0xC0)."
  echo
  if [[ -f "$OUT/diffgate-report.md" ]]; then
    echo "## diffgate detail"
    echo
    grep -E '^###|^\- \*\*|MISSING|OK \*\*' "$OUT/diffgate-report.md" | head -40 || true
  fi
} >"$OUT/summary.md"

echo "diffgate exit=$DG_EC -> $OUT/diffgate-report.md + $OUT/summary.md"