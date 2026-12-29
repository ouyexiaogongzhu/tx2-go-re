#!/usr/bin/env python3
"""T2 Step 5 — client one-directional stream synthesizer (capture-joiner).

Turns one frida probe run (frames jsonl) + the driver marker timeline into a
golden session v2 document: golden v1 frame grammar (t_ms/ts/dir/ch/len/hex)
plus the four mandatory keys (session_epoch/action_id/attempt_id/frame_seq).
Four-key validation runs HERE at generation — a session that would fail
session_schema.py is never written (Step 4 hard gate wired into the writer).

Usage:
  capture-joiner.py synthesize --frames frames_run1.jsonl --markers markers_run1.json \
      --out capture/golden/session-v2-<epoch>.json --epoch <int> --attempt 1 --account v
"""
import argparse, datetime, json, sys, os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from session_schema import KEYS  # single source of truth for key names


def assign_action(t_ms, actions):
    cur = "unknown"
    for a in actions:
        if a["t_ms"] <= t_ms:
            cur = a["action"]
        else:
            break
    return cur


def synthesize(frames_path, markers_path, out, epoch, attempt, account):
    marks = json.load(open(markers_path))
    actions = marks["actions"]
    rows = []
    with open(frames_path) as f:
        for line in f:
            line = line.strip()
            if line:
                rows.append(json.loads(line))
    if not rows:
        sys.exit("joiner: no frames in %s" % frames_path)
    t0 = marks["actions"][0]["t_ms"] if actions else rows[0].get("t_ms", 0)
    frames = []
    quarantined = []
    for r in rows:
        t_ms = r.get("t_ms")
        if t_ms is None:
            quarantined.append(r)
            continue
        ch = "base" if r.get("rport") == 32201 else "login"
        fr = {
            "t_ms": t_ms - t0, "ts": r.get("ts", ""), "dir": r.get("dir", "?"),
            "ch": ch, "len": r.get("len", 0), "hex": r.get("hex", ""),
            "session_epoch": epoch,
            "action_id": assign_action(t_ms - t0, actions),
            "attempt_id": attempt,
            "frame_seq": len(frames),
        }
        missing = [k for k in KEYS if not k in fr or fr[k] is None]
        if missing:  # fail-stop: hard gate — never emit a keyless golden frame
            quarantined.append({"frame": fr, "missing": missing})
            continue
        frames.append(fr)
    if quarantined:
        sys.exit("joiner: %d frame(s) failed four-key gate — fix probe, do not weaken" % len(quarantined))
    doc = {
        "name": os.path.basename(out), "kind": "session", "schema": 2,
        "source": "frida:rolelist_inject.js:%s" % os.path.basename(frames_path),
        "peer": marks.get("peer", ""), "account": account,
        "started": rows[0].get("ts", ""), "ended": rows[-1].get("ts", ""),
        "session_epoch": epoch, "attempt_id": attempt,
        "capture_path": marks.get("capture_path", "host"),
        "fingerprint": marks.get("fingerprint", {}),
        "golden": {"d18": [f["hex"] for f in frames if f["hex"][:4] == "b801" and f["hex"][12:14] == "c0" and f["len"] == 48],
                   "d16": [f["hex"] for f in frames if f["hex"][:4] == "b801" and f["hex"][12:14] == "c3"]},
        "frames": frames,
    }
    with open(out, "w") as f:
        json.dump(doc, f, indent=1, ensure_ascii=False)
    span = frames[-1]["t_ms"] - frames[0]["t_ms"] if frames else 0
    print("session=%s frames=%d actions=%d span_ms=%d" % (
        out, len(frames), len(actions), span))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["synthesize"])
    ap.add_argument("--frames", required=True)
    ap.add_argument("--markers", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--epoch", type=int, required=True)
    ap.add_argument("--attempt", type=int, default=1)
    ap.add_argument("--account", default="v")
    a = ap.parse_args()
    synthesize(a.frames, a.markers, a.out, a.epoch, a.attempt, a.account)


if __name__ == "__main__":
    main()
