#!/usr/bin/env python3
"""byte-parity replay driver — replays the golden-1222 client uplink against
an isolated Go cluster and captures every RX datagram with relative t.

Golden ground truth: capture/golden-session-1222/analysis/frames.json
(ORIG tw2106serverc v1.1, real tw2.exe client, char 顶顶顶顶地方 created
in-session @t=360.522 → auto world entry @361.532).

Usage: replay_golden_client.py [gate_host] [gate_port] [acct] [out.json] [window_s]
"""
import json
import socket
import struct
import sys
import time
import uuid

GATE = (sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1",
        int(sys.argv[2]) if len(sys.argv) > 2 else 32600)
ACCT = (sys.argv[3] if len(sys.argv) > 3 else ("bp" + uuid.uuid4().hex[:6]))
OUT = sys.argv[4] if len(sys.argv) > 4 else "/tmp/bp_replay.json"
WINDOW = float(sys.argv[5]) if len(sys.argv) > 5 else 35.0
BASE = (GATE[0], GATE[1] + 1)

A1_HEX = (
    "a1000093cbf800000000227600000000000000000000000000000000000000000000000000000000000000000000"
    "00000000000000000000000000000000000000000000000000000000004535303632324334443735353800000000"
    "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
    "000010483e441b288b5cc2f6ec2ab083066b52010001000000"
)
A1 = bytes.fromhex(A1_HEX)
NAME = bytes.fromhex("b6a5b6a5b6a5b6a5b5d8b7bd")  # 顶顶顶顶地方 GBK (golden-1222)

RX = []          # [(t_rel, hex)]
T0 = time.time()
C2_AT = [None]


def log(msg):
    print("[%7.3f] %s" % (time.time() - T0, msg), flush=True)


def pump(dur):
    """recv for dur seconds, recording every datagram."""
    end = time.time() + dur
    while True:
        rem = end - time.time()
        if rem <= 0:
            return
        s.settimeout(rem)
        try:
            d, a = s.recvfrom(65536)
        except socket.timeout:
            return
        except OSError:
            return
        RX.append((round(time.time() - T0, 4), d.hex()))
        log("RX len=%3d %s" % (len(d), d.hex()))


def tx(tag, data, dest=None):
    dest = dest or GATE
    s.sendto(data, dest)
    if tag == "create-C2":
        C2_AT[0] = time.time() - T0
    log("TX %-14s len=%3d %s -> %s:%d" % (tag, len(data), data.hex(), dest[0], dest[1]))


s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(3)
s.bind(("0.0.0.0", 0))
log("replay acct=%s gate=%s:%d base=%s:%d window=%.1fs" % (ACCT, GATE[0], GATE[1], BASE[0], BASE[1], WINDOW))

# ---- 1. a1 login (golden 163B shape; account swapped for isolation) ----
a1 = bytearray(A1)
acc = ACCT.encode()
a1[12:16] = struct.pack(">I", len(acc) + 1)
a1[16:16 + len(acc)] = acc
tx("a1", bytes(a1))
pump(2.0)

a4 = None
for t, hx in RX:
    if hx.startswith("a4ff") and len(hx) >= 34:
        a4 = hx
base = BASE
if a4:
    b = bytes.fromhex(a4)
    ip = "%d.%d.%d.%d" % (b[11], b[12], b[13], b[14])
    port = struct.unpack_from(">H", b, 15)[0]
    if port and ip not in ("0.0.0.0", ""):
        base = (ip, port)
log("base -> %s:%d" % base)

tx("0401-6B", bytes.fromhex("040100000001"))
pump(0.6)

bal = bytearray(20)
bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, 0x5d86)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
tx("baseAppLogin", bytes(bal), base)
pump(1.5)

key = None
for t, hx in RX:
    if hx.startswith("00ff") and len(hx) >= 28:
        key = struct.unpack_from("<I", bytes.fromhex(hx), 10)[0]
        break
if key is None:
    key = ((0x5d86 * 0x01010101) ^ 0x52e55202) & 0xFFFFFFFF
    log("WARN no 00ff claim; computed key")
log("channel key = %08x" % key)


def b8(inner):
    p = bytearray(6)
    p[0] = 0xB8
    p[1] = 0x01
    struct.pack_into("<I", p, 2, key)
    return bytes(p) + inner


sb = bytearray(6)
sb[0:2] = b"\x00\x01"
struct.pack_into("<I", sb, 2, key)
tx("startBusiness", bytes(sb), base)
pump(1.5)
tx("b801-ctr0", b8(struct.pack("<I", 0)), base)
pump(1.5)
tx("startBusiness2", bytes(sb), base)
pump(0.6)
tx("enableEnt", b8(b"\x08" + b"\xd3" * 8 + struct.pack("<I", 1)), base)
pump(3.0)
tx("0401-2", bytes.fromhex("040100000001"), base)
pump(0.6)
for ctr in range(1, 13):
    tx("b801-ctr%d" % ctr, b8(struct.pack("<I", ctr)), base)
    time.sleep(0.065)
pump(2.0)

# ---- golden C2 create: b8|key| c2 0016 0c <name12> <9 params>, tail b6 000000 ----
c2 = b8(bytes.fromhex("c200160c") + NAME + bytes.fromhex("02010000803f000201") + bytes.fromhex("b6"))
tx("create-C2", c2, base)
log("C2 sent at t=%.4f (t0 anchor)" % C2_AT[0])
pump(2.0)

# ---- client reliable pump: 10B empty bundles @60ms until window end ----
ctr = 13
end = time.time() + WINDOW
while time.time() < end:
    tx("", b8(struct.pack("<I", ctr % 256)), base)
    ctr += 1
    pump(0.06)

json.dump({"acct": ACCT, "gate": list(GATE), "base": list(base), "key": key,
           "c2_t": C2_AT[0], "rx": RX}, open(OUT, "w"))
log("saved %s (%d rx frames)" % (OUT, len(RX)))
