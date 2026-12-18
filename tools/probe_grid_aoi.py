#!/usr/bin/env python3
"""G2 hook-driven AoI probe — Task L.

Enters the world on the master cluster (32200/32201), keeps the session
alive, then GM-teleports the char to space 2 (野猪王 anchor 559,0,436).
Asserts:
  1. b801 0x06 createEntity frames for space-2 monsters arrive AFTER the
     teleport (delivered by playerGrid.dispatch via aoi.Space reconcile —
     the hook-driven path, not a direct worldValues scan).
  2. Server log shows "grid dispatch: ... sent=N" with N>0 and
     "aoiEnter grid:" lines.

Usage: python3 probe_grid_aoi.py [gate] [base] [acct]
Env: PROBE_GM=http://127.0.0.1:18092 PROBE_TOKEN=gmtoken123
"""
import socket, struct, time, sys, os, json, re, urllib.request

GATE = ("127.0.0.1", int(sys.argv[1]) if len(sys.argv) > 1 else 32200)
BASE = ("127.0.0.1", int(sys.argv[2]) if len(sys.argv) > 2 else 32201)
ACCT = (sys.argv[3] if len(sys.argv) > 3 else "g2probe%d" % (time.time() % 100000)).encode()
GM = os.environ.get("PROBE_GM", "http://127.0.0.1:18092")
TOKEN = os.environ.get("PROBE_TOKEN", "gmtoken123")
LOG = "/tmp/go-cluster-master.log"

FAILURES = []

def check(name, cond, detail=""):
    tag = "PASS" if cond else "FAIL"
    print(f"  [{tag}] {name} {detail}")
    if not cond:
        FAILURES.append(name)

# reuse the exact captured a1 from probe_orig_replay.py (same directory)
A1_HEX = None
_src = os.path.join(os.path.dirname(os.path.abspath(__file__)), "probe_orig_replay.py")
if os.path.exists(_src):
    _txt = open(_src).read()
    _m = re.search(r'A1_HEX = \(\s*((?:"[0-9a-f]+"\s*)+)\)', _txt)
    if _m:
        A1_HEX = "".join(re.findall(r'"([0-9a-f]+)"', _m.group(1)))
if not A1_HEX:
    A1_HEX = ("a1000093cbf8000000002276000000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000453530363232433444373535380000"
              "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
              "00000000000000000000000000000000000000000000000000000000000000000000000000000000000010483e441b288b5cc2f6ec2ab083066b52010001000000")
A1 = bytes.fromhex(A1_HEX)
assert len(A1) == 163, len(A1)

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(0.2)
s.bind(("127.0.0.1", 0))

def tx(port, data):
    s.sendto(data, ("127.0.0.1", port))

rx = []
def collect(tag, t=1.0):
    t0 = time.time()
    while time.time() - t0 < t:
        try:
            d, a = s.recvfrom(65536)
            rx.append((tag, d))
        except socket.timeout:
            pass

# ---- login (same chain as probe_orig_replay) ----
tx(GATE[1], A1)
collect("a1", 1.0)
tx(GATE[1], bytes.fromhex("040100000001"))
collect("0401", 0.5)

key = None
for tag, d in rx:
    if d[:2] == b"\x00\xff" and len(d) >= 14:
        key = struct.unpack_from("<I", d, 10)[0]
        break
rid = 0x5d86
if key is None:
    pkt = bytearray(20)
    pkt[0:2] = b"\x04\x01"
    struct.pack_into("<I", pkt, 2, rid)
    tx(BASE[1], bytes(pkt) + ACCT + b"\x00" * 8)
    collect("bal", 1.5)
    for tag, d in rx:
        if d[:2] == b"\x00\xff" and len(d) >= 14:
            key = struct.unpack_from("<I", d, 10)[0]
            break
if key is None:
    key = ((rid * 0x01010101) ^ 0x52e55202) & 0xFFFFFFFF
print("channel key = %08x" % key)

def b8(inner):
    p = bytearray(6)
    p[0] = 0xb8
    p[1] = 0x01
    struct.pack_into("<I", p, 2, key)
    return bytes(p) + inner

tx(BASE[1], b"\x00\x01" + struct.pack("<I", key))
collect("sb", 1.0)
tx(BASE[1], b8(struct.pack("<I", 0)))
collect("ctr0", 1.0)
tx(BASE[1], b"\x00\x01" + struct.pack("<I", key))
collect("sb2", 0.5)
tx(BASE[1], b8(b"\x08" + b"\xd3" * 8 + struct.pack("<I", 1)))
collect("enableEnt", 2.0)
tx(GATE[1], bytes.fromhex("040100000001"))
collect("0401-2", 0.5)
for ctr in range(1, 13):
    tx(BASE[1], b8(struct.pack("<I", ctr)))
    time.sleep(0.065)
collect("storm", 1.5)

name = b"G2P%d" % (time.time() % 1000000)
tx(BASE[1], b8(bytes([0xC2, len(name)]) + name))
collect("create", 2.5)
tx(BASE[1], b8(bytes([0xC3, len(name)]) + name))
collect("select", 5.0)

n_create_pre = sum(1 for t, d in rx if t == "select" and d[:2] == b"\xb8\x01" and len(d) > 8 and d[6] == 0x06)
print("pre-teleport b801 0x06 createEntity frames: %d" % n_create_pre)

log_size = os.path.getsize(LOG) if os.path.exists(LOG) else 0

# ---- GM teleport to space 2 ----
from urllib.parse import urlencode
qs = urlencode({"token": TOKEN, "op": "go", "target": "area", "name": name.decode(),
               "space": "2", "x": "559", "y": "0", "z": "436"})
url = GM + "/gm/api/tele?" + qs
try:
    with urllib.request.urlopen(url, timeout=8) as r:
        resp = json.loads(r.read().decode())
    print("GM tele resp:", resp.get("ok"), resp.get("msg", ""))
    if not resp.get("ok"):
        FAILURES.append("gm-tele")
except Exception as e:
    print("GM tele ERR", e)
    FAILURES.append("gm-tele")

tele_rx = []
t0 = time.time()
while time.time() - t0 < 6.0:
    try:
        d, a = s.recvfrom(65536)
        tele_rx.append(d)
    except socket.timeout:
        pass

n_create_post = sum(1 for d in tele_rx if d[:2] == b"\xb8\x01" and len(d) > 8 and d[6] == 0x06)
n_leave = sum(1 for d in tele_rx if len(d) > 4 and d[2] == 0x0a)
print("post-teleport frames: %d (b801 0x06 createEntity=%d, 0x0a leaveAoI=%d)" % (len(tele_rx), n_create_post, n_leave))
check("teleport delivered createEntity frames via grid dispatch", n_create_post > 0, f"n={n_create_post}")

# ---- log evidence ----
time.sleep(0.5)
with open(LOG, "rb") as f:
    f.seek(max(0, log_size - 200))
    logtail = f.read().decode("utf-8", "replace")
m = re.findall(r"grid dispatch: ev=(\d+) sent=(\d+) dedup=(\d+) spaceSkip=(\d+) gridN=(\d+)", logtail)
sent_max = max((int(x[1]) for x in m), default=0)
print("log grid dispatch lines since tele:", len(m), "max sent:", sent_max)
check("grid dispatch sent>0 in log (hook-driven delivery proven)", sent_max > 0, f"last={m[-3:] if m else []}")
check("aoiEnter grid log line present", "aoiEnter grid:" in logtail)

s.close()
print("==== %s ====" % ("ALL PASS" if not FAILURES else "FAILURES: %s" % FAILURES))
sys.exit(1 if FAILURES else 0)
