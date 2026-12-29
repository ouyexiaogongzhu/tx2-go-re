#!/usr/bin/env python3
"""movecap-digest — ORIG movecap.pcap (read-only) op digest for movement /
summon-pet / action families. Base decoder grammar inherited from
reports/orig-digest-20261230/parse_pcap.py (lane 5).

Envelope: uplink b801 = [b8 01][key u32 LE] <records...> [seq u32 LE];
records: [msgID u8] + (len-prefixed: u16be len + payload) or fixed layout
(03 movement 29B incl msgID, 02 movement 21B incl msgID).
Downlink 9c01 = [9c 01][key u32 LE][msgID u8][...][seq][ack][flag];
rawIE down = [00][op u8][len u16be][body].

Usage: movecap_digest.py <outdir>   (writes frames.tsv + 3 CSVs, prints summary)
"""
import csv, struct, sys, collections
from pathlib import Path

CAP = Path("/home/vincent/rea-work/tx2/captures/orig-play-20261230/movecap.pcap")
OUT = Path(sys.argv[1] if len(sys.argv) > 1 else ".")

def udp_payloads(path):
    with open(path, "rb") as f:
        gh = f.read(24)
        endian = "<" if gh[:4] == b"\xd4\xc3\xb2\xa1" else ">"
        assert struct.unpack(endian + "I", gh[20:24])[0] == 228
        while True:
            ph = f.read(16)
            if len(ph) < 16:
                break
            ts, tu, incl, _ = struct.unpack(endian + "IIII", ph)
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

def f32(b, o):
    return struct.unpack("<f", b[o:o + 4])[0]

records, texts, dn_events, ups = [], [], [], []
cls = collections.Counter()
split_fail = 0
for ts, tu, sp, dp, pay in udp_payloads(CAP):
    t = ts + tu
    cls["packets"] += 1
    d = "up" if dp in (32200, 32201) else "down"
    if d == "up":
        if pay[:2] == b"\xb8\x01":
            if len(pay) == 10:
                cls["ping"] += 1
                continue
            cls["up_b801"] += 1
            ups.append((t, pay))
            key = pay[2:6].hex()
            b = bytes([pay[6]]) + pay[7:-4]          # re-attach first msgID
            i, ok = 0, True
            while i < len(b):
                m = b[i]
                if m == 0x03 and i + 29 <= len(b) and struct.unpack("<I", b[i + 1:i + 5])[0] < 0x10000:
                    # movement: eid u32 + pad u32 + pos f32x3 + tail8
                    rec = b[i:i + 29]
                    records.append((t, key, "03", rec[1:].hex()))
                    i += 29
                elif m == 0x02 and i + 21 <= len(b):  # movement: pos+tail8
                    rec = b[i:i + 21]
                    records.append((t, key, "02", rec[1:].hex()))
                    i += 21
                elif i + 3 <= len(b):
                    ln = struct.unpack(">H", b[i + 1:i + 3])[0]
                    if i + 3 + ln <= len(b):
                        records.append((t, key, "%02x" % m, b[i + 3:i + 3 + ln].hex()))
                        i += 3 + ln
                    else:
                        ok = False
                        break
                else:
                    ok = False
                    break
            if not ok or i != len(b):
                split_fail += 1
        else:
            cls["up_other_%s" % pay[:2].hex()] += 1
    else:
        if pay[:2] == b"\x9c\x01":
            if len(pay) == 15:
                cls["dn_ack"] += 1
            else:
                cls["dn_9c01"] += 1
                op = "dn_%02x" % pay[6]
                dn_events.append((t, op, pay.hex()))
                if pay[6] in (0x80, 0x99, 0x9a, 0x9e, 0xa0, 0xa3, 0xa4, 0xa5):
                    tx = gbk(pay[9:-9]).strip()
                    if tx:
                        texts.append((t, tx))
        elif pay[:2] == b"\x98\x01":
            cls["dn_ctl"] += 1
        elif pay[0] == 0:
            cls["dn_rawIE"] += 1
            dn_events.append((t, "raw_%02x" % pay[1], pay.hex()))
        else:
            cls["dn_other"] += 1

texts.sort()
t0 = min(t for t, _ in ups)

