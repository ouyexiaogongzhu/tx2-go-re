#!/usr/bin/env python3
"""ORIG/Go real-client flow replay probe — Vincent tw2.exe sequence 2026-12-18.

Replays the EXACT frame sequence the real client sent to the Go cluster
(log /tmp/go-cluster-master.log 00:28:16, peer 192.168.100.183:48421):

  a1 (163B, acct v, machine E50622C4D7558)  -> a4ff
  040100000001 (6B)
  baseAppLogin (20B, rid 0x5d86)            -> 00ff claim + 9801 x2
  [00 01 key] startBusiness                 -> ?
  b801 key 00000000 (10B empty bundle ctr=0)
  [00 01 key] again
  b801 key 08 d3d3d3d3d3d3d3d3 01000000 (19B enableEntities seq=1)
  040100000001
  b801 key ctr=1..N (10B reliable retries, 65ms apart)
  b801 key C2 <nameLen> <name GBK>   (create)
  b801 key C3 <nameLen> <name GBK>   (select)

Usage: python3 probe_orig_replay.py [gate_host] [gate_port] [acct] [base_host] [base_port]
  defaults: 127.0.0.1 32200 vprobe 127.0.0.1 32201
Env: PROBE_A1=<hex> overrides the a1 bytes (account/machine of the capture).
"""
import socket, struct, time, sys, os

GATE = (sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1",
        int(sys.argv[2]) if len(sys.argv) > 2 else 32200)
ACCT = (sys.argv[3] if len(sys.argv) > 3 else "vprobe").encode()
BASE = (sys.argv[4] if len(sys.argv) > 4 else "127.0.0.1",
        int(sys.argv[5]) if len(sys.argv) > 5 else 32201)

A1_HEX = os.environ.get("PROBE_A1", "").strip()
if not A1_HEX:
    # exact a1 from the Go log capture (acct "v", machine E50622C4D7558)
    A1_HEX = ("a1000093cbf8000000002276000000000000000000000000000000000000000000000000000000000000000000"
              "000000000000000000000000000000000000000000000000000000000000453530363232433444373535380000"
              "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
              "000000000010483e441b288b5cc2f6ec2ab083066b52010001000000")
A1 = bytes.fromhex(A1_HEX)
assert len(A1) == 163, len(A1)

OUT = []
RXFRAMES = []
t0 = time.time()

def log(msg):
    line = "[%7.3f] %s" % (time.time() - t0, msg)
    print(line, flush=True)
    OUT.append(line)

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(3)
s.bind(("0.0.0.0", 0))
log("sock bound %s:%d -> gate %s:%d base %s:%d" % (s.getsockname()[0], s.getsockname()[1], GATE[0], GATE[1], BASE[0], BASE[1]))

def drain(tag, t=1.0):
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
        RXFRAMES.append(d)
        log("RX %-14s len=%3d %s" % (tag, len(d), d.hex()))
    if n == 0:
        log("RX %-14s (none)" % tag)

def tx(tag, data, dest=None):
    dest = dest or GATE
    s.sendto(data, dest)
    log("TX %-14s len=%3d %s -> %s:%d" % (tag, len(data), data.hex(), dest[0], dest[1]))

# ---- 1. a1 login ----
tx("a1", A1)
drain("after-a1", 2.0)

# find the a4 frame; extract baseApp ip:port
a4 = None
for d in RXFRAMES:
    if d[:2] == b"\xa4\xff":
        a4 = d
base = (GATE[0], GATE[1] + 1)
if a4 and len(a4) >= 17:
    ip = "%d.%d.%d.%d" % (a4[11], a4[12], a4[13], a4[14])  # network order on wire
    port = struct.unpack_from(">H", a4, 15)[0]
    if port and ip not in ("0.0.0.0", "") and os.environ.get("D16_FOLLOW_A4"):
        base = (ip, port)
    log("a4 baseApp addr -> %s:%d (skey=%s)" % (base[0], base[1], a4[19:23].hex()))
else:
    log("no a4 parsed; using %s:%d" % base)

# ---- 2. 6B ack ----
tx("0401-6B", bytes.fromhex("040100000001"))
drain("after-0401", 0.6)

# ---- 3. baseAppLogin 20B (rid 0x5d86 like the real client) ----
rid = 0x5d86
bal = bytearray(20)
bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
tx("baseAppLogin", bytes(bal), base)
drain("after-bal", 1.5)

# ---- 4. claim -> newSkey ----
key = None
for d in RXFRAMES:
    if d[:2] == b"\x00\xff" and len(d) >= 14:
        key = struct.unpack_from("<I", d, 10)[0]
        break
if key is None:
    key = ((rid * 0x01010101) ^ 0x52e55202) & 0xFFFFFFFF
    log("WARN no 00ff claim seen; computed newSkey=%08x" % key)
else:
    log("channel key = %08x" % key)

def b8(inner):
    p = bytearray(6)
    p[0] = 0xb8
    p[1] = 0x01
    struct.pack_into("<I", p, 2, key)
    return bytes(p) + inner

# ---- 5. startBusiness [00 01 key] ----
sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, key)
tx("startBusiness", bytes(sb), base)
drain("after-sb", 1.5)

# ---- 6. 10B empty bundle ctr=0 ----
tx("b801-ctr0", b8(struct.pack("<I", 0)), base)
drain("after-ctr0", 1.5)

# ---- 7. startBusiness again ----
tx("startBusiness2", bytes(sb), base)
drain("after-sb2", 0.6)

# ---- 8. 19B enableEntities: 08 d3*8 seq=1 ----
tx("enableEnt", b8(b"\x08" + b"\xd3" * 8 + struct.pack("<I", 1)), base)
drain("after-enableEnt", 3.0)

# ---- 9. 0401 again ----
tx("0401-2", bytes.fromhex("040100000001"), base)
drain("after-0401-2", 0.6)

# ---- 10. reliable retry storm ctr=1..12 @65ms ----
for ctr in range(1, 13):
    tx("b801-ctr%d" % ctr, b8(struct.pack("<I", ctr)), base)
    time.sleep(0.065)
drain("after-storm", 2.0)

# ---- 11. D16: real-client 24B varlen C3 select (no create) ----
# b8 01 key c3 00 <len BE16=nl+1> <nameLen> <name GBK> <seq u32>
name = (os.environ.get("D16_NAME") or "B86A748768").encode("gbk")
seq = 0x6e
inner = bytes([0xC3, 0x00]) + struct.pack(">H", 1 + len(name)) + bytes([len(name)]) + name + struct.pack("<I", seq)
tx("select-C3-varlen", b8(inner), base)
drain("after-select", 6.0)

# ---- 12. D16b: nonexistent name -> expect 0080 loginReply(3), not silence ----
name2 = (os.environ.get("D16_NAME2") or "NOCHAR999").encode("gbk")
inner2 = bytes([0xC3, 0x00]) + struct.pack(">H", 1 + len(name2)) + bytes([len(name2)]) + name2 + struct.pack("<I", seq + 1)
tx("select-C3-missing", b8(inner2), base)
drain("after-select-missing", 4.0)

# ---- 13. trailing drain for late world-entry frames ----
drain("tail", 3.0)

log("==== frames RX total: %d ====" % sum(1 for l in OUT if "RX" in l and "(none)" not in l))
with open("probe_d16_c3.out", "w") as f:
    f.write("\n".join(OUT) + "\n")
print("saved probe_d16_c3.out")