#!/usr/bin/env python3
"""G5/G7 runtime probe — world entry then NPC dialog (IE 0x23) + quest accept
(IE 0x25) against the cluster ports (default 32400/32401; we cluster =
32800/32801 via PROBE_GATE/PROBE_BASE env).

G1 Task 2 addition: dumps the 0007 CCP frame hex and asserts field2
(2nd u32 = vehicleID) == 0 in every mode (TW2_CCP_MODE=plain32|orig155|
zword739).

Usage: python3 probe_g5.py [acct] [pw] [charname]
"""
import os, socket, struct, hashlib, sys, time

acct = (sys.argv[1] if len(sys.argv) > 1 else "g5probe").encode()
pw = (sys.argv[2] if len(sys.argv) > 2 else "probe12").encode()
charname = sys.argv[3].encode("gbk") if len(sys.argv) > 3 else "G5测试员".encode("gbk")

GATE = ("127.0.0.1", int(os.environ.get("PROBE_GATE", "32400")))
BASE = ("127.0.0.1", int(os.environ.get("PROBE_BASE", "32401")))

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(3)

def recv(drain=False):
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
newSkey = struct.unpack_from("<I", claim, 10)[0]
print("skey =", hex(newSkey))

sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, newSkey)
s.sendto(bytes(sb), BASE)
time.sleep(0.3); recvall(0.5)

def b8(inner):
    p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
    struct.pack_into("<I", p, 2, newSkey)
    p += inner
    return bytes(p)

def ie(ieId, body):
    # mercury IE packet: [02 00][id][len][body]
    return bytes([0x02, 0x00, ieId, len(body) & 0xff]) + body

# create char (ignore if exists)
s.sendto(b8(bytes([0xC2, len(charname)]) + charname), BASE)
time.sleep(0.3); recvall(0.5)

# select -> world entry
s.sendto(b8(bytes([0xC3, len(charname)]) + charname), BASE)
frames = recvall(4.0)
print("world entry:", len(frames), "frames")
ccp = [f for f in frames if f[:2] == b"\x00\x07"]
print("CCP 0007 frames:", len(ccp), ("len=%d" % len(ccp[0])) if ccp else "")

# --- G1 Task 2: CCP mode evidence — hex dump + field2(vehicleID)==0 assert ---
mode = os.environ.get("TW2_CCP_MODE", "") or "plain32(default)"
if not ccp:
    print("FATAL: no 0007 frame captured"); sys.exit(1)
f0 = ccp[0]
body0 = f0[4:]  # strip [00 07][BE16 len]
spaceID = struct.unpack_from("<I", body0, 0)[0]
field2 = struct.unpack_from("<I", body0, 4)[0]
print("CCP mode=%s frameLen=%d bodyLen=%d spaceID=%d field2(vehicleID)=%d"
      % (mode, len(f0), len(body0), spaceID, field2))
print("CCP hex:", f0.hex())
assert field2 == 0, "field2 (vehicleID) != 0: %d" % field2
if mode.startswith("plain32"):
    assert len(body0) == 32, "plain32 body %d != 32" % len(body0)
elif mode.startswith("orig155"):
    assert len(body0) == 617, "orig155 body %d != 617" % len(body0)
    assert body0[32:34] == b"\x00\x46", "orig155 attr marker missing"
elif mode.startswith("zword739"):
    assert len(body0) > 0x40, "zword739 body too short: %d" % len(body0)
print("CCP field2/mode asserts OK")

# --- G5a: NPC dialog click. IE 0x23 body = [u32 LE wireNPCID], wire = spawn^0x80000000.
# spawn 47 = 老夫子 RingQuestNpc (data/npc/01-江南.json placeId 317)
WIRE47 = struct.pack("<I", 47 ^ 0x80000000)
s.sendto(ie(0x23, WIRE47), BASE)
f23 = recvall(2.0)
print("IE 0x23 touch -> ", len(f23), "frames")
for f in f23[:8]:
    print("   ", f[:28].hex())

# --- G5b: quest accept. IE 0x25 body = [u32 wireNPC][u16 questID]. quest 1 = 商人的请求 req1.
QID = 11
s.sendto(ie(0x25, WIRE47 + struct.pack("<H", QID)), BASE)
f25 = recvall(2.5)
print("IE 0x25 accept q=%d ->" % QID, len(f25), "frames")
for f in f25[:10]:
    print("   ", f[:32].hex())

# --- G5c: dialog option answer (len>=6 path): [u32 wireNPC][u16 optionValue]
s.sendto(ie(0x23, WIRE47 + struct.pack("<h", 0)), BASE)
fa = recvall(2.0)
print("IE 0x23 answer opt0 ->", len(fa), "frames")
for f in fa[:6]:
    print("   ", f[:28].hex())

print("DONE")