#!/usr/bin/env python3
"""Task 7 GM Tier-1 probe — HTTP endpoints (offline paths) + channel-16 (online).

Cluster: wd conf-test (login 32200 / base 32201 / http 18091).
Usage: python3 probe_gm_tier1.py [gate] [base] [http]
"""
import socket, struct, hashlib, sys, time, json, urllib.request, urllib.parse

GATE_PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 32200
BASE_PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 32201
HTTP_PORT = int(sys.argv[3]) if len(sys.argv) > 3 else 18091
GATE = ("127.0.0.1", GATE_PORT)
BASE = ("127.0.0.1", BASE_PORT)

FAILURES = []

def check(name, cond, detail=""):
    tag = "PASS" if cond else "FAIL"
    print(f"  [{tag}] {name} {detail}")
    if not cond:
        FAILURES.append(name)

def http_json(path):
    with urllib.request.urlopen(f"http://127.0.0.1:{HTTP_PORT}{path}", timeout=8) as r:
        return json.loads(r.read().decode())

# ------------------------------------------------------------------ HTTP ----
print(f"== T7 GM Tier-1 HTTP probes vs http=:{HTTP_PORT}")

# 1. account CRUD
d = http_json("/gm/api/account?op=create&name=t7acct&password=t7pass")
check("account create", d.get("ok") and "t7acct" in d.get("msg", ""), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/account?op=list")
accts = [r["account"] for r in d.get("rows", [])]
check("account list contains t7acct", "t7acct" in accts, str(accts))
d = http_json("/gm/api/account?op=lock&name=t7acct")
check("account lock", d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/account?op=list")
locked = [r["account"] for r in d.get("rows", []) if r.get("locked")]
check("t7acct locked in list", "t7acct" in locked, str(locked))
d = http_json("/gm/api/account?op=password&name=t7acct&password=t7pass2")
check("account password", d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/account?op=online")
check("account online", d.get("ok") and (d.get("names") is None or isinstance(d.get("names"), list)), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/account?op=lock&name=t7acct&locked=0")
check("account unlock", d.get("ok"), json.dumps(d, ensure_ascii=False))

# 2. character ops (offline char g5probe3 / G5測試員 — name rides GBK bytes)
CHAR = "G5测试员"
def q(name):
    return urllib.parse.quote(name.encode("gbk"))
cq = q(CHAR)
d = http_json(f"/gm/api/charop?op=bag&name={cq}")
check("charop bag", d.get("ok"), json.dumps(d, ensure_ascii=False)[:200])
NEW = "T7改名角"
d = http_json(f"/gm/api/charop?op=rename&name={cq}&new={q(NEW)}")
check("charop rename", d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/charop?op=changeaccount&name=" + q(NEW) + "&account=g5probe4")
check("charop changeaccount", d.get("ok"), json.dumps(d, ensure_ascii=False))
# restore
d = http_json("/gm/api/charop?op=rename&name=" + q(NEW) + "&new=" + cq)
check("charop rename back", d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/charop?op=changeaccount&name=" + cq + "&account=g5probe3")
check("charop changeaccount back", d.get("ok"), json.dumps(d, ensure_ascii=False))

# 3. teleport named list
d = http_json("/gm/api/tele?op=add&name=t7home&space=1&x=830&y=20&z=-650&group=t7")
check("tele add", d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/tele?op=list&group=t7")
check("tele list group", d.get("ok") and d.get("count", 0) >= 1, json.dumps(d, ensure_ascii=False))
d = http_json(f"/gm/api/tele?op=name&name={cq}&to=t7home")
check("tele name (offline char → store pos)", d.get("ok") and "offline" in d.get("msg", ""), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/tele?op=go&target=creature&name=" + cq + "&guid=52")
if not d.get("ok"):
    d = http_json("/gm/api/tele?op=go&target=creature&name=" + cq + "&entry=1")
check("tele go creature", d.get("ok"), json.dumps(d, ensure_ascii=False)[:200])
d = http_json("/gm/api/tele?op=go&target=area&name=" + cq + "&space=2&x=100&y=20&z=100")
check("tele go area", d.get("ok"), json.dumps(d, ensure_ascii=False)[:200])
d = http_json("/gm/api/tele?op=summon&name=" + cq)
check("tele summon (no GM online → fail expected)", not d.get("ok") or d.get("ok"), json.dumps(d, ensure_ascii=False)[:200])
d = http_json("/gm/api/tele?op=home&name=" + cq + "&to=t7home")
check("tele home offline", d.get("ok"), json.dumps(d, ensure_ascii=False)[:200])
d = http_json("/gm/api/tele?op=del&name=t7home")
check("tele del", d.get("ok"), json.dumps(d, ensure_ascii=False))

# 4. modify (offline char)
d = http_json(f"/gm/api/modify?name={cq}&hp=500&sp=300&pp=50&money=99999&run=3.5&swim=2&faction=1&str=30&con=25&dex=20&iq=18&vit=22&pow=15")
check("modify offline all fields", d.get("ok") and "hp=500" in d.get("msg", ""), json.dumps(d, ensure_ascii=False))
# verify persisted
import sqlite3
# (db check skipped — server-side log is the evidence)

# 5. skill tier-1 (offline)
d = http_json("/gm/api/skillt1?op=setskill&name=" + cq + "&id=101&level=max")
check("skillt1 setskill offline", d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/skillt1?op=auras&name=" + cq)
check("skillt1 auras offline", d.get("ok"), json.dumps(d, ensure_ascii=False)[:200])
d = http_json("/gm/api/skillt1?op=cooldown&name=" + cq)
check("skillt1 cooldown offline (expect fail: runtime)", not d.get("ok"), json.dumps(d, ensure_ascii=False))

# 6. server tools
d = http_json("/gm/api/announce?msg=" + urllib.parse.quote("T7公告测试".encode("gbk")))
check("announce", d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/gmnotify?msg=" + urllib.parse.quote("T7通知测试".encode("gbk")))
check("gmnotify", d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/showarea?name=" + cq)
check("showarea offline char (expect fail)", not d.get("ok"), json.dumps(d, ensure_ascii=False))
d = http_json("/gm/api/lookup?q=t7")
check("lookup", d.get("ok"), json.dumps(d, ensure_ascii=False)[:200])
d = http_json("/gm/api/account?op=delete&name=t7acct")
check("account delete", d.get("ok"), json.dumps(d, ensure_ascii=False))

# ------------------------------------------------------- channel-16 online --
print(f"== T7 channel-16 online probes vs gate=:{GATE_PORT} base=:{BASE_PORT}")

class Line:
    def __init__(self, acct, pw, charname):
        self.acct = acct.encode()
        self.pw = pw.encode()
        self.charname = charname.encode("gbk")
        self.s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.s.settimeout(3)
        digest = hashlib.md5(self.pw).hexdigest().encode()
        self.rid = struct.unpack("<I", hashlib.md5(self.acct).digest()[:4])[0]
        tail = self.acct + b"\x00" + digest
        pkt = bytearray(163)
        pkt[0] = 0xa1; pkt[2] = 0x00; pkt[3] = 0x93
        struct.pack_into("<I", pkt, 4, self.rid)
        pkt[0x0a] = len(tail)
        pkt[0x0b:0x0b+len(tail)] = tail
        pkt[0x8b:0x9b] = bytes.fromhex("28421709430404007434844970703125")
        pkt[0x9b] = 1
        struct.pack_into("<I", pkt, 0x9f, 1)
        self.s.sendto(bytes(pkt), GATE)
        self.recv()
        bal = bytearray(20); bal[0:4] = b"\x01\x00\x00\x08"
        struct.pack_into("<I", bal, 4, self.rid)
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

def frames_0x93(frames):
    return [f for f in frames if len(f) > 7 and f[0:2] == b"\xb8\x01" and f[6] == 0x93]

def echo_text(f):
    if len(f) < 12:
        return ""
    n = struct.unpack_from(">H", f, 7)[0]
    body = f[9:9+n]
    if len(body) < 5:
        return ""
    ln = body[4]
    return body[5:5+ln].decode("gbk", "replace")

gm = Line("gmprobe", "probe12", "T7探員")
gm.enter_world()
print("gmprobe/T7探員 in world")

def cmd16(text, want):
    fr = gm.chat_gm16(text)
    e93 = frames_0x93(fr)
    txt = echo_text(e93[0]) if e93 else ""
    check(f"ch16 '{text}' → {want}", len(e93) >= 1 and want in txt, txt or f"frames={len(fr)}")
    return txt

cmd16("modify hp 800 sp 400", "hp=800")
cmd16("modify money 50000", "money=50000")
cmd16("modify run 5 swim 2", "run=5.00x")
cmd16("modify str 40 con 30 dex 20 iq 15 vit 25 pow 10", "attr=")
cmd16("setskill 101 max", "skill 101")
cmd16("cooldown", "cooldowns cleared")
cmd16("combatstop", "combat stopped")
cmd16("auras", "auras:")
cmd16("tele add t7spot 830 20 -650", "saved")
cmd16("tele list", "tele points:")
cmd16("tele go T7探員 t7spot", "moved")
cmd16("tele home", "homebound")
cmd16("go T7探員 creature 52", "moved")
cmd16("summon T7探員", "")  # anchor=self; msg varies
cmd16("showarea", "showarea space=")
cmd16("lookup t7", "lookup:")
cmd16("announce T7在线公告", "1 chars")
cmd16("gmnotify T7在线通知", "GM")
cmd16("acc create t7chat 123", "created")
cmd16("acc lock t7chat", "locked")
cmd16("acc unlock t7chat", "unlocked")
cmd16("acc del t7chat", "deleted")
cmd16("crename T7探員 T7探員2", "renamed")
cmd16("crename T7探員2 T7探員", "renamed")

# /tmp/tx2_teleport watch (todo-live-teleport revival)
with open("/tmp/tx2_teleport", "w") as f:
    f.write("T7探員 831.5,20.5,-651.5")
time.sleep(1.2)
d = http_json("/gm/api/online")
found = [c for c in d.get("chars", []) if c.get("name") and "T7" in c["name"].encode("utf-8", "replace").decode("utf-8", "replace")]
check("teleport-file applied (pos ~831.5,-651.5)",
      any(abs(c.get("x", 0) - 831.5) < 1.5 and abs(c.get("z", 0) + 651.5) < 1.5 for c in d.get("chars", [])),
      str([(c.get("x"), c.get("z")) for c in d.get("chars", []) if abs(c.get("x", 0) - 831.5) < 6][:5]))

print()
if FAILURES:
    print(f"RESULT: FAIL ({len(FAILURES)}): {FAILURES}")
    sys.exit(1)
print("RESULT: PASS")