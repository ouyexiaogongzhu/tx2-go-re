#!/usr/bin/env python3
"""Gate-2 anti-silence fuzz — sweep every C→S IE id × shape against the
local cluster and assert each probe gets a response or a loud unknownIe
log. Silent cases are the D16/D17/D18 onion root cause (unseen packet
shapes mis-routed/dropped without a trace).

Shapes (all sent on the b801 business channel after a real login, plus an
envelope-level shape):
  bare       b8 01 <key> [id][4B body]
  varlen     b8 01 <key> [id][len BE16=4][4B body]
  unwrapped  [id][8B body]  (no b8 envelope — envelope-level routing)

Response = any datagram back within the drain window. Loud = a new
"unknown IE 0x.."/"unknownIe"-ish line appended to the gate framelog.
Caveat: logUnknownIe prints at most once per minute (global rate limit,
server_core.go npcAliasWarnAt) — so no-rx candidates get a paced
confirmation send (waits out the window) before being declared silent.

Usage:
  python3 tools/probe_unknown_ie.py [host] [port]      (default 127.0.0.1 32200)
Env: FUZZ_ACCT (default w3fuzz), FUZZ_LOG (default log/gate.log),
     FUZZ_DRAIN (drain seconds, default 0.35), FUZZ_CONFIRM=0 to skip phase 2.
Exit 0 = no silent case, 1 = silent cases found (list printed).
"""
import glob, hashlib, os, socket, struct, sys, time

HOST = sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1"
PORT = int(sys.argv[2] if len(sys.argv) > 2 else 32200)
BASE = (HOST, PORT + 1)
GATE = (HOST, PORT)
ACCT = os.environ.get("FUZZ_ACCT", "w3fuzz").encode()
DRAIN = float(os.environ.get("FUZZ_DRAIN", "0.35"))

# dispatchIE dedicated case arms (server_login.go) — ids that can swallow
# malformed bodies WITHOUT reaching the default logUnknownIe arm.
CASE_IDS = {0x01, 0x02, 0x03, 0x07, 0x08, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
            0x10, 0x11, 0x12, 0x14, 0x15, 0x16, 0x23, 0x25,
            0x26, 0x27, 0x28, 0x2B, 0x2C, 0x2D, 0x2E,
            0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89}

LOGF = os.environ.get("FUZZ_LOG", "log/gate.log")


def log_size():
    try:
        return os.path.getsize(LOGF)
    except OSError:
        return 0


def new_log_lines(offset):
    out = []
    try:
        with open(LOGF, "r", errors="replace") as f:
            f.seek(offset)
            out = f.read().splitlines()
    except OSError:
        pass
    return out


s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(DRAIN)
s.bind(("0.0.0.0", 0))
print("FUZZ unknown-IE sweep acct=%s -> %s:%d (log=%s)" % (ACCT.decode(), HOST, PORT, LOGF))


def drain(t=None):
    end = time.time() + (DRAIN if t is None else t)
    rx = []
    while time.time() < end:
        s.settimeout(max(end - time.time(), 0.05))
        try:
            d, _ = s.recvfrom(65536)
            rx.append(d)
        except Exception:
            break
    return rx


def tx(data, dest=None):
    s.sendto(data, dest or BASE)


# ---- session setup (real-client flow, cf. probe_d18_c3) ----
digest = hashlib.md5(b"probe12").hexdigest().encode()
rid = struct.unpack("<I", hashlib.md5(ACCT).digest()[:4])[0]
tail = ACCT + b"\x00" + digest
pkt = bytearray(163)
pkt[0] = 0xA1; pkt[2] = 0x00; pkt[3] = 0x93
struct.pack_into("<I", pkt, 4, rid)
pkt[0x0A] = len(tail)
pkt[0x0B:0x0B + len(tail)] = tail
pkt[0x8B:0x9B] = bytes.fromhex("28421709430404007434844970703125")
pkt[0x9B] = 1
struct.pack_into("<I", pkt, 0x9F, 1)
tx(bytes(pkt), GATE); drain(2.0)

bal = bytearray(20)
bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51E5)
struct.pack_into("<I", bal, 16, 0x10000)
tx(bytes(bal), BASE); rx = drain(1.5)

key = None
for d in rx:
    if d[:2] == b"\x00\xff" and len(d) >= 14:
        key = struct.unpack_from("<I", d, 10)[0]; break
if key is None:
    print("FATAL: no 00ff claim — no session"); sys.exit(2)


def b8(inner):
    p = bytearray(6); p[0] = 0xB8; p[1] = 0x01
    struct.pack_into("<I", p, 2, key)
    return bytes(p) + inner


sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, key)
tx(bytes(sb)); drain(1.0)
tx(b8(struct.pack("<I", 0))); drain(1.0)
print("session up key=%08x — sweeping 256 ids x 3 shapes" % key)

results = {}   # (id, shape) -> ("rx", n) | ("log",) | ("silent?",)
base_off = log_size()
last_unknown_print = 0.0

SHAPES = ("bare", "varlen", "unwrapped")


def probe_one(iid, shape, off):
    global last_unknown_print
    if shape == "bare":
        data = b8(bytes([iid]) + b"\x00" * 4)
    elif shape == "varlen":
        data = b8(bytes([iid, 0x00, 0x04]) + b"\x00" * 4)
    else:
        data = bytes([iid]) + b"\x00" * 8
    tx(data)
    rx = drain()
    lines = new_log_lines(off)
    for ln in lines:
        if "unknown IE" in ln or "unknownIe" in ln or "unknown base envelope" in ln:
            last_unknown_print = time.time()
            break
    if rx:
        results[(iid, shape)] = ("rx", len(rx))
    elif any("unknown IE" in ln or "unknownIe" in ln or "unknown base envelope" in ln for ln in lines):
        results[(iid, shape)] = ("log",)
    else:
        results[(iid, shape)] = ("silent?",)


off = base_off
for shape in SHAPES:
    for iid in range(256):
        probe_one(iid, shape, off)
        off = log_size()

cands = sorted(k for k, v in results.items() if v[0] == "silent?")
print("phase 1 done: rx=%d log=%d silent-candidates=%d" % (
    sum(1 for v in results.values() if v[0] == "rx"),
    sum(1 for v in results.values() if v[0] == "log"), len(cands)))

# ---- phase 2: paced confirmation (rate-limit window is 60s) ----
if cands and os.environ.get("FUZZ_CONFIRM", "1") != "0":
    for (iid, shape) in cands:
        wait = 61.0 - (time.time() - last_unknown_print)
        if wait > 0:
            time.sleep(wait)
        probe_one(iid, shape, log_size())
        v = results[(iid, shape)]
        print("confirm %s 0x%02x -> %s" % (shape, iid, v[0]))
        if v[0] == "silent?":
            # one more retry after a full window before declaring silence
            wait = 61.0 - (time.time() - last_unknown_print)
            if wait > 0:
                time.sleep(wait)
            probe_one(iid, shape, log_size())
            v = results[(iid, shape)]

silent = sorted(k for k, v in results.items() if v[0] == "silent?")
suppressed = sorted(k for k, v in results.items() if v[0] == "silent?")

print("---- SILENT CASES (no response AND no unknownIe log) ----")
for (iid, shape) in silent:
    print("SILENT 0x%02x %s dedicated_case=%s" % (iid, shape, iid in CASE_IDS))
print("total silent: %d" % len(silent))
sys.exit(1 if silent else 0)
