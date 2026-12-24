#!/usr/bin/env python3
# byte_diff.py v4 — dual-axis reconciliation.
# Axis A (byte): per-op SEQUENCE alignment — golden nth occurrence of each op
#   vs Go nth occurrence, bodies envelope-normalized (9c: strip [9c01][key4]
#   head + [entID][echo][01] tail; bare: op=datagram[:2]). No cross-op
#   positional walk (interleave jitter caused v3 cascade desyncs).
# Axis B (timing): server-send kernel timestamps from a lo-interface tcpdump
#   pcap of the Go capture (client-drain-distorted RX times are NOT used);
#   anchors createOK-relative, ±50ms.
# Skips: 0081/0082 (slot-dependent charlist echo rows), 9801 (client b801-seq
#   echo — replay client's seq count can't match golden's 883-bundle history),
#   b801 (heartbeat cadence), <17B 9c channel acks (both sides).
#   0008-Tod body[14:18] (f32 worldclock era) is session-clock-dependent —
#   excluded from byte equality, documented.
import json, struct, sys, argparse, subprocess, os
from collections import Counter, defaultdict

C2g = 360.522
SKIP = {"0081", "0082", "9801", "b801"}

def norm(hx):
    b = bytes.fromhex(hx)
    if b[:2] == b"\x9c\x01":
        if len(b) < 17:
            return None
        body = b[6:-9]
        return body[:2].hex(), body[2:].hex()
    return b[:2].hex(), b[2:].hex()

def load_golden(window):
    fr = json.load(open("/home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json"))
    rows = []
    for f in fr:
        if f.get("flow") != "phase1" or f.get("dir") != "down":
            continue
        rel = (f["t"] - C2g) * 1000
        if 0 <= rel <= (window + 0.2) * 1000:
            n = norm(f["hex"])
            if n:
                rows.append((rel, n[0], n[1], f.get("idx", len(rows))))
    # frames.json is already in capture (send) order; intra-ms sniffer
    # timestamp jitter must NOT reorder it — keep raw order.
    return rows

def load_go_pcap(pcap, window):
    # parse pcap of UDP :32601 server->client datagrams (linktype EN10MB)
    data = open(pcap, "rb").read()
    gh = data[:24]
    magic = gh[:4]
    if magic == b"\xd4\xc3\xb2\xa1":
        endian = "<"
    elif magic == b"\xa1\xb2\xc3\xd4":
        endian = ">"
    else:
        raise SystemExit("not a pcap: %r" % magic)
    rows = []
    off = 24
    n = len(data)
    while off + 16 <= n:
        ts_s, ts_us, incl, orig = struct.unpack(endian + "IIII", data[off:off + 16])
        off += 16
        pkt = data[off:off + incl]
        off += incl
        if len(pkt) < 34:
            continue
        eth_type = struct.unpack(">H", pkt[12:14])[0]
        ip_off = 14
        if eth_type == 0x8100:  # vlan
            ip_off = 18
        if struct.unpack(">H", pkt[ip_off - 2:ip_off])[0] != 0x0800:
            continue
        ihl = (pkt[ip_off] & 0xF) * 4
        proto = pkt[ip_off + 9]
        if proto != 17:
            continue
        src = pkt[ip_off + 12:ip_off + 16]
        udp_off = ip_off + ihl
        sport, dport = struct.unpack(">HH", pkt[udp_off:udp_off + 4])
        if sport != 32601:  # server -> client datagrams
            continue
        payload = pkt[udp_off + 8:]
        try:
            hx = payload.hex()
        except Exception:
            continue
        nrm = norm(hx)
        if nrm is None:
            continue
        rows.append(((ts_s + ts_us / 1e6) * 1000.0, nrm[0], nrm[1]))
    rows.sort()
    return rows

def createl(rows):
    # createOK-relative: first 0080 whose body is the create row (>=40 hex
    # chars); pcap rows carry absolute kernel ms, frames.json rows carry
    # C2-relative ms.
    for row in rows:
        rel, op, b = row[0], row[1], row[2]
        if op == "0080" and len(b) >= 40:
            return rel
    return 0.0

ap = argparse.ArgumentParser()
ap.add_argument("--pcap", default="/tmp/bp_entry_I.pcap")
ap.add_argument("--window", type=float, default=21.0)
ap.add_argument("--report", default="/tmp/byte_diff_report_3.md")
ap.add_argument("--max-details", type=int, default=40)
a = ap.parse_args()

g = load_golden(a.window)
v = load_go_pcap(a.pcap, a.window)
ck_g, ck_v = createl(g), createl(v)
gs = [(r - ck_g, op, b) for r, op, b, _i in g
      if op not in SKIP and r - ck_g <= a.window * 1000]
# drop pre-createOK frames from the Go capture (login/charlist phase rows)
vs = [(r - ck_v, op, b) for r, op, b in v
      if op not in SKIP and -10 <= r - ck_v <= a.window * 1000]

gseq, vseq = defaultdict(list), defaultdict(list)
for rel, op, b in gs:
    gseq[op].append((rel, b))
