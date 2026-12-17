#!/usr/bin/env python3
"""G4 出生點 live probe — login → create char → select → world entry, then
assert the spawn position in the position-carrying frames:

  1. 0007 createCellPlayer (CCP). plain32 body = [spaceID u32][vehicleID u32]
     [6×f32 pos] (32B). Expected space 1 → jn 江南 birthplace (1582, 1, -302)
     per looks.BirthplaceByClientSpaceNo @0x7eb4a0 (9 rows .data@0x1014c88).
  2. 9c01 channel 0x33 detailedPosition: payload = [u32 6][f32 x][f32 y]
     [f32 z][f32 hx][f32 hy][f32 hz][u32 3][u32 3][u8 1].

Usage: python3 probe_spawn.py [acct] [pw] [charname]
Env: PROBE_GATE (default 32800), PROBE_BASE (default 32801).
"""
import os, socket, struct, hashlib, sys, time

acct = (sys.argv[1] if len(sys.argv) > 1 else "g4spawn%d" % (time.time() % 100000)).encode()
pw = (sys.argv[2] if len(sys.argv) > 2 else "probe12").encode()
charname = sys.argv[3].encode("gbk") if len(sys.argv) > 3 else "G4出生點".encode("gbk")

GATE = ("127.0.0.1", int(os.environ.get("PROBE_GATE", "32800")))
BASE = ("127.0.0.1", int(os.environ.get("PROBE_BASE", "32801")))

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(3)

def recv():
    try:
        d, a = s.recvfrom(4096)
        return d
    except Exception:
        return None

def recvall(t=2.0):
    out = []
    t0 = time.time()
    while time.time() - t0 < t:
        d = recv()
        if d is None:
            continue
        out.append(d)
    return out

digest = hashlib.md5(pw).hexdigest().encode()
rid = struct.unpack("<I", hashlib.md5(acct).digest()[:4])[0]
tail = acct + b"\x00" + digest
pkt = bytearray(163)
pkt[0] = 0xa1; pkt[2] = 0x00; pkt[3] = 0x93
struct.pack_into("<I", pkt, 4, rid)
pkt[0x0a] = len(tail)
pkt[0x0b:0x0b+len(tail)] = tail
pkt[0x8b:0x9b] = bytes.fromhex("28421709430404007434844970703125")
pkt[0x9b] = 1
struct.pack_into("<I", pkt, 0x9f, 1)
s.sendto(bytes(pkt), GATE)
a4 = recv()
print(acct.decode(), "a1 ->", (a4 or b"NONE")[:6].hex())

bal = bytearray(20); bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
s.sendto(bytes(bal), BASE)
claim = recv()
if claim is None:
    print("FATAL: no claim reply"); sys.exit(1)
skey = struct.unpack_from("<I", claim, 10)[0]
print("skey =", hex(skey))

sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, skey)
s.sendto(bytes(sb), BASE)
time.sleep(0.3); recvall(0.5)

def b8(inner):
    p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
    struct.pack_into("<I", p, 2, skey)
    p += inner
    return bytes(p)

# create char (ignore if exists)
s.sendto(b8(bytes([0xC2, len(charname)]) + charname), BASE)
time.sleep(0.3); recvall(0.5)

# select -> world entry
s.sendto(b8(bytes([0xC3, len(charname)]) + charname), BASE)
frames = recvall(4.0)
print("world entry:", len(frames), "frames")

# --- expected birthplace: space 1 -> jn 江南·流云渡 (1582, 1, -302) ---
EXP_POS = (1582.0, 1.0, -302.0)
TOL = 0.5

fails = []

# 1. CCP 0007 frame
ccp = [f for f in frames if f[:2] == b"\x00\x07"]
if not ccp:
    print("FATAL: no 0007 CCP frame"); sys.exit(1)
f0 = ccp[0]
body0 = f0[4:]  # strip [00 07][BE16 len]
spaceID = struct.unpack_from("<I", body0, 0)[0]
vehicleID = struct.unpack_from("<I", body0, 4)[0]
print("CCP 0007: len=%d bodyLen=%d spaceID=%d vehicleID=%d" % (len(f0), len(body0), spaceID, vehicleID))
print("CCP hex:", f0.hex())
assert vehicleID == 0, "vehicleID != 0"
if len(body0) == 32:  # plain32
    pos = struct.unpack_from("<6f", body0, 8)
    print("CCP pos (6×f32):", tuple(round(v, 3) for v in pos))
    for i, axis in enumerate("xyz"):
        if abs(pos[i] - EXP_POS[i]) > TOL:
            fails.append("CCP %s=%r expected %r" % (axis, pos[i], EXP_POS[i]))
else:
    fails.append("CCP bodyLen=%d != 32 (plain32 expected)" % len(body0))

# 2. 9c01 channel 0x33 detailedPosition
dp = [f for f in frames if f[:2] == b"\x9c\x01" and len(f) > 7 and f[6] == 0x33]
if not dp:
    fails.append("no 0x33 detailedPosition frame in entry burst")
else:
    f = dp[0]
    payload = f[7:len(f) - 8]  # strip [9c 01][chkey u32][ieId] ... [seq u32][1]
    n = struct.unpack_from("<I", payload, 0)[0]
    pos = struct.unpack_from("<3f", payload, 4)
    print("0x33 dp: marker=%d pos=%s" % (n, tuple(round(v, 3) for v in pos)))
    print("0x33 hex:", f.hex())
    for i, axis in enumerate("xyz"):
        if abs(pos[i] - EXP_POS[i]) > TOL:
            fails.append("0x33 %s=%r expected %r" % (axis, pos[i], EXP_POS[i]))

# 3. 0x0a avatarUpdate also carries pos [f32 x][f32 z] in the golden pattern —
#    informational only (pattern not byte-locked).
av = [f for f in frames if f[:2] == b"\x9c\x01" and len(f) > 7 and f[6] == 0x0a]
if av:
    print("0x0a avatarUpdate frames:", len(av), "first hex:", av[0].hex())

if fails:
    print("G4 FAIL:")
    for f in fails:
        print("  -", f)
    sys.exit(1)
print("G4 OK: spawn pos == jn birthplace %s in CCP 0007 + 0x33 dp (tol %.1f)" % (EXP_POS, TOL))
print("DONE")