# ---- decode-coverage check --------------------------------------------------
fail = split_fail
print("packets=%d up_b801=%d split_fail=%d ack=%d ctl=%d ping=%d" % (
    cls["packets"], cls["up_b801"], fail, cls["dn_ack"], cls["dn_ctl"], cls["ping"]))

# ---- movement: per-op era + speed clusters ----------------------------------
mv = []
for t, key, m, ph in records:
    if m not in ("02", "03"):
        continue
    b = bytes.fromhex(ph)
    off = 8 if m == "03" else 0                     # skip eid+pad
    mv.append((t, key, m, (f32(b, off), f32(b, off + 4), f32(b, off + 8)), b[off + 12:].hex()))
mv.sort()

era02 = [p for p in mv if p[2] == "02"]
era03 = [p for p in mv if p[2] == "03"]
def speeds(pts):
    out = []
    for i in range(1, len(pts)):
        dt = pts[i][0] - pts[i - 1][0]
        if dt <= 0 or dt > 1.5 or pts[i][2] != pts[i - 1][2]:
            continue
        (x1, y1, z1), (x2, y2, z2) = pts[i - 1][3], pts[i][3]
        out.append((((x2 - x1) ** 2 + (y2 - y1) ** 2 + (z2 - z1) ** 2) ** .5) / dt)
    return out

def cluster(sp):
    return sorted(collections.Counter(round(s) for s in sp).items())

sp02, sp03 = speeds(era02), speeds(era03)
print("up_02 n=%d span=%.1f-%.1f speeds=%s" % (len(era02), era02[0][0] - t0, era02[-1][0] - t0, cluster(sp02)))
print("up_03 n=%d span=%.1f-%.1f speeds=%s" % (len(era03), era03[0][0] - t0, era03[-1][0] - t0, cluster(sp03)))

# ---- bd short-cmd records + nearest dn_9a echo -------------------------------
def nearest_text(t, win=1.2):
    best = None
    for tt, tx in texts:
        if abs(tt - t) <= win:
            best = (tt - t, tx)
    return best

cmds = []
for t, key, m, ph in records:
    if m == "bd" and len(ph) // 2 <= 10:
        cmds.append((t, key, ph))
# 78/79 -> dn_0b echo correlation
n0b = {}
for t, op, hx in dn_events:
    if op == "dn_0b":
        near = min(cmds, key=lambda c: abs(c[0] - t), default=None)
        if near and abs(near[0] - t) < 1.0:
            n0b[near[2]] = n0b.get(near[2], 0) + 1

# ---- write CSVs --------------------------------------------------------------
OUT.mkdir(parents=True, exist_ok=True)
with open(OUT / "frames.tsv", "w") as f:
    for t, pay in ups:
        f.write("%.3f\t%s\n" % (t, pay.hex()))

def echo_label(ph):
    e = nearest_text([c[0] for c in cmds if c[2] == ph][0], 1.0)
    return e[1] if e else ""

# Table A: movement
with open(OUT / "table_a_movement.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["op", "session_key", "count", "era_rel_s", "record_bytes",
                "layout", "speed_clusters_ups", "verdict", "hex_sample"])
    s02 = [r for r in records if r[2] == "02"]
    s03 = [r for r in records if r[2] == "03"]
    for key in ("ae63d760", "de4ef84f"):
        ss = [r for r in s02 if r[1] == key]
        if ss:
            ts_ = sorted(r[0] for r in ss)
            w.writerow(["0x02", key, len(ss), "%.0f-%.0f" % (ts_[0] - t0, ts_[-1] - t0), 20,
                        "pos f32x3 + tail8(yaw?u16|u16|u8|u8|ctr u16) UNKNOWN 部分; 無 eid 前綴",
                        cluster([s for s in speeds([(t, k, m, p, tl) for t, k, m, p, tl in mv if k == key and m == "02"])]),
                        "mouse-era movement (inferred from era switch); ORIG 確有送 0x02",
                        ss[0][3]])
        ss = [r for r in s03 if r[1] == key]
        if ss:
            ts_ = sorted(r[0] for r in ss)
            w.writerow(["0x03", key, len(ss), "%.0f-%.0f" % (ts_[0] - t0, ts_[-1] - t0), 28,
                        "eid u32 + pad u32 + pos f32x3 + tail8(yaw?u16|u16|u8|u8|ctr u16) UNKNOWN 部分",
                        cluster([s for s in speeds([(t, k, m, p, tl) for t, k, m, p, tl in mv if k == key and m == "03"])]),
                        "keyboard-era movement; 主體 op",
                        ss[0][3]])
    w.writerow(["dn_0x33", "-", sum(1 for _, o, _ in dn_events if o == "dn_33"), "-", 44,
                "eid u32 + pos f32x3 + dir u32x3 (schema msg_0033; loopcap-validated; 4786/4786 len=44B)",
                "", "server movement broadcast", ""])
    # pace note: walk~2 run~5 clusters exist in BOTH eras -> pace switch is not an op switch

