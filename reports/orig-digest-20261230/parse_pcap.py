#!/usr/bin/env python3
"""ORIG play capture digest — parse loopcap*.pcap (read-only) into op distribution,
timeline milestones, world-entry windows, and schema field validation.

Envelope grammar (empirically verified against 2026-12-30 ORIG↔ORIG loopback capture
+ Go decoder src/internal/miniclient/session.go + re/CLIENT-WIRE-CHEATSHEET.md):

  uplink (client→server, dst 32200/32201)
    b801 reliable channel: [b8 01][key u32 LE][msgID u8][<op-specific body>][seq u32 LE]
      len==10            -> channel ping (key + seq, no msg)
      len==15            -> [b8 01][key][seq u32][01]?? (rare; kept raw)
    handshake (rare): 0xa1 login, 0x04, 0x01/0x0001, 0x0401, 0x0100

  downlink (server→client, src 32200/32201)
    9c01 reliable channel: [9c 01][key u32 LE] ...
      len==15            -> pure ack [ack u32][seq u32][flag u8=01]
      else data frame    -> [msgID u8][<op body>][seq u32][ack u32][flag u8]
                            (op body may embed u16be length prefix per schema)
    9801 channel control: [98 01][key u32 LE][...]
    raw datagram (base/login stage): [00][op u8][len u16 BE][body]
    a4ff login-channel reply (1 packet)

    rawIE: check len==len(pay)-4 -> pass/fail (schema-ops get full validators)
    ch9c01: msgID + optional len + body + [seq][ack][flag=01]

Validated ops (schemas): rawIE 0x06/0x07/0x08/0x09; ch 0x05/0x06/0x07/0x0a/0x0c/
0x0d/0x33/0x34 (layouts: re/CLIENT-WIRE-CHEATSHEET.md + miniclient onServerIE tree).
Usage: parse_pcap.py <outdir>
"""
import csv, struct, sys, collections
from pathlib import Path

# ch9c01 ops that carry GBK text (miniclient onChatIE / status tree)
TEXT_OPS = {0x80, 0x99, 0x9a, 0x9e, 0xa0, 0xa3, 0xa4, 0xa5}

CAPS = [Path("/home/vincent/rea-work/tx2/captures/orig-play-20261230/loopcap.pcap"),
        Path("/home/vincent/rea-work/tx2/captures/orig-play-20261230/loopcap2.pcap")]
OUT = Path(sys.argv[1] if len(sys.argv) > 1 else ".")

def udp_payloads(path):
    with open(path, "rb") as f:
        gh = f.read(24)
        endian = "<" if gh[:4] == b"\xd4\xc3\xb2\xa1" else ">"
        linktype = struct.unpack(endian + "I", gh[20:24])[0]
        assert linktype == 228, "linktype %d != 228 (raw IPv4)" % linktype
        while True:
            ph = f.read(16)
            if len(ph) < 16:
                break
            ts, tu, incl, orig = struct.unpack(endian + "IIII", ph)
            data = f.read(incl)
            if len(data) < incl:
                break
            if len(data) < 28 or data[0] >> 4 != 4 or data[9] != 17:
                continue
            ihl = (data[0] & 0xf) * 4
            sport, dport, ulen, _ = struct.unpack(">HHHH", data[ihl:ihl + 8])
            yield ts, tu / 1e6, sport, dport, data[ihl + 8:ihl + ulen]

def gbk(b):
    try:
        return b.decode("gbk", "replace").strip("\x00")
    except Exception:
        return ""

# ---- classification -------------------------------------------------------
def classify(d, pay):
    if pay[:2] == b"\xb8\x01":
        return "ping10" if len(pay) == 10 else "b801"
    if pay[:2] == b"\x9c\x01":
        return "ack15" if len(pay) == 15 else "ch9c01"
    if pay[:2] == b"\x98\x01":
        return "ctl9801"
    if d == "down" and pay[0] == 0x00:
        return "rawIE"
    if pay[:2] == b"\xa4\xff":
        return "login_a4"
    return "raw_up" if d == "up" else "raw_down"

# ---- schema field validation (per tools/probe/schemas/*.ksy) --------------
def val_0008(pay):  # msg_0008_space_data: 0008 len_be space_id u4 entry_id u8 key u2 value
    if len(pay) < 18: return False, "short"
    ln = struct.unpack(">H", pay[2:4])[0]
    ok = (ln == len(pay) - 4)
    return ok, "len=%d body=%d" % (ln, len(pay) - 4)

