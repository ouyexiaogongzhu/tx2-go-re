#!/usr/bin/env python3
"""family_parity.py — live downlink families vs protocol.json golden set.

Parses run/framelog-<RUNID>.log TX (server->client) frames with the R2 v1.1
keying reused from golden_census.down_group, and diffs the resulting key set
against protocol.json families.downlink (the golden-derived canon, all
inferred). Prints one page:
  A) live-only extra families (key / count / first-seen) — candidates the
     golden capture never produced, e.g. a6 npc_dialog on run 30b456d
  B) golden families hit x/145
  C) golden-only families not exercised (count only; the run's scenario may
     simply not reach them)
Block parsing follows tools/frame_audit/session_diff.py conventions:
`(NB)` trigger line starts a frame, following `INFO framelog` hex lines are
collected until NB bytes; blocks that never reach NB are skipped (unknown).
"""
import argparse
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from golden_census import down_group  # R2 v1.1 downlink keying (single source)

# framelogs are untracked; the canonical run/ dir lives in the main checkout
MAIN_RUN_DIR = "/home/vincent/rea-work/tx2-go-re/run"

TRIGGER = re.compile(r"^(\S+) INFO framelog .*dir=(rx|tx) .*\((\d+)B\)\s*$")
HEXLINE = re.compile(r"^\S+ INFO framelog\s+([0-9a-f]{2}(?: [0-9a-f]{2})*)\s*$")


def find_log(repo, run):
    for base in (os.path.join(repo, "run"), MAIN_RUN_DIR):
        p = os.path.join(base, "framelog-%s.log" % run)
        if os.path.exists(p):
            return p
    raise SystemExit("family_parity: framelog-%s.log not found in %s/run or %s"
                     % (run, repo, MAIN_RUN_DIR))


def parse_down(lines):
    """-> ({key: [count, first_t]}, skipped_blocks) for TX frames.

    `lines` is any iterable of log lines (file object or list).
    """
    fams, skipped = {}, 0
    pending, buf = None, b""
    for line in lines:
        m = TRIGGER.match(line)
        if m:
            if pending is not None and len(buf) != pending[2]:
                skipped += 1  # never reached NB (interleaved/truncated)
            pending, buf = (m.group(2), m.group(1), int(m.group(3))), b""
            continue
        m = HEXLINE.match(line)
        if m and pending is not None:
            buf += bytes.fromhex(m.group(1).replace(" ", ""))
            if len(buf) >= pending[2]:
                d, t, _ = pending
                if d == "tx":
                    k = down_group(buf, len(buf))
                    r = fams.get(k)
                    if r is None:
                        fams[k] = r = [0, t]
                    r[0] += 1
                pending, buf = None, b""
    if pending is not None:
        skipped += 1
    return fams, skipped


def main():
    ap = argparse.ArgumentParser(description="live downlink family parity vs "
                                 "protocol.json families.downlink")
    ap.add_argument("--run", required=True, help="RUNID: run/framelog-<RUNID>.log")
    a = ap.parse_args()
    repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    log = find_log(repo, a.run)
    with open(log, encoding="utf-8", errors="replace") as fh:
        fams, skipped = parse_down(fh)
    with open(os.path.join(repo, "protocol.json"), encoding="utf-8") as fh:
        golden = set(f["key"] for f in json.load(fh)["families"]["downlink"])
    extra = sorted((t, k, c) for k, (c, t) in fams.items() if k not in golden)
    hit = len(golden.intersection(fams))
    print("family_parity run=%s down_families=%d log=%s" % (a.run, len(fams), log))
    print("A) live-only extra families (not in protocol.json families.downlink): %d"
          % len(extra))
    for t, k, c in extra:
        print("  %-16s count=%-6d first=%s" % (k, c, t))
    if not extra:
        print("  (none)")
    if skipped:
        print("  unknown: %d block(s) skipped (never reached declared NB)" % skipped)
    print("B) golden downlink families hit: %d/%d" % (hit, len(golden)))
    print("C) golden-only families not exercised this run: %d" % (len(golden) - hit))


if __name__ == "__main__":
    main()
