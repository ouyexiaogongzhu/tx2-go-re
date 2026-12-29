#!/usr/bin/env bash
# incident.sh — one-shot incident bundle for a tx2-go-re / tw2 crash.
#
#   scripts/incident.sh <t0> <t1> [outdir]
#
#   t0, t1   ISO-8601 UTC window, e.g. 2026-12-25T22:53:37 2026-12-25T22:54:08
#            (the `2026/12/25 22:53:37` form is accepted too)
#   outdir   default: <repo>/run/incident-<t0 compact>
#
# Bundle contents
#   log-window.txt     every log line whose timestamp is in [t0, t1]
#   frames.tsv         frames extracted from that window: ts dir op len label hex
#   frames-stats.txt   ops / len / 9c-ack sequence statistics
#   session-diff.txt   session_diff.py text report vs golden frames.json
#   session-diff.json  same, machine readable
#   crash-*.dmp        newest /tmp/crash-*.dmp (if any) copied verbatim
#   crashdump.txt      crashdump.py report on that dump (if a dump + exe exist)
#   env.txt            git sha/branch, conf files, bin md5s, tw2 exe md5, host
#   manifest.txt       what is in the bundle (sizes + sha256) + one-line verdict
#
# Env overrides: INCIDENT_REPO, INCIDENT_LOG, INCIDENT_GOLDEN, TW2_EXE,
#                INCIDENT_DMP_GLOB, PY
set -euo pipefail

REPO="${INCIDENT_REPO:-$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)}"
PY="${PY:-python3}"

if [ "$#" -lt 2 ]; then
  echo "usage: scripts/incident.sh <t0> <t1> [outdir]" >&2
  echo "  e.g. scripts/incident.sh 2026-12-25T22:53:37 2026-12-25T22:54:08" >&2
  exit 2
fi
T0="$1"; T1="$2"
SLUG="$(printf '%s' "$T0" | tr -d ':[-]')"
OUT="${3:-$REPO/run/incident-$SLUG}"
mkdir -p "$OUT"
OUT="$(cd "$OUT" && pwd)"

# run/ is untracked, so a git worktree has no run/ of its own: fall back to the
# checked-out tree's sibling if needed.
LOG="${INCIDENT_LOG:-}"
if [ -z "$LOG" ]; then
  for c in "$REPO/run/cluster-manual-w3.log" \
           "$(dirname "$REPO")/tx2-go-re/run/cluster-manual-w3.log"; do
    [ -f "$c" ] && { LOG="$c"; break; }
  done
fi
GOLDEN="${INCIDENT_GOLDEN:-}"
if [ -z "$GOLDEN" ]; then
  for c in "$REPO/capture/golden-session-1222/analysis/frames.json" \
           "$(dirname "$REPO")/tx2-go-re/capture/golden-session-1222/analysis/frames.json"; do
    [ -f "$c" ] && { GOLDEN="$c"; break; }
  done
fi
TW2_EXE="${TW2_EXE:-/tmp/tw2-vm.exe}"
DMP_GLOB="${INCIDENT_DMP_GLOB:-/tmp/crash-*.dmp}"

echo "[incident] repo=$REPO"
echo "[incident] window=$T0 .. $T1  out=$OUT"
echo "[incident] log=${LOG:-<none>}"

# ---------------------------------------------------------------- 1. log window
if [ -n "$LOG" ] && [ -f "$LOG" ]; then
  "$PY" - "$LOG" "$T0" "$T1" "$OUT/log-window.txt" <<'PYEOF'
import re, sys
log, t0, t1, out = sys.argv[1:5]
from datetime import datetime, timezone
def ep(s):
    s = s.strip().replace("/", "-")
    if s.endswith("Z"): s = s[:-1] + "+00:00"
    d = datetime.fromisoformat(s)
    if d.tzinfo is None: d = d.replace(tzinfo=timezone.utc)
    return d.timestamp()
a, b = ep(t0), ep(t1)
ts1 = re.compile(r"^\[[^\]]+\] (\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d(?:\.\d+)?)")
ts2 = re.compile(r"^\[[^\]]+\] (?:\[[^\]]+\] )?(\d{4}/\d\d/\d\d \d\d:\d\d:\d\d(?:\.\d+)?)")
n = kept = 0
with open(log, encoding="utf-8", errors="replace") as fi, open(out, "w") as fo:
    for line in fi:
        n += 1
        m = ts1.match(line) or ts2.match(line)
        if not m:
            continue
        try:
            t = ep(m.group(1))
        except ValueError:
            continue
        if a <= t <= b:
            fo.write(line)
            kept += 1
