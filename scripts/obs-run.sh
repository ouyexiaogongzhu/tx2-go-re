#!/usr/bin/env bash
# usage: scripts/obs-run.sh <run-id>
#
# 一鍵帶齊 L1 framelog / L2 facts / L5 OTel env 啟動 cluster——env 靠手抄易漏項。
# 產物：run/framelog-<id>.log run/facts-<id>.jsonl run/facts-ent-<id>.jsonl
#       run/cluster-manual-<id>.log run/<id>.pid
set -euo pipefail

if [ "$#" -ne 1 ]; then
    echo "usage: scripts/obs-run.sh <run-id>" >&2
    exit 2
fi

cd "$(dirname "$0")/.."
run_id="$1"
mkdir -p run

if [ -e "run/${run_id}.pid" ] || [ -e "run/tw2cluster.lock" ]; then
    echo "error: run/${run_id}.pid 或 run/tw2cluster.lock 已存在，先確認舊 run 已停再啟" >&2
    exit 1
fi

# M1: 副行程 pid 殘留 — 經腳本外啟動的 cluster 不會留 tw2cluster.lock/<run_id>.pid，
# 故 game/chat/dbmgr/gate pid 若指向活行程 equally 拒絕雙開。
for f in run/game.pid run/chat.pid run/dbmgr.pid run/gate.pid; do
    if [ -e "$f" ]; then
        p="$(cat "$f" 2>/dev/null)"
        if [ -n "$p" ] && kill -0 "$p" 2>/dev/null; then
            echo "error: $f 指向活行程 pid=$p（cluster 可能經腳本外啟動），拒絕雙開" >&2
            exit 1
        fi
    fi
done

export TW2_RUN_ID="$run_id"
export TW2_FRAMELOG=1
export TW2_FRAMELOG_FILE="run/framelog-${run_id}.log"
export TW2_FRAMELOG_ECHO=1
export TW2_FACTS_FILE="run/facts-${run_id}.jsonl"
export TW2_FACTS_B_FILE="run/facts-ent-${run_id}.jsonl"
export TW2_OTEL_ENDPOINT=127.0.0.1:4317
export TW2_OTEL_SAMPLING=1
export TW2_BLACKBOX=1
export TW2_BLACKBOX_DIR="run/blackbox-${run_id}"

nohup ./bin/tw2cluster run --conf conf-test/cluster.ini > "run/cluster-manual-${run_id}.log" 2>&1 &
echo $! > "run/${run_id}.pid"
echo "started run-id=${run_id} pid=$(cat "run/${run_id}.pid") log=run/cluster-manual-${run_id}.log"
echo "verify: python3 tools/parity_gate.py --run ${run_id} && python3 tools/p1_mainline.py --run ${run_id}"
