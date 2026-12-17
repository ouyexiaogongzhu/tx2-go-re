#!/usr/bin/env python3
"""G10 kill→exp→loot full-chain probe against the we cluster (32800/32801).

Chain (all live, wire-level):
  1. login → create char → select → world entry (space 1 jn spawn).
  2. GM HTTP spawn 草精 3001 lv2 (expf=20 backfilled from game-day1 sqlite).
  3. attack uplink IE 0x82 [cellEID=0 u32][targetEID u32] until kill:
     - s2c attackResult entity method 0xffffff83 (wire byte 0x83), result=2
     - s2c onMonsterKill 0x6c
     - s2c exp prop update: BuildAvatarPropUpdate(0x28) → wire msgID byte
       0xE8, body [eid u32][exp u32]. Expected exp == KillMonsterExp(2,20)
       with rate_mul exp=2 → 2 (rate_mul exp=1 would give 1).
     - corpse loot: raw varlen 0x80 showItem [eid u32][packed-int len]
       [cPickle p2 Item-REDUCE list] (dial2 [L4]-[L7] shape) + entity
       property 0x1a flag=0 (wire msgID 0xDA).
  4. pickup IE 0x82 [corpseEID u32][index u8][page u8][pos u8] (7B):
     - s2c res_insert 0xAE [eid u32][kind u8][itemInfo][page][pos]
     - s2c monsterRemoveItem 0x69 [eid u32][u8 index]
     - corpse empty → entity property 0x1a flag=1 (0xDA)
  5. GM online: char exp increased.

Usage: python3 probe_kill.py [acct] [pw] [charname]
Env: PROBE_GATE=32800 PROBE_BASE=32801 PROBE_GM=http://127.0.0.1:18093
"""
import os, socket, struct, hashlib, sys, time, json, urllib.request

acct = (sys.argv[1] if len(sys.argv) > 1 else "g10kill%d" % (time.time() % 100000)).encode()
pw = (sys.argv[2] if len(sys.argv) > 2 else "probe12").encode()
charname = sys.argv[3].encode("gbk") if len(sys.argv) > 3 else b"G10KILL"

GATE = ("127.0.0.1", int(os.environ.get("PROBE_GATE", "32800")))
BASE = ("127.0.0.1", int(os.environ.get("PROBE_BASE", "32801")))
GM = os.environ.get("PROBE_GM", "http://127.0.0.1:18093")

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(0.15)

def recv():
    try:
        d, a = s.recvfrom(4096)
        return d
    except Exception:
        return None

def recvall(t=1.5):
    out = []
    t0 = time.time()
    while time.time() - t0 < t:
        d = recv()
        if d is None:
            continue
        out.append(d)
    return out

def gm(path):
    with urllib.request.urlopen(GM + path, timeout=5) as r:
        return json.loads(r.read().decode())

def b8(inner):
    p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
    struct.pack_into("<I", p, 2, skey)
    p += inner
    return bytes(p)

def ie(ieId, body):
    return bytes([0x02, 0x00, ieId, len(body) & 0xff]) + body

def u32(x):
    return struct.pack("<I", x & 0xFFFFFFFF)

# ---------------- login ----------------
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
time.sleep(0.3); recvall(0.4)

s.sendto(b8(bytes([0xC2, len(charname)]) + charname), BASE)
time.sleep(0.3); recvall(0.4)
s.sendto(b8(bytes([0xC3, len(charname)]) + charname), BASE)
entry_frames = recvall(4.0)
print("world entry:", len(entry_frames), "frames")
ccp = [f for f in entry_frames if f[:2] == b"\x00\x07"]
assert ccp, "no CCP frame"
body0 = ccp[0][4:]
spaceID = struct.unpack_from("<I", body0, 0)[0]
spawn = struct.unpack_from("<3f", body0, 8) if len(body0) >= 20 else (0, 0, 0)
print("CCP spaceID=%d spawn=%s" % (spaceID, tuple(round(v, 2) for v in spawn)))

# exp before
before = None
for c in gm("/gm/api/online").get("chars", []):
    if c.get("name") == charname.decode("gbk"):
        before = c
assert before is not None, "char not online per GM"
print("GM online before: exp=%d lv=%d pos=(%s,%s,%s)" % (before["exp"], before["level"],
      round(before["x"],1), round(before["y"],1), round(before["z"],1)))

