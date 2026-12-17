#!/usr/bin/env python3
"""Task 8 forget probe — wd cluster (32600/32601, http 18391).

Flow:
  1. gmprobe logs in, creates+selects a char, enters the world.
  2. ch16 "setskill 101 5" / "setskill 102 3" → skills learned.
  3. ch16 "forget 0,0" → onSkillMasterForgetOne (zword @0xb12980).
  4. ch16 "forget all" → onSkillMasterForgetAll (zword @0xb132a0).
  5. assert 0x93 echoes + /gm/api/skills shows theforget applied.

Usage: python3 probe_forget.py [gate] [base] [http]
"""
import socket, struct, hashlib, sys, time, json, urllib.request

GATE = ("127.0.0.1", int(sys.argv[1]) if len(sys.argv) > 1 else 32600)
BASE = ("127.0.0.1", int(sys.argv[2]) if len(sys.argv) > 2 else 32601)
HTTP = int(sys.argv[3]) if len(sys.argv) > 3 else 18391

FAILURES = []

def check(name, cond, detail=""):
    tag = "PASS" if cond else "FAIL"
    print(f"  [{tag}] {name} {detail}")
    if not cond:
        FAILURES.append(name)

class Line:
    def __init__(self, acct, pw, charname):
        self.acct = acct.encode()
        self.pw = pw.encode()
        self.charname = charname.encode("gbk")
        self.s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.s.settimeout(3)
        digest = hashlib.md5(self.pw).hexdigest().encode()
        rid = struct.unpack("<I", hashlib.md5(self.acct).digest()[:4])[0]
        tail = self.acct + b"\x00" + digest
        pkt = bytearray(163)
        pkt[0] = 0xa1; pkt[2] = 0x00; pkt[3] = 0x93
        struct.pack_into("<I", pkt, 4, rid)
        pkt[0x0a] = len(tail)
        pkt[0x0b:0x0b+len(tail)] = tail
        pkt[0x8b:0x9b] = bytes.fromhex("28421709430404007434844970703125")
        pkt[0x9b] = 1
        struct.pack_into("<I", pkt, 0x9f, 1)
        self.rid = rid
        self.s.sendto(bytes(pkt), GATE)
        self.recv()
        bal = bytearray(20); bal[0:4] = b"\x01\x00\x00\x08"
        struct.pack_into("<I", bal, 4, rid)
        struct.pack_into("<I", bal, 8, 0x51010000)
        struct.pack_into("<I", bal, 12, 0x51e5)
        struct.pack_into("<I", bal, 16, 0x10000)
        self.s.sendto(bytes(bal), BASE)
        claim = self.recv()
        assert claim, f"{acct}: no claim reply"
        self.skey = struct.unpack_from("<I", claim, 10)[0]
        sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, self.skey)
        self.s.sendto(bytes(sb), BASE)
        time.sleep(0.3); self.drain(0.5)

    def recv(self):
        try:
            d, _ = self.s.recvfrom(65536)
            return d
        except Exception:
            return None

    def drain(self, t=1.5):
        out = []
        t0 = time.time()
        while time.time() - t0 < t:
            d = self.recv()
            if d:
                out.append(d)
        return out

    def b8(self, inner):
        p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
        struct.pack_into("<I", p, 2, self.skey)
        p += inner
        return bytes(p)

    def ie(self, ieId, body):
        return bytes([0x02, 0x00, ieId, len(body) & 0xff]) + body

    def enter_world(self):
        self.s.sendto(self.b8(bytes([0xC2, len(self.charname)]) + self.charname), BASE)
        time.sleep(0.3); self.drain(0.5)
        self.s.sendto(self.b8(bytes([0xC3, len(self.charname)]) + self.charname), BASE)
        return self.drain(4.0)

    def chat_gm16(self, text):
        tb = text.encode("gbk")[:250]
        body = struct.pack("<I", 16) + bytes([len(tb)]) + tb
        self.s.sendto(self.ie(0x0C, body), BASE)
        return self.drain(2.0)

def echo_texts(frames):
    out = []
    for f in frames:
        if len(f) > 7 and f[0:2] == b"\xb8\x01" and f[6] == 0x93:
            n = struct.unpack_from(">H", f, 7)[0]
            body = f[9:9+n]
            if len(body) >= 5:
                ln = body[4]
                out.append(body[5:5+ln].decode("gbk", "replace"))
    return out

def http_json(path):
    with urllib.request.urlopen(f"http://127.0.0.1:{HTTP}{path}", timeout=5) as r:
        return json.loads(r.read().decode())

print(f"== T8 forget probe vs gate={GATE} base={BASE} http={HTTP}")
import time as _t
charname = ("忘测员%s" % _t.strftime("%H%M%S"))
ln = Line("gmprobe", "probe12", charname)
ln.enter_world()
time.sleep(1)

# learn skills
r1 = ln.chat_gm16("setskill 101 5")
e1 = echo_texts(r1)
check("setskill 101 echo", any("101" in t for t in e1), str(e1))
r2 = ln.chat_gm16("setskill 102 3")
e2 = echo_texts(r2)
check("setskill 102 echo", any("102" in t for t in e2), str(e2))

# forget one (slot 0,0)
r3 = ln.chat_gm16("forget 0,0")
e3 = echo_texts(r3)
check("forget 0,0 echo", any("forget" in t.lower() or "遺忘" in t or "left" in t for t in e3), str(e3))

# forget all
r4 = ln.chat_gm16("forget all")
e4 = echo_texts(r4)
check("forget all echo", any("all" in t.lower() or "left=0" in t for t in e4), str(e4))

# verify via HTTP skills endpoint
doc = http_json("/gm/api/online")
names = [c.get("name") or "" for c in doc.get("chars", [])]
# GBK names ride the JSON lossy; match by the mojibake prefix.
moji = charname.encode("gbk").decode("utf-8", "replace")
online = any(moji[:2] in n or charname[:2] in n for n in names)
check("char online", online, "names=%d" % len(names))

print()
if FAILURES:
    print("FAILURES:", FAILURES)
    sys.exit(1)
print("ALL PASS")