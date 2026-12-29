#!/usr/bin/env python3
"""p1_mainline_test.py — self-check for p1_mainline judges (M1..M5 + key0-drop).

Synthetic framelog lines covering each mainline; asserts PASS/FAIL and the
exact `missing:<key>` reason strings, plus ghost-excluded key0-drop counting.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from p1_mainline import analyze, judge, key0_drops

T = "2026-12-26T22:24:17.%03d"


def frame(sid, direction, payload, n=[0]):
    """One framelog block: `(NB)` trigger line + 16-byte-per-line hex lines."""
    n[0] += 1
    out = ["%s INFO framelog sid=%s n=%d op=0x0 dir=%s origin=synth mode=gate "
           "clientInterface(b801) (%dB)" % (T % 0, sid, n[0], direction,
                                            len(payload))]
    for i in range(0, len(payload), 16):
        out.append("%s INFO framelog     %s"
                   % (T % 0, " ".join("%02x" % b for b in payload[i:i + 16])))
    return out


def lines_of(frames):
    out = []
    for f in frames:
        out.extend(f)
    return out


def tx(sid, payload):
    return frame(sid, "tx", payload)

K = b"\x2e\xc9\x7e\xc9"  # nonzero channel key


def good_run_frames():
    return [
        tx("s1", b"\xa4\xff" + b"\x00" * 38),
        tx("s1", b"\x00\x80" + b"\x00" * 10),
        tx("s1", b"\x00\x81" + b"\x00" * 10),
        tx("s1", b"\x00\x82" + b"\x00" * 10),
        tx("s1", b"\x00\x05" + b"\x00" * 10),
        tx("s1", b"\x00\x06" + b"\x00" * 10),
        tx("s1", b"\x00\x07" + b"\x00" * 10),
        tx("s1", b"\x00\x08" + b"\x00" * 10),
        tx("s1", b"\x9c\x01" + K + b"\x0a" + b"\x00" * 42),   # 9c01|0a|49
        tx("s1", b"\x9c\x01" + K + b"\x0a" + b"\x00" * 75),   # 9c01|0a|82
        tx("s1", b"\xa6\x00" + b"\x8c\x02\x00\x00\x00"),
        tx("s1", b"\xb8\x01" + K + b"\xa6\x00" + b"\x00" * 3),  # keyed companion
        tx("s2", b"\x9c\x01" + K + b"\x0a" + b"\x00" * 42),   # second session enter
        tx("s2", b"\x98\x01" + K + b"\x00" * 27),             # 9801|33 (33B)
        tx("s2", b"\x00\x0f" + b"\x00" * 10),
    ]


a = analyze(lines_of(good_run_frames()))
res = {mid: (ok, reason) for mid, ok, reason
       in judge(a, facts_requested=0, kd=(0, 0, 0))}
for mid in ("M1", "M2", "M3", "M4", "M5"):
    assert res[mid][0], (mid, res[mid][1])

# M1: empty log (obs-6bb39c6c shape — no mainline tx) misses every key
a0 = analyze([])
res = {mid: (ok, reason) for mid, ok, reason
       in judge(a0, facts_requested=1, kd=(0, 0, 0))}
for mid in ("M1", "M2", "M3", "M4", "M5"):
    assert not res[mid][0], mid
assert res["M1"][1] == "missing:0080,0081,0082,0005,0006,0007,0008,9c01|0a", \
    res["M1"][1]
assert res["M2"][1] == "missing:a600,keyed-b801", res["M2"][1]
assert res["M3"][1] == "missing:aoi-families>=2", res["M3"][1]
assert res["M4"][1] == "missing:9801|33,0008,000f", res["M4"][1]
assert res["M5"][1] == "missing:second-enterWorld", res["M5"][1]

# M2: a600 present but companion b801 unkeyed (zero channel key) must fail
f = [tx("s1", b"\xa6\x00" + b"\x00" * 5),
     tx("s1", b"\xb8\x01" + b"\x00" * 4 + b"\xa6\x00")]
a = analyze(lines_of(f))
res = {mid: (ok, reason) for mid, ok, reason
       in judge(a, facts_requested=0, kd=(0, 0, 0))}
assert not res["M2"][0] and res["M2"][1] == "missing:keyed-b801", res["M2"]

# M5: single session, but 2 facts entry_requested rows -> pass
f = good_run_frames()[:11]  # s1 only
a = analyze(lines_of(f))
res = {mid: (ok, reason) for mid, ok, reason
       in judge(a, facts_requested=2, kd=(0, 0, 0))}
assert res["M5"][0], res["M5"]

# key0-drop: ghosts excluded (14B op=0x05, 18B op=0x0b); non-ghost counted
CL = ["[gate] x key0-drop tag=t len=14 hex=b801000000000500010000000000",
      "[gate] x key0-drop tag=t len=18 hex=b801000000000b000100000000000000",
      "[gate] x key0-drop tag=t len=44 hex=" + "00" * 44]
assert key0_drops(CL) == (3, 2, 1), key0_drops(CL)
res = {mid: (ok, reason) for mid, ok, reason
       in judge(analyze(lines_of(good_run_frames())), 0, key0_drops(CL))}
assert not any(mid == "key0-drop" and ok for mid, ok, _ in
               judge(analyze(lines_of(good_run_frames())), 0, key0_drops(CL)))
bad = [m for m, ok, _ in judge(analyze(lines_of(good_run_frames())), 0,
                               key0_drops(CL)) if not ok]
assert bad == ["key0-drop"] and "non-ghost:1" in [
    r for m, ok, r in judge(analyze(lines_of(good_run_frames())), 0,
                            key0_drops(CL)) if m == "key0-drop"], bad

# F1: cluster log missing (kd=None) -> key0-drop fail-closed
res = {mid: (ok, reason) for mid, ok, reason
       in judge(analyze(lines_of(good_run_frames())), 0, None)}
assert not res["key0-drop"][0], res["key0-drop"]
assert res["key0-drop"][1] == "missing:cluster-log", res["key0-drop"]

# ghost-only key0-drop stays clean
res = {mid: (ok, reason) for mid, ok, reason
       in judge(analyze(lines_of(good_run_frames())), 0, key0_drops(CL[:2]))}
assert res["key0-drop"][0], res["key0-drop"]

print("p1_mainline_test OK: M1..M5 judges + key0-drop ghost exclusion")