print("log-window: %d/%d lines in [%s, %s] -> %s" % (kept, n, t0, t1, out))
PYEOF
else
  echo "[incident] WARN no log found; skipping log-window.txt" >&2
  : > "$OUT/log-window.txt"
fi

# ---------------------------------------------------------------- 2. frames + diff
SD="$REPO/tools/frame_audit/session_diff.py"
if [ -f "$SD" ] && [ -n "$LOG" ] && [ -f "$LOG" ]; then
  GARGS=()
  [ -f "$GOLDEN" ] && GARGS=(--golden "$GOLDEN")
  "$PY" "$SD" --log "$LOG" --since "$T0" --until "$T1" "${GARGS[@]}" \
        --show 20 --frames-out "$OUT/frames.tsv" > "$OUT/session-diff.txt"
  "$PY" "$SD" --log "$LOG" --since "$T0" --until "$T1" "${GARGS[@]}" \
        --json > "$OUT/session-diff.json"
  head -6 "$OUT/session-diff.txt"
else
  echo "[incident] WARN session_diff.py or log missing; skipping frame diff" >&2
fi

# ---------------------------------------------------------------- 3. frame stats
if [ -s "$OUT/frames.tsv" ]; then
  "$PY" - "$OUT/frames.tsv" "$OUT/frames-stats.txt" <<'PYEOF'
import sys, collections
src, dst = sys.argv[1], sys.argv[2]
rows = []
with open(src) as fh:
    hdr = fh.readline()
    for line in fh:
        p = line.rstrip("\n").split("\t")
        if len(p) < 6:
            continue
        rows.append(dict(ts=p[0], dir=p[1], op=p[2], len=int(p[3]), label=p[4], hex=p[5]))
out = []
out.append("frames=%d up=%d down=%d bytes=%d" % (
    len(rows), sum(1 for r in rows if r["dir"] == "up"),
    sum(1 for r in rows if r["dir"] == "down"), sum(r["len"] for r in rows)))
if rows:
    out.append("window=%s .. %s" % (rows[0]["ts"], rows[-1]["ts"]))
out.append("")
out.append("== OP histogram (dir op len -> n) ==")
c = collections.Counter((r["dir"], r["op"], r["len"]) for r in rows)
for k, v in c.most_common(30):
    out.append("OP    %-4s %-8s %4dB  x%d" % (k[0], k[1], k[2], v))
out.append("")
out.append("== LEN histogram ==")
cl = collections.Counter(r["len"] for r in rows)
for k, v in cl.most_common(20):
    out.append("LEN   %5dB x%d" % (k, v))
out.append("")
out.append("== 9c.ack sequence (pkt[6] counter of 15B 9c frames, dir=down) ==")
seqs = [int(r["hex"][12:14], 16) for r in rows if r["op"] == "9c.ack" and r["dir"] == "down"]
if seqs:
    gaps = [(a, b) for a, b in zip(seqs, seqs[1:]) if (b - a) % 256 != 1]
    out.append("ACK   n=%d first=%d last=%d gaps=%d %s" % (len(seqs), seqs[0], seqs[-1], len(gaps), gaps[:8]))
else:
    out.append("ACK   n=0")
out.append("")
out.append("== b8.c0 (0xC0 token upload) and the 15B ack that must follow ==")
n_c0 = n_paired = 0
for i, r in enumerate(rows):
    if r["dir"] == "up" and r["op"] == "b8.c0":
        n_c0 += 1
        nxt = rows[i + 1] if i + 1 < len(rows) else None
        if nxt and nxt["dir"] == "down" and nxt["op"] == "9c.ack" and nxt["len"] == 15:
            n_paired += 1
out.append("C0    uploads=%d followed_by_15B_ack=%d missing_ack=%d" % (n_c0, n_paired, n_c0 - n_paired))
with open(dst, "w") as fh:
    fh.write("\n".join(out) + "\n")
print("frames-stats: %d frames -> %s" % (len(rows), dst))
PYEOF
fi

