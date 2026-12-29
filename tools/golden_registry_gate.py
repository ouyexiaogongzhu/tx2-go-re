#!/usr/bin/env python3
"""GP-10 D2 deep gate: recount golden-session-1222 families from frames.json
and diff them against protocol.json families. Reuses the tools/golden_census.py
pure functions (classify_up/classify_down/down_group); main() is NEVER called
(it writes OUT_JSON outside the repo) and this gate only reads.
Contract: frames.json absent (capture/ untracked) -> print SKIP, exit 0;
sha256 != pinned L0 -> exit 2 (a swapped original must fail, not skip);
any family key/count drift -> print missing/extra/diff tables, exit 1;
everything matches -> exit 0. Default frames.json = SRC_REF under the repo
root; pass an explicit path to check a foreign checkout."""
import hashlib, json, os, sys

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
SRC_REF = "capture/golden-session-1222/analysis/frames.json"
from golden_census import classify_up, classify_down, down_group, EXPECT_SHA

def main():
    src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, SRC_REF)
    if not os.path.exists(src):
        print("SKIP: frames.json absent (untracked): %s" % src)
        return 0
    raw = open(src, "rb").read()
    sha = hashlib.sha256(raw).hexdigest()
    if sha != EXPECT_SHA:
        print("FAIL: frames.json sha256 %s != pinned %s (%s)" % (sha, EXPECT_SHA, src))
        return 2
    got = {}  # (dir, family key) -> [count_recorded, set of (t, hex)]
    for f in json.loads(raw):
        p = bytes.fromhex(f["hex"])
        key = "%s|%d" % (p[:2].hex(), f["len"]) if f["dir"] == "up" else down_group(p, f["len"])
        r = got.setdefault((f["dir"], key), [0, set()])
        r[0] += 1
        r[1].add((f["t"], f["hex"]))
    with open(os.path.join(ROOT, "protocol.json")) as fh:
        proto = json.load(fh)
    want = {}
    for d, fams in (("up", proto["families"]["uplink"]), ("down", proto["families"]["downlink"])):
        for e in fams:
            want[(d, e["key"])] = (e["count_recorded"], e["count_logical"])
    missing = sorted(k for k in want if k not in got)
    extra = sorted(k for k in got if k not in want)
    diff = sorted(k for k in set(want) & set(got) if (want[k][0], want[k][1]) != (got[k][0], len(got[k][1])))
    for d, k in missing:
        print("MISSING %s %s: pinned in protocol.json, absent from recomputed census" % (d, k))
    for d, k in extra:
        print("EXTRA %s %s: recomputed from frames.json, absent from protocol.json" % (d, k))
    for d, k in diff:
        wr, wl = want[(d, k)]
        print("DIFF %s %s: protocol.json rec/log=%d/%d, recomputed=%d/%d" % (d, k, wr, wl, got[(d, k)][0], len(got[(d, k)][1])))
    if missing or extra or diff:
        print("FAIL: families drift vs %s (sha %s...): missing=%d extra=%d diff=%d" % (SRC_REF, sha[:8], len(missing), len(extra), len(diff)))
        return 1
    print("OK: %d families match the recomputed census of %s (sha %s..., %d frames)" % (len(want), SRC_REF, sha[:8], sum(r[0] for r in got.values())))
    return 0

if __name__ == "__main__":
    sys.exit(main())
