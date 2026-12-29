#!/usr/bin/env python3
"""0007 createCellPlayer body sectioner for ORIG live pcap (props-rca).
Walks the variable-length attr run stream from offset 32, reports runs and
fix gaps, locates [nameLen u8][name GBK], dumps the pickle tail sections.
Usage: ccp7_decode.py <frames.tsv>
"""
import struct, sys
from pathlib import Path

frames = []
for line in open(Path(sys.argv[1])):
    t, sock, d, op, nb, hx = line.split("\t")
    frames.append((float(t), int(sock), d, op, int(nb), hx.strip()))
frames.sort()

def u16le(b, o): return struct.unpack_from("<H", b, o)[0]
def u32le(b, o): return struct.unpack_from("<I", b, o)[0]

cells = [(t, bytes.fromhex(hx)) for t, s, d, op, nb, hx in frames
         if op == "op_07" and d == "down"]

def walk_attr(b, start, end):
    """Walk run/fix stream: run = [cnt u8][00 00][u32 LE x cnt]."""
    o = start
    seg = []  # (offset, kind, payload)
    while o < end:
        cnt = b[o]
        if cnt <= 16 and b[o+1] == 0 and b[o+2] == 0 and o + 4 + 4*cnt <= end:
            vals = [u32le(b, o + 4 + 4*i) for i in range(cnt)]
            seg.append((o, "run", (cnt, vals)))
            o += 4 + 4*cnt
        else:
            # accumulate fix bytes until next plausible run
            j = o
            while j < end:
                c2 = b[j]
                if c2 <= 16 and b[j+1] == 0 and b[j+2] == 0 and j + 4 + 4*c2 <= end:
                    break
                j += 1
            seg.append((o, "fix", b[o:j]))
            o = j
    return seg

for fi, (t, pay) in enumerate(cells):
    ln = struct.unpack(">H", pay[2:4])[0]
    body = pay[4:4+ln]
    space, veh = u32le(body, 0), u32le(body, 4)
    pos = struct.unpack_from("<6f", body, 8)
    print("== frame %d t=%.3f body=%d space=%d veh=%d pos=%s ==" % (
        fi, t, ln, space, veh, [round(p, 2) for p in pos[:3]]))
    # locate name: try every offset o where body[o] plausible namelen and the
    # following pickle tail starts within bounds; verify name decodes as GBK
    # ascii/utf CJK with no garbage. Use ascii-name shortcut for frame0.
    cand = []
    for o in range(150, ln - 20):
        nl = body[o]
        if not (1 <= nl <= 24): continue
        nm = body[o+1:o+1+nl]
        try: s = nm.decode("gbk")
        except Exception: continue
        if not all((isinstance(ch, str) and 32 <= ord(ch) < 127) or '\u4e00' <= ch <= '\u9fff' for ch in s):
            continue
        tail = body[o+1+nl:]
        if len(tail) < 200: continue
        cand.append((o, nl, s, len(tail)))
    print("   name candidates:", cand[:6])
    o, nl, s, tlen = cand[0]
    attr_end = o - 1
    seg = walk_attr(body, 32, attr_end)
    attr_len = attr_end - 32
    print("   attr section: %dB (golden=155) end@%d, name=%r(%dB) tail=%dB" % (
        attr_len, attr_end, s, nl, tlen))
    for off, kind, p in seg:
        if kind == "run":
            cnt, vals = p
            print("     @%03d run cnt=%d %s" % (off, cnt,
                  [hex(v) for v in vals[:8]] + (["..."] if cnt > 8 else [])))
        else:
            if p and any(p):
                print("     @%03d fix %dB %s" % (off, len(p), p.hex()))
            else:
                print("     @%03d fix %dB zeros" % (off, len(p)))
    tail = body[o+1+nl:]
    print("   tail[0..34]:", tail[:34].hex())
    print("   tail[34..46]:", tail[34:46].hex(), " tail[@99..140]:", tail[99:140].hex())
    print("   tail hex tail[-120:]:", tail[-120:].hex())