# ---------------------------------------------------------------- 4. crash dump
shopt -s nullglob
DMPS=( $DMP_GLOB )
shopt -u nullglob
if [ "${#DMPS[@]}" -gt 0 ]; then
  LATEST="$(ls -t "${DMPS[@]}" | head -1)"
  cp -p "$LATEST" "$OUT/"
  echo "[incident] crash dump: $LATEST -> $OUT/$(basename "$LATEST")"
  if [ -f "$TW2_EXE" ]; then
    "$PY" "$REPO/tools/frame_audit/crashdump.py" "$OUT/$(basename "$LATEST")" \
          --exe "$TW2_EXE" --docs "$REPO/docs" > "$OUT/crashdump.txt" || true
    head -4 "$OUT/crashdump.txt"
  else
    echo "[incident] WARN no tw2 exe ($TW2_EXE); crashdump.py skipped" >&2
  fi
else
  echo "[incident] no crash dump matching $DMP_GLOB"
fi

# ---------------------------------------------------------------- 5. env
{
  echo "# env collected $(date -u +%Y-%m-%dT%H:%M:%SZ) on $(hostname)"
  echo "repo=$REPO"
  echo "uname=$(uname -a)"
  echo "python=$("$PY" --version 2>&1)"
  echo "capstone=$("$PY" -c 'import capstone;print(capstone.__version__)' 2>&1 || true)"
  echo ""
  echo "## git"
  echo "HEAD=$(git -C "$REPO" rev-parse HEAD 2>&1)"
  echo "branch=$(git -C "$REPO" symbolic-ref --short -q HEAD 2>&1 || echo detached)"
  echo "describe=$(git -C "$REPO" describe --always --dirty 2>&1)"
  echo "dirty_files=$(git -C "$REPO" status --short 2>/dev/null | wc -l)"
  echo "log=$(git -C "$REPO" log -1 --format='%h %ci %s' 2>&1)"
  echo ""
  echo "## conf files"
  for d in "$REPO"/conf-*; do
    [ -d "$d" ] || continue
    find "$d" -maxdepth 2 -type f | grep -v '/log/' | sort | while read -r f; do
      echo "conf  $(md5sum "$f" | cut -d' ' -f1)  ${f#$REPO/}"
    done
  done
  echo ""
  echo "## binaries"
  found_bin=0
  for b in "$REPO"/bin "$(dirname "$REPO")/tx2-go-re/bin"; do
    [ -d "$b" ] || continue
    found_bin=1
    for f in "$b"/*; do
      [ -f "$f" ] && echo "bin   $(md5sum "$f" | cut -d' ' -f1)  $f"
    done
  done
  [ "$found_bin" = 0 ] && echo "bin   <no bin/ dir in $REPO or $(dirname "$REPO")/tx2-go-re>"
  for e in "$TW2_EXE" /tmp/tw2-vm.exe; do
    [ -f "$e" ] && echo "exe   $(md5sum "$e" | cut -d' ' -f1)  $e" && break
  done
  echo ""
  echo "## log"
  if [ -n "$LOG" ] && [ -f "$LOG" ]; then
    echo "log   $(md5sum "$LOG" | cut -d' ' -f1)  $LOG  lines=$(wc -l < "$LOG")  bytes=$(stat -c%s "$LOG")"
  else
    echo "log   <none>"
  fi
} > "$OUT/env.txt"

# ---------------------------------------------------------------- 6. manifest
{
  echo "# incident bundle"
  echo "window   $T0 .. $T1"
  echo "created  $(date -u +%Y-%m-%dT%H:%M:%SZ)"
  echo "repo     $REPO"
  echo "git      $(git -C "$REPO" rev-parse --short HEAD 2>/dev/null) $(git -C "$REPO" symbolic-ref --short -q HEAD 2>/dev/null || echo detached)"
  echo "log      ${LOG:-<none>}"
  echo ""
  echo "## verdict"
  [ -f "$OUT/session-diff.txt" ] && sed -n '1,5p' "$OUT/session-diff.txt"
  [ -f "$OUT/frames-stats.txt" ] && sed -n '1,4p' "$OUT/frames-stats.txt"
  [ -f "$OUT/crashdump.txt" ] && sed -n '2,3p' "$OUT/crashdump.txt"
  echo ""
  echo "## files"
  ( cd "$OUT" && for f in $(ls -1 | grep -v '^manifest.txt$'); do
      printf "%-24s %10d  %s\n" "$f" "$(stat -c%s "$f")" "$(sha256sum "$f" | cut -d' ' -f1)"
    done )
} > "$OUT/manifest.txt"

echo "[incident] bundle ready: $OUT"
ls -1 "$OUT"
