#!/usr/bin/env python3
"""Entry-window op tables (per reset anchor), bb timeline, milestone text scan."""
import re, collections
from pathlib import Path

D = Path("/tmp/origdigest")
frames = []
for line in open(D / "frames.tsv"):
    t, sock, d, op, nb, hx = line.split("\t")
    frames.append((float(t), int(sock), d, op, int(nb), hx.strip()))
frames.sort()
resets = [f[0] for f in frames if f[2] == "down" and f[3] == "op_05"]

SKIP = {"msg_33", "msg_03", "msg_0c", "ping", "ack", "ctl9801"}
for i, r in enumerate(resets):
    win = [f for f in frames if r - 0.8 <= f[0] <= r + 12.0]
    c = collections.Counter()
    for f in win:
        if f[3] in SKIP:
            continue
        c[(f[2], f[3], f[4])] += 1
    print("== anchor %d reset@%.3f ==" % (i, r))
    for k, v in sorted(c.items(), key=lambda x: -x[1])[:22]:
        print("   %s %s %dB x%d" % (k[0], k[1], k[2], v))
    m = [f for f in win if f[3] == "msg_34"]
    print("   msg_34 in window:", len(m))

bb = [f for f in frames if f[3] == "msg_bb"]
print("== msg_bb timeline: first=%.3f last=%.3f total=%d ==" % (bb[0][0], bb[-1][0], len(bb)))
near = collections.Counter()
for r in resets:
    for f in bb:
        if 0 <= f[0] - r <= 60:
            near[round(f[0] - r, 1)] += 1
print("bb within 60s after each reset:", dict(near))
bd = [f for f in frames if f[3] == "msg_bd"]
print("msg_bd total=%d first=%.3f" % (len(bd), bd[0][0]) if bd else "msg_bd total=0")

# milestone text scan (events.tsv note column)
print("== text milestones ==")
for line in open(D / "events.tsv"):
    parts = line.rstrip("\n").split("\t")
    if len(parts) < 7:
        continue
    t, sock, d, c, op, nb, note = parts[0], parts[1], parts[2], parts[3], parts[4], parts[5], "	".join(parts[6:])
    if re.search(r"師|技能|購買|购买|裝備|装备|幻化|銷毀|销毁|死亡|復活|复活|獲得|获得|失敗|成功|離開|离开|下线|下線", note):
        print("  %s %s %s %s" % (t, op, nb, note[:60]))
