#!/usr/bin/env python3
"""probe_itemattr.py — G16 live probe: /gm/api/item-attr + 0xE0 (wire 0xA0) push.

Logs into the Go cluster (PROBE_GATE/PROBE_BASE, default 32200/32201), creates
+ selects a char, keeps the socket open, then calls the GM endpoint with
polish/dur/attr overrides and captures the 0xA0 attr push. Verifies:
  - frame = b8 01 <skey> A0 <lenBE16=56> <eid u32> <payload 52B> <skey2>
  - payload = [u32 lv][aspect 15B][physique 9B][6xu32 str con dex iq vit pow]
  - attrs match what we set via ?str=..&con=.. (AttribAdd path)
Usage: python3 probe_itemattr.py [acct]
"""
import os, socket, struct, hashlib, sys, time, json, urllib.request, urllib.parse

acct = (sys.argv[1] if len(sys.argv) > 1 else "iaProbe").encode()
pw = b"probe12"
GATE = ("127.0.0.1", int(os.environ.get("PROBE_GATE", "32200")))
BASE = ("127.0.0.1", int(os.environ.get("PROBE_BASE", "32201")))
GM = os.environ.get("GM", "http://127.0.0.1:18092")
CHAR = ("IaChar" + time.strftime("%H%M%S")).encode()

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(3)

def recvall(t=2.0):
    out = []
    t0 = time.time()
    while time.time() - t0 < t:
        try:
            d, a = s.recvfrom(65535)
            out.append(d)
        except Exception:
            pass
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
recvall(1.0)

bal = bytearray(20); bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
s.sendto(bytes(bal), BASE)
claim = recvall(1.5)
newSkey = None
for d in claim:
    if d[:2] == b"\x00\xff" and len(d) >= 14:
        newSkey = struct.unpack_from("<I", d, 10)[0]
        break
assert newSkey, "no claim"
key = newSkey
print("skey = %#x" % key)

sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, key)
s.sendto(bytes(sb), BASE)
time.sleep(0.3); recvall(0.5)

def b8(inner):
    p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
    struct.pack_into("<I", p, 2, key)
    return bytes(p) + inner

s.sendto(b8(bytes([0xC2, len(CHAR)]) + CHAR), BASE)
time.sleep(0.3); recvall(0.5)
s.sendto(b8(bytes([0xC3, len(CHAR)]) + CHAR), BASE)
frames = recvall(4.0)
print("world entry:", len(frames), "frames")
charname = CHAR.decode()

# find player wire eid from a b801 0x06-ish frame or the 9c01 name frame
peid = None
for f in frames:
    if f[0] == 0x9c and f[1] == 0x01 and charname.encode() in f:
        # 9c01 key <ie> ... name — eid not directly here; use 0007 CCP if present
        pass
for f in frames:
    if f[:2] == b"\xb8\x01" and len(f) > 13 and f[6] == 0x00:
        peid = struct.unpack_from("<I", f, 10)[0]
        break
print("player eid guess:", peid)

# GM item-attr: set polish 7, dur 200/326, attrs str=88 con=77 dex=66 iq=55 vit=44 pow=33
q = urllib.parse.urlencode({"name": charname, "slot": 0, "polish": 7, "dur": 200,
                            "mdur": 326, "str": 88, "con": 77, "dex": 66,
                            "iq": 55, "vit": 44, "pow": 33})
r = json.load(urllib.request.urlopen(GM + "/gm/api/item-attr?" + q + "&token=" + __import__("os").environ.get("PROBE_TOKEN","gmtoken123"), timeout=5))
print("GM item-attr:", json.dumps(r, ensure_ascii=False))
assert r.get("ok"), "GM failed"
pushed = r.get("pushed0xE0", 0)
print("pushed bytes:", pushed)

# capture the 0xA0 push
got = recvall(2.5)
a0 = [f for f in got if len(f) > 9 and f[6] == 0xA0]
print("0xA0 frames captured:", len(a0))
ok = False
for f in a0:
    print("  A0 len=%d %s" % (len(f), f.hex()))
    skey1 = struct.unpack_from("<I", f, 2)[0]
    bodylen = struct.unpack_from(">H", f, 7)[0]
    eid = struct.unpack_from("<I", f, 9)[0]
    payload = f[13:13+52]
    lv = struct.unpack_from("<I", payload, 0)[0]
    aspect = payload[4:19]
    physique = payload[19:28]
    attrs = struct.unpack_from("<6I", payload, 28)
    print("  frame: skey=%#x bodylen=%d eid=%d payloadlen=%d" % (skey1, bodylen, eid, len(payload)))
    print("  lv=%d aspect=%s physique=%s" % (lv, aspect.hex(), physique.hex()))
    print("  attrs str,con,dex,iq,vit,pow =", attrs)
    assert bodylen == 56, "bodylen %d != 56" % bodylen
    assert len(payload) == 52, "payload %d != 52" % len(payload)
    # attrs = AttrBaseFinal(base(lv), AttribAdd, grow, lv)
    #        = round(base[i] + add[i] + grow[i]*lv)
    # lv1: base=[6,6,6,6,6,6] (3L+3=6, v11=6), grow=[2.0,1.6,1.2,1.4,1.0,1.0]
    set_attrs = (88, 77, 66, 55, 44, 33)
    grow = (2.0, 1.6, 1.2, 1.4, 1.0, 1.0)
    import math
    def bwrnd(x):
        return int(math.floor(x + 0.5))
    exp = tuple(bwrnd(6 + set_attrs[i] + grow[i] * lv) for i in range(6))
    assert attrs == exp, "attrs %r != expected base+add+grow %r" % (attrs, exp)
    assert len(aspect) == 15 and len(physique) == 9
    ok = True
assert ok, "no valid 0xA0 frame with 52B payload"
print("PROBE_ITEMATTR PASS: 0xE0 push = %dB frame (52B payload), attrs exact" % (13 + 52 + 4))