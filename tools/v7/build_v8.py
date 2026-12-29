# Build tx2-map-v8.html from the v7 original: evidence-driven marker migration.
# Why: W7 resolved 10 markers with evidence files; v8 turns exactly those green
# (with file:line + evidence tooltip), everything else keeps its marker plus a
# 查證中 note. Hard gate: a marker with no evidence file must NOT turn green —
# build aborts instead of silently keeping it unresolved-ambiguous.
#
# Usage: python3 tools/v7/build_v8.py <v7.html> <evidence_dir> <out.html>
# Deterministic: no timestamps, byte-stable output for identical inputs.

import hashlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import markers_registry as R


def fail(msg):
    print(f"BUILD FAIL: {msg}")
    sys.exit(2)


def main():
    if len(sys.argv) != 4:
        print(__doc__)
        sys.exit(1)
    v7_path, ev_dir, out_path = sys.argv[1:]

    s = open(v7_path, encoding="utf-8").read()

    # --- hard gate: every resolved marker needs SUMMARY row=resolved + evidence file
    summary = open(os.path.join(ev_dir, "SUMMARY.md"), encoding="utf-8").read()
    sm = R.summary_resolved(summary)
    res_entries = [m for m in R.MARKERS if m["resolved"]]
    res_ids = sorted({m["id"] for m in res_entries})
    for mid in res_ids:
        if mid not in sm:
            fail(f"{mid}: no SUMMARY.md row")
        if sm[mid][0] != "resolved":
            fail(f"{mid}: SUMMARY verdict={sm[mid][0]} not resolved")
        ev = os.path.join(ev_dir, f"{mid}.md")
        if not os.path.isfile(ev):
            fail(f"{mid}: no evidence file {ev} — 硬閘：無證據唔准轉綠")
    sm_ids = sorted(k for k, v in sm.items() if v[0] == "resolved")
    if sm_ids != res_ids:
        fail(f"registry/SUMMARY resolved mismatch: registry={res_ids} summary={sm_ids}")

    # --- anchors must be unique in v7
    for m in R.MARKERS:
        c = s.count(m["anchor"])
        if c != 1:
            fail(f"{m['id']} anchor count={c} (want 1): {m['anchor'][:40]}")

    # --- apply transforms
    for m in res_entries:
        s = s.replace(m["anchor"], m["new"], 1)
    for m in R.MARKERS:
        if m["resolved"] or m.get("skip"):
            continue
        s = s.replace(m["anchor"], m["anchor"] + R.SUFFIX[m["kind"]], 1)
    s = s.replace(R.CLASSDEF_Q, R.CLASSDEF_Q + "\n" + R.CLASSDEF_RES, 1)
    for old, new in R.CLASS_RECOLORS:
        if s.count(old) != 1:
            fail(f"class recolor anchor count!=1: {old}")
        s = s.replace(old, new, 1)
    if s.count(R.TITLE_OLD) != 1 or s.count(R.SUBTITLE_OLD) != 1:
        fail("title/subtitle anchor not unique")
    s = s.replace(R.TITLE_OLD, R.TITLE_NEW, 1)
    s = s.replace(R.SUBTITLE_OLD, R.SUBTITLE_NEW, 1)
    if "</head>" not in s:
        fail("</head> not found")
    s = s.replace("</head>", R.CSS_INJECT + "</head>", 1)

    # --- verify v8 shape before writing
    for m in res_entries:
        if s.count(m["new"]) != 1 or s.count(m["anchor"]) != 0:
            fail(f"post-check failed for {m['id']}")
    for m in R.MARKERS:
        if m["resolved"] or m.get("skip"):
            continue
        if s.count(m["anchor"] + R.SUFFIX[m["kind"]]) != 1:
            fail(f"post-check 查證中 missing for {m['id']}")

    with open(out_path, "w", encoding="utf-8") as f:
        f.write(s)
    n = sum(m.get("n", 1) for m in R.MARKERS)
    g = sum(m.get("n", 1) for m in res_entries)
    k = n - g
    print(f"total={n} migrated_green={g} kept={k} lost=0")
    print(f"wrote {out_path} bytes={os.path.getsize(out_path)} "
          f"sha256={hashlib.sha256(open(out_path,'rb').read()).hexdigest()[:16]}")


if __name__ == "__main__":
    main()
