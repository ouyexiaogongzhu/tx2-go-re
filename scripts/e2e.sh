#!/usr/bin/env bash
# e2e.sh — task-9 E2E runner.
#
#   1. builds bin/tx2seed + bin/tw2e2e (and the cluster set when sources moved)
#   2. stages static data (scripts/stage-data.sh, idempotent)
#   3. seeds the test account/character (bin/tx2seed)
#   4. boots the minimal cluster (bin/tw2cluster run --conf conf-test/cluster.ini)
#      when the supervisor + service binaries exist; otherwise falls back to
#      bin/tw2e2e -inprocess (server spun inside the driver)
#   5. runs bin/tw2e2e, tears everything down, exits nonzero on any FAIL
#
# Tolerates missing cluster binaries: clear error + in-process fallback.
set -uo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/.." && pwd)"
cd "$ROOT"

GO="${GO:-/home/vincent/go/bin/go}"
BIN="$ROOT/bin"
LOGROOT="$ROOT/logs"
TS="$(date +%Y%m%d-%H%M%S)"
E2E_LOGDIR="$LOGROOT/e2e-$TS"
mkdir -p "$BIN" "$LOGROOT"

fail() { echo "e2e: FATAL: $*" >&2; exit 1; }

# ---- 1. build ----------------------------------------------------------------
if [[ ! -x "$GO" ]]; then
  [[ -x "$BIN/tx2seed" && -x "$BIN/tw2e2e" ]] || fail "no go toolchain ($GO) and no prebuilt bin/tx2seed|bin/tw2e2e"
else
  (cd "$ROOT/src" && "$GO" build -o "$BIN/tx2seed" ./cmd/tx2seed) || fail "build tx2seed"
  (cd "$ROOT/src" && "$GO" build -o "$BIN/tw2e2e" ./cmd/tw2e2e)   || fail "build tw2e2e"
  # Rebuild the cluster set when the supervisor exists but predates the sources
  # (task-9 touch-ups live in internal/server + internal/protocol).
  if [[ -x "$BIN/tw2cluster" ]]; then
    newest_src=$(find "$ROOT/src" -name '*.go' -newer "$BIN/tw2cluster" -print -quit 2>/dev/null)
    if [[ -n "$newest_src" ]]; then
      echo "e2e: sources newer than bin/tw2cluster — rebuilding service set"
      (cd "$ROOT/src" && "$GO" build -o "$BIN/tw2dbmgr" ./cmd/tw2dbmgr \
        && "$GO" build -o "$BIN/tw2gate" ./cmd/tw2gate \
        && "$GO" build -o "$BIN/tw2map" ./cmd/tw2map \
        && "$GO" build -o "$BIN/tw2game" ./cmd/tw2game \
        && "$GO" build -o "$BIN/tw2chat" ./cmd/tw2chat \
        && "$GO" build -o "$BIN/tw2team" ./cmd/tw2team \
        && "$GO" build -o "$BIN/tw2cluster" ./cmd/tw2cluster) || echo "e2e: WARN service rebuild failed — using stale binaries"
    fi
  fi
fi

[[ -x "$BIN/tx2seed" ]] || fail "bin/tx2seed missing"
[[ -x "$BIN/tw2e2e" ]]   || fail "bin/tw2e2e missing"

# ---- 2. stage data -----------------------------------------------------------
bash "$ROOT/scripts/stage-data.sh" || echo "e2e: WARN stage-data reported missing inputs (tolerated)"

# ---- 3. seed -----------------------------------------------------------------
export TW2_ROOT="$ROOT"
# per-run DB so repeated e2e runs never collide on leftover characters
export TW2_DB_FILE="$ROOT/data/tw2-e2e-$TS.db"
rm -f "$TW2_DB_FILE"
"$BIN/tx2seed" -db "$TW2_DB_FILE" -schema "$ROOT/data/schema.sql" -q \
  || fail "tx2seed against $TW2_DB_FILE"
echo "e2e: seeded account/character into $TW2_DB_FILE"

# ---- 4+5. run ----------------------------------------------------------------
CLUSTER_OK=0
MODE="inprocess"

have_cluster() {
  [[ -x "$BIN/tw2cluster" && -x "$BIN/tw2dbmgr" && -x "$BIN/tw2gate" && -x "$BIN/tw2map" ]]
}

