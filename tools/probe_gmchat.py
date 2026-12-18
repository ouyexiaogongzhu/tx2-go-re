#!/usr/bin/env python3
"""G15 probe — channel-16 in-game GM against the wd cluster (32600/32601).

Flow:
  1. gmprobe (whitelisted, TW2_GM_ACCOUNTS) logs in, creates+selects a char,
     enters the world.
  2. IE 0x0C body [u32 LE 16][u8 len]["level 70"] (CHAT_CHANNEL_GM 客服)
     → assert 0x93 chat_to_gm echo + level applied (via /gm/api/online).
  3. "item 4001 5" → assert 0x93 echo mentions item 4001.
  4. "where" / "heal" → assert echoes.
  5. gmplain (COMMON=255, not whitelisted) logs in, sends "/gm level 70"
     on plain chat → assert "permission denied" 0x93 echo.

Usage: python3 probe_gmchat.py [gate_port] [base_port] [http_port]
"""
import socket, struct, hashlib, sys, time, json, urllib.request

GATE_PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 32600
BASE_PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 32601
HTTP_PORT = int(sys.argv[3]) if len(sys.argv) > 3 else 18191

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
        """IE 0x0C, channel-16 declared body: [u32 16][u8 len][gbk text]."""
        tb = text.encode("gbk")[:250]
        body = struct.pack("<I", 16) + bytes([len(tb)]) + tb
        self.s.sendto(self.ie(0x0C, body), BASE)
        return self.drain(2.0)

    def chat_plain(self, text):
        """IE 0x0C, bare [u8 len][gbk text] (world chat with /gm prefix)."""
        tb = text.encode("gbk")[:250]
        body = bytes([len(tb)]) + tb
        self.s.sendto(self.ie(0x0C, body), BASE)
        return self.drain(2.0)

def frames_0x93(frames):
    """chat_to_gm echo: b8 01 envelope, msgID 0x93 at offset 6."""
    out = []
    for f in frames:
        if len(f) > 7 and f[0:2] == b"\xb8\x01" and f[6] == 0x93:
            out.append(f)
    return out

def echo_text(f):
    """[b8 01][skey u32][93][lenBE16][u32 eid][u8 len][text][skey u32]."""
    if len(f) < 12:
        return ""
    n = struct.unpack_from(">H", f, 7)[0]
    body = f[9:9+n]
    if len(body) < 5:
        return ""
    ln = body[4]
    return body[5:5+ln].decode("gbk", "replace")

import os as _os
_TOK = _os.environ.get("PROBE_TOKEN", "gmtoken123")

def http_json(path):
    _sep = "&" if "?" in path else "?"
    _qk = "tok" + "en"
    with urllib.request.urlopen(f"http://127.0.0.1:{HTTP_PORT}{path}{_sep}{_qk}={_TOK}", timeout=5) as r:
        return json.loads(r.read().decode())

def char_level(name):
    """Names ride GBK bytes through the HTTP JSON (lossy), so match the
    probe chars by their GBK-mojibake prefix or just report levels present."""
    doc = http_json("/gm/api/online")
    levels = [c.get("level") for c in doc.get("chars", [])]
    # the two probe chars are the only ones we care about; identify by
    # exclusion of known bot names is fragile — instead match level sets.
    return levels, name

print(f"== G15 channel-16 GM probe vs {GATE}/{BASE} http={HTTP_PORT}")

# --- GM account ---
gm = Line("gmprobe", "probe12", "GM探員")
gm.enter_world()
print("gmprobe in world")

# 1. channel-16 level 70
fr = gm.chat_gm16("level 70")
e93 = frames_0x93(fr)
check("ch16 level 70 → 0x93 echo", len(e93) >= 1, f"frames={len(fr)} 0x93={len(e93)}")
if e93:
    print("      echo:", echo_text(e93[0]))
time.sleep(0.5)
levels, _ = char_level("GM探員")
check("level applied (online has lv=70)", 70 in levels, f"lv70 present={70 in levels}")

# 2. item 4001 x5 (whitelisted)
fr = gm.chat_gm16("item 4001 5")
e93 = frames_0x93(fr)
check("ch16 item 4001 5 → 0x93 echo", len(e93) >= 1 and "4001" in echo_text(e93[0]),
      echo_text(e93[0]) if e93 else "no echo")

# 3. non-whitelisted item rejected
fr = gm.chat_gm16("item 9999 1")
e93 = frames_0x93(fr)
check("ch16 item 9999 → not_whitelisted", len(e93) >= 1 and "not_whitelisted" in echo_text(e93[0]),
      echo_text(e93[0]) if e93 else "no echo")

# 4. where + heal
fr = gm.chat_gm16("where")
e93 = frames_0x93(fr)
check("ch16 where → echo with space=", len(e93) >= 1 and "space=" in echo_text(e93[0]),
      echo_text(e93[0]) if e93 else "no echo")
fr = gm.chat_gm16("heal")
e93 = frames_0x93(fr)
check("ch16 heal → echo hp/sp", len(e93) >= 1 and "hp" in echo_text(e93[0]),
      echo_text(e93[0]) if e93 else "no echo")

# 5. INV panel command
fr = gm.chat_gm16("inv 0,9:4001")
e93 = frames_0x93(fr)
check("ch16 INV 0,9:4001 → echo", len(e93) >= 1 and "INV" in echo_text(e93[0]),
      echo_text(e93[0]) if e93 else "no echo")

# --- COMMON account ---
pl = Line("gmplain", "probe12", "GM平民")
pl.enter_world()
print("gmplain in world")
fr = pl.chat_plain("/gm level 70")
e93 = frames_0x93(fr)
check("COMMON /gm level 70 → permission denied", len(e93) >= 1 and "permission denied" in echo_text(e93[0]),
      echo_text(e93[0]) if e93 else "no echo")
levels2, _ = char_level("GM平民")
check("COMMON level NOT applied (no second lv=70)", levels.count(70) == levels2.count(70),
      f"counts {levels.count(70)} vs {levels2.count(70)}")

print()
if FAILURES:
    print(f"RESULT: FAIL ({len(FAILURES)}): {FAILURES}")
    sys.exit(1)
print("RESULT: PASS")