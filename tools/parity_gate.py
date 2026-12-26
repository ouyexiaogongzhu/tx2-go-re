#!/usr/bin/env python3
"""parity_gate.py — strict per-run parity gate (extras=0).

Parses run/framelog-<RUNID>.log TX frames via family_parity and fails if any
live downlink family key is absent from protocol.json families.downlink.
"""
import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from family_parity import find_log, parse_down

REPO = Path(__file__).resolve().parent.parent


def gate(keys, golden):
    """sorted live-only keys (extras) not covered by the golden set."""
    return sorted(keys - golden)


def main(argv=None):
    ap = argparse.ArgumentParser(description="strict parity gate (extras=0)")
    ap.add_argument("--run", required=True, help="RUNID: run/framelog-<RUNID>.log")
    ap.add_argument("--log", help="override framelog path")
    args = ap.parse_args(argv)

    golden = {f["key"] for f in
              json.loads((REPO / "protocol.json").read_text())["families"]["downlink"]}
    log = args.log or find_log(str(REPO), args.run)
    with open(log, encoding="utf-8", errors="replace") as fh:
        fams, skipped = parse_down(fh)
    keys = set(fams)
    if not keys:
        print("PARITY GATE: FAIL run=%s reason=no TX frames" % args.run)
        return 1
    extras = gate(keys, golden)
    if skipped:
        print("unknown: %d block(s) skipped" % skipped)
    if extras:
        print("PARITY GATE: FAIL run=%s extras=%d keys=%s"
              % (args.run, len(extras), extras))
        return 1
    print("PARITY GATE: PASS run=%s extras=0" % args.run)
    return 0


if __name__ == "__main__":
    sys.exit(main())
