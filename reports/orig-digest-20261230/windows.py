#!/usr/bin/env python3
"""Window analysis over frames.tsv + events.tsv: world-entry windows, 0x34 audit,
0x80 flag values, teleport windows, Go-stall comparison inputs."""
import struct, collections
from pathlib import Path

D = Path("/tmp/origdigest")
frames = []
for line in open(D / "frames.tsv"):
    t, sock, d, op, nb, hx = line.split("\t")
    frames.append((float(t), int(sock), d, op, int(nb), hx.strip()))
frames.sort()

def show(lo, hi, label, maxrows=200):
    print("== %s ==" % label)
    n = 0
    for t, sock, d, op, nb, hx in frames:
        if lo <= t <= hi:
            if op.startswith("msg_33") or op.startswith("msg_03"):
                continue  # movement spam; counted separately
            print("  %+.3f %s %s %d %s" % (t - lo, d, op, nb, hx[:72]))
            n += 1
            if n >= maxrows:
                print("  ...truncated"); break
    m33 = sum(1 for t, s, dd, op, nb, hx in frames if lo <= t <= hi and op in ("msg_33", "msg_34"))
    m34 = [(t - lo, nb, hx) for t, s, dd, op, nb, hx in frames if lo <= t <= hi and op == "msg_34"]
    print("  [movement 33/34 in window: %d; msg_34: %s]" % (m33, [(round(x,2), nb) for x, nb, _ in m34] or "NONE"))

# entry/teleport anchors: rawIE op_05 (resetEntities) precedes every (re)entry
resets = [t for t, s, d, op, nb, hx in frames if d == "down" and op == "op_05"]
print("reset(0005) anchors:", ["%.3f" % t for t in resets])
for i, r in enumerate(resets):
    show(r - 1.5, r + 6.0, "window %d: entry/reset @ %.3f" % (i, r), 60)

# any 9c01-channel spaceData (0x08) / viewport (0x09) anywhere?
ch0809 = [(t, s, d, op, nb, hx) for t, s, d, op, nb, hx in frames if op in ("msg_08", "msg_09")]
print("== ch9c01 msg_08/09 anywhere ==", len(ch0809))
for r in ch0809[:10]:
    print("   %.3f sock=%d %s %s %d %s" % (r[0], r[1], r[2], r[3], r[4], r[5][:60]))

# all msg_34 occurrences anywhere (context +-1.5s condensed)
m34 = [(t, s, nb, hx) for t, s, d, op, nb, hx in frames if op == "msg_34"]
print("== msg_34 total:", len(m34), "==")
for t, s, nb, hx in m34:
    print("   t=%.3f sock=%d body=%dB %s" % (t, s, nb - 16, hx))
    for t2, s2, d2, op2, nb2, hx2 in frames:
        if abs(t2 - t) < 1.5 and op2 not in ("msg_33", "msg_03", "ping", "ack", "msg_0c"):
            print("      ctx %+.3f %s %s %d" % (t2 - t, d2, op2, nb2))

# rawIE 0x80 loginStatus flags + times
print("== rawIE op_80 loginStatus flags ==")
for t, s, d, op, nb, hx in frames:
    if op == "op_80":
        flag = hx[-2:] if len(hx) >= 8 else "?"
        print("   t=%.3f sock=%d hex=%s flag=0x%s" % (t, s, hx, flag))

# ch9c01 msg_80 status flags (channel-status)
print("== ch9c01 msg_80 status ==")
c80 = collections.Counter()
for t, s, d, op, nb, hx in frames:
    if op == "msg_80":
        # body = pay[7:-9]; hex field is full frame: msgID at byte6 = chars 12:14
        body = bytes.fromhex(hx)[7:-9]
        c80[(s, body[:1].hex(), body[:6])] += 1
for k, v in c80.most_common(12):
    print("   ", k.hex() if isinstance(k, bytes) else k, v)
