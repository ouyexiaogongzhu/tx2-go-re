# Machine comparison of marker migration completeness: v7 -> v8.
# Why: plan T8 Step2 hard gate — v8 marker count must equal v7 marker count,
# reconciled per marker_id; lost>0 is a failure.
#
# Usage: python3 tools/v7/migrate_check.py <v7.html> <v8.html>
#   (evidence dir = tools/v7/evidence next to this script)
# Output: single line `total=N migrated_green=G kept=K lost=0` (or ... lost=X)
# Exit 0 only if lost==0 and every reconciliation assertion holds.

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import markers_registry as R


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    v7_path, v8_path = sys.argv[1:]
    here = os.path.dirname(os.path.abspath(__file__))
    ev_dir = os.path.join(here, "evidence")
    v7 = open(v7_path, encoding="utf-8").read()
    v8 = open(v8_path, encoding="utf-8").read()

    summary = R.summary_resolved(open(os.path.join(ev_dir, "SUMMARY.md"), encoding="utf-8").read())
    problems = []
    lost = 0
    total = green = kept = 0
    seen_ids = set()
    for m in R.MARKERS:
        n = m.get("n", 1)
        total += n
        seen_ids.add(m["id"])
        if m["resolved"]:
            # evidence-driven: green form present, original gone
            if v8.count(m["new"]) == 1 and v8.count(m["anchor"]) == 0:
                green += n
            else:
                lost += n
                problems.append(f"LOST resolved {m['id']}: v8 missing green form or original still present")
            # hard gate: evidence must exist
            mid = m["id"]
            if summary.get(mid, ("", ""))[0] != "resolved" or \
               not os.path.isfile(os.path.join(ev_dir, f"{mid}.md")):
                problems.append(f"GATE violation {mid}: green without evidence")
        else:
            if m.get("skip"):
                # shares an anchor with another entry; original must survive
                if v8.count(m["anchor"]) == 1:
                    kept += n
                else:
                    lost += n
                    problems.append(f"LOST kept {m['id']}: anchor absent in v8")
            else:
                if v8.count(m["anchor"] + R.SUFFIX[m["kind"]]) == 1:
                    kept += n
                else:
                    lost += n
                    problems.append(f"LOST kept {m['id']}: no original+查證中 in v8")

    # per-marker_id reconciliation against W7 evidence ledger
    sum_ids = {k for k, v in summary.items() if v[0] == "resolved"}
    reg_ids = {m["id"] for m in R.MARKERS if m["resolved"]}
    if sum_ids != reg_ids:
        problems.append(f"id mismatch registry={sorted(reg_ids)} summary={sorted(sum_ids)}")
    for mid in reg_ids:
        if mid not in seen_ids:
            problems.append(f"SUMMARY id {mid} not in registry")
    if v8 == v7:
        problems.append("v8 identical to v7 — migration did not run")
    if R.TITLE_NEW not in v8:
        problems.append("v8 title missing")

    print(f"total={total} migrated_green={green} kept={kept} lost={lost}")
    for p in problems:
        print("FAIL:", p)
    sys.exit(0 if lost == 0 and not problems else 1)


if __name__ == "__main__":
    main()
