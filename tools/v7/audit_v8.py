# Deterministic text-only audit of tx2-map-v8.html (no visual claims here;
# visual semantics are corroborated separately by the local VLM + human review).
#
# Usage: python3 tools/v7/audit_v8.py <v7.html> <v8.html>
# Exit 0 = all assertions pass; each check prints PASS/FAIL with numbers.

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import markers_registry as R


def count(s, pat):
    return len(re.findall(pat, s))


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    v7 = open(sys.argv[1], encoding="utf-8").read()
    v8 = open(sys.argv[2], encoding="utf-8").read()
    checks = []

    def chk(name, ok, detail):
        checks.append(ok)
        print(f"{'PASS' if ok else 'FAIL'} {name}: {detail}")

    # 1. structure preserved
    for name, pat in [
        ("mermaid blocks", r'class="mermaid"'),
        ("canvas nodes", r'class="node"'),
        ("script tags", r"<script>"),
        ("addEventListener", r"addEventListener\("),
        ("svg elements built (el()", r"const el = "),
        ("mermaid.initialize", r"mermaid\.initialize"),
    ]:
        c7, c8 = count(v7, pat), count(v8, pat)
        chk(name, c7 == c8, f"v7={c7} v8={c8}")

    # 2. external refs unchanged (standalone-ness)
    ext7 = sorted(re.findall(r'(?:src|href)="(https?://[^"]+)"', v7))
    ext8 = sorted(re.findall(r'(?:src|href)="(https?://[^"]+)"', v8))
    chk("external refs unchanged", ext7 == ext8, f"v7={ext7} v8={ext8}")

    # 3. marker symbol distribution (raw char counts, legend included)
    sym_ok = True
    detail = []
    for sym, exp in [("❓", 4), ("❌", 13), ("⚠️", 9)]:
        c8 = v8.count(sym)
        sym_ok = sym_ok and c8 == exp
        detail.append(f"{sym} v8={c8} exp={exp}")
    chk("remaining unresolved symbols", sym_ok, " ".join(detail))
    chk("查證中 annotations", v8.count("⏳查證中") == 18, f"v8={v8.count('⏳查證中')} exp=18")

    # 4. green markers: exactly the registry replacements + recolors
    green = sum(1 for m in R.MARKERS if m["resolved"] and v8.count(m["new"]) == 1)
    chk("green replacements present", green == 11, f"v8={green} exp=11")
    chk("res classDef added", v8.count(R.CLASSDEF_RES.strip()) == 1, "classDef res")
    recolors = all(v8.count(new) == 1 and v8.count(old) == 0 for old, new in R.CLASS_RECOLORS)
    chk("q->res recolors", recolors, "a4,g4,h2,e3")

    # 5. v8-only edits are exactly the documented set (no other drift)
    rebuilt = v7
    for m in R.MARKERS:
        if m["resolved"]:
            rebuilt = rebuilt.replace(m["anchor"], m["new"], 1)
        elif not m.get("skip"):
            rebuilt = rebuilt.replace(m["anchor"], m["anchor"] + R.SUFFIX[m["kind"]], 1)
    rebuilt = rebuilt.replace(R.CLASSDEF_Q, R.CLASSDEF_Q + "\n" + R.CLASSDEF_RES, 1)
    for old, new in R.CLASS_RECOLORS:
        rebuilt = rebuilt.replace(old, new, 1)
    rebuilt = rebuilt.replace(R.TITLE_OLD, R.TITLE_NEW, 1)
    rebuilt = rebuilt.replace(R.SUBTITLE_OLD, R.SUBTITLE_NEW, 1)
    rebuilt = rebuilt.replace("</head>", R.CSS_INJECT + "</head>", 1)
    chk("v8 == v7 + documented transforms only", rebuilt == v8,
        f"rebuilt==v8: {rebuilt == v8}")

    # 6. title/version
    chk("v8 title", R.TITLE_NEW in v8 and R.TITLE_OLD not in v8, "title replaced")

    n_fail = sum(1 for c in checks if not c)
    print(f"AUDIT {'PASS' if n_fail == 0 else 'FAIL'}: {len(checks) - n_fail}/{len(checks)} checks passed")
    sys.exit(0 if n_fail == 0 else 1)


if __name__ == "__main__":
    main()
