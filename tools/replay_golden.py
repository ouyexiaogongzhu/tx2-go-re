#!/usr/bin/env python3
"""Gate-3 golden replay — replay a captured real-client session against the
local cluster and assert the response frame sequence.

Reads capture/golden/*.json produced by tools/golden_capture.py:
  kind=frame   → loads the linked session_file, replays the c2s prefix up to
                 and including the golden frame, then asserts doc["expect"].
  kind=session → replays all milestone c2s frames and asserts the observed
                 s2c class sequence contains the captured class sequence in
                 the same order.

Response classes (s2c bare IE frames): 0080 loginReply (flag byte 4),
0082 characterDetail (charlist), 0081 characterCount, 0005 resetEntities.

Usage:
  python3 tools/replay_golden.py capture/golden/d18-c0-login-v.json [host] [port]
Exit 0 = PASS, 1 = FAIL.
"""
import json, os, socket, struct, sys, time

CLASS_BY_PREFIX = [("0082", "charlist"), ("0081", "charcount"),
                   ("0080", "loginreply"), ("0005", "reset"),
                   ("00ff", "claim"), ("a4ff", "loginack"), ("9801", "ack")]


def classify(d):
    h = d.hex()
    for pref, cls in CLASS_BY_PREFIX:
        if h.startswith(pref):
            if cls == "loginreply" and len(d) > 8:
                # loginReply frame [00][80][len BE16][body]; flag = body[4] = pkt[8]
                return "loginreply:flag=%d" % d[8]
            return cls
    if h.startswith("b801") or h.startswith("9c01"):
        return "chanframe"
    return "other"


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "capture/golden/d18-c0-login-v.json"
    host = sys.argv[2] if len(sys.argv) > 2 else "127.0.0.1"
    port = int(sys.argv[3] if len(sys.argv) > 3 else 32200)
    speed = float(os.environ.get("REPLAY_SPEED", "20"))  # t_ms / speed between frames
    doc = json.load(open(path))
    if doc.get("kind") == "frame":
        sdoc = json.load(open(os.path.join(os.path.dirname(path), doc["session_file"])))
        golden = {f["hex"] for f in sdoc["frames"] if f.get("note")}
        if doc["hex"] not in golden:
            # single-frame goldens: locate by hex match in the session
            golden.add(doc["hex"])
        cutoff = None
        for i, f in enumerate(sdoc["frames"]):
            if f["hex"] == doc["hex"] and f["dir"] == "c2s":
                cutoff = i
        if cutoff is None:
            print("REPLAY FAIL: golden frame not found in session c2s frames")
            return 1
        frames = sdoc["frames"][:cutoff + 1]
        expect = doc["expect"]
    else:
        frames = doc["frames"]
        expect = [c + (":flag=6" if c == "loginreply" else "") for c in doc["s2c_classes"]
                  if c not in ("createok",)]

    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.settimeout(0.6)
    observed = []
    t_prev = None
    final = frames[-1]
    print("REPLAY %s (%d c2s frames, %s) -> %s:%d" % (doc["name"], len(frames),
                                                      doc.get("captured", doc.get("started")), host, port))
    for f in frames:
        if f["dir"] != "c2s":
            continue
        if t_prev is not None and speed > 0:
            delay = min(max(f["t_ms"] - t_prev, 0) / 1000.0 / speed, 0.3)
            if delay > 0.01:
                time.sleep(delay)
        t_prev = f["t_ms"]
        dest = (host, port if f["ch"] == "login" else port + 1)
        s.sendto(bytes.fromhex(f["hex"]), dest)
        # drain responses
        end = time.time() + (2.5 if f is final else 0.5)
        while time.time() < end:
            s.settimeout(max(end - time.time(), 0.05))
            try:
                d, _ = s.recvfrom(65536)
            except Exception:
                break
            cls = classify(d)
            observed.append(cls)
            if f is final or cls.startswith("loginreply"):
                print("  TX len=%3d %s.. -> RX %s" % (f["len"], f["hex"][:24], cls))

    # ordered-subset assertion of expect over observed
    obs_seq = [c.split(":")[0] for c in observed]
    missing, i = [], 0
    for e in expect:
        cls = e.split(":")[0]
        flag = None
        if ":" in e and "=" in e:
            flag = e.split("=")[1]
        found = False
        while i < len(observed):
            c = observed[i]
            i += 1
            if c.split(":")[0] == cls and (flag is None or c.endswith("flag=" + flag)):
                found = True
                break
        if not found:
            missing.append(e)
        else:
            print("  OK %s (at rx#%d)" % (e, i))
    if missing:
        print("REPLAY FAIL %s: missing expected responses after golden frame: %s"
              % (doc["name"], ", ".join(missing)))
        print("OBSERVED: %s" % " | ".join(observed[-40:]))
        return 1
    print("REPLAY PASS %s: all %d expected responses seen in order" % (doc["name"], len(expect)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