def val_0009(pay):  # msg_0009_space_viewport_info: fixed 13B
    ok = len(pay) == 13
    return ok, "len=%d" % len(pay)

def val_0007(pay):  # createCellPlayer: len u16be + u32 id u32 spaceID pos[3]f32 dir[3] + props
    ln = struct.unpack(">H", pay[2:4])[0]
    ok = (ln == len(pay) - 4) and ln >= 4 + 4 + 12 + 12
    return ok, "len=%d" % ln

def val_0006(pay):  # createBasePlayer: len u16be + body
    ln = struct.unpack(">H", pay[2:4])[0]
    ok = (ln == len(pay) - 4)
    return ok, "len=%d" % ln

def val_000c(body):  # enterAoi in 9c01 envelope (inferred): u32 id LE [+ u8]
    if len(body) not in (4, 5): return False, "body=%dB" % len(body)
    eid = struct.unpack("<I", body[:4])[0]
    return True, "eid=0x%08x" % eid

def ch_fixed(*sizes):  # validator factory: body must be one of given sizes
    def v(body):
        return (len(body) in sizes, "body=%dB" % len(body))
    return v

def ch_min(n):  # body at least n bytes (miniclient sanity gates)
    def v(body):
        return (len(body) >= n, "body=%dB" % len(body))
    return v

def ch_lenprefixed(body):  # msgID + u16be len + body(len) + tail
    if len(body) < 2: return False, "short"
    ln = struct.unpack(">H", body[0:2])[0]
    return (ln == len(body) - 2, "len=%d actual=%d" % (ln, len(body) - 2))

CH_VALID = {
    0x05: ch_fixed(0),            # resetEntities
    0x06: ch_min(6),              # createBasePlayer: eid u32 + type u16 + props
    0x07: ch_min(0x20),           # spawnself (miniclient: len>=0x20, pose@8/0xc/0x10)
    0x0a: ch_min(0x15),           # spawn (miniclient: len>=0x15 + tagged)
    0x0c: val_000c,               # enterAoi: u32 id [+ u8]
    0x33: ch_fixed(28), 0x34: ch_fixed(28),  # move variants: eid u32 + 3 f32 + 3 u32
    0x35: ch_lenprefixed,         # controlEntity u16be len + ... (schema)
}

VALIDATORS_RAW = {0x08: val_0008, 0x09: val_0009, 0x07: val_0007, 0x06: val_0006}

# ---- main pass -------------------------------------------------------------
op_up = collections.Counter(); bytes_up = collections.Counter()
op_down = collections.Counter(); bytes_down = collections.Counter()
first_up = {}; first_down = {}          # op -> (t, file, n)
samples_up = collections.defaultdict(list); samples_down = collections.defaultdict(list)
events = []                              # (t, sock, dir, cls, op, nbytes, note)
frames = []                              # all business frames (minus ping/ack)
rawIE_pass = collections.Counter(); rawIE_fail = collections.Counter()
valid = collections.Counter(); invalid = collections.Counter(); inval_notes = []
raw_up_cnt = collections.Counter(); raw_up_sample = {}
sockets = {}                             # cport -> first ts

