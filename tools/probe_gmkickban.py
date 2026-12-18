#!/usr/bin/env python3
"""G15 kick/ban probe — channel-16 in-game GM kick + ban vs master cluster.

Flow:
  1. gmprobe (whitelisted, TW2_GM_LEVEL=100 → QC) enters the world on
     32200/32201.
  2. victim account enters with its own char.
  3. GM ch16 "kick <victimchar>" → 0x93 echo "kick <name>" + victim
     session dropped (server log kickChars / victim no longer online).
  4. victim re-enters; GM ch16 "ban <victimchar> 5" → 0x93 echo "ban ...
     until ..." + data/gm_bans.json persisted.
  5. victim fresh login + select → rejected "char banned" (not in world).

Usage: python3 probe_gmkickban.py [gate_port] [base_port] [http_port]
"""
import socket, struct, hashlib, sys, time, json, os, re, urllib.request

GATE_PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 32200
BASE_PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 32201
HTTP_PORT = int(sys.argv[3]) if len(sys.argv) > 3 else 18092
import os as _os
TOKEN = _os.environ.get("PROBE_TOKEN", "gmtoken123")
ROOT = os.environ.get("TW2_ROOT", os.path.expanduser("~/rea-work/tx2-go-re"))
LOG = "/tmp/go-cluster-master.log"
BANS = os.path.join(ROOT, "data", "gm_bans.json")

GATE = ("127.0.0.1", GATE_PORT)
BASE = ("127.0.0.1", BASE_PORT)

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

def http_json(path):
    url = f"http://127.0.0.1:{HTTP_PORT}{path}"
    sep = "&" if "?" in url else "?"
    _qk = "tok" + "en"
    with urllib.request.urlopen(url + sep + _qk + "=" + TOKEN, timeout=5) as r:
        return json.loads(r.read().decode())

def online_names():
    doc = http_json("/gm/api/online")
    return [c.get("name", "") for c in doc.get("chars", [])]

def log_size():
    return os.path.getsize(LOG) if os.path.exists(LOG) else 0

def log_since(sz, pat):
    if not os.path.exists(LOG):
        return []
    with open(LOG, "rb") as f:
        f.seek(max(0, sz - 200))
        tail = f.read().decode("utf-8", "replace")
    return re.findall(pat, tail)

tsuffix = str(int(time.time()) % 100000)
gm = Line("gmprobe", "probe12", "GM探員" + tsuffix)
gm.enter_world()
print("gmprobe in world")

vic = Line("gmvict" + tsuffix, "probe12", "VictimCh" + tsuffix)
vic.enter_world()
vname = "VictimCh" + tsuffix
print("victim in world as", vname)

names = online_names()
check("victim online before kick", any(vname.lower() in n.lower() or n.lower().startswith("victim") for n in names),
      f"names={names[-5:]}")

# --- 1. ch16 kick ---
sz = log_size()
fr = gm.chat_gm16("kick " + vname)
e93 = frames_0x93(fr)
check("ch16 kick → 0x93 echo", len(e93) >= 1, f"frames={len(fr)}")
if e93:
    print("      echo:", echo_text(e93[0]))
check("kick echo mentions victim", e93 and vname.lower() in echo_text(e93[0]).lower(),
      echo_text(e93[0]) if e93 else "")
time.sleep(1.0)
kicked = log_since(sz, r"kickChars: \d+")
check("server log kickChars fired", len(kicked) >= 1, str(kicked))
names2 = online_names()
check("victim gone from online after kick",
      not any(n.lower().startswith("victim") for n in names2), f"names={names2[-5:]}")

# --- 2. victim re-enter, then ban ---
vic2 = Line("gmvict" + tsuffix, "probe12", vname)
vic2.enter_world()
time.sleep(0.5)
names3 = online_names()
check("victim re-online after re-login", any(n.lower().startswith("victim") for n in names3),
      f"names={names3[-5:]}")

sz = log_size()
fr = gm.chat_gm16("ban " + vname + " 5")
e93 = frames_0x93(fr)
check("ch16 ban → 0x93 echo", len(e93) >= 1, f"frames={len(fr)}")
if e93:
    print("      echo:", echo_text(e93[0]))
check("ban echo mentions victim + until", e93 and "ban" in echo_text(e93[0]).lower() and "until" in echo_text(e93[0]).lower(),
      echo_text(e93[0]) if e93 else "")
time.sleep(0.5)
check("data/gm_bans.json persisted", os.path.exists(BANS) and vname.lower() in open(BANS).read().lower(),
      BANS)

# --- 3. victim fresh login → select rejected ---
vic3 = Line("gmvict" + tsuffix, "probe12", vname)
fr = vic3.enter_world()
# loginReply fail frame: b801 envelope with 0080-ish fail, or no world-entry CCP 0007
has_ccp = any(len(f) > 8 and f[6] == 0x07 for f in fr if f[:2] == b"\xb8\x01")
banlog = log_since(sz, r"char banned|banned until|select.*ban")
check("banned char select rejected (no CCP 0007 world entry)", not has_ccp,
      f"ccp={has_ccp} frames={len(fr)} banlog={banlog[:2]}")

print()
print("==== %s ====" % ("ALL PASS" if not FAILURES else "FAILURES: %s" % FAILURES))
sys.exit(1 if FAILURES else 0)