for rel, op, b in vs:
    vseq[op].append((rel, b))

fails, passes = [], 0
for op in sorted(set(gseq) | set(vseq)):
    G, V = gseq.get(op, []), vseq.get(op, [])
    nmax = max(len(G), len(V))
    for i in range(nmax):
        if i >= len(G):
            fails.append((op, i, "GO-ONLY", None, V[i][0], "", V[i][1]))
        elif i >= len(V):
            fails.append((op, i, "GO-MISSING", G[i][0], None, G[i][1], ""))
        else:
            bg, bv = G[i][1], V[i][1]
            if op == "0008" and len(bg) == 48 and len(bv) == 48:
                # exclude session-clock f32 worldtime: Tod body bytes 16-19
                # = hex chars 32:40 (f32b=8.0 tail stays compared)
                bg2 = bg[:32] + bg[40:]
                bv2 = bv[:32] + bv[40:]
            else:
                bg2, bv2 = bg, bv
            if bg2 == bv2:
                passes += 1
            else:
                xb, yb = bytes.fromhex(bg), bytes.fromhex(bv)
                diff_at = next((k for k, (x, y) in enumerate(zip(xb, yb)) if x != y), min(len(xb), len(yb)))
                fails.append((op, i, "BYTE-DIFF len %d vs %d @body[%d]" % (len(bg) // 2, len(bv) // 2, diff_at), G[i][0], V[i][0], bg, bv))

ANCH = [("0005", 0), ("0006", 0), ("0007", 0), ("0080", 2), ("3302", 0), ("ed00", 0),
        ("0a00", 0), ("0c01", 0), ("e500", 0), ("e600", 0),
        ("d900", 0), ("da00", 0), ("c900", 0), ("e700", 0), ("e500", 8), ("e600", 8)]
def first_at(seq, op, nth):
    return seq[op][nth][0] if len(seq.get(op, [])) > nth else None
timing = []
tpass = tfail = 0
for op, nth in ANCH:
    tg, tv = first_at(gseq, op, nth), first_at(vseq, op, nth)
    if tg is None or tv is None:
        timing.append((op, nth, tg, tv, None, "MISSING")); tfail += 1; continue
    d = tv - tg
    ok = abs(d) <= 50
    timing.append((op, nth, round(tg), round(tv), round(d), "PASS" if ok else "FAIL"))
    tpass, tfail = tpass + (1 if ok else 0), tfail + (0 if ok else 1)

rep = ["# byte_diff_report_3 — 字節＋時序雙軸 round 3 (2026-12-24)\n"]
rep.append("- golden: frames.json phase1 down, C2=360.522, createOK=C2+63 (createOK-rel %.0fms)" % ck_g)
rep.append("- go: %s pcap kernel-send timestamps (client-drain distortion eliminated), createOK-rel %.0fms" % (a.pcap, ck_v))
rep.append("- axis A: per-op nth alignment; skips=%s; <17B 9c acks excluded both sides" % sorted(SKIP))
rep.append("- 0008-Tod body[14:18] (f32 worldclock era) excluded as session-clock-dependent\n")
rep.append("## 軸 A: byte PASS=%d FAIL=%d\n" % (passes, len(fails)))
rep.append("fail 分佈: %s\n" % Counter(f[0] + ":" + f[2].split(";")[0].split(" ")[0] for f in fails).most_common())
rep.append("## 軸 B: 錨點 createOK-rel ±50ms (pcap kernel timestamps)")
rep.append("| op | nth | golden ms | go ms | Δ | 判定 |")
rep.append("|---|---|---|---|---|---|")
for op, nth, tg, tv, d, s in timing:
    rep.append("| %s#%d | %s | %s | %s | %s |" % (op, nth + 1, tg, tv, d, s))
rep.append("\ntiming PASS=%d FAIL=%d\n" % (tpass, tfail))
rep.append("## 軸 A FAIL 明細（前 %d）" % a.max_details)
for og, i, status, tg, tv, bg, bv in fails[: a.max_details]:
    rep.append("### FAIL ('%s', %d) — %s\n```" % (og, i, status))
    if tg is not None:
        rep.append("golden @+%.0fms body(%dB): %s" % (tg, len(bg) // 2, bg))
    if tv is not None:
        rep.append("Go     @+%.0fms body(%dB): %s" % (tv, len(bv) // 2, bv))
    rep.append("```")
cen = lambda seq: Counter(op for op in seq for _ in seq[op])
cg, cv = Counter({o: len(v_) for o, v_ in gseq.items()}), Counter({o: len(v_) for o, v_ in vseq.items()})
rep.append("\n## op census\n\n| op | golden | go |\n|---|---|---|")
for op in sorted(set(gseq) | set(vseq)):
    rep.append("| %s | %d | %d |" % (op, len(gseq.get(op, [])), len(vseq.get(op, []))))
open(a.report, "w").write("\n".join(rep))
print("byte PASS=%d FAIL=%d | timing PASS=%d FAIL=%d" % (passes, len(fails), tpass, tfail))
