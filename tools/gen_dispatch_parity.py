#!/usr/bin/env python3
"""Gate-1 dispatch-parity extraction (W3 2026-12-21, detection-only).

Extracts ORIG's full raw-wire IE id set from the D19 decompile of
onBaseAppPacketLocked (re/decomp/tw2server/server.(_Server).
onBaseAppPacketLocked__9502c0.c — the bVar3 else-if chain) and compares it
against the Go port's `case 0x..` ids in src/internal/server/*.go.

Writes re/dispatch-parity.tsv:
  id_hex  id_dec  orig_call  go_case  status
  status: OK       — ORIG handles it, Go has a case for it
          MISSING  — ORIG handles it, Go falls to default (the onion face)
Conflict semantics (0x02/0x03/0x83/0x85: same id, different meaning) are
the audit's RISK domain (gate 5 / D20), NOT this mechanical check.

CI consumer: src/internal/server/dispatch_parity_test.go — FAILs while any
MISSING row exists ("ORIG 識而我哋無 handler"), and FAILs if an OK id loses
its Go case (regression guard). D20 closing A1-A11 flips rows to OK; rerun
this script to regenerate the TSV.

Usage: python3 tools/gen_dispatch_parity.py   (from repo root)
"""
import glob, re, sys

DEC = "re/decomp/tw2server/server.(_Server).onBaseAppPacketLocked__9502c0.c"
SRC_GLOB = "src/internal/server/*.go"
OUT = "re/dispatch-parity.tsv"

# ---- ORIG side: else-if chain ids + first call inside each branch ----
orig = {}   # id -> first call seen in that branch
text = open(DEC, errors="replace").read().splitlines()
cur = None
seen = 0
for ln in text:
    m = re.search(r"== (0x[0-9a-fA-F]+|-0x[0-9a-fA-F]+|\d+)\)", ln)
    if m:
        v = int(m.group(1), 0)
        if v < 0:
            v += 0x100
        cur = v if 0 <= v <= 0xFF else None
        seen = 0
        if cur is not None and cur not in orig:
            orig[cur] = "?"
        continue
    if cur is not None and seen < 25:
        seen += 1
        cm = re.search(r"([A-Za-z_][\w.]*__?9[0-9a-f]{5}|func_0x[0-9a-f]+|[A-Za-z_]\w+)\(", ln)
        if cm and orig.get(cur) == "?":
            orig[cur] = cm.group(1)

# ---- Go side: every `case 0x..` in the server package ----
gocase = {}  # id -> "file:line"
for path in sorted(glob.glob(SRC_GLOB)):
    for i, ln in enumerate(open(path, errors="replace"), 1):
        for hm in re.finditer(r"case\s+((?:0x[0-9a-fA-F]+|\d+)(?:\s*,\s*(?:0x[0-9a-fA-F]+|\d+))*)\s*:", ln):
            for tok in hm.group(1).split(","):
                v = int(tok.strip(), 0)
                if 0 <= v <= 0xFF:
                    gocase.setdefault(v, "%s:%d" % (path.split("/")[-1], i))

# ---- TSV ----
rows = []
for iid in sorted(orig):
    loc = gocase.get(iid, "-")
    rows.append((iid, orig[iid], loc, "OK" if loc != "-" else "MISSING"))
extra = sorted(set(gocase) - set(orig))   # Go-only ids (miniclient conventions)
with open(OUT, "w") as f:
    f.write("# ORIG raw-wire dispatch parity (gate-1, W3 2026-12-21)\n")
    f.write("# source: %s bVar3 chain vs %s\n" % (DEC, SRC_GLOB))
    f.write("# status MISSING = ORIG handles it, Go port falls to default = CI FAIL (D20 worklist)\n")
    f.write("id_hex\tid_dec\torig_call\tgo_case\tstatus\n")
    for iid, oc, loc, st in rows:
        f.write("0x%02x\t%d\t%s\t%s\t%s\n" % (iid, iid, oc, loc, st))
ok = sum(1 for r in rows if r[3] == "OK")
miss = [r for r in rows if r[3] == "MISSING"]
print("ORIG raw ids=%d  OK=%d  MISSING=%d  go-only(miniclient conv)=%d" % (len(rows), ok, len(miss), len(extra)))
for iid, oc, loc, st in miss:
    print("MISSING 0x%02x orig=%s" % (iid, oc))
sys.exit(0)
