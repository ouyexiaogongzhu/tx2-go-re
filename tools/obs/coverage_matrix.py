#!/usr/bin/env python3
"""T10 Step 1: baseline coverage matrix (three-signal version, rev6).

For each of the 14 service binaries: svclib wiring | static span sites
(file:line, grepped live — never hardcoded) | Jaeger trace present (live API)
| fact writer | blackbox env state. Empty signals are recorded as gaps, never
as coverage (M-C2 discipline). Writes tools/obs/coverage_matrix.md and prints
`baseline coverage=N/14` plus one matrix line per service.

usage: python3 tools/obs/coverage_matrix.py baseline
"""
import json
import os
import subprocess
import sys
import urllib.request

REPO = subprocess.run(["git", "rev-parse", "--show-toplevel"],
                      capture_output=True, text=True).stdout.strip()
JAEGER = "http://127.0.0.1:16686"

# service → (binary, span-site grep targets: [dir], span pattern)
SERVICES = [
    ("tw2dbmgr",    ["src/cmd/tw2dbmgr", "src/internal/remotedb"]),
    ("tw2gate",     ["src/cmd/tw2gate", "src/internal/server"]),
    ("tw2map",      ["src/cmd/tw2map", "src/internal/server"]),
    ("tw2game",     ["src/cmd/tw2game", "src/internal/server"]),
    ("tw2chat",     ["src/cmd/tw2chat", "src/internal/cluster"]),
    ("tw2team",     ["src/cmd/tw2team", "src/internal/cluster"]),
    ("tw2cluster",  ["src/cmd/tw2cluster", "src/internal/cluster"]),
    ("tw2actcode",  ["src/cmd/tw2actcode", "src/internal/cluster"]),
    ("tw2actcodeq", ["src/cmd/tw2actcodeq"]),
    ("tw2gm",       ["src/cmd/tw2gm", "src/internal/cluster"]),
    ("tw2mini",     ["src/cmd/tw2mini", "src/internal/cluster"]),
    ("tw2native",   ["src/cmd/tw2native", "src/internal/cluster"]),
    ("tw2ctl",      ["src/cmd/tw2ctl", "src/internal/cluster"]),
    ("tw2server",   ["src/cmd/tw2server", "src/internal/server"]),
]

FACT_DOMAINS = {"tw2gate", "tw2map", "tw2game", "tw2server", "tw2dbmgr"}  # facts writer wired (server_facts/remotedb); chat/team/cluster/dbmgr domains none — recorded as gaps


def sh(cmd):
    r = subprocess.run(cmd, shell=True, capture_output=True, text=True, cwd=REPO)
    return r.stdout


def grep_span_sites(dirs):
    """Live grep: obstrace.StartSpan call sites with file:line."""
    out = []
    for d in dirs:
        r = sh("grep -rn 'obstrace.StartSpan' %s --include='*.go' | grep -v _test | head -6" % d)
        for line in r.splitlines():
            path = line.split(":", 1)[0].replace(REPO + "/", "")
            rest = line.split(":", 1)[1]
            lineno = rest.split(":", 1)[0]
            name = line.split('"')[1] if '"' in line else "?"
            out.append("%s:%s %s" % (path, lineno, name))
    return out


def jaeger_has_trace(service):
    try:
        with urllib.request.urlopen(
                "%s/api/traces?service=%s&limit=1" % (JAEGER, service), timeout=5) as f:
            data = json.load(f)
        return "yes(%d)" % len(data.get("data") or []) if data.get("data") else "no"
    except Exception as e:
        return "err:%s" % type(e).__name__


def svclib_wired(binary):
    return "yes" if "svclib" in sh("grep -rl svclib src/cmd/%s/main.go" % binary) else "no"


def blackbox_env():
    v = os.environ.get("TW2_BLACKBOX", "")
    return v if v else "off(unset)"


def main():
    if len(sys.argv) < 2 or sys.argv[1] != "baseline":
        print("usage: coverage_matrix.py baseline")
        return 2
    bb = blackbox_env()
    rows = []
    covered = 0
    for binary, dirs in SERVICES:
        svc = "tx2-" + binary
        sites = grep_span_sites(dirs)
        traces = jaeger_has_trace(svc)
        has_span = len(sites) > 0
        has_trace = traces.startswith("yes")
        if has_span and has_trace:
            covered += 1
        facts = "yes" if binary in FACT_DOMAINS else "GAP(no writer)"
        rows.append((svc, svclib_wired(binary), sites, traces, facts, bb))

    lines = []
    lines.append("# T10 coverage matrix (baseline, %s)" %
                 subprocess.run(["date", "+%Y-%m-%d %H:%M"], capture_output=True,
                                text=True).stdout.strip())
    lines.append("")
    lines.append("服務｜svclib｜span 點（file:line）｜Jaeger trace｜fact writer｜blackbox")
    for svc, sv, sites, traces, facts, b in rows:
        site_txt = "<br>".join(sites) if sites else "GAP(no site)"
        lines.append("| %s | %s | %s | %s | %s | %s |" % (svc, sv, site_txt, traces, facts, b))
    lines.append("")
    lines.append("基線覆蓋率：span site＋Jaeger trace 雙訊號齊先計 1；fact 缺口如實記，唔冒充覆蓋。")
    out = os.path.join(REPO, "tools", "obs", "coverage_matrix.md")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w") as f:
        f.write("\n".join(lines) + "\n")
    print("baseline coverage=%d/14 matrix=%s" % (covered, out.replace(REPO + "/", "")))
    return 0


if __name__ == "__main__":
    sys.exit(main())