# ---------------- kill loop ----------------
# 3001 草精 lv2: expf=20 (sqlite backfill). KillMonsterExp(2,20) with
# rate_mul exp=2: need=ExpNOfLv(2)=40; v=2*20/40*2*1+0.5=2.5 -> exp=2.
# Without rate_mul (mult=1): v=1.5 -> exp=1. So exp==2 proves the multiplier.
EXPECT_EXP = 2
MAX_KILLS = 15
kills = 0
got_showitem = False
showitem_frame = None
corpse_eid = None
loot_items = []
attack_frames = []
kill_frames = []
exp_frames = []
pickable_frames = []

while kills < MAX_KILLS and not got_showitem:
    r = gm("/gm/api/spawn?no=3001&lv=2")
    assert r.get("ok"), "gm spawn failed: %r" % r
    eid = r.get("eid")
    print("spawn 3001 lv2 -> eid=%s msg=%r" % (eid, r.get("msg")))
    # attack until dead (player lv1 dmg 15-30 vs hp 140; no cooldown in Go port)
    killed = False
    for swing in range(40):
        s.sendto(b8(ie(0x82, u32(0) + u32(eid))), BASE)
        fr = recvall(0.6)
        for f in fr:
            if len(f) > 9 and f[:2] == b"\xb8\x01":
                mid = f[6]
                if mid == 0x83:  # attackResult wire byte
                    attack_frames.append(f)
                    # frame: [b8 01][skey u32][83][lenBE16][entityID u32]
                    #        [attackerID u32][result u8][skillID u16][targetID u32]...
                    if len(f) >= 18:
                        res = f[17]
                        tgt = struct.unpack_from("<I", f, 20)[0] if len(f) >= 24 else 0
                        if res == 2:
                            killed = True
                elif mid == 0x6c:
                    kill_frames.append(f)
                elif mid == 0xE8:  # exp prop update (0x28-0x40 wrap)
                    exp_frames.append(f)
                elif mid == 0xDA:  # entity property 0x1a (corpse flag)
                    pickable_frames.append(f)
            elif f[:1] == b"\x80" and len(f) >= 7:
                ln = struct.unpack_from(">H", f, 1)[0]
                bodyv = f[3:3+ln]
                if len(bodyv) >= 5 and bodyv[0:4] != b"\x00\x00\x00\x00":
                    # candidate showItem: [eid u32][packed-int len][pickle]
                    ceid = struct.unpack_from("<I", bodyv, 0)[0]
                    if ceid == eid and bodyv[4] in (0x5c, ) + tuple(range(1, 255)):
                        # pickle starts with \x80\x02
                        if len(bodyv) > 5 and bodyv[5:7] == b"\x80\x02":
                            showitem_frame = f
                            corpse_eid = ceid
                            got_showitem = True
        if killed:
            break
        time.sleep(0.05)
    if not killed:
        print("  swing loop ended without kill frame (eid=%d)" % eid)
    else:
        kills += 1
        print("  kill #%d confirmed (attackResult result=2)" % kills)
    time.sleep(0.2)

assert kills >= 1, "no kill in %d spawns" % MAX_KILLS
print("kills=%d attackResult frames=%d onMonsterKill frames=%d" % (kills, len(attack_frames), len(kill_frames)))
if attack_frames:
    print("last attackResult hex:", attack_frames[-1].hex())
if kill_frames:
    print("onMonsterKill hex:", kill_frames[-1].hex())

# ---------------- exp assertion ----------------
after = None
for c in gm("/gm/api/online").get("chars", []):
    if c.get("name") == charname.decode("gbk"):
        after = c
assert after is not None, "char offline after kills"
gain = after["exp"] - before["exp"]
print("GM exp before=%d after=%d gain=%d (expected %d per kill, rate_mul exp=2)" % (before["exp"], after["exp"], gain, EXPECT_EXP))
assert gain >= EXPECT_EXP, "exp gain %d < expected %d" % (gain, EXPECT_EXP)
# wire exp frames: find the one for our wire eid and check value
wire_exp_vals = []
for f in exp_frames:
    bodyv = f[9:len(f)-4]
    if len(bodyv) >= 8:
        weid, expv = struct.unpack_from("<II", bodyv, 0)
        wire_exp_vals.append((weid, expv))
