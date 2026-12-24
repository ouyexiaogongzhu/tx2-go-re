#!/usr/bin/env python3
"""m0v43 full-flow bot — b8-dialect (real-client) sequence vs gate 32200.

a1 login -> baseAppLogin claim -> startBusiness -> b801 ctr0 -> enableEntities
-> charlist -> createRole C2 (GBK name) -> select C3 -> world-entry burst
(0005/0006/0008x2/0007/0080/0xed/0x0a AoI) -> hold >=30s with b8 heartbeats.

Frame shapes per tools/probe_zerochar.py (D15 round-2 proven) + server
onB8Channel contract. Wire ground truth = gate framelog (log/gate.log).

Usage: python3 tools/probe_botv43.py [host] [port] [acct]
Env: PROBE_OUT=<path> (default probe_botv43.out), HOLD_S (default 32)
"""
import socket, struct, hashlib, sys, time, os, re

HOST = sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1"
PORT = int(sys.argv[2]) if len(sys.argv) > 2 else 32200
ACCT = (sys.argv[3] if len(sys.argv) > 3 else "botv43").encode()
CHAR_NAME = os.environ.get("BOT_CHAR", "江南·流雲渡")
NAME = CHAR_NAME.encode("gbk")
HOLD = float(os.environ.get("HOLD_S", "32"))
OUT_PATH = os.environ.get("PROBE_OUT", "probe_botv43.out")

OUT = []
t0 = time.time()
skey = None

def save():
    with open(OUT_PATH, "w") as f:
        f.write("\n".join(OUT) + "\n")
    print("saved", OUT_PATH)

def log(msg):
    line = "[%7.3f] %s" % (time.time() - t0, msg)
    print(line, flush=True)
    OUT.append(line)

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(3)
s.bind(("0.0.0.0", 0))

# ---- P2b round-8: full-packet pcap writer (PROBE_PCAP env) ----
# M-series pcaps carry every S>C datagram from UDP 32601; byte_diff7 filters
# sport==32601. Client recv ts on loopback ~= server kernel-send ts (+us).
_PF = None
def pcap_save():
    pass

def pcap_close():
    if _PF is not None:
        _PF.close()

def pcap_write(d, a):
    global _PF
    path = os.environ.get("PROBE_PCAP", "")
    if not path:
        return
    if _PF is None:
        _PF = open(path, "wb")
        _PF.write(struct.pack("<IHHiIII", 0xA1B2C3D4, 2, 4, 0, 0, 65535, 1))
    ts = time.time()
    sec, usec = int(ts), int((ts - int(ts)) * 1e6)
    sport, dport = a[1], s.getsockname()[1]
    udp_len = 8 + len(d)
    udp = struct.pack(">HHHH", sport, dport, udp_len, 0) + d
    ip_len = 20 + udp_len
    ip = struct.pack(">BBHHHBBH4s4s", 0x45, 0, ip_len, 0, 0, 64, 17, 0,
                     socket.inet_aton(a[0]), socket.inet_aton("127.0.0.1"))
    pkt = b"\x00" * 12 + b"\x08\x00" + ip + udp
    _PF.write(struct.pack("<IIII", sec, usec, len(pkt), len(pkt)) + pkt)
    _PF.flush()
# ---- end pcap writer ----

log("sock gate=%s:%d acct=%r char=%r (gbk=%s)" % (HOST, PORT, ACCT, CHAR_NAME, NAME.hex()))

stats = {"rx": 0, "b801": 0, "merc": 0}
aoi_eids = set()
fsm_reset = False

def classify(d):
    """light client-side frame classification for RX logging"""
    if d[:2] == b"\x00\xff":
        return "claim00ff"
    if d[:2] == b"\xa4\xff":
        return "loginReply-a4"
    if d[:2] == b"\x9c\x01":
        return "chan9c-ack"
    if d[:2] == b"\x98\x01":
        return "chan98-push"
    if d[0] == 0x00 and len(d) >= 3:
        mid = d[1]
        names = {0x05: "0005-resetEntities", 0x06: "0006-createBase",
                 0x07: "0007-createCell", 0x08: "0008-spaceData",
                 0x09: "0009-spaceViewport", 0x0A: "000A-createEntity",
                 0x80: "0080-loginReply", 0x81: "0081-charCount",
                 0x82: "0082-charDetail"}
        if mid in names:
            if mid == 0x0A and len(d) >= 0x15:
                aoi_eids.add(struct.unpack_from("<I", d, 3)[0])
            if mid == 0x05:
                globals()["fsm_reset"] = True
            return names[mid]
    return "raw"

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
            pcap_write(d, a)
        except socket.timeout:
            break
        except OSError:
            break
        n += 1
        stats["rx"] += 1
        cls = classify(d)
        log("RX %-14s %-20s len=%4d %s" % (tag, cls, len(d), d[:64].hex() + (".." if len(d) > 64 else "")))
    if n == 0:
        log("RX %-14s (none)" % tag)
    return n

def tx(tag, data, dest=None):
    dest = dest or GATE
    s.sendto(data, dest)
    log("TX %-14s len=%4d -> %s:%d %s" % (tag, len(data), dest[0], dest[1], data[:48].hex() + (".." if len(data) > 48 else "")))

GATE = (HOST, PORT)
BASE = (HOST, PORT + 1)

