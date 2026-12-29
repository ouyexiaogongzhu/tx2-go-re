# W9 three-way consistency check: evidence/SUMMARY.md verdicts <-> marker
# colors (markers_registry) <-> v8 HTML document content.
# Why: plan T9 hard gate — a resolved marker is releasable only when the
# evidence verdict, the green registry replacement and the actual v8 DOM text
# all agree on the same file:line anchor; conflicts>0 sends the delivery back
# to W8 (no release).
#
# Usage: python3 tools/v7/consistency_check.py <SUMMARY.md> <v8.html>
# Output: single line `checked=N consistent=N conflicts=0` on stdout;
#         conflict details on stderr. Exit 0 only if conflicts==0.

import os
import sys
from html.parser import HTMLParser

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import markers_registry as R


class _DomText(HTMLParser):
    # collects DOM-visible text only (attributes like title="evidence/…" excluded)
    def __init__(self):
        super().__init__()
        self.parts = []

    def handle_data(self, data):
        self.parts.append(data)


def dom_text(html):
    p = _DomText()
    p.feed(html)
    return "".join(p.parts)


def is_fileline(s):
    return bool(s) and ":" in s and s.rsplit(":", 1)[1].isdigit()


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    summary_path, v8_path = sys.argv[1:]
    v8 = open(v8_path, encoding="utf-8").read()
    dom = dom_text(v8)
    summary = R.summary_resolved(open(summary_path, encoding="utf-8").read())

    conflicts = []  # (marker_id, side, detail)

    def bad(mid, side, detail):
        conflicts.append((mid, side, detail))

    checked = 0
    for mid in sorted(summary):
        checked += 1
        verdict, fileline = summary[mid]
        if verdict != "resolved":
            bad(mid, "evidence", f"SUMMARY verdict={verdict!r} not resolved")
            continue
        if not is_fileline(fileline):
            bad(mid, "evidence", f"SUMMARY anchor {fileline!r} is not file:line")
            continue
        # side 1: evidence file exists and cites the same file:line
        ev_path = os.path.join(os.path.dirname(summary_path), f"{mid}.md")
        if not os.path.isfile(ev_path):
            bad(mid, "evidence", f"missing evidence/{mid}.md")
        elif fileline not in open(ev_path, encoding="utf-8").read():
            bad(mid, "evidence", f"{fileline} not cited in evidence/{mid}.md")
        # side 2: registry colors the marker green with the same file:line
        entries = [m for m in R.MARKERS if m["id"] == mid]
        if not entries:
            bad(mid, "registry", "no registry entry")
            continue
        res = [m for m in entries if m["resolved"]]
        if not res:
            bad(mid, "registry", "registry entry not resolved (not green)")
            continue
        for m in res:
            if not ("✅" in m["new"] and fileline in m["new"]):
                bad(mid, "registry", f"green replacement lacks ✅/{fileline}: {m['new'][:60]!r}")
        # side 3: v8 document — replacement present exactly once, v7 anchor gone,
        # file:line visible in rendered DOM text
        for m in res:
            n = v8.count(m["new"])
            if n != 1:
                bad(mid, "v8", f"replacement count={n} (exp 1): {m['new'][:60]!r}")
            if m["anchor"] in v8:
                bad(mid, "v8", "old v7 anchor still present in v8")
        if fileline not in dom:
            bad(mid, "v8", f"{fileline} not found in v8 DOM text")

    # reverse set check: every registry-resolved id must have a SUMMARY row
    for mid in sorted({m["id"] for m in R.MARKERS if m["resolved"]} - set(summary)):
        bad(mid, "evidence", "registry resolved but no SUMMARY resolved row")

    failed = {mid for mid, _, _ in conflicts if mid in summary}
    consistent = checked - len(failed)
    for mid, side, detail in conflicts:
        print(f"CONFLICT {mid} [{side}] {detail}", file=sys.stderr)
    print(f"checked={checked} consistent={consistent} conflicts={len(conflicts)}")
    sys.exit(0 if not conflicts else 1)


if __name__ == "__main__":
    main()
