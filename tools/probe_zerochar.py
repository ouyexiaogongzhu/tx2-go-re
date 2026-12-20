#!/usr/bin/env python3
"""D3 zero-char probe — ORIG/Go login->charlist frame truth for a FRESH account.

Replays the real tw2.exe sequence (probe_orig_replay.py shape, a1 built the
probe_charlist.py way so the account name is fresh) and then pokes exactly the
two degenerate packets M0 saw the poisoned client send:
  - createRole with EMPTY name  (b8 c2 00)
  - selectCharacter with name "\x00" (b8 c3 01 00)

Usage: python3 tools/probe_zerochar.py [gate_host] [gate_port] [acct]
  defaults: 127.0.0.1 32200 d3z1
Env: PROBE_OUT=<path> saves the transcript there (default probe_zerochar.out).
"""
import socket, struct, hashlib, sys, time, os

GATE = (sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1",
        int(sys.argv[2]) if len(sys.argv) > 2 else 32200)
BASE = (GATE[0], GATE[1] + 1)
acct = (sys.argv[3] if len(sys.argv) > 3 else "d3z1").encode()
OUT_PATH = os.environ.get("PROBE_OUT", "probe_zerochar.out")

OUT = []
t0 = time.time()

def log(msg):
    line = "[%7.3f] %s" % (time.time() - t0, msg)
    print(line, flush=True)
    OUT.append(line)

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(3)
s.bind(("0.0.0.0", 0))
log("sock %s:%d gate=%s:%d base=%s:%d acct=%r" % (s.getsockname()[0], s.getsockname()[1], GATE[0], GATE[1], BASE[0], BASE[1], acct))

def drain(tag, t=1.5):
    end = time.time() + t
    n = 0
    while True:
        rem = end - time.time()
        if rem <= 0:
            break
        s.settimeout(rem)
        try:
            d, a = s.recvfrom(65536)
        except socket.timeout:
            break
        except OSError:
            break
        n += 1
        log("RX %-16s len=%3d %s" % (tag, len(d), d.hex()))
    if n == 0:
        log("RX %-16s (none)" % tag)

def tx(tag, data, dest=None):
    dest = dest or GATE
    s.sendto(data, dest)
    log("TX %-16s len=%3d %s -> %s:%d" % (tag, len(data), data.hex(), dest[0], dest[1]))

# ---- 1. a1 login (fresh account, probe_charlist.py a1 shape) ----
digest = hashlib.md5(b"probe12").hexdigest().encode()
rid = struct.unpack("<I", hashlib.md5(acct).digest()[:4])[0]
tail = acct + b"\x00" + digest
a1 = bytearray(163)
a1[0] = 0xa1; a1[2] = 0x00; a1[3] = 0x93
struct.pack_into("<I", a1, 4, rid)
a1[0x0a] = len(tail)
a1[0x0b:0x0b+len(tail)] = tail
a1[0x8b:0x9b] = bytes.fromhex("28421709430404007434844970703125")
a1[0x9b] = 1
struct.pack_into("<I", a1, 0x9f, 1)
tx("a1", bytes(a1))
drain("after-a1", 2.5)

# ---- 2. 6B ack ----
tx("0401-6B", bytes.fromhex("040100000001"))
drain("after-0401", 0.6)

# ---- 3. baseAppLogin 20B -> claim skey ----
bal = bytearray(20); bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
tx("baseAppLogin", bytes(bal), BASE)
drain("after-bal", 2.0)

key = None
# scan transcript for claim frame (00 ff ... skey@10)
for line in OUT:
    if "RX after-bal" in line and " len=" in line:
        hexpart = line.rsplit(" ", 1)[1]
        try:
            d = bytes.fromhex(hexpart)
        except ValueError:
            continue
        if d[:2] == b"\x00\xff" and len(d) >= 14:
            key = struct.unpack_from("<I", d, 10)[0]
            break
if key is None:
    key = ((rid * 0x01010101) ^ 0x52e55202) & 0xFFFFFFFF
    log("WARN no 00ff claim; computed key=%08x" % key)
else:
    log("channel key = %08x" % key)

def b8(inner):
    p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
    struct.pack_into("<I", p, 2, key)
    return bytes(p) + inner

# ---- 4. startBusiness ----
sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, key)
tx("startBusiness", bytes(sb), BASE)
drain("after-sb", 1.5)

# ---- 5. b801 ctr=0 ----
tx("b801-ctr0", b8(struct.pack("<I", 0)), BASE)
drain("after-ctr0", 1.5)

# ---- 6. startBusiness2 ----
tx("startBusiness2", bytes(sb), BASE)
drain("after-sb2", 0.6)

# ---- 7. enableEntities 19B: 08 d3*8 seq=1  (charlist trigger) ----
tx("enableEnt", b8(b"\x08" + b"\xd3" * 8 + struct.pack("<I", 1)), BASE)
drain("after-enableEnt", 4.0)   # zero-char charlist lands here

# ---- 8. reliable retry storm ctr=1..6 ----
for ctr in range(1, 7):
    tx("b801-ctr%d" % ctr, b8(struct.pack("<I", ctr)), BASE)
    time.sleep(0.065)
drain("after-storm", 1.5)

# ---- 9. EMPTY-name createRole: b8 c2 00 ----
tx("create-C2-empty", b8(bytes([0xC2, 0])), BASE)
drain("after-c2-empty", 3.0)

# ---- 10. selectCharacter name="\x00": b8 c3 01 00 ----
tx("select-C3-nul", b8(bytes([0xC3, 1, 0])), BASE)
drain("after-c3-nul", 5.0)

# ---- 11. tail drain ----
drain("tail", 2.0)

log("==== frames RX total: %d ====" % sum(1 for l in OUT if l.count("RX") and "(none)" not in l))
with open(OUT_PATH, "w") as f:
    f.write("\n".join(OUT) + "\n")
print("saved", OUT_PATH)
