#!/usr/bin/env python3
"""T8 botHearChat probe: login, enter world, send plain world chat with
keywords (你好/怪), assert bot replies via botHearChat log + chat frames."""
import socket, struct, hashlib, time, sys

GATE = ("127.0.0.1", 32600)
BASE = ("127.0.0.1", 32601)
acct = b"gmprobe"; pw = b"probe12"
charname = "聽眾員".encode("gbk")
s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM); s.settimeout(3)
digest = hashlib.md5(pw).hexdigest().encode()
rid = struct.unpack("<I", hashlib.md5(acct).digest()[:4])[0]
tail = acct + b"\x00" + digest
pkt = bytearray(163)
pkt[0] = 0xa1; pkt[2] = 0; pkt[3] = 0x93
struct.pack_into("<I", pkt, 4, rid)
pkt[0x0a] = len(tail); pkt[0x0b:0x0b+len(tail)] = tail
pkt[0x8b:0x9b] = bytes.fromhex("28421709430404007434844970703125")
pkt[0x9b] = 1
struct.pack_into("<I", pkt, 0x9f, 1)
s.sendto(bytes(pkt), GATE)

def recv(t=1.0):
    out = []; t0 = time.time()
    while time.time() - t0 < t:
        try:
            d, _ = s.recvfrom(65536); out.append(d)
        except Exception:
            pass
    return out

recv(0.5)
bal = bytearray(20); bal[0:4] = b"\x01\x00\x00\x08"
struct.pack_into("<I", bal, 4, rid)
struct.pack_into("<I", bal, 8, 0x51010000)
struct.pack_into("<I", bal, 12, 0x51e5)
struct.pack_into("<I", bal, 16, 0x10000)
s.sendto(bytes(bal), BASE)
claim = recv(1.0)
cl = [f for f in claim if len(f) >= 14 and f[0:2] == b"\x00\x01"]
skey = struct.unpack_from("<I", cl[0], 10)[0] if cl else 0
sb = bytearray(6); sb[0:2] = b"\x00\x01"; struct.pack_into("<I", sb, 2, skey)
s.sendto(bytes(sb), BASE)
recv(0.5)

def b8(inner):
    p = bytearray(6); p[0] = 0xb8; p[1] = 1
    struct.pack_into("<I", p, 2, skey)
    return bytes(p) + inner

s.sendto(b8(bytes([0xC2, len(charname)]) + charname), BASE)
recv(0.5)
s.sendto(b8(bytes([0xC3, len(charname)]) + charname), BASE)
recv(3.0)
tb = "你好啊，邊度有怪打？".encode("gbk")
body = bytes([len(tb)]) + tb
ie = bytes([2, 0, 0x0C, len(body) & 0xff]) + body
s.sendto(b8(ie), BASE)
time.sleep(8)
print("chat sent")