# Table B: summon/pet
with open(OUT / "table_b_summon.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["cmd", "bd_payload", "count", "first_rel_s", "server_echo(dn_9a <=1.2s)", "meaning"])
    seen = collections.Counter(c[2] for c in cmds)
    firsts = {}
    for t, k, ph in cmds:
        firsts.setdefault(ph, t)
    big16 = "00000000830a80024b004b008671012e"
    rows = []
    cast = [r for r in records if r[2] == "83"]
    for ph, c in sorted(seen.items(), key=lambda x: firsts[x[0]]):
        rows.append(["bd", ph, c, "%.1f" % (firsts[ph] - t0), echo_label(ph), ""])
    # summon cast 0x83
    rows.insert(0, ["83(len11)", cast[0][3] if cast else "", len(cast),
                    "%.1f" % (cast[0][0] - t0) if cast else "",
                    "技能冷却中（还需 5.0 秒）→ 4.0s 後 召唤出了「中型凤凰」", "summon skill cast (炎鳳真言)"])
    # keepalive bd 16B
    ka = [r for r in records if r[2] == "bd" and r[3] == big16]
    rows.append(["bd(len16)", big16, len(ka), "%.1f" % (ka[0][0] - t0) if ka else "",
                 "", "periodic keepalive/status (語義 UNKNOWN)"])
    for r in rows:
        ph = r[1]
        if ph.startswith("0000000089"):
            r[5] = "召回/靠近主人"
        elif ph.startswith("000000008802"):
            r[5] = "跟隨模式 (88 02)"
        elif ph.startswith("000000008801"):
            r[5] = "防禦模式 (88 01)"
        elif ph.startswith("000000008a"):
            r[5] = "攻擊指定目標 eid=%s" % ("0x%08x" % struct.unpack("<I", bytes.fromhex(ph[10:18]))[0] if len(ph) >= 18 else "?")
        elif ph in n0b:
            r[5] = "動作指令 → dn_0b 廣播 x%d" % n0b[ph]
        w.writerow(r)
    w.writerow(["解散", "-", 0, "-", "無 dn_9a 解散文字", "NOT_RUN: 捕獲期無解散指令"])

# Table C: action/emote
with open(OUT / "table_c_action.csv", "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["cmd", "payload", "count", "times_rel_s", "server_echo", "meaning"])
    for ph in ("0000000078", "0000000079", "000000007a", "000000007b",
               "000000007c", "000000007e", "000000007f"):
        ts_ = ["%.1f" % (c[0] - t0) for c in cmds if c[2] == ph]
        if not ts_:
            continue
        w.writerow(["bd u8 0x%02x" % int(ph[8:10], 16), ph, len(ts_), ",".join(ts_),
                    ("dn_0b 廣播 x%d" % n0b[ph]) if ph in n0b else "dn_bd/dn_e5/f1/f2 或 bb 屬性流", "UNKNOWN（動作/表情候選）"])
    n99 = [r for r in records if r[2] == "99"]
    w.writerow(["99(len7)", n99[0][3] if n99 else "", len(n99),
                ",".join("%.1f" % (r[0] - t0) for r in n99), "dn_bb props burst", "UNKNOWN（狀態查詢/面板候選）"])
    w.writerow(["跳躍", "-", 0, "-", "無", "NOT_FOUND: 捕獲期無獨立 jump wire op（client-local 推測）"])

print("CSVs written to", OUT)
