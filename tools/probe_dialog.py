#!/usr/bin/env python3
"""probe_dialog.py — G5 tail runtime probe: 0xA6 npc_dialog text channel
+ dialog.sqlite grounding + 0x51 options.

Flow (we cluster 32800/32801):
  1. login + create char + select → world entry
  2. IE 0x23 touch 老夫子 (spawn 47, RingQuestNpc, cdata placeID 317)
  3. assert s2c 0xA6 frame: text non-empty, GBK-decodes to the
     dialog.sqlite quest:317 row (「想来这“百兽宴”一定气派非凡吧！」)
  4. assert s2c 0x51 options frame (entClientMethod mthNpcDialog with
     PyPickleNpcOptions blob) present

Usage: python3 probe_dialog.py [acct] [pw]
"""
import os, socket, struct, hashlib, sys, time, sqlite3

acct = (sys.argv[1] if len(sys.argv) > 1 else "dlgProbe").encode()
pw = (sys.argv[2] if len(sys.argv) > 2 else "probe12").encode()
import time as _t
charname = (("Dlg测员%s" % _t.strftime("%H%M%S")).encode("gbk"))

GATE = ("127.0.0.1", int(os.environ.get("PROBE_GATE", "32800")))
BASE = ("127.0.0.1", int(os.environ.get("PROBE_BASE", "32801")))
DIALOG_SQLITE = os.environ.get("TW2_DIALOG_SQLITE",
    "/home/vincent/rea-work/tx2-go-re-we/data/dialog.sqlite")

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
newSkey = struct.unpack_from("<I", claim, 10)[0]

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

s.sendto(b8(bytes([0xC2, len(charname)]) + charname), BASE)
time.sleep(0.3); recvall(0.5)
s.sendto(b8(bytes([0xC3, len(charname)]) + charname), BASE)
frames = recvall(4.0)
print("world entry:", len(frames), "frames")

# --- expected text from dialog.sqlite (grounding source of truth) ---
db = sqlite3.connect("file:%s?mode=ro" % DIALOG_SQLITE, uri=True)
# 老夫子: npcdata spawn 47 → cdata placeID 317 → dialog.sqlite quest:317
row = db.execute("select text from dialog where npc_id='quest:317' limit 1").fetchone()
assert row, "no quest:317 dialog row in dialog.sqlite"
expected_text = row[0]
expected_gbk = expected_text.encode("gbk")
print("dialog.sqlite quest:317 text:", expected_text[:50], "(%d GBK bytes)" % len(expected_gbk))
stats = {k: v for k, v in db.execute("select key, value from stats_coverage").fetchall()
         if k in ("npc_total", "dialog_rows", "quest_npc_links")}
print("sqlite stats:", stats)
assert int(stats["dialog_rows"]) == 2392 and int(stats["npc_total"]) == 1677 \
    and int(stats["quest_npc_links"]) == 10788, "sqlite row counts drifted: %r" % stats

# --- touch 老夫子 spawn 47 ---
SPAWN = 47
WIRE = struct.pack("<I", SPAWN ^ 0x80000000)
s.sendto(ie(0x23, WIRE), BASE)
f23 = recvall(2.5)
print("IE 0x23 touch spawn", SPAWN, "->", len(f23), "frames")

a6 = None
f51 = None
for f in f23:
    if f[0] == 0xA6:
        a6 = f
    # b8 01 client-interface frame with msgID 0x51: [b8 01][a5 u32][51][lenBE16]...
    if f[:2] == b"\xb8\x01" and len(f) > 5 and f[6] == 0x51:
        f51 = f
    # mercFrame 0051 variant
    if f[:2] == b"\x00\x51":
        f51 = f

assert a6 is not None, "no 0xA6 npc_dialog text frame"
ln = struct.unpack_from(">H", a6, 1)[0]
body = a6[3:3+ln]
peid, neid = struct.unpack_from("<II", body, 0)
n = body[8]
q = body[9:9+n]
layer = body[9+n]
pyopts = body[10+n:]
print("0xA6: player=%d npc=%d len=%d layer=%d" % (peid, neid, n, layer))
print("0xA6 text GBK:", q.hex())
print("0xA6 text    :", q.decode("gbk", "replace"))
assert len(q) > 0, "0xA6 text empty"
assert q == expected_gbk, "0xA6 text != dialog.sqlite quest:317 row:\n got %r\nwant %r" % (q, expected_gbk)
# options marshal v2 list
assert pyopts[0] == 0x5B, "0xA6 options not a marshal list: %r" % pyopts[:4].hex()
nopts = struct.unpack_from("<I", pyopts, 1)[0]
print("0xA6 marshal options count:", nopts)

assert f51 is not None, "no 0x51 options frame (entClientMethod mthNpcDialog)"
print("0x51 options frame:", f51[:40].hex())
# PyPickleNpcOptions blob: \x80\x02]q( ... e .
blob = f51[11:] if f51[:2] == b"\xb8\x01" else f51[3:]
print("0x51 blob head:", blob[:16].hex())

print("PROBE_DIALOG PASS: 0xA6 text grounded (dialog.sqlite quest:317) + 0x51 options present")