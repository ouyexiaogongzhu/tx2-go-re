#!/usr/bin/env bash
# thin stub (T10b sh→py): real impl is scripts/tx2ops.py incident. usage: scripts/incident.sh <t0> <t1> [outdir]
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TX2OPS_PROG="$0" exec python3 "$ROOT/scripts/tx2ops.py" incident "$@"