for path in CAPS:
    for ts, tu, sp, dp, pay in udp_payloads(path):
        d = "up" if dp in (32200, 32201) else "down"
        sock = sp if d == "up" else dp
        if sock not in sockets:
            sockets[sock] = ts
        c = classify(d, pay)
        t = ts + tu
        if d == "up":
            if c == "b801":
                op = "ping" if len(pay) == 10 else "msg_%02x" % pay[6]
            else:
                op = "raw_%s" % pay[:2].hex()
                raw_up_cnt[op] += 1
                raw_up_sample.setdefault(op, (path.name, t, pay.hex()))
            op_up[op] += 1; bytes_up[op] += len(pay)
            first_up.setdefault(op, (t, path.name))
            if c == "b801" and len(pay) > 10:
                frames.append((t, sock, d, op, len(pay), pay.hex()))
            if c == "b801" and len(pay) > 10 and len(samples_up["msg_%02x" % pay[6]]) < 3:
                samples_up["msg_%02x" % pay[6]].append((path.name, t, len(pay), pay[:48].hex()))
        else:
            if c == "ack15":
                op = "ack"
            elif c == "ctl9801":
                op = "ctl9801" if len(pay) == 10 else "ctl9801_%dB" % len(pay)
            elif c == "rawIE":
                op = "op_%02x" % pay[1]
                body = pay[4:]
                if pay[1] in VALIDATORS_RAW:
                    ok, note = VALIDATORS_RAW[pay[1]](pay)
                    (valid if ok else invalid)[pay[1]] += 1
                    if not ok:
                        inval_notes.append((path.name, t, pay[1], note, pay.hex()))
                    if pay[1] == 0x08:
                        sid, eid, key = struct.unpack("<I", pay[4:8])[0], struct.unpack("<Q", pay[8:16])[0], struct.unpack("<H", pay[16:18])[0]
                        events.append((t, sock, d, c, op, len(pay), "spaceData space=0x%x entry=0x%x key=%d value=%r" % (sid, eid, key, gbk(pay[18:])[:24])))
                        continue
            elif c == "ch9c01":
                msg = pay[6]
                op = "msg_%02x" % msg
                body = pay[7:len(pay) - 9]
                if msg in TEXT_OPS:
                    events.append((t, sock, d, c, op, len(pay), gbk(body)[:70]))
                elif msg in (0x05, 0x06, 0x07, 0x0a, 0x33, 0x34):
                    events.append((t, sock, d, c, op, len(pay), body[:32].hex()))
                if msg in CH_VALID:
                    ok, note = CH_VALID[msg](body)
                    (valid if ok else invalid)[msg] += 1
                    if not ok:
                        inval_notes.append((path.name, t, msg, note, pay[:32].hex()))
            else:
                op = "raw_%s" % pay[:2].hex()
            op_down[op] += 1; bytes_down[op] += len(pay)
            first_down.setdefault(op, (t, path.name))
            if c in ("rawIE", "ch9c01", "ctl9801"):
                frames.append((t, sock, d, op, len(pay), pay.hex()))
                if c == "rawIE":
                    ln = struct.unpack(">H", pay[2:4])[0] if len(pay) >= 4 else -1
                    if ln == len(pay) - 4:
                        rawIE_pass[pay[1]] += 1
                    else:
                        rawIE_fail[pay[1]] += 1
            if c in ("rawIE", "ch9c01", "ctl9801") and len(samples_down[op]) < 3:
                samples_down[op].append((path.name, t, len(pay), pay[:64].hex()))
            if c == "rawIE" and pay[1] in (0x80, 0x9a, 0x99, 0x82, 0x81):
                events.append((t, sock, d, c, op, len(pay), gbk(pay[4:])[:60]))
            elif c == "ctl9801" and len(pay) != 10:
                events.append((t, sock, d, c, op, len(pay), pay.hex()))
            elif c in ("rawIE",) and pay[1] in (0x05, 0x06, 0x07, 0x0f, 0xff):
                events.append((t, sock, d, c, op, len(pay), pay.hex()))

OUT.mkdir(parents=True, exist_ok=True)

def write_csv(name, cnt, byt, first):
    with open(OUT / name, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["op", "count", "total_bytes", "mean_bytes", "first_ts_epoch"])
        for op in sorted(cnt, key=lambda o: -cnt[o]):
            w.writerow([op, cnt[op], byt[op], round(byt[op] / cnt[op], 1), "%.3f" % first[op][0]])

write_csv("op_dist_up.csv", op_up, bytes_up, first_up)
write_csv("op_dist_down.csv", op_down, bytes_down, first_down)

with open(OUT / "events.tsv", "w") as f:
    for t, sock, d, c, op, nb, note in events:
        f.write("%.3f\t%s\t%s\t%s\t%s\t%d\t%s\n" % (t, sock, d, c, op, nb, note.replace("\n", " ")))

# full business-frame dump (minus ping/ack) for window analysis

tot_up = sum(op_up.values()); tot_down = sum(op_down.values())

with open(OUT / "frames.tsv", "w") as f:
    for t, sock, d, op, nb, hx in frames:
        f.write("%.3f\t%s\t%s\t%s\t%d\t%s\n" % (t, sock, d, op, nb, hx))
print("rawIE envelope pass:", dict(rawIE_pass), " fail:", dict(rawIE_fail))
print("uplink datagrams:", tot_up, " downlink datagrams:", tot_down)
print("sockets:", {k: "%.3f" % v for k, v in sorted(sockets.items(), key=lambda x: x[1])})
print("validated ok:", dict(valid), " invalid:", dict(invalid))
for note in inval_notes[:10]:
    print("INVALID:", note)
print("raw uplink:", dict(raw_up_cnt))
for op, s in raw_up_sample.items():
    print("  raw", op, s[0], "%.3f" % s[1], s[2][:80])
