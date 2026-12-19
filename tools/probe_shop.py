#!/usr/bin/env python3
"""probe_shop.py — G14 runtime probe: stall wire 0x80-0x85 round trip.

Flow (vs we cluster 32800/32801, PROBE_GATE/PROBE_BASE env):
  1. login + create char + select → world entry
  2. GM mail $5000 → cash 5000
  3. IE 0x23 touch 桑老头 (SystemTrader spawn) → dialog 打開商店 option
  4. IE 0x23 answer option 1 → dialogShopOpen → s2c 0xA6 greeting +
     0x80 stall_open + 0x58 cash
  5. extract trader wire eid from stall_open body
  6. IE 0x80 use(eid) → 0xA6 + 0x80 + 0x58 again
  7. IE 0x81 turnPage(eid, page0, stamp0) → 0x82 stall_send_semi
     (PYTHON marshal rows [(0,4001,30),(1,4002,30),...])
  8. IE 0x82 detail(eid, page0, pos0) → 0x83 stall_send_full (item 4001
     红花散 price 120)
  9. IE 0x84 sell(eid, page0, pos0, count1, dest0, dest0) → buy from NPC:
     cash 5000→4880 + 0xAE res_insert + 0x58 cash
 10. IE 0x83 buy(eid, page0, pos0, count2) → sell to NPC:
     cash 4880→4940 (2×rpr30) + 0xAF/0xAE + 0x58 cash

Usage: python3 probe_shop.py [acct] [pw] [charname]
"""
import os, socket, struct, hashlib, sys, time, json, urllib.request

acct = (sys.argv[1] if len(sys.argv) > 1 else "shoppProbe").encode()
pw = (sys.argv[2] if len(sys.argv) > 2 else "probe12").encode()
# unique char name per run: GM mail findEntryByName matches the FIRST
# same-name world entry, and stale probe chars linger.
import time as _t
charname = (("Shop测员%s" % _t.strftime("%H%M%S")).encode("gbk"))

GATE = ("127.0.0.1", int(os.environ.get("PROBE_GATE", "32800")))
BASE = ("127.0.0.1", int(os.environ.get("PROBE_BASE", "32801")))
GM = os.environ.get("GM", "http://127.0.0.1:18093")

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
    return bytes([0x02, 0x00, ieId, len(body) & 0xff]) + body

# create char (ignore if exists) + select
s.sendto(b8(bytes([0xC2, len(charname)]) + charname), BASE)
time.sleep(0.3); recvall(0.5)
s.sendto(b8(bytes([0xC3, len(charname)]) + charname), BASE)
frames = recvall(4.0)
print("world entry:", len(frames), "frames")

# GM mail $5000 → cash. The world-entry name encoding differs per cluster:
# the we cluster stores the RAW GBK bytes as the Go string, master stores
# the UTF-8 decode. Try GBK first, then UTF-8; first delivered wins.
try:
    import urllib.parse
    delivered = False
    for to_bytes in (charname, charname.decode("gbk").encode("utf-8")):
        to_q = "".join("%%%02X" % b for b in to_bytes)
        u = GM + "/gm/api/mail?to=" + to_q + "&subject=" + urllib.parse.quote("$5000") + "&body=shop+probe+grant&token=" + __import__("os").environ.get("PROBE_TOKEN","gmtoken123")
        try:
            r = json.load(urllib.request.urlopen(u, timeout=5))
        except Exception as e:
            print("GM mail FAIL:", e)
            continue
        print("GM mail:", r)
        if r.get("delivered"):
            delivered = True
            break
    if not delivered:
        print("FATAL: GM mail not delivered — cash grant failed")
        sys.exit(1)
except SystemExit:
    raise
recvall(0.5)

# --- touch 桑老头: SystemTrader, npcdata clientIndex 122 (01-江南.json) ---
SPAWN = 122
WIRE = struct.pack("<I", SPAWN ^ 0x80000000)
s.sendto(ie(0x23, WIRE), BASE)
f23 = recvall(2.0)
print("IE 0x23 touch spawn", SPAWN, "->", len(f23), "frames")
for f in f23[:8]:
    print("   ", f[:32].hex())

