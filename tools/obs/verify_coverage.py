#!/usr/bin/env python3
"""T10 Step 9 (M-C2): assert 14/14 services each ≥1 trace via the Jaeger API.

Prints a single line `coverage=14/14 traces_min=N`; exit 1 (red) when any
service is missing — the assertion is never lowered (plan Step 9: 紅＝退
Step 2-6 修，唔准降斷言). The verification run itself (cluster + minimal
traffic + sampling=1.0) needs Manager authorization — this tool is what runs
once that window opens.
"""
import json
import sys
import urllib.request

JAEGER = "http://127.0.0.1:16686"
SERVICES = ["tw2dbmgr", "tw2gate", "tw2map", "tw2game", "tw2chat", "tw2team",
            "tw2cluster", "tw2actcode", "tw2actcodeq", "tw2gm", "tw2mini",
            "tw2native", "tw2ctl", "tw2server"]


def trace_count(service):
    url = "%s/api/traces?service=tx2-%s&limit=100" % (JAEGER, service)
    with urllib.request.urlopen(url, timeout=10) as f:
        data = json.load(f)
    return len(data.get("data") or [])


def main():
    covered = 0
    missing = []
    counts = {}
    for svc in SERVICES:
        try:
            n = trace_count(svc)
        except Exception as e:
            n = 0
            missing.append("%s(err:%s)" % (svc, type(e).__name__))
        counts[svc] = n
        if n >= 1:
            covered += 1
        else:
            missing.append(svc)
    tmin = min(counts.values()) if counts else 0
    print("coverage=%d/%d traces_min=%d" % (covered, len(SERVICES), tmin))
    if missing:
        print("missing: %s" % ",".join(missing))
    return 0 if covered == len(SERVICES) else 1


if __name__ == "__main__":
    sys.exit(main())
