#!/usr/bin/env python3
"""p1_mainline.py — P1 five-mainline judges (M1..M5) + key0-drop==0 check.

Parses run/framelog-<RUNID>.log with family_parity's TRIGGER/HEXLINE and the
R2 v1.1 down_group keying (single source: golden_census), the run's cluster
log `key0-drop` lines, and facts-ent-<RUNID>.jsonl. Downlink family keys:
  M1 login->char->world : tx 0080/0081/0082/0005/0006/0007/0008 + >=1 9c01|0a|*
  M2 npc dialog 0xA6    : tx a600 + same-run tx b801 companion keyed (key!=0)
  M3 AoI full spawn     : >=2 distinct 9c01|0a|<len> families
  M4 move / teleport    : tx 9801|33 (33B chan98) + 0008 + 000f
  M5 re-enter world     : >=2 framelog sessions (sid=) with 9c01|0a|* tx; else
                          >=2 entry_requested facts rows; else (no sid col)
                          >=2 tx 9c01|0a|* frames (assumption, see cases doc)
key0-drop: cluster-log gate drops with ghost shapes (14B op=0x05, 18B op=0x0b)
excluded; non-ghost count must be 0.
Output: `P1 MAINLINE: PASS M1..M5` or one `P1 MAINLINE: FAIL <judge>
reason=...` line per failing judge. Exit 1 on any fail (gate-friendly).
"""
import argparse
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from golden_census import down_group
from family_parity import TRIGGER, HEXLINE, MAIN_RUN_DIR, find_log

M1_KEYS = ("0080", "0081", "0082", "0005", "0006", "0007", "0008")
M4_KEYS = ("9801|33", "0008", "000f")
AOI = "9c01|0a|"
SID = re.compile(r"\bsid=(\S+)")
K0 = re.compile(r"key0-drop .*len=(\d+) hex=([0-9a-f]*)")


def find_like(repo, run, pattern):
    for base in (os.path.join(repo, "run"), MAIN_RUN_DIR):
        p = os.path.join(base, pattern % run)
        if os.path.exists(p):
            return p
    return None


def analyze(lines):
    """Walk framelog lines -> judge inputs (tx families, per-session AoI,
    keyed-b801 flag). Mirrors family_parity.parse_down block collection."""
    fams, enter_sids, has_sid = {}, set(), False
    keyed_b801 = aoi_frames = 0
    pending = buf = sid = None
    for line in lines:
        m = TRIGGER.match(line)
        if m:
            s = SID.search(line)
            sid = s.group(1) if s else None
            if sid:
                has_sid = True
            pending, buf = (m.group(2), m.group(1), int(m.group(3))), b""
            continue
        m = HEXLINE.match(line)
        if m and pending is not None:
            buf += bytes.fromhex(m.group(1).replace(" ", ""))
            if len(buf) >= pending[2]:
                if pending[0] == "tx":
                    k = down_group(buf, len(buf))
                    r = fams.get(k)
                    if r is None:
                        fams[k] = r = [0, pending[1]]
                    r[0] += 1
                    if k.startswith(AOI):
                        aoi_frames += 1
                        if sid:
                            enter_sids.add(sid)
                    if buf[:2] == b"\xb8\x01" and len(buf) >= 6 \
                            and buf[2:6] != b"\x00\x00\x00\x00":
                        keyed_b801 += 1
                pending, buf = None, b""
    return {"fams": fams, "enter_sids": enter_sids, "has_sid": has_sid,
            "keyed_b801": keyed_b801, "aoi_frames": aoi_frames}


def key0_drops(lines):
    """-> (total, ghost, non_ghost); ghost = 14B hex[12:14]==05 / 18B ==0b."""
    total = ghost = 0
    for line in lines:
        m = K0.search(line)
        if not m:
            continue
        total += 1
        n, h = int(m.group(1)), m.group(2)
        if (n == 14 and h[12:14] == "05") or (n == 18 and h[12:14] == "0b"):
            ghost += 1
    return total, ghost, total - ghost


def judge(a, facts_requested, kd):
    """-> [(judge_id, ok, reason)] for M1..M5 + key0-drop."""
    fams = a["fams"]
    missing = [k for k in M1_KEYS if k not in fams]
    if not any(k.startswith(AOI) for k in fams):
        missing.append("9c01|0a")
    res = [("M1", not missing, "missing:" + ",".join(missing) if missing else "")]

    m2 = []
    if "a600" not in fams:
        m2.append("a600")
    if not a["keyed_b801"]:
        m2.append("keyed-b801")
    res.append(("M2", not m2, "missing:" + ",".join(m2) if m2 else ""))

    n_aoi = len(set(k for k in fams if k.startswith(AOI)))
    res.append(("M3", n_aoi >= 2,
                "" if n_aoi >= 2 else "missing:aoi-families>=2"))

    m4 = [k for k in M4_KEYS if k not in fams]
    res.append(("M4", not m4, "missing:" + ",".join(m4) if m4 else ""))

    # two enterWorld segments: two sessions, or two facts requests, or (no
    # sid column in the framelog) two AoI bursts — see cases doc assumption
    second = (len(a["enter_sids"]) >= 2
              or facts_requested >= 2
              or (not a["has_sid"] and a["aoi_frames"] >= 2))
    res.append(("M5", second, "" if second else "missing:second-enterWorld"))

    if kd is None:
        # cluster log missing = no evidence -> fail-closed (audit F1)
        res.append(("key0-drop", False, "missing:cluster-log"))
        return res
    total, ghost, non_ghost = kd
    res.append(("key0-drop", non_ghost == 0,
                "" if non_ghost == 0 else "non-ghost:%d" % non_ghost))
    return res


def main():
    ap = argparse.ArgumentParser(description="P1 five-mainline judge "
                                 "(M1..M5) + key0-drop==0 (ghost-excluded)")
    ap.add_argument("--run", required=True, help="RUNID: run/framelog-<RUNID>.log")
    a = ap.parse_args()
    repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    log = find_log(repo, a.run)
    with open(log, encoding="utf-8", errors="replace") as fh:
        an = analyze(fh)
    facts = find_like(repo, a.run, "facts-ent-%s.jsonl")
    facts_requested = 0
    if facts:
        with open(facts, encoding="utf-8", errors="replace") as fh:
            facts_requested = sum(1 for l in fh if '"entry_requested"' in l)
    clus = find_like(repo, a.run, "cluster-manual-%s.log")
    kd = None
    if clus:
        kd = key0_drops(open(clus, encoding="utf-8", errors="replace"))
    print("p1_mainline run=%s framelog=%s facts=%s cluster=%s"
          % (a.run, log, facts, clus))
    for mid, ok, reason in judge(an, facts_requested, kd):
        print("%s %s%s" % (mid, "PASS" if ok else "FAIL",
                           "" if ok else " " + reason))
    if kd is not None:
        print("key0-drop total=%d ghost=%d non-ghost=%d" % kd)
    bad = [(m, r) for m, ok, r in judge(an, facts_requested, kd) if not ok]
    if not bad:
        print("P1 MAINLINE: PASS M1..M5")
        return 0
    for m, r in bad:
        print("P1 MAINLINE: FAIL %s reason=%s" % (m, r))
    return 1


if __name__ == "__main__":
    sys.exit(main())