# find the 0xA6 npc_dialog text frame + 打開商店 option value
def parse_a6(f):
    # mercury IE frame or raw varlen: scan for a6 00xx
    if f[0] == 0xA6:
        body = f[3:]
    elif f[:2] == b"\x02\x00" and len(f) > 3 and f[2] == 0xA6:
        body = f[4 + (f[3] & 0xFF) - len(f) + 4:] if False else f[4:]
    else:
        return None
    peid, neid = struct.unpack_from("<II", body, 0)
    n = body[8]
    q = body[9:9+n]
    rest = body[9+n+1:]
    return peid, neid, q, rest

a6found = None
for f in f23:
    p = parse_a6(f)
    if p:
        a6found = p
        break
# option answer: value 1 = 打開商店 (flag 2 shop family single option)
s.sendto(ie(0x23, WIRE + struct.pack("<h", 1)), BASE)
fA = recvall(2.5)
print("IE 0x23 answer opt1 (打開商店) ->", len(fA), "frames")
trader_eid = None
for f in fA:
    print("   ", f[:40].hex())
    # stall_open 0x80 varlen: [80][lenBE16][eid u32][npcNo u16][pages u8][ratio f32][iteminfo]
    if f[0] == 0x80 and len(f) >= 12:
        ln = struct.unpack_from(">H", f, 1)[0]
        if 4 <= ln <= len(f) - 3:
            trader_eid = struct.unpack_from("<I", f, 3)[0]
    if f[0] == 0xA6:
        ln = struct.unpack_from(">H", f, 1)[0]
        body = f[3:3+ln]
        peid, neid = struct.unpack_from("<II", body, 0)
        n = body[8]
        print("    0xA6 npc_dialog: player=%d npc=%d question=%r" % (peid, neid, body[9:9+n].decode("gbk", "replace")))
    if f[0] == 0x58:
        ln = struct.unpack_from(">H", f, 1)[0]
        body = f[3:3+ln]
        eid, cash = struct.unpack_from("<II", body, 0)
        print("    0x58 cash: eid=%d cash=%d" % (eid, cash))

if trader_eid is None:
    print("FATAL: no stall_open 0x80 frame / trader eid")
    sys.exit(1)
print("trader wire eid =", trader_eid)

E = struct.pack("<I", trader_eid)

# --- use() 0x80 ---
s.sendto(ie(0x80, E), BASE)
fU = recvall(2.0)
print("IE 0x80 use ->", len(fU), "frames:", [f[0] for f in fU[:10]])
has = lambda fs, mid: any(f[0] == mid for f in fs)
assert has(fU, 0xA6), "use: no 0xA6 dialog"
assert has(fU, 0x80), "use: no 0x80 stall_open"
assert has(fU, 0x58), "use: no 0x58 cash"

# --- turnPage 0x81: [page u8][stamp u64] ---
s.sendto(ie(0x81, E + bytes([0]) + struct.pack("<Q", 0)), BASE)
fT = recvall(2.0)
print("IE 0x81 turnPage ->", len(fT), "frames:", [f[0] for f in fT[:10]])
semi = None
for f in fT:
    if f[0] == 0x82:
        semi = f
        break
assert semi is not None, "turnPage: no 0x82 stall_send_semi"
ln = struct.unpack_from(">H", semi, 1)[0]
body = semi[3:3+ln]
seid = struct.unpack_from("<I", body, 0)[0]
npcno = struct.unpack_from("<H", body, 4)[0]
page = body[6]
stamp = struct.unpack_from("<Q", body, 7)[0]
py = body[15:]
print("    semi: eid=%#x npcNo=%d page=%d stamp=%d marshal=%s" % (seid, npcno, page, stamp, py.hex()))
# marshal v2 rows: 5b <count> then per row 28 03000000 69<pos> 69<item> 69<cwrap>
assert py[0] == 0x5B, "semi marshal not a list"
nrows = struct.unpack_from("<I", py, 1)[0]
rows = []
off = 5
for i in range(nrows):
    assert py[off] == 0x28, "row %d not tuple" % i
    n = struct.unpack_from("<I", py, off+1)[0]
    assert n == 3
    o = off + 5
    vals = []
    for j in range(3):
        assert py[o] == 0x69, "not int"
        vals.append(struct.unpack_from("<i", py, o+1)[0])
        o += 5
    rows.append(tuple(vals))
    off = o
print("    rows:", rows)
assert rows[0] == (0, 4001, 30), "row0 != (0,4001,30): %r" % (rows[0],)

