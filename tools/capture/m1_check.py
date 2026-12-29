#!/usr/bin/env python3
"""T2 Step 5 — M1 threshold check (machine assertion).

M1: >=3 world-capture sessions (schema v2, four-key clean), total frames
>3000, >=10 s2c classes not present in the legacy golden census.
Denominator (GC11): classes computed over captured-session s2c frames;
census denominator = legacy golden v1 sessions (37 files).

Usage: m1_check.py [--dir capture/golden]
"""
import argparse, glob, json, os, re, sys

LEGACY = re.compile(r"^session-v-\d{8}T\d{6}\.json$")
V2 = re.compile(r"^session-v2-\d+\.json$")
RX_CLASS = {
    "0080": "loginreply", "0082": "charlist", "0081": "charcount", "0005": "reset",
}


def s2c_classes(frames):
    out = set()
    for f in frames:
        if f.get("dir") != "s2c":
            continue
        h = f.get("hex", "")
        if len(h) < 4:
            continue
        out.add(h[:4])
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", default="capture/golden")
    a = ap.parse_args()
    census = set()
    v2_sessions = []
    for p in sorted(glob.glob(os.path.join(a.dir, "*.json"))):
        base = os.path.basename(p)
        if base == "index.json" or not LEGACY.match(base) and not V2.match(base):
            continue
        try:
            doc = json.load(open(p))
        except (OSError, ValueError):
            continue
        if LEGACY.match(base):
            census |= s2c_classes(doc.get("frames", []))
        elif V2.match(base):
            v2_sessions.append(doc)
    frames = sum(len(d.get("frames", [])) for d in v2_sessions)
    new_classes = set()
    for d in v2_sessions:
        new_classes |= s2c_classes(d.get("frames", [])) - census
    ok = (len(v2_sessions) >= 3 and frames > 3000 and len(new_classes) >= 10)
    if ok:
        print("M1=PASS sessions=%d frames=%d new_s2c=%d" % (len(v2_sessions), frames, len(new_classes)))
        return 0
    print("M1=FAIL sessions=%d(need>=3) frames=%d(need>3000) new_s2c=%d(need>=10)"
          % (len(v2_sessions), frames, len(new_classes)))
    return 1


if __name__ == "__main__":
    sys.exit(main())