udp_listening() { # udp_listening <port> <login|base>
  local port=$1 mode=$2
  python3 - "$port" "$mode" <<'PY'
import socket, sys
port = int(sys.argv[1])
mode = sys.argv[2]
s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(0.6)
if mode == "login":
    # recovered FIXED 163B login frame: [0]=0xa1 [2:4]=0x9300 LE [4:8]=reqID
    # [0xa]=tail len [0xb..]=account\0md5hex [0x8b..]=salt16 [0x9b]=u16 1
    # [0x9f:0xa3]=seq u32 LE
    acct = b"probe"
    tail = acct + b"\x00" + b"a" * 32  # account \0 md5-hex digest
    pkt = bytearray(163)
    pkt[0] = 0xa1
    pkt[2] = 0x00
    pkt[3] = 0x93
    pkt[4:8] = (12345).to_bytes(4, "little")
    pkt[0x0a] = len(tail)
    pkt[0x0b:0x0b + len(tail)] = tail
    pkt[0x8b:0x9b] = bytes.fromhex("28421709430404007434844970703125")
    pkt[0x9b:0x9d] = (1).to_bytes(2, "little")
    pkt[0x9f:0xa3] = (1).to_bytes(4, "little")
    pkt = bytes(pkt)
else:
    # baseapp: kind=02 flags=00 + IE 0x01 (onAccountLogin) -> entity+charlist reply
    pkt = bytes([0x02, 0x00, 0x01, 0x00])
s.sendto(pkt, ("127.0.0.1", port))
try:
    s.recvfrom(2048)
    sys.exit(0)  # server answered -> listening
except socket.timeout:
    sys.exit(1)
PY
}

CLUSTER_PIDS=""
teardown() {
  if [[ -n "$CLUSTER_PIDS" ]]; then
    for pid in $CLUSTER_PIDS; do
      kill -TERM "$pid" 2>/dev/null || true
    done
    sleep 1
    for pid in $CLUSTER_PIDS; do
      kill -KILL "$pid" 2>/dev/null || true
    done
    # belt and braces: any stray children from this conf
    pkill -KILL -f "rea-work/tx2-go-re/bin/tw2" 2>/dev/null || true
  fi
}
trap teardown EXIT

if have_cluster; then
  MODE="cluster"
  echo "e2e: booting cluster (conf-test/cluster.ini)"
  # kill stragglers from previous runs so registry/db ports are free
  pkill -KILL -f "rea-work/tx2-go-re/bin/tw2" 2>/dev/null || true
  sleep 0.5
  # cluster mode serves the live DB (dbmgr 32220 -> data/tw2.db), not the
  # per-run tw2-e2e-$TS.db seeded above; tw2e2e selects SeedChar there, so
  # seed it too or the 0xc3 select denies no_char (p1-fixture-char.md §4)
  "$BIN/tx2seed" -db "$ROOT/data/tw2.db" -schema "$ROOT/data/schema.sql" -q \
    || echo "e2e: WARN live-db seed failed — expect entry_deny no_char"
  "$BIN/tw2cluster" run --conf "$ROOT/conf-test/cluster.ini" --ports "$ROOT/data/ports.xml" \
    > "$E2E_LOGDIR-cluster-supervisor.log" 2>&1 &
  SUP=$!
  CLUSTER_PIDS="$SUP"
  # wait for the gate UDP ports (up to 25s)
  up=0
  for i in $(seq 1 50); do
    if udp_listening 32200 login && udp_listening 32201 base; then up=1; break; fi
    sleep 0.5
  done
  if [[ "$up" != "1" ]]; then
    echo "e2e: WARN cluster ports 32200/32201 never came up — falling back to inprocess"
    echo "----- supervisor log -----"
    cat "$E2E_LOGDIR-cluster-supervisor.log" 2>/dev/null | head -30
    echo "--------------------------"
    MODE="inprocess"
    teardown
    CLUSTER_PIDS=""
  fi
else
  echo "e2e: cluster binaries absent (need bin/tw2cluster tw2dbmgr tw2gate tw2map) — using --inprocess"
fi

RC=0
if [[ "$MODE" == "cluster" ]]; then
  "$BIN/tw2e2e" -host 127.0.0.1 -login-port 32200 -base-port 32201 \
    -account e2euser -password e2epass -char SeedChar -newchar "E2EHero$TS" \
    -outdir "$E2E_LOGDIR" -timeout 25s || RC=$?
else
  # in-process: fresh DB per run so the seeded-state assertions are deterministic
  INDB="$E2E_LOGDIR/tw2.db"
  "$BIN/tx2seed" -db "$INDB" -schema "$ROOT/data/schema.sql" -q || RC=$?
  if [[ "$RC" == "0" ]]; then
    "$BIN/tw2e2e" -inprocess -login-port 32200 -base-port 32201 \
      -account e2euser -password e2epass -char SeedChar -newchar "E2EHero$TS" \
      -db "$INDB" -outdir "$E2E_LOGDIR" -timeout 25s || RC=$?
  fi
fi

teardown
CLUSTER_PIDS=""

echo "e2e: mode=$MODE logs=$E2E_LOGDIR rc=$RC"
exit "$RC"