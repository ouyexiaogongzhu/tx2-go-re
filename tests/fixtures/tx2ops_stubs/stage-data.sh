#!/usr/bin/env bash
# thin stub (T10b sh→py): real impl is scripts/tx2ops.py stage. usage: scripts/stage-data.sh
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TX2OPS_PROG="$0" exec python3 "$ROOT/scripts/tx2ops.py" stage "$@"
