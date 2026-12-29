#!/usr/bin/env python3
"""T2 Step 4 — four-key schema validation (HARD GATE).

Every captured frame must carry session_epoch/action_id/attempt_id/frame_seq.
Frames missing any key are quarantined (written to quarantine/, never counted
in stats) — Review Focus #5. Never mutates the session file itself (GC2).

Usage:
  session_schema.py validate capture/golden/session-v-<n>.json [--quarantine-dir DIR]
"""
import json, os, sys

KEYS = ["session_epoch", "action_id", "attempt_id", "frame_seq"]


def validate(path, quarantine_dir=None):
    doc = json.load(open(path))
    frames = doc.get("frames", [])
    bad, good = [], []
    for fr in frames:
        missing = [k for k in KEYS if k not in fr or fr[k] is None]
        if missing:
            bad.append({"frame": fr, "missing": missing})
        else:
            good.append(fr)
    if bad and quarantine_dir:
        os.makedirs(quarantine_dir, exist_ok=True)
        q = os.path.join(quarantine_dir, os.path.basename(path) + ".quarantine.json")
        with open(q, "w") as f:
            json.dump({"source": path, "reason": "missing four-key(s)", "frames": bad}, f, indent=1)
    return len(frames), len(bad), bad


def main():
    if len(sys.argv) < 3 or sys.argv[1] != "validate":
        sys.exit(__doc__)
    path = sys.argv[2]
    qdir = None
    if "--quarantine-dir" in sys.argv:
        qdir = sys.argv[sys.argv.index("--quarantine-dir") + 1]
    n, m, bad = validate(path, qdir)
    print("frames=%d quarantined=%d" % (n, m))
    for b in bad[:5]:
        print("missing=%s frame_seq=%s" % (b["missing"], b["frame"].get("frame_seq", "?")))
    return 0


if __name__ == "__main__":
    sys.exit(main())