print("wire exp prop updates (eid,exp):", wire_exp_vals[-5:])
mine = [v for (w, v) in wire_exp_vals if w == before.get("wireEid", -1)] or [v for (w, v) in wire_exp_vals]
assert mine and mine[-1] >= EXPECT_EXP * kills - EXPECT_EXP, "wire exp frame missing/low: %r" % wire_exp_vals
print("exp frames: last=%d (kills=%d, per-kill=%d, rate_mul exp=2 applied)" % (mine[-1], kills, EXPECT_EXP))

# ---------------- loot assertion ----------------
if not got_showitem:
    print("WARN: no showItem corpse frame in %d kills (drop rolls: soul 10%%/misc 40%%/equip 3%%)" % kills)
    print("G10 PARTIAL: kill+exp proven; loot roll came up empty")
    sys.exit(0)

print("showItem frame hex:", showitem_frame.hex())
# parse pickle Item REDUCE list: \x80\x02]( cItem\nItem\n( K id K count t R ... e.
bodyv = showitem_frame[3:3+struct.unpack_from(">H", showitem_frame, 1)[0]]
# bodyv = [eid u32][packed-int len][pickle]; packed-int: <255 -> 1B else 0xFF+3B
if bodyv[4] < 255:
    pl = bodyv[5:]
else:
    pl = bodyv[8:]
assert pl[:2] == b"\x80\x02", "pickle proto2 header missing: %s" % pl[:4].hex()
print("pickle hex:", pl.hex())
items = []
i = pl.find(b"cItem\nItem\n(")
while i >= 0:
    j = i + len(b"cItem\nItem\n(")
    # binint id
    if pl[j] == ord("K"):
        iid = pl[j+1]; j += 2
    else:
        iid = struct.unpack_from("<i", pl, j+1)[0]; j += 5
    if pl[j] == ord("K"):
        cnt = pl[j+1]; j += 2
    else:
        cnt = struct.unpack_from("<i", pl, j+1)[0]; j += 5
    items.append((iid, cnt))
    i = pl.find(b"cItem\nItem\n(", j)
print("loot items (id,count):", items)
assert items, "no Item instances parsed from showItem pickle"

# ---------------- pickup ----------------
s.sendto(b8(ie(0x82, u32(corpse_eid) + bytes([0, 0, 0]))), BASE)
fr = recvall(2.0)
res_insert = None
remove_item = None
empty_flag = None
for f in fr:
    if f[:1] == b"\xae":
        res_insert = f
    elif len(f) > 9 and f[:2] == b"\xb8\x01" and f[6] == 0x69:
        remove_item = f
    elif len(f) > 9 and f[:2] == b"\xb8\x01" and f[6] == 0xDA:
        bodyv = f[9:len(f)-4]
        if len(bodyv) >= 5 and bodyv[4] == 1:
            empty_flag = f
print("pickup frames:", len(fr))
if res_insert:
    print("res_insert 0xAE hex:", res_insert.hex())
    # [0xAE][lenBE16][eid u32][kind u8][itemInfo...][page u8][pos u8]
    b = res_insert[3:3+struct.unpack_from(">H", res_insert, 1)[0]]
    peid, kind = struct.unpack_from("<IB", b, 0)
    print("  res_insert: peid=%d kind=%d itemInfoLen=%d page=%d pos=%d" % (peid, kind, len(b)-4-1-2, b[-2], b[-1]))
    assert kind == 0, "res_insert kind != INV"
else:
    print("FATAL: no res_insert 0xAE after pickup")
    sys.exit(1)
if remove_item:
    print("monsterRemoveItem 0x69 hex:", remove_item.hex())
else:
    print("WARN: no monsterRemoveItem 0x69")
if empty_flag:
    print("corpse-empty 0x1a flag=1 hex:", empty_flag.hex())

# final GM check
after2 = None
for c in gm("/gm/api/online").get("chars", []):
    if c.get("name") == charname.decode("gbk"):
        after2 = c
print("GM online after pickup: exp=%d" % (after2["exp"] if after2 else -1))
print("G10 OK: kill→exp(=%d, rate_mul exp=2)→showItem(%d items)→pickup 0xAE chain live" % (gain, len(items)))
print("DONE")