# --- detail 0x82: [page u8][pos u8] ---
s.sendto(ie(0x82, E + bytes([0, 0])), BASE)
fD = recvall(2.0)
print("IE 0x82 detail ->", len(fD), "frames:", [f[0] for f in fD[:10]])
full = None
for f in fD:
    if f[0] == 0x83:
        full = f
        break
assert full is not None, "detail: no 0x83 stall_send_full"
ln = struct.unpack_from(">H", full, 1)[0]
body = full[3:3+ln]
feid, fnpc, fpage, fpos = struct.unpack_from("<IHBB", body, 0)
# ITEM_INFO at body[8]: 01 presence, packed name, id u16...
assert body[8] == 1, "ITEM_INFO presence != 1"
nlen = body[9]
name = body[10:10+nlen].decode("gbk", "replace")
iid = struct.unpack_from("<H", body, 10+nlen)[0]
pr = struct.unpack_from("<I", body, 14+nlen)[0]
print("    full: eid=%#x page=%d pos=%d item=%d name=%r price=%d" % (feid, fpage, fpos, iid, name, pr))
assert iid == 4001 and pr == 120 and name == "红花散", "detail golden mismatch"

# --- sell 0x84 (玩家向 NPC 買): [page][pos][count u16][destPage][destPos] ---
s.sendto(ie(0x84, E + bytes([0, 0]) + struct.pack("<H", 1) + bytes([0, 0])), BASE)
fS = recvall(2.5)
print("IE 0x84 sell(buy from NPC x1) ->", len(fS), "frames:", [(hex(f[0])) for f in fS[:12]])
cash_after_buy = None
ae = None
for f in fS:
    if f[0] == 0x58:
        ln = struct.unpack_from(">H", f, 1)[0]
        eid2, cash_after_buy = struct.unpack_from("<II", f[3:3+ln], 0)
    if f[0] == 0xAE:
        ae = f
assert cash_after_buy == 4880, "cash after buy != 4880: %r" % cash_after_buy
assert ae is not None, "no 0xAE res_insert"
ln = struct.unpack_from(">H", ae, 1)[0]
body = ae[3:3+ln]
aeid, akind = struct.unpack_from("<I", body, 0)[0], body[4]
# res_insert body: [eid u32][kind u8][ITEM_INFO][page u8][pos u8] — pos is last byte
a_page, a_pos = body[-2], body[-1]
print("    0xAE res_insert: eid=%d kind=%d page=%d pos=%d cash=4880 OK" % (aeid, akind, a_page, a_pos))

# --- buy 0x83 (玩家賣給 NPC): [page][pos][count u16] — sell the 4001 we just bought ---
# golden: 4880 →sell 1×4001@pr/2=60→ 4940
s.sendto(ie(0x83, E + bytes([a_page, a_pos]) + struct.pack("<H", 1)), BASE)
fB = recvall(2.5)
print("IE 0x83 buy(sell to NPC x2) ->", len(fB), "frames:", [(hex(f[0])) for f in fB[:12]])
cash_after_sell = None
for f in fB:
    if f[0] == 0x58:
        ln = struct.unpack_from(">H", f, 1)[0]
        eid2, cash_after_sell = struct.unpack_from("<II", f[3:3+ln], 0)
assert cash_after_sell == 4940, "cash after sell != 4940: %r" % cash_after_sell
print("CASH ROUND TRIP: 5000 -> 4880 (buy 1x4001@120) -> 4940 (sell 2x4001@rpr30) OK")

# --- turnPage again with cached stamp → 0x81 keep ---
s.sendto(ie(0x81, E + bytes([0]) + struct.pack("<Q", stamp)), BASE)
fK = recvall(2.0)
keep = [f for f in fK if f[0] == 0x81]
print("IE 0x81 turnPage(cached stamp) -> keep frames:", len(keep))
assert keep, "no 0x81 stall_send_keep on cached stamp"

# --- retrieve 0x85 ---
s.sendto(ie(0x85, E), BASE)
fR = recvall(2.0)
print("IE 0x85 retrieve ->", len(fR), "frames:", [(hex(f[0])) for f in fR[:10]])
assert any(f[0] == 0x84 for f in fR), "no 0x84 stall_retrieve"

print("PROBE_SHOP PASS")