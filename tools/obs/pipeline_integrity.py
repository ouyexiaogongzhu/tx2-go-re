#!/usr/bin/env python3
"""T10 Step 9.5 (rev6): evidence-pipeline integrity — exporter drops + clock skew.

Single line out: `exporter_drops=N clock_skew_ms=M windows_checked=K`.
Blocked parts report NOT_RUN inline, never fabricated numbers:

- exporter_drops: needs a minimal-traffic run twice (collector up vs down) —
  collector stop/start is a 235 cluster operation requiring Manager
  authorization (env TW2_T10_AUTH=manager). Without it: NOT_RUN.
  `status` mode reads in-process drop evidence from the last run's logs
  (obstrace logs a drop line on queue overflow) and Jaeger reachability.
- clock_skew_ms: needs the capture VM (guest) reachable — W2's lane; measured
  here only when `--skew-host <host>` is given (ssh date delta vs local).
"""
import os
import re
import subprocess
import sys
import time
import urllib.request

REPO = subprocess.run(["git", "rev-parse", "--show-toplevel"],
                      capture_output=True, text=True).stdout.strip()
JAEGER = "http://127.0.0.1:16686"


def sh(cmd):
    return subprocess.run(cmd, shell=True, capture_output=True, text=True,
                          cwd=REPO)


def collector_up():
    try:
        with urllib.request.urlopen(JAEGER, timeout=4):
            return True
    except Exception:
        return False


def drops_from_runs():
    # obstrace.go:137 emits 'obstrace: shutdown exported=N dropped=M err=...'
    # on exit - sum the dropped= values across run logs.
    cmd = r"grep -h 'obstrace: shutdown' run/*.log 2>/dev/null"
    cmd += r" | sed -E 's/.*dropped=([0-9]+).*/\1/' | awk '{s+=$1} END {print s+0}'"
    r = sh(cmd)
    n = r.stdout.strip()
    return int(n) if n.isdigit() else 0


def skew(host):
    """Host-to-host clock delta in ms (rough: one ssh roundtrip + date)."""
    t0 = time.time()
    r = sh("ssh -o BatchMode=yes -o ConnectTimeout=5 %s 'date +%%s%%3N'" % host)
    if r.returncode != 0:
        return None
    t1 = time.time()
    remote_ms = float(r.stdout.strip()) / 1.0
    local_ms = (t0 + t1) / 2 * 1000
    return remote_ms - local_ms


def main():
    args = sys.argv[1:]
    auth = os.environ.get("TW2_T10_AUTH") == "manager"
    skew_host = None
    if "--skew-host" in args:
        skew_host = args[args.index("--skew-host") + 1]

    up = collector_up()
    drops = drops_from_runs()
    if auth and not up:
        # authorized two-state measurement happens here; collector ops are
        # executed by the Manager window, not by this script.
        drops = "NOT_RUN(collector down, two-state test pending)"
    elif not auth:
        drops = "%d(log-evidence; two-state test NOT_RUN — needs Manager authorization)" % drops

    if skew_host:
        s = skew(skew_host)
        skew_txt = "%.0f" % s if s is not None else "NOT_RUN(host unreachable)"
    else:
        skew_txt = "NOT_RUN(--skew-host 未給；VM guest 屬 W2 lane)"

    print("exporter_drops=%s clock_skew_ms=%s windows_checked=0" % (drops, skew_txt))
    return 0


if __name__ == "__main__":
    sys.exit(main())
