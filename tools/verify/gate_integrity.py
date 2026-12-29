#!/usr/bin/env python3
"""Gate self-audit (T1 Step 5.6, rev6): hash the Makefile `gate` target and
scan the repo for t.Skip() / KNOWN_FAIL markers.

--baseline  record current state to tools/verify/gate_baseline.json
(default)   compare against that baseline; any NEW skip or gate-definition
            change = FAIL (GC4: 驗收基準不變 — no test weakening allowed).
"""
import argparse
import hashlib
import json
import re
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]  # tools/verify/ -> repo root
BASELINE = REPO / "tools" / "verify" / "gate_baseline.json"
SKIP_DIRS = {".git", "node_modules", "backups", "data", "run", "logs",
             "_work_b", "p0_state"}


def gate_block_text():
    lines = (REPO / "Makefile").read_text().splitlines()
    start = next(i for i, ln in enumerate(lines)
                 if re.match(r"^gate:", ln))
    block = [lines[start]]
    for ln in lines[start + 1:]:
        if re.match(r"^[A-Za-z0-9_.\-]+:", ln):
            break
        block.append(ln)
    return "\n".join(block)


def scan_markers():
    skips, known_fail = [], []
    for p in REPO.rglob("*"):
        if not p.is_file() or p.suffix not in (".go", ".py"):
            continue
        rel = p.relative_to(REPO)
        if any(part in SKIP_DIRS for part in rel.parts):
            continue
        if rel.parts[0] in ("bin", "evidence", "reports") or "logs" in rel.parts:
            continue
        for i, ln in enumerate(p.read_text(errors="replace").splitlines(), 1):
            if "t.Skip(" in ln:
                skips.append(f"{rel}:{i}")
            if "KNOWN_FAIL" in ln:
                known_fail.append(f"{rel}:{i}")
    return skips, known_fail


def snapshot():
    block = gate_block_text()
    skips, known_fail = scan_markers()
    return {"gate_hash": hashlib.sha256(block.encode()).hexdigest(),
            "gate_block": block,
            "skips": skips, "known_fail": known_fail,
            "recorded_at": time.strftime("%Y-%m-%dT%H:%M:%S%z"),
            "git_head": _git_head()}


def _git_head():
    import subprocess
    try:
        return subprocess.check_output(["git", "rev-parse", "HEAD"],
                                       cwd=REPO, text=True).strip()
    except Exception:
        return "UNKNOWN"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--baseline", action="store_true",
                    help="record current state as baseline")
    args = ap.parse_args()
    snap = snapshot()
    if args.baseline:
        BASELINE.write_text(json.dumps(snap, ensure_ascii=False, indent=1))
        print(f"gate_hash={snap['gate_hash'][:12]} "
              f"skips_existing={len(snap['skips'])} "
              f"known_fail={len(snap['known_fail'])} baseline_written=true")
        return 0
    if not BASELINE.exists():
        print("gate_integrity FAIL baseline missing — run with --baseline first")
        return 2
    base = json.loads(BASELINE.read_text())
    new_skips = sorted(set(snap["skips"]) - set(base["skips"]))
    gone_gate = snap["gate_hash"] != base["gate_hash"]
    ok = not new_skips and not gone_gate
    print(f"gate_integrity {'PASS' if ok else 'FAIL'} "
          f"gate_hash={snap['gate_hash'][:12]} "
          f"(baseline {base['gate_hash'][:12]}) "
          f"skips_existing={len(snap['skips'])} new_skips={new_skips[:5]} "
          f"known_fail={len(snap['known_fail'])}")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
