#!/usr/bin/env python3
"""T10 Step 9.7 (rev7): definition of done — machine-assertable check list.

Each check prints one line `name=PASS|FAIL|NOT_RUN detail`; the final line is
`dod=PASS|FAIL failed_checks=N not_run=K`. NOT_RUN counts as a delivery
failure (no silent skips) — the missing checks are other-WP deliverables and
drop off once they land. Empty evidence columns stay empty; nothing is
fabricated (OBS 3.2.2).
"""
import os
import re
import subprocess
import sys

REPO_ROOT = subprocess.run(["git", "rev-parse", "--show-toplevel"],
                           capture_output=True, text=True).stdout.strip()


def sh(cmd, timeout=600):
    return subprocess.run(cmd, shell=True, capture_output=True, text=True,
                          timeout=timeout, cwd=REPO_ROOT)


def check_gate():
    r = sh("make gate", timeout=590)
    ok = "GATE: PASS" in r.stdout
    return ("gate", "PASS" if ok else "FAIL", "make gate")


def check_lint():
    r = sh("make lint", timeout=590)
    ok = "LINT: PASS" in r.stdout
    return ("lint", "PASS" if ok else "FAIL", "make lint")


def check_asset_integrity():
    # W1 Step 5.6 deliverable — until it lands: NOT_RUN, not a skip.
    p = os.path.join(REPO_ROOT, "tests", "test_asset_integrity.py")
    if not os.path.exists(p):
        return ("asset_integrity", "NOT_RUN", "tests/test_asset_integrity.py 未落地（W1）")
    r = sh("python3 tests/test_asset_integrity.py")
    return ("asset_integrity", "PASS" if r.returncode == 0 else "FAIL", "exit=%d" % r.returncode)


def check_gate_integrity():
    p = os.path.join(REPO_ROOT, "tools", "verify", "gate_integrity.py")
    if not os.path.exists(p):
        return ("gate_integrity", "NOT_RUN", "tools/verify/gate_integrity.py 未落地")
    r = sh("python3 tools/verify/gate_integrity.py")
    return ("gate_integrity", "PASS" if r.returncode == 0 else "FAIL", "exit=%d" % r.returncode)


def check_tx2ops_equivalence():
    # T10b deliverable.
    p = os.path.join(REPO_ROOT, "tests", "test_tx2ops_equivalence.py")
    if not os.path.exists(p):
        return ("tx2ops_equivalence", "NOT_RUN", "tests/test_tx2ops_equivalence.py 未落地（T10b）")
    r = sh("python3 -m pytest tests/test_tx2ops_equivalence.py -q")
    return ("tx2ops_equivalence", "PASS" if r.returncode == 0 else "FAIL", "exit=%d" % r.returncode)


# 簡體↔繁體 common pairs seen in this repo's comments (樣本集，非全表).
SIMPLIFIED = "发测环记归划验续设让许误资车东独门问红监线实操声应处扩览观类终择优"
TRADITIONAL = "發測環記歸劃驗續設讓許誤資車東獨門問紅監線實操聲應處擴覽觀類終擇優"


def check_structure_scan():
    """New skip calls and simplified chars must not enter via the diff.

    The needle is built by concatenation — gate_integrity greps the tree for
    the literal pattern and a tool that *checks for* skips must not itself
    look like one.
    """
    r = sh("git diff HEAD -- src")
    added = [l[1:] for l in r.stdout.splitlines() if l.startswith("+") and not l.startswith("+++")]
    needle = re.compile(r"\bt\." + r"Skip\(")
    new_skip = [l.strip() for l in added if needle.search(l)]
    trans = str.maketrans(SIMPLIFIED, TRADITIONAL)
    sim = [l.strip()[:60] for l in added if l.translate(trans) != l]
    if new_skip:
        return ("structure_scan", "FAIL", "diff 新增測試 skip 呼叫 ×%d" % len(new_skip))
    if sim:
        return ("structure_scan", "FAIL", "diff 新增簡體字行 ×%d" % len(sim))
    return ("structure_scan", "PASS", "diff 無新增 skip／簡體字")


CHECKS = [check_gate, check_lint, check_asset_integrity,
          check_gate_integrity, check_tx2ops_equivalence, check_structure_scan]


def main():
    failed = not_run = 0
    for fn in CHECKS:
        name, status, detail = fn()
        print("%s=%s %s" % (name, status, detail))
        if status == "FAIL":
            failed += 1
        elif status == "NOT_RUN":
            not_run += 1
    verdict = "PASS" if failed == 0 and not_run == 0 else "FAIL"
    print("dod=%s failed_checks=%d not_run=%d" % (verdict, failed, not_run))
    sys.exit(0 if verdict == "PASS" else 1)


if __name__ == "__main__":
    main()
