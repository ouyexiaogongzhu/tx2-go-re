#!/usr/bin/env python3
"""D18 probe: replay the live tw2.exe 07:59:30 char-select flow that stalled.

a1(acct v) -> baseAppLogin -> claim -> b801 channel -> charlist burst ->
48B VARLEN 0xC0 token frame (" "+md5("v")+"\\0\\0", tail seq=2) -> 62ms polls.

PASS = after the 48B C0 the server draws loginReply(0080 flag=6) + world
entry (0005 RESET / d9/da/c9/e7 load tier / autoEnter), not ack-only.
"""
import socket, struct, time, sys, os, hashlib

GATE = (sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1",
        int(sys.argv[2]) if len(sys.argv) > 2 else 32200)
BASE = (GATE[0], GATE[1] + 1)
ACCT = os.environ.get("D18_ACCT", "v")

A1_HEX = "a1000093cbf8000000002276000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000453530363232433444373535380000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000010483e441b288b5cc2f6ec2ab083066b52010001000000"
A1 = bytes.fromhex(A1_HEX)

OUT = []
RX = []
t0 = time.time()
def log(m):
    line = "[%7.3f] %s" % (time.time() - t0, m)
    print(line, flush=True); OUT.append(line)

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM); s.settimeout(3)
s.bind(("0.0.0.0", 0))
log("probe D18 acct=%s md5=%s" % (ACCT, hashlib.md5(ACCT.encode()).hexdigest()))

def drain(tag, t=1.0):
    end = time.time() + t; n = 0
    while True:
        rem = end - time.time()
        if rem <= 0: break
        s.settimeout(rem)
        try: d, a = s.recvfrom(65536)
        except Exception: break
        n += 1; RX.append(d)
        log("RX %-16s len=%3d %s" % (tag, len(d), d.hex()[:96]))
    if n == 0: log("RX %-16s (none)" % tag)

def tx(tag, data, dest=None):
    s.sendto(data, dest or GATE)
    log("TX %-16s len=%3d %s" % (tag, len(data), data.hex()[:96]))

tx("a1", A1); drain("after-a1", 2.0)

rid = 0x5d86
bal = bytearray(20)
bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
tx("baseAppLogin", bytes(bal), BASE); drain("after-bal", 1.5)

key = None
for d in RX:
    if d[:2] == b"\x00\xff" and len(d) >= 14:
        key = struct.unpack_from("<I", d, 10)[0]; break
if key is None:
    key = ((rid * 0x01010101) ^ 0x52e55202) & 0xFFFFFFFF
    log("WARN no 00ff; computed key=%08x" % key)
else:
    log("channel key = %08x" % key)

def b8(inner):
    p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
    struct.pack_into("<I", p, 2, key)
    return bytes(p) + inner

sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, key)
tx("startBusiness", bytes(sb), BASE); drain("after-sb", 1.5)
tx("b801-ctr0", b8(struct.pack("<I", 0)), BASE); drain("after-ctr0", 1.5)
tx("startBusiness2", bytes(sb), BASE); drain("after-sb2", 0.6)
tx("enableEnt", b8(b"\x08" + b"\xd3" * 8 + struct.pack("<I", 1)), BASE); drain("after-enableEnt", 3.0)
for ctr in range(1, 8):
    tx("b801-ctr%d" % ctr, b8(struct.pack("<I", ctr)), BASE)
    time.sleep(0.065)
drain("after-storm", 2.0)

# ---- D18: the live 48B varlen C0 token frame (seq=2) ----
token = b" " + hashlib.md5(ACCT.encode()).hexdigest().encode() + b"\x00\x00"
# real 48B inner = [C0][len BE16][token][seq] - the 00 is the len HIGH byte
inner = bytes([0xC0]) + struct.pack(">H", len(token)) + token + struct.pack("<I", 2)
frame = b8(inner)
log("D48 frame len=%d %s" % (len(frame), frame.hex()))
tx("D18-C0-token", frame, BASE); drain("after-C0", 6.0)

# ---- the client then polls 10B every 62ms (loading keep-alive) ----
for seq in range(3, 9):
    tx("poll-%d" % seq, b8(struct.pack("<I", seq)), BASE)
    time.sleep(0.062)
drain("after-polls", 3.0)
drain("tail", 2.0)

got_loginreply6 = any(d[:2] == b"\x00\x80" and len(d) > 4 and d[3] == 6 or (b"\x00\x80" in d[:20]) for d in RX)
got_reset = any(d[:1] == b"\x00" and len(d) > 2 and d[1] == 0x05 for d in RX)
log("==== frames RX total: %d ====" % len(RX))
with open("probe_d18_c0.out", "w") as f:
    f.write("\n".join(OUT) + "\n")
print("saved probe_d18_c0.out  loginReply_seen=%s reset_seen=%s" % (got_loginreply6, got_reset))
