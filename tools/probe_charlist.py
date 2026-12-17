#!/usr/bin/env python3
"""G13 probe — 0082 charlist empty-name root cause.

Logs in with a fresh account against the we cluster (32800/32801), creates
TWO characters with GBK names via 0xC2, then decodes every 0082/0081 frame
the server pushes, field by field, against:

  client def (3f2feccf.bwpack.xml Account ClientMethods):
    characterDetail(KEY_NAME name, LEVEL lv, APPEARANCE_INFO 15B, PHYSIQUE_INFO 9B)
    characterCount (UINT8 number, UINT8 create, KEY_NAME last)
  dial2 client-verified 0x82 body (gui-charlist-golden-20261122, GUI render):
    [eid u32][nameLen u8][name GBK][lv u8][aspect 15B][physique 9B]  = 30+n
  golden #005 / zword BuildCharacterDetail:
    [charID u32][nameLen u8][name GBK][face u8][look 15B][extra 9B][final u8] = 31+n

Usage: python3 probe_charlist.py [account] [port]
"""
import socket, struct, hashlib, sys, time

acct = (sys.argv[1] if len(sys.argv) > 1 else "g13probe").encode()
GATE = ("127.0.0.1", int(sys.argv[2]) if len(sys.argv) > 2 else 32800)
BASE = ("127.0.0.1", GATE[1] + 1)

# two chars, GBK names: 甲乙 (jia/yi) and 丙丁 (bing/ding)
NAMES = ["甲乙", "丙丁"]
NAMEB = [n.encode("gbk") for n in NAMES]

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(3)

def recv():
    try:
        d, a = s.recvfrom(65536)
        return d
    except Exception:
        return None

def recvall(t=1.5):
    out = []
    t0 = time.time()
    while time.time() - t0 < t:
        d = recv()
        if d is not None:
            out.append(d)
    return out

digest = hashlib.md5(b"probe12").hexdigest().encode()
rid = struct.unpack("<I", hashlib.md5(acct).digest()[:4])[0]

# ---- a1 login (163B, same shape as probe_g5) ----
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
print(acct.decode(), "a1 ->", (a4 or b"NONE")[:8].hex())

# ---- baseAppLogin 20B ----
bal = bytearray(20); bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
s.sendto(bytes(bal), BASE)
claim = recvall(1.0)
claim = [f for f in claim if f[:2] == b"\x00\xff"]
if not claim:
    print("FATAL: no claim reply"); sys.exit(1)
newSkey = struct.unpack_from("<I", claim[0], 10)[0]
print("skey =", hex(newSkey))

# ---- startBusiness pkt1 [00 01][skey] → auth burst ----
sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, newSkey)
s.sendto(bytes(sb), BASE)
burst = recvall(1.5)
print("auth burst:", len(burst), "frames")

def b8(inner):
    p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
    struct.pack_into("<I", p, 2, newSkey)
    p += inner
    return bytes(p)

# ---- create char 1 + char 2 via 0xC2 ----
createFrames = []
for i, nb in enumerate(NAMEB):
    s.sendto(b8(bytes([0xC2, len(nb)]) + nb), BASE)
    time.sleep(0.4)
    fr = recvall(1.0)
    createFrames += fr
    print(f"create #{i+1} {nb!r} -> {len(fr)} frames")

# final charlist push after last create
final = recvall(1.5)
allframes = burst + createFrames + final

def parse_merc(f):
    """mercury [00][id][lenBE16][body] -> (id, body) or None."""
    if len(f) >= 4 and f[0] == 0x00:
        return f[1], f[4:4+struct.unpack_from(">H", f, 2)[0]]
    return None

def decode_0082(body):
    """zword/golden layout: [charID u32][nameLen u8][name][face][look15][extra9][final]."""
    if len(body) < 6:
        return None
    cid = struct.unpack_from("<I", body, 0)[0]
    nlen = body[4]
    if 5 + nlen + 1 + 15 + 9 + 1 != len(body):
        return ("LEN-MISMATCH", cid, nlen, len(body), body.hex())
    name = body[5:5+nlen]
    face = body[5+nlen]
    look = body[6+nlen:21+nlen]
    extra = body[21+nlen:30+nlen]
    fin = body[30+nlen]
    return ("OK", cid, nlen, name, face, look.hex(), extra.hex(), fin)

def decode_0081_client(body):
    """client def characterCount(UINT8 number, UINT8 create, KEY_NAME last)
    with entity-method head [eid u32] first."""
    if len(body) < 5:
        return None
    eid = struct.unpack_from("<I", body, 0)[0]
    number = body[4]
    create = body[5]
    nlen = body[6] if len(body) > 6 else -1
    last = body[7:7+nlen] if nlen >= 0 else b""
    return (eid, number, create, nlen, last, body.hex())

print()
print("==== 0082 characterDetail rows ====")
rows82 = [f for f in allframes if (m := parse_merc(f)) and m[0] == 0x82]
for f in rows82:
    mid, body = parse_merc(f)
    print(f"frame len={len(f)} body len={len(body)}")
    print(f"  hex: {f.hex()}")
    d = decode_0082(body)
    print(f"  decoded: {d}")
    if d and d[0] == "OK":
        cid, nlen, name = d[1], d[2], d[3]
        expect = None
        for nb in NAMEB:
            if name == nb:
                expect = "GBK-OK"
        gbk_match = any(name == nb for nb in NAMEB)
        print(f"  name={name!r} gbk_match={gbk_match} nameLen={nlen} charID={cid}")

print()
print("==== 0081 characterCount frames ====")
rows81 = [f for f in allframes if (m := parse_merc(f)) and m[0] == 0x81]
for f in rows81:
    mid, body = parse_merc(f)
    print(f"frame len={len(f)} body={body.hex()}")
    print(f"  client-parse: {decode_0081_client(body)}")

print()
print("==== other frames in burst ====")
for f in allframes:
    m = parse_merc(f)
    if m and m[0] in (0x06, 0x05, 0x80):
        print(f"  [{m[0]:02x}] len={len(f)} body={m[1].hex()}")
    elif not m:
        print(f"  [?] len={len(f)} hex={f[:24].hex()}")

# ---- select char 2 (the one that should NOT vanish) ----
print()
nb2 = NAMEB[1]
s.sendto(b8(bytes([0xC3, len(nb2)]) + nb2), BASE)
sel = recvall(2.5)
print("select 丙丁 ->", len(sel), "frames")
ccp = [f for f in sel if f[:2] == b"\x00\x07"]
for f in ccp:
    print("CCP 0007 len=", len(f))
    print("  hex:", f.hex())
    body = f[4:]
    if len(body) >= 8:
        space = struct.unpack_from("<I", body, 0)[0]
        f2 = struct.unpack_from("<I", body, 4)[0]
        pos = struct.unpack_from("<6f", body, 8)
        print(f"  spaceID={space} field2={f2} pos={pos}")
print("DONE")