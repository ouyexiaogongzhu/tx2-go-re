#!/usr/bin/env python3
"""Task B1b / w4-gapfill2-20261221: mechanical (zero-LLM) coverage check for the
341 deep-read-queue entries that deep-read-paths.tsv missed.

Finding: all 341 already have a .c in extract/decompiled/ whose JSON
function.name matches the Go symbol, with non-empty pseudocode (327 substantive,
14 tiny-but-complete closures). The paths-builder heuristic was stale, not the
corpus. Re-decompiling is a no-op (spot check: pseudocode byte-identical from
cached zword artifacts). This script re-derives that result and appends the
missing rows to re/deep-read-paths.tsv (idempotent: skips funcs already there).
"""
import json, glob, collections

ROOT = "/home/vincent/rea-work/tx2-go-re"
DEC = ROOT + "/extract/decompiled"
QUEUE = ROOT + "/re/deep-read-queue.tsv"
PATHS = ROOT + "/re/deep-read-paths.tsv"

byname = {}
for p in glob.glob(DEC + "/*.c"):
    try:
        d = json.load(open(p))
    except Exception:
        continue
    nm = (d.get("function") or {}).get("name")
    if nm and nm not in byname:
        byname[nm] = p

grade, queue = {}, []
for line in open(QUEUE):
    if line.startswith("#") or not line.strip():
        continue
    parts = line.rstrip("\n").split("\t")
    queue.append(parts[1])
    grade[parts[1]] = parts[2] if len(parts) > 2 else ""

have = set()
for line in open(PATHS):
    if line.startswith("#") or not line.strip():
        continue
    have.add(line.split("\t")[0])

missing = [f for f in queue if f not in have]
stat = collections.Counter()
appended = 0
with open(PATHS, "a") as fh:
    for f in missing:
        p = byname.get(f)
        if p is None:
            stat["NO_FILE"] += 1
            continue
        d = json.load(open(p))
        pc = d.get("pseudocode") or ""
        if len(pc.strip()) == 0:
            stat["NO_PSEUDO"] += 1
            continue
        stat["OK"] += 1
        if len(pc) < 120:
            stat["TINY"] += 1
        fh.write(f"{f}\t{p}\t{grade.get(f) or ''}\n")
        appended += 1

n = sum(1 for l in open(PATHS) if not l.startswith("#") and l.strip())
print(f"missing={len(missing)} appended={appended} stats={dict(stat)} paths_total={n}")
