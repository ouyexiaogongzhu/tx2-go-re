#!/usr/bin/env python3
"""probe_dak.py — Task 13 runtime probe: dak 拍賣六階段 live on wd cluster.

Flow (vs wd cluster 32600/32601, GM 18392; PROBE_GATE/PROBE_BASE/PROBE_GM env):
  1. login + create char + select -> world entry
  2. GM mail $5000 -> cash 5000
  3. GM dak force-phase 1 (OFFER) + open listing (item 4001 price 100)
  4. GM dak bid (offer 500) -> cash 5000-500=4500 + 0x58 push + 0x65 offer frame
  5. GM dak force-phase 2 (PRICE) + price set
  6. GM dak settle -> winner item transfer (0xAE res_insert) + seller payout
  7. GM dak force-phase 5 (INCOME) -> income draw -> cash up + 0x58
  8. GM dak force-phase 6 (OUTDATE) -> phase log + push
  9. GM dak list -> assert slot settled, winner recorded
 10. ch16 "dak list" via IE 0x0C chat -> echo frame

Usage: python3 probe_dak.py [acct] [pw] [charname]
"""
import os, socket, struct, hashlib, sys, time, json, urllib.request, urllib.parse

acct = (sys.argv[1] if len(sys.argv) > 1 else "gmprobe").encode()  # TW2_GM_ACCOUNTS whitelist for ch16
pw = (sys.argv[2] if len(sys.argv) > 2 else "probe12").encode()
charname = (("Dak测员%s" % time.strftime("%H%M%S")).encode("gbk"))

GATE = ("127.0.0.1", int(os.environ.get("PROBE_GATE", "32600")))
BASE = ("127.0.0.1", int(os.environ.get("PROBE_BASE", "32601")))
GM = os.environ.get("PROBE_GM", "http://127.0.0.1:18391")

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

def gm(path):
    u = GM + path + ("&" if "?" in path else "?") + "token=" + __import__("os").environ.get("PROBE_TOKEN","gmtoken123")
    return json.load(urllib.request.urlopen(u, timeout=5))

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
    return bytes([0x02, 0x00, ieId, len(body) & 0xff]) + body

# create char (ignore if exists) + select
s.sendto(b8(bytes([0xC2, len(charname)]) + charname), BASE)
time.sleep(0.3); recvall(0.5)
s.sendto(b8(bytes([0xC3, len(charname)]) + charname), BASE)
frames = recvall(4.0)
print("world entry:", len(frames), "frames")

# GM mail $5000 -> cash
to_q = "".join("%%%02X" % b for b in charname)
r = gm("/gm/api/mail?to=" + to_q + "&subject=" + urllib.parse.quote("$5000") + "&body=dak+probe+grant")
print("GM mail:", r)
if not r.get("delivered"):
    print("FATAL: GM mail not delivered"); sys.exit(1)
recvall(0.5)

CHARQ = "name=" + to_q
PASS = 0; FAIL = 0
def check(name, cond, detail=""):
    global PASS, FAIL
    if cond: PASS += 1; print("PASS", name, detail)
    else: FAIL += 1; print("FAIL", name, detail)

# unique station num per run — slots persist in the bid book across probe
# runs (same round outset), so reuse would hit an already-settled slot.
NUM = 100 + (int(time.time()) % 800)

# 1. force OFFER phase + open listing
r = gm("/gm/api/dak?op=force-phase&p=1")
check("force-phase OFFER", r.get("ok") and r.get("forced") == 1, str(r))
time.sleep(0.4)
r = gm("/gm/api/dak?op=open&num=%d&slot=0&item=4001&price=100&seller=" % NUM + to_q)
check("dak open", r.get("ok") and r.get("open", {}).get("item") == 4001, str(r))

