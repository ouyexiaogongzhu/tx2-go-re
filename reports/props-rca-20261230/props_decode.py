#!/usr/bin/env python3
"""props-rca: decode ORIG post-entry props burst (bb/bd/c7/c1) + 0007 attr
stream diff vs Go 625B. Read-only over frames.tsv (regenerated from
orig-play-20261230 pcap by parse_pcap.py).

ch9c01 data-frame envelope (verified vs Go chanMethodFrame server_login.go:3709
and len-prefix assertion below): [9c01][key u32LE][mid][len u16be][content]
[seq u32][ack u32][flag u8]. parse_pcap frames.tsv 'body' = pay[7:-9] which is
[len u16be][content]; content = body[2:].

Usage: props_decode.py <frames.tsv> <outdir>
"""
import struct, sys, collections, csv
from pathlib import Path

FRAMES = Path(sys.argv[1])
OUT = Path(sys.argv[2] if len(sys.argv) > 2 else ".")
OUT.mkdir(parents=True, exist_ok=True)

frames = []
for line in open(FRAMES):
    t, sock, d, op, nb, hx = line.split("\t")
    frames.append((float(t), int(sock), d, op, int(nb), hx.strip()))
frames.sort()

def gbk(b):
    try: return b.decode("gbk", "replace").strip("\x00")
    except Exception: return ""

def u16le(b, o): return struct.unpack_from("<H", b, o)[0]
def u32le(b, o): return struct.unpack_from("<I", b, o)[0]

def content_of(hx):
    pay = bytes.fromhex(hx)
    if pay[:2] != b"\x9c\x01": return None
    body = pay[7:len(pay) - 9]
    if len(body) < 2: return None
    ln = struct.unpack(">H", body[0:2])[0]
    c = body[2:]
    return c if ln == len(c) else None

# ---- bb: BuildResInsertBBBody shape (build_stall.go:248) -------------------
# [eid u32][kind u8][pres u8][nameLen u8][name GBK][itemID u16][type u8]
# [stype u8][pr u32][rpr u32][wt u16][lv u8][mwrap u16][cwrap u16][other u32]
# [str2len u8][page u8][pos u8][pad 30]  => fixed 63B + nameLen
def dec_bb(c):
    if len(c) < 8: return None
    r = dict(eid=u32le(c, 0), kind=c[4], pres=c[5])
    o = 6
    nl = c[o]; o += 1
    r["nameLen"] = nl; r["name"] = gbk(c[o:o+nl]); o += nl
    exp = 63 + nl
    r["lenOK"] = (len(c) == exp)
    if len(c) - o >= 2: r["itemID"] = u16le(c, o); o += 2
    if len(c) - o >= 1: r["type"] = c[o]; o += 1
    if len(c) - o >= 1: r["stype"] = c[o]; o += 1
    for k in ("pr", "rpr"):
        if len(c) - o >= 4: r[k] = u32le(c, o); o += 4
    if len(c) - o >= 2: r["wt"] = u16le(c, o); o += 2
    if len(c) - o >= 1: r["lv"] = c[o]; o += 1
    for k in ("mwrap", "cwrap"):
        if len(c) - o >= 2: r[k] = u16le(c, o); o += 2
    if len(c) - o >= 4: r["other"] = u32le(c, o); o += 4
    if len(c) - o >= 1: r["str2len"] = c[o]; o += 1
    if len(c) - o >= 1: r["page"] = c[o]; o += 1
    if len(c) - o >= 1: r["pos"] = c[o]; o += 1
    r["pad_len"] = len(c) - o
    r["pad_nonzero"] = sum(1 for b in c[o:] if b)
    return r

# ---- bd: Go pushEquipDurAt shape [eid u32][06][slot][mdur][mdur][rpr u32] --
def dec_bd(c):
    if len(c) < 5: return None
    r = dict(eid=u32le(c, 0), lead="0x%02x" % c[4], rest_len=len(c) - 5,
             rest_hex=c[5:].hex())
    if len(c) >= 7: r["slot"] = c[5]
    if len(c) >= 11:
        r["mdur1"] = u16le(c, 6); r["mdur2"] = u16le(c, 8); r["rpr"] = u32le(c, 10)
    return r

def dec_c7(c):
    if len(c) < 8: return None
    r = dict(eid=u32le(c, 0))
    try: r["f32"] = round(struct.unpack_from("<f", c, 4)[0], 3)
    except Exception: pass
    r["rest_len"] = len(c) - 8
    if r["rest_len"]: r["rest_hex"] = c[8:].hex()
    return r

def dec_c1(c):
    r = dict(c_len=len(c))
    if len(c) >= 4: r["eid"] = u32le(c, 0)
    if len(c) >= 5: r["b4"] = c[4]
    if len(c) > 5: r["rest_hex"] = c[5:].hex()
    return r

DEC = {"msg_bb": dec_bb, "msg_bd": dec_bd, "msg_c7": dec_c7, "msg_c1": dec_c1}

rows = []
lenfail = collections.Counter()
for t, sock, d, op, nb, hx in frames:
    if op in DEC and d == "down":
        c = content_of(hx)
        if c is None:
            lenfail[op] += 1
            continue
        rec = dict(t="%.3f" % t, sock=sock, pkt=nb, c_len=len(c), op=op)
        rec.update(DEC[op](c) or {})
        rows.append((t, rec))
rows.sort(key=lambda x: x[0])

