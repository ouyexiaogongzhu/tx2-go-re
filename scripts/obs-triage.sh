#!/usr/bin/env bash
# obs-triage.sh <run-id> <keyword> — 把一個 run 的四個日誌源中含 keyword 的行彙成一頁證據 pack
# why: 人工翻 log 拼證據太慢；pack 一次給齊 L2/L1/cluster 匹配行＋後續查詢入口
set -euo pipefail

if [[ $# -ne 2 ]]; then
  echo "usage: $0 <run-id> <keyword>" >&2
  exit 1
fi
RUN_ID="$1"
KEYWORD="$2"

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
RUN_DIR="$ROOT/run"
SAFE_KW="$(printf '%s' "$KEYWORD" | sed 's/[^A-Za-z0-9]/_/g')"
OUT="$ROOT/reports/obs-v3.2/packs/${RUN_ID}-${SAFE_KW}.md"
MAX_LINES=40

mkdir -p "$(dirname "$OUT")"

dump_facts() { # <path> <label> — facts 可全量，不截斷
  local path="$1" label="$2"
  echo "### ${label}"
  if [[ -f "$path" ]]; then
    grep -F -- "$KEYWORD" "$path" || true
  else
    echo "（檔案不存在：run/$(basename "$path")）"
  fi
  echo
}

dump_capped() { # <path> <label> — 最多 MAX_LINES 行
  local path="$1" label="$2" total
  echo "### ${label}"
  if [[ -f "$path" ]]; then
    total="$(grep -cF -- "$KEYWORD" "$path" || true)"
    grep -F -- "$KEYWORD" "$path" | head -n "$MAX_LINES" || true
    if (( total > MAX_LINES )); then
      echo "（截斷：共 ${total} 行匹配，僅列前 ${MAX_LINES} 行）"
    fi
  else
    echo "（檔案不存在：run/$(basename "$path")）"
  fi
  echo
}

{
  echo "# OBS triage pack：run=${RUN_ID} keyword=${KEYWORD}"
  echo
  echo "產生時間：$(date -u '+%Y-%m-%dT%H:%M:%SZ')"
  echo
  echo "## L2 facts 匹配行"
  dump_facts "$RUN_DIR/facts-${RUN_ID}.jsonl" "facts-${RUN_ID}.jsonl"
  dump_facts "$RUN_DIR/facts-ent-${RUN_ID}.jsonl" "facts-ent-${RUN_ID}.jsonl"
  echo "## L1 framelog 匹配行"
  dump_capped "$RUN_DIR/framelog-${RUN_ID}.log" "framelog-${RUN_ID}.log"
  echo "## cluster log 匹配行"
  dump_capped "$RUN_DIR/cluster-manual-${RUN_ID}.log" "cluster-manual-${RUN_ID}.log"
  echo "## 後續查詢"
  echo "- Jaeger：http://127.0.0.1:16686/trace?service=tx2-tw2gate"
  echo "- L3：python3 tools/obs_diag.py --run-id ${RUN_ID} run/test-${RUN_ID}.json（go test -json 輸出檔）"
} > "$OUT"

echo "pack: $OUT"