def wait_for(pred, tag, timeout=8.0):
    """drain until pred(d) true; returns matching frame or None"""
    end = time.time() + timeout
    while time.time() < end:
        rem = max(0.05, end - time.time())
        s.settimeout(rem)
        try:
            d, a = s.recvfrom(65536)
            pcap_write(d, a)
        except socket.timeout:
            continue
        stats["rx"] += 1
        cls = classify(d)
        log("RX %-14s %-20s len=%4d %s" % (tag, cls, len(d), d[:64].hex() + (".." if len(d) > 64 else "")))
        if pred(d):
            return d
    return None

# ---- 1. a1 login ----
digest = hashlib.md5(b"probe12").hexdigest().encode()
rid = struct.unpack("<I", hashlib.md5(ACCT).digest()[:4])[0]
tail = ACCT + b"\x00" + digest
a1 = bytearray(163)
a1[0] = 0xA1; a1[2] = 0x00; a1[3] = 0x93
struct.pack_into("<I", a1, 4, rid)
a1[0x0A] = len(tail)
a1[0x0B:0x0B+len(tail)] = tail
a1[0x8B:0x9B] = bytes.fromhex("28421709430404007434844970703125")
a1[0x9B] = 1
struct.pack_into("<I", a1, 0x9F, 1)
tx("a1", bytes(a1))
rep = wait_for(lambda d: d[:2] == b"\xa4\xff" and len(d) >= 0x17, "a4-reply", 8)
if rep is None:
    log("FATAL no a4 login reply"); save(); sys.exit(2)
base_port = struct.unpack_from(">H", rep, 0xF)[0]
log("a4: status=%d basePort=%d" % (rep[0xA], base_port))

# ---- 2. 6B ack ----
tx("0401-6B", bytes.fromhex("040100000001"))
drain("after-0401", 0.4)

# ---- 3. baseAppLogin 20B -> claim ----
BASE = (HOST, base_port)
bal = bytearray(20); bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
tx("baseAppLogin", bytes(bal), BASE)
cl = wait_for(lambda d: d[:2] == b"\x00\xff" and len(d) >= 14, "00ff-claim", 8)
if cl is None:
    log("FATAL no 00ff claim"); save(); sys.exit(2)
skey = struct.unpack_from("<I", cl, 10)[0]
log("channel key = %08x" % skey)

def b8(inner):
    p = bytearray(6); p[0] = 0xB8; p[1] = 0x01
    struct.pack_into("<I", p, 2, skey)
    return bytes(p) + inner

# ---- 4. startBusiness ----
sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, skey)
tx("startBusiness", bytes(sb), BASE)
drain("after-sb", 0.5)

# ---- 5. b801 ctr=0 (account entity provisioning) ----
tx("b801-ctr0", b8(struct.pack("<I", 0)), BASE)
drain("after-ctr0", 1.5)

# ---- 6. startBusiness2 ----
tx("startBusiness2", bytes(sb), BASE)
drain("after-sb2", 0.4)

# ---- 7. enableEntities 19B (charlist trigger) ----
tx("enableEnt", b8(b"\x08" + b"\xd3" * 8 + struct.pack("<I", 1)), BASE)
clrow = wait_for(lambda d: d[0] == 0x00 and d[1] in (0x80, 0x81, 0x82), "charlist", 8)
# drain the rest of the burst
drain("charlist-burst", 1.5)
if clrow is None:
    log("FATAL no charlist burst (0080/0081/0082)"); save(); sys.exit(2)
log("charlist burst seen (fs key=%08x)" % skey)

# ---- 8. createRole C2: [c2][nameLen][GBK name][9B tail][seq] ----
tail9 = bytes([1, 0, 0, 0]) + struct.pack("<f", 1.0) + bytes([1])  # sex,face,hair,hairColor,scale,birthplace
c2 = bytearray(b"\xc2")
c2.append(len(NAME)); c2 += NAME; c2 += tail9
tx("createRole-C2", b8(bytes(c2) + struct.pack("<I", 2)), BASE)
got = wait_for(lambda d: d[0] == 0x00 and d[1] in (0x80, 0x82), "create-reply", 8)
drain("create-burst", 1.5)
if got is None:
    log("FATAL no createRole reply (0080/0082)"); save(); sys.exit(2)
log("createRole reply seen")

# ---- 9. selectCharacter C3: [c3][nameLen][GBK name][seq] ----
c3 = bytearray(b"\xc3")
c3.append(len(NAME)); c3 += NAME
tx("select-C3", b8(bytes(c3) + struct.pack("<I", 3)), BASE)
entry = wait_for(lambda d: d[0] == 0x00 and d[1] in (0x05, 0x06, 0x07, 0x08, 0x80), "world-entry", 20)
if entry is None:
    log("FATAL no world-entry burst"); save(); sys.exit(2)
# full entry burst drain
drain("entry-burst", 6.0)
log("world entry burst drained: rx=%d aois=%d fsm_reset=%s" % (stats["rx"], len(aoi_eids), fsm_reset))

# ---- 10. hold with b8 heartbeats ----
end = time.time() + HOLD
ctr = 4
while time.time() < end:
    tx("hold-b8-%d" % ctr, b8(struct.pack("<I", ctr)), BASE)
    ctr += 1
    drain("hold", 5.0)
log("HOLD done: %.0fs rx_total=%d aois=%d fsm_reset=%s" % (HOLD, stats["rx"], len(aoi_eids), fsm_reset))
log("==== SUMMARY rx=%d aois=%d fsm_reset=%s ====" % (stats["rx"], len(aoi_eids), fsm_reset))
pcap_close(); save()