names = sorted({k for _, r in rows for k in r})
base = ["t", "sock", "op", "pkt", "c_len"]
with open(OUT / "props_ops.csv", "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=base + [n for n in names if n not in base])
    w.writeheader()
    for _, r in rows: w.writerow(r)

print("len-prefix fail:", dict(lenfail))
c = collections.Counter(r["op"] for _, r in rows)
print("decoded:", dict(c), "total", len(rows))
for op in ("msg_bb", "msg_bd", "msg_c7", "msg_c1"):
    sub = [r for _, r in rows if r["op"] == op]
    if not sub: continue
    print("\n== %s n=%d c_len min=%d max=%d ==" % (op, len(sub),
          min(r["c_len"] for r in sub), max(r["c_len"] for r in sub)))
    for r in sub[:3] + sub[-1:]:
        print("   ", {k: v for k, v in r.items() if "hex" not in k})
if rows:
    blc = collections.Counter(r["c_len"] for _, r in rows if r["op"] == "msg_bb")
    print("\nbb c_len hist:", dict(sorted(blc.items())))
    ok = sum(1 for _, r in rows if r["op"] == "msg_bb" and r.get("lenOK"))
    print("bb fixed-63+nameLen match: %d/%d" % (ok, blc and sum(blc.values())))

# ---- 0007 rawIE decode ------------------------------------------------------
# rawIE envelope: [00][07][len u16be][body]; body = spaceID u32 + veh u32 +
# 6xf32 (32B) + 155B attr blob + [nameLen u8][name GBK] + pickle tail
def parse_runs(b, o, end):
    """attr-blob run walker: [u8 cnt][00 00][u32 LE x cnt]."""
    runs = []
    while o + 4 <= end and o < end:
        cnt = b[o]
        if b[o+1] or b[o+2] or o + 4 + 4*cnt > end:
            break
        vals = [u32le(b, o + 4 + 4*i) for i in range(cnt)]
        runs.append((o, cnt, vals))
        o += 4 + 4*cnt
    return runs, o

def scan_pickle(b, o):
    """Structural scan of pickle v2 stream: list framing constants + BININTs."""
    marks = []
    i = o
    while i < len(b):
        if b[i:i+2] == b"\x80\x02":
            marks.append((i - o, "PROTO2"))
            i += 2
        elif b[i] == 0x5d:  # EMPTY_LIST
            marks.append((i - o, "LIST"))
            i += 1
        elif b[i] == 0x4b:  # BININT1
            marks.append((i - o, "int1=%d" % b[i+1]))
            i += 2
        elif b[i] == 0x8a or b[i] == 0x4e:  # LONG1 / BININT
            n = b[i+1]
            v = int.from_bytes(b[i+2:i+2+n], "little")
            marks.append((i - o, "int%d=%d" % (n, v)))
            i += 2 + n
        elif b[i] == 0x2e:  # STOP
            marks.append((i - o, "STOP"))
            i += 1
            if len([m for m in marks if m[1] == "STOP"]) > 2:
                break
        else:
            i += 1
    return marks

print("\n== 0007 createCellPlayer (rawIE op_07) ==")
cells = [(t, bytes.fromhex(hx)) for t, s, d, op, nb, hx in frames
         if op == "op_07" and d == "down"]
for t, pay in cells:
    ln = struct.unpack(">H", pay[2:4])[0]
    body = pay[4:4+ln]
    space = u32le(body, 0); veh = u32le(body, 4)
    pos = struct.unpack_from("<6f", body, 8)
    attr = body[32:32+155]
    o = 44
    nl = body[o]; o += 1
    name = gbk(body[o:o+nl]); o += nl
    tail = body[o:]
    lv = struct.unpack(">H", attr[0:2])[0]
    runs, _ = parse_runs(attr, 2, 155)
    print("t=%.3f len=%d space=%d veh=%d pos=%s" % (t, ln, space, veh,
          [round(p, 1) for p in pos[:3]]))
    print("   name(%dB)=%r tail=%dB  attr_lv=%d" % (nl, name, len(tail), lv))
    print("   attr runs:", [(i, c, [hex(v) for v in vals]) for i, c, vals in runs])
    pm = scan_pickle(tail, 138 if len(tail) > 200 else 0)
    print("   pickle marks (first 25):", pm[:25])
    print("   tail hex [0..40]:", tail[:40].hex(), " [@99..140]:", tail[99:140].hex())

# ---- burst timing vs entry resets + uplink precursor ------------------------
resets = [f[0] for f in frames if f[2] == "down" and f[3] == "op_05"]
ups = sorted((t, "msg_%02x" % bytes.fromhex(hx)[6]) for t, s, d, op, nb, hx in frames
             if d == "up" and op not in ("ping",))
print("\n== burst windows (per reset anchor, +120s) ==")
for i, r in enumerate(resets):
    win = [rr for tt, rr in rows if r <= tt <= r + 120]
    c = collections.Counter(rr["op"] for rr in win)
    firsts = {}
    for tt, rr in rows:
        if r <= tt <= r + 120 and rr["op"] not in firsts:
            # nearest preceding uplink op within 5s
            prev = [u for ut, u in ups if tt - 5 <= ut <= tt]
            firsts[rr["op"]] = ("+%.1fs" % (tt - r), prev[-1] if prev else "-")
    print("  anchor %d @%.3f: %s" % (i, r, dict(c)))
    for k, v in sorted(firsts.items()):
        print("     first %s at %s prec_up=%s" % (k, v[0], v[1]))