# 2. bid 500 (cash 5000 -> 4500)
r = gm("/gm/api/dak?op=bid&" + CHARQ + "&num=%d&slot=0&offer=500" % NUM)
check("dak bid", r.get("ok") and r.get("bid", {}).get("cash") == 4500, str(r))
fB = recvall(1.5)
has58 = any(f[0] == 0x58 for f in fB)
# 0x65 station-offer rides the b8 entity-method envelope: msgID at offset 6
# (b8 01 skey32 ...) or raw f[0]; scan both.
def has_mid(fs, mid):
    for f in fs:
        if f and f[0] == mid:
            return True
        if len(f) > 6 and f[0] == 0xB8 and f[6] == mid:
            return True
        if len(f) > 3 and f[2] == mid:
            return True
    return False
has65 = has_mid(fB, 0x65)
check("bid 0x58 cash push", has58, "frames=%d" % len(fB))
check("bid 0x65 offer frame", has65, "")

# 3. PRICE phase + set price
r = gm("/gm/api/dak?op=force-phase&p=2")
check("force-phase PRICE", r.get("ok"), str(r))
time.sleep(0.3)
r = gm("/gm/api/dak?op=price&" + CHARQ + "&num=%d&slot=0&price=120" % NUM)
check("dak price", r.get("ok"), str(r))

# 4. settle -> item transfer + seller payout (seller==winner here: 4500-? seller pays price to seller=winner... winner=bidder=char, seller=char => cash net: paid 500 at bid, gets item, seller payout +120)
r = gm("/gm/api/dak?op=settle&num=%d" % NUM)
check("dak settle", r.get("ok") and r.get("settled", 0) >= 1, str(r))
fS = recvall(1.5)
hasAE = has_mid(fS, 0xAE)
check("settle 0xAE res_insert", hasAE, "frames=%d" % len(fS))

# 5. INCOME phase + draw
r = gm("/gm/api/dak?op=force-phase&p=5")
check("force-phase INCOME", r.get("ok"), str(r))
time.sleep(0.3)
r = gm("/gm/api/dak?op=income&" + CHARQ + "&num=%d&slot=0" % NUM)
inc = r.get("income", {})
check("dak income draw", r.get("ok") and inc.get("cash", 0) > 4500, str(r))

# 6. OUTDATE phase
r = gm("/gm/api/dak?op=force-phase&p=6")
check("force-phase OUTDATE", r.get("ok"), str(r))
time.sleep(0.4)

# 7. list assertions
r = gm("/gm/api/dak?op=list")
slots = r.get("slots", [])
check("dak list count", r.get("count", 0) >= 1, str(r.get("count")))
ok_slot = any(x.get("num") == NUM and x.get("slot") == 0 and x.get("settled") and x.get("winner") for x in slots)
check("dak slot settled+winner", ok_slot, str(slots))
check("windows present", len(r.get("windows", {})) == 6, str(r.get("windows")))

# 8. forceday
r = gm("/gm/api/dak?op=forceday")
check("dak forceday", r.get("ok") and r.get("forceday"), str(r))

# 9. ch16 dak list via chat IE 0x0C channel-16: [u32 LE 16][u8 len][text]
txt = b"dak list"
chbody = struct.pack("<I", 16) + bytes([len(txt)]) + txt
s.sendto(ie(0x0C, chbody), BASE)
fC = recvall(2.0)
echo = any(b"dak" in f for f in fC)
check("ch16 dak list echo", echo, "frames=%d" % len(fC))
# ch16 force-phase via chat too
txt2 = b"dak force-phase 6"
s.sendto(ie(0x0C, struct.pack("<I", 16) + bytes([len(txt2)]) + txt2), BASE)
fC2 = recvall(1.5)
check("ch16 dak force-phase echo", any(b"dak" in f or b"phase" in f for f in fC2), "frames=%d" % len(fC2))

# 10. auto phase (force-phase 0)
r = gm("/gm/api/dak?op=force-phase&p=0")
check("force-phase auto", r.get("ok"), str(r))

print("\nRESULT: PASS=%d FAIL=%d" % (PASS, FAIL))
sys.exit(1 if FAIL else 0)