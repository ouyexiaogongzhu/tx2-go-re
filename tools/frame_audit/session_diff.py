#!/usr/bin/env python3
"""session_diff.py — align a Go gate-log window (or a pcap) against the golden
session frame list and diff them as a /sequence of (dir, op, len)/ tokens.

WHY
  `src/internal/server/framelog.go:195` (TX) prints only `len+peer` and :216
  (RX) prints only `which+peer+len`; the hex body is printed by the wire-gate
  observe helpers as `收包原文 (NB)` / `发 <label> (NB)`.  Comparing a live
  window against capture/golden-session-1222/analysis/frames.json tells you
  which frame (op + length) the Go server did not send / sent extra, without
  needing a pcap.

INPUTS
  --log <path>      gate log ("[gate] <ISO> INFO gate ...") or the dedicated
                    framelog ("<ISO> INFO framelog ..."), default
                    <repo>/run/cluster-manual-w3.log
  --log-fmt <fmt>   auto (default) | gate | framelog. auto picks framelog
                    when any line contains " INFO framelog ", else gate.
  --pcap <path>     alternative: classic pcap, UDP payloads only
  --since/--until   ISO-8601 window (inclusive). Naive timestamps are used as
                    written: gate and framelog lines carry local (+08) wall
                    clock, so a log window is compared against log lines as-is
                    (both sides parse naive as UTC, identical offset); golden
                    frames.json t is relative seconds and is NOT windowed.
                    For --pcap the window is compared against the pcap epoch
                    (UTC), i.e. pcap windows must be given in UTC.
  --golden <path>   frames.json (list of {t,dir,flow,src,dst,len,hex})
  --flow <name>     golden flow filter (default: phase1; "all" = every flow)

FRAME EXTRACTION (log — gate and framelog share the trigger shape)
  RX  trigger line : `收包原文 (NB)`            -> dir=up   (client -> server)
  TX  trigger line : `发 <label> (NB)`          -> dir=down (server -> client)
  then the following lines `INFO gate  aa bb ..` (gate) or
  `INFO framelog     aa bb ..` (framelog), 16 bytes/line, are collected until
  NB bytes are read.  A block whose collected length != NB is dropped
  and counted in `SKIP`.  Lines without a timestamp are ignored.  Framelog
  header lines (`收 ... len=NB` / `发 ... NB → peer`) are not triggers; only
  the `(NB)` form is, so each frame is collected exactly once.

OP DECODE (b801 envelope / 9c 01 envelope)
  b[0]==0x9c and b[1]==0x01 : op = b[6]                -> symbol "9c.<b6>"
                              EXCEPT len==15 and b[14]==0x01: the 15B 9c frame
                              is the rolling ack (b[6] is a counter 0,1,2,...
                              on both sides, never an op) -> symbol "9c.ack".
                              raw b[6] is kept in the JSON as `op_byte`.
  b[0]==0xb8                : feature = b[6] (msgID)   -> symbol "b8.<b6>"
  anything else             : first two bytes hex      -> symbol "<b0b1>"

ALIGNMENT
  difflib.SequenceMatcher (autojunk=False) over the two token lists, then every
  non-equal block is classified:
    MISSING   token in golden, absent in Go
    EXTRA     token in Go, absent in golden
    OUT-OF-ORDER  same token multiset in both, different order
    LEN-DIFF  same (dir, op), different length
    TRUNCATION (subset of MISSING) golden frames past the end of the Go window
  plus a targeted rule:
    ACK_RULE  an `up b8.c0 48` (0xC0 token upload) must be followed by a
              `down 9c.ack 15`; golden has it, Go does not -> ACK_MISS.
"""
import argparse
import difflib
import json
import os
import re
import struct
import sys
from collections import Counter
from datetime import datetime, timezone

REPO = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
DEF_LOG = os.path.join(REPO, "run", "cluster-manual-w3.log")
DEF_GOLDEN = os.path.join(REPO, "capture", "golden-session-1222", "analysis", "frames.json")

GATE_TS = re.compile(r"^\[gate\] (\S+?) INFO gate ")
FRAMELOG_TS = re.compile(r"^(\S+?) INFO framelog ")
RX_MARK = re.compile(r"收包原文 \((\d+)B\)")
TX_MARK = re.compile(r"发\s+(.*?)\s*\((\d+)B\)\s*$")
HEX_LINE = re.compile(r"INFO gate\s+((?:[0-9a-f]{2})(?: [0-9a-f]{2}){0,15})\s*$")
FRAMELOG_HEX = re.compile(r"INFO framelog\s+((?:[0-9a-f]{2})(?: [0-9a-f]{2}){0,15})\s*$")


# ---------------------------------------------------------------- helpers
def parse_epoch(s):
    s = s.strip().replace("/", "-")
    if not s:
        raise ValueError("empty timestamp")
    if s.endswith("Z"):
        s = s[:-1] + "+00:00"
    d = datetime.fromisoformat(s)
    if d.tzinfo is None:
        d = d.replace(tzinfo=timezone.utc)
    return d.timestamp()


def parse_ports(spec):
    ports = set()
    for part in spec.split(","):
        part = part.strip()
        if not part:
            continue
        if "-" in part:
            a, b = part.split("-", 1)
            ports.update(range(int(a), int(b) + 1))
        else:
            ports.add(int(part))
    return ports


def op_of(raw):
    """Return (symbol, op_byte).  See module docstring."""
    if len(raw) >= 8 and raw[0] == 0x9C and raw[1] == 0x01:
        if len(raw) == 15 and raw[14] == 0x01:
            return "9c.ack", raw[6]
        return "9c.%02x" % raw[6], raw[6]
    if raw and raw[0] == 0xB8:
        if len(raw) > 6:
            return "b8.%02x" % raw[6], raw[6]
        return "b8", None
    return raw[:2].hex(), None


def token(f):
    return (f["dir"], f["op"], f["len"])


def detect_log_fmt(lines):
    for ln in lines:
        if " INFO framelog " in ln:
            return "framelog"
    return "gate"


# ---------------------------------------------------------------- inputs
def frames_from_log(path, since, until, log_fmt="auto"):
    with open(path, encoding="utf-8", errors="replace") as fh:
        lines = fh.read().split("\n")
    if log_fmt == "auto":
        log_fmt = detect_log_fmt(lines)
    ts_re = FRAMELOG_TS if log_fmt == "framelog" else GATE_TS
    hex_re = FRAMELOG_HEX if log_fmt == "framelog" else HEX_LINE
    frames, skipped, n = [], 0, len(lines)
    i = 0
    while i < n:
        line = lines[i]
        m = ts_re.match(line)
        if m:
            ts = m.group(1)
            try:
                t = parse_epoch(ts)
            except ValueError:
                t = None
            rx = RX_MARK.search(line)
            tx = None if rx else TX_MARK.search(line)
            if t is not None and since <= t <= until and (rx or tx):
                nb = int(rx.group(1) if rx else tx.group(2))
                direction = "up" if rx else "down"
                label = "收包原文" if rx else tx.group(1)
                cur, hx = i + 1, []
                while cur < n and len(hx) * 16 < nb:
                    m2 = hex_re.search(lines[cur])
                    if not m2:
                        break
                    hx.append(m2.group(1))
                    cur += 1
                raw = bytes.fromhex("".join(hx))
                if len(raw) >= nb:
                    raw = raw[:nb]
                    sym, ob = op_of(raw)
                    frames.append(dict(t=ts, dir=direction, len=nb, op=sym,
                                       op_byte=ob, label=label, hex=raw.hex()))
                else:
                    skipped += 1
                i = cur
                continue
        i += 1
    return frames, skipped


def frames_from_pcap(path, since, until, server_ports):
    data = open(path, "rb").read()
    if data[:4] == b"\xd4\xc3\xb2\xa1":
        endian, scale = "<", 1e-6
    elif data[:4] == b"\xa1\xb2\xc3\xd4":
        endian, scale = ">", 1e-6
    elif data[:4] == b"\x4d\x3c\xb2\xa1":
        endian, scale = "<", 1e-9
    elif data[:4] == b"\xa1\xb2\x3c\x4d":
        endian, scale = ">", 1e-9
    else:
        raise SystemExit("not a classic pcap: %s" % path)
    frames, off, n = [], 24, len(data)
    while off + 16 <= n:
        ts_s, ts_f, incl, _o = struct.unpack(endian + "IIII", data[off:off + 16])
        off += 16
        pkt = data[off:off + incl]
        off += incl
        if len(pkt) < 34:
            continue
        ip_off = 14
        if struct.unpack(">H", pkt[12:14])[0] == 0x8100:
            ip_off = 18
        if struct.unpack(">H", pkt[ip_off - 2:ip_off])[0] != 0x0800:
            continue
        ihl = (pkt[ip_off] & 0xF) * 4
        if pkt[ip_off + 9] != 17:
            continue
        udp = ip_off + ihl
        sport, dport = struct.unpack(">HH", pkt[udp:udp + 4])
        payload = pkt[udp + 8:]
        t = ts_s + ts_f * scale
        if not (since <= t <= until):
            continue
        if not payload:
            continue
        direction = "down" if sport in server_ports else "up"
        sym, ob = op_of(payload)
        frames.append(dict(t="%.6f" % t, dir=direction, len=len(payload), op=sym,
                           op_byte=ob, label="pcap:%d>%d" % (sport, dport),
                           hex=payload.hex()))
    return frames, 0


def load_golden(path, flow):
    if not path or not os.path.exists(path):
        sys.stderr.write("WARN golden not found: %s (diffing against an empty set)\n" % path)
        return []
    with open(path) as fh:
        fr = json.load(fh)
    out = []
    for f in fr:
        if flow != "all" and f.get("flow") != flow:
            continue
        raw = bytes.fromhex(f["hex"])
        sym, ob = op_of(raw)
        out.append(dict(t=f["t"], dir=f["dir"], len=len(raw), op=sym, op_byte=ob,
                        label=f.get("flow", ""), hex=f["hex"], src=f.get("src"),
                        dst=f.get("dst"), raw=raw))
    out.sort(key=lambda f: f["t"])
    return out


# ---------------------------------------------------------------- diff
class Blk:
    def __init__(self, kind, gidx=(), xidx=(), note=""):
        self.kind = kind
        self.gidx = list(gidx)
        self.xidx = list(xidx)
        self.note = note


def align(g_tokens, x_tokens):
    """Return (blocks, pairs) ; pairs = list of (golden_idx, go_idx).

    Common prefix/suffix are trimmed first: on a 18k-frame golden set difflib's
    find_longest_match is O(n*m) in Python and an identical pair would take
    ~70s; after trimming, identical input is free and real windows stay <2s.
    """
    ng, nx = len(g_tokens), len(x_tokens)
    if g_tokens == x_tokens:
        return [], [(i, i) for i in range(ng)]
    pl = 0
    while pl < ng and pl < nx and g_tokens[pl] == x_tokens[pl]:
        pl += 1
    sl = 0
    while sl < ng - pl and sl < nx - pl and g_tokens[ng - 1 - sl] == x_tokens[nx - 1 - sl]:
        sl += 1
    pairs = [(i, i) for i in range(pl)]
    for k in range(sl):
        pairs.append((ng - sl + k, nx - sl + k))

    gs = g_tokens[pl:ng - sl]
    xs = x_tokens[pl:nx - sl]
    sm = difflib.SequenceMatcher(None, gs, xs, autojunk=False)
    blocks = []
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        i1 += pl; i2 += pl; j1 += pl; j2 += pl
        if tag == "equal":
            pairs.extend((i1 + k, j1 + k) for k in range(i2 - i1))
            continue
        if tag == "delete":
            note = "tail: golden continues past log window" if i2 == ng and j2 == nx else ""
            blocks.append(Blk("missing", range(i1, i2), (), note))
        elif tag == "insert":
            blocks.append(Blk("extra", (), range(j1, j2)))
        else:  # replace
            if Counter(g_tokens[i1:i2]) == Counter(x_tokens[j1:j2]):
                blocks.append(Blk("ooo", range(i1, i2), range(j1, j2)))
                continue
            gp = list(range(i1, i2))
            xp = list(range(j1, j2))
            # 1) drop the tokens present on both sides (order ignored): matched
            for gpos in list(gp):
                for xpos in xp:
                    if x_tokens[xpos] == g_tokens[gpos]:
                        gp.remove(gpos)
                        xp.remove(xpos)
                        break
            # 2) same (dir, op) but different length -> LEN-DIFF
            for gpos in list(gp):
                for xpos in list(xp):
                    gt, bt = g_tokens[gpos], x_tokens[xpos]
                    if gt[0] == bt[0] and gt[1] == bt[1] and gt[2] != bt[2]:
                        blocks.append(Blk("len_diff", [gpos], [xpos], "%dB!=%dB" % (gt[2], bt[2])))
                        gp.remove(gpos)
                        xp.remove(xpos)
                        break
            for gpos in gp:
                blocks.append(Blk("missing", [gpos]))
            for xpos in xp:
                blocks.append(Blk("extra", (), [xpos]))
    return blocks, pairs


def fmt_g(f):
    return "t=%s %s %s %dB" % (f["t"] if not isinstance(f["t"], float) else "%.3f" % f["t"], f["dir"], f["op"], f["len"])


def fmt_x(f):
    return "%s %s %s %dB" % (f["t"], f["dir"], f["op"], f["len"])


def group_rows(blocks, frames, idx_attr):
    """Group frames inside blocks by (dir, op, len) preserving first-seen order."""
    rows, order = {}, []
    for b in blocks:
        for i in getattr(b, idx_attr):
            f = frames[i]
            key = (f["dir"], f["op"], f["len"])
            if key not in rows:
                rows[key] = {"n": 0, "first": f["t"], "last": f["t"], "idx": [], "note": b.note}
                order.append(key)
            r = rows[key]
            r["n"] += 1
            r["last"] = f["t"]
            r["idx"].append(i)
            if b.note:
                r["note"] = b.note
    return [(k, rows[k]) for k in order]


def main():
    ap = argparse.ArgumentParser(description="diff a gate log / pcap frame window against golden frames.json")
    ap.add_argument("--log", default=None, help="gate log path (default <repo>/run/cluster-manual-w3.log)")
    ap.add_argument("--log-fmt", choices=("auto", "gate", "framelog"), default="auto",
                    help="log line format (default auto: framelog when ' INFO framelog ' is present)")
    ap.add_argument("--pcap", default=None, help="classic pcap input instead of --log")
    ap.add_argument("--frames-json", default=None,
                    help="input side taken from a frames.json-shaped file (honours --flow); "
                         "use with --golden <same file> for the golden-vs-golden self test")
    ap.add_argument("--since", default="", help="ISO-8601 start (inclusive, UTC)")
    ap.add_argument("--until", default="", help="ISO-8601 end (inclusive, UTC)")
    ap.add_argument("--golden", default=DEF_GOLDEN, help="golden frames.json")
    ap.add_argument("--flow", default="phase1", help="golden flow filter (default phase1; 'all' = all)")
    ap.add_argument("--cap", type=int, default=0, help="cap golden to first N frames (0=no cap)")
    ap.add_argument("--server-ports", default="32200-32210,32601",
                    help="pcap: UDP ports (or a-b ranges) owned by the server -> dir=down")
    ap.add_argument("--show", type=int, default=30, help="max rows per section in text output")
    ap.add_argument("--json", action="store_true", help="emit machine-readable JSON instead of text")
    ap.add_argument("--frames-out", default=None, help="write the input frames (ts,dir,label,len,op,hex) as TSV")
    args = ap.parse_args()

    # golden (or the log/frames input) may live only in the main tree because
    # capture/golden-* is untracked: resolve against REPO, then the sibling tree.
    def resolve(p):
        if not p:
            return p
        sib = os.path.join(os.path.dirname(REPO.rstrip("/")), "tx2-go-re")
        cands = [p]
        if os.path.isabs(p) and p.startswith(REPO + os.sep):
            cands.append(os.path.join(sib, os.path.relpath(p, REPO)))
        cands += [os.path.join(REPO, p), os.path.join(sib, p)]
        for c in cands:
            if os.path.exists(c):
                return c
        return p

    args.golden = resolve(args.golden)
    if args.frames_json:
        args.frames_json = resolve(args.frames_json)
    if args.log is None:
        args.log = DEF_LOG
    args.log = resolve(args.log)

    since = parse_epoch(args.since) if args.since else 0.0
    until = parse_epoch(args.until) if args.until else 4e18

    skipped = 0
    if args.frames_json:
        src = "frames-json=%s" % args.frames_json
        xframes = []
        for f in json.load(open(args.frames_json)):
            if args.flow != "all" and f.get("flow") != args.flow:
                continue
            raw = bytes.fromhex(f["hex"])
            sym, ob = op_of(raw)
            xframes.append(dict(t=float(f["t"]), dir=f["dir"], len=len(raw), op=sym,
                                op_byte=ob, label=f.get("flow", ""), hex=f["hex"]))
        xframes.sort(key=lambda f: f["t"])
    elif args.pcap:
        src = "pcap=%s" % args.pcap
        xframes, skipped = frames_from_pcap(args.pcap, since, until, parse_ports(args.server_ports))
    else:
        log = args.log or DEF_LOG
        if not os.path.exists(log):
            alt = os.path.join(os.path.dirname(REPO.rstrip("/")), "tx2-go-re", "run", "cluster-manual-w3.log")
            if os.path.exists(alt) and not args.log:
                log = alt
        if not os.path.exists(log):
            raise SystemExit("log not found: %s" % log)
        if args.log_fmt == "auto":
            with open(log, encoding="utf-8", errors="replace") as fh:
                lfmt = detect_log_fmt(fh.read().split("\n"))
        else:
            lfmt = args.log_fmt
        src = "log=%s fmt=%s" % (log, lfmt)
        xframes, skipped = frames_from_log(log, since, until, lfmt)

    gframes = load_golden(args.golden, args.flow)
    if args.cap:
        gframes = gframes[:args.cap]

    gtok = [token(f) for f in gframes]
    xtok = [token(f) for f in xframes]
    blocks, pairs = align(gtok, xtok)

    b_missing = [b for b in blocks if b.kind == "missing"]
    b_tail = [b for b in b_missing if b.note.startswith("tail")]
    b_miss = [b for b in b_missing if not b.note.startswith("tail")]
    b_extra = [b for b in blocks if b.kind == "extra"]
    b_ooo = [b for b in blocks if b.kind == "ooo"]
    b_len = [b for b in blocks if b.kind == "len_diff"]

    # ---- ACK rule: up b8.c0 48 followed by down 9c.ack 15
    g2x = dict(pairs)
    ack = {"golden_pairs": 0, "ok": 0, "miss": []}
    for gi in range(len(gtok) - 1):
        if gtok[gi] == ("up", "b8.c0", 48) and gtok[gi + 1] == ("down", "9c.ack", 15):
            ack["golden_pairs"] += 1
            xj = g2x.get(gi + 1)
            if xj is not None and g2x.get(gi, -9) + 1 == xj:
                ack["ok"] += 1
            else:
                ack["miss"].append({"golden_t": gframes[gi]["t"],
                                    "go_t": xframes[g2x[gi]]["t"] if gi in g2x else None})
    ack["go_b8c0"] = sum(1 for t in xtok if t == ("up", "b8.c0", 48))
    ack["go_ack"] = sum(1 for t in xtok if t == ("down", "9c.ack", 15))

    # ---- per (dir,op,len) stats
    gc = Counter(gtok)
    xc = Counter(xtok)
    keys = sorted(set(gc) | set(xc), key=lambda k: (-abs(gc.get(k, 0) - xc.get(k, 0)), k))
    stats = [{"dir": k[0], "op": k[1], "len": k[2], "golden": gc.get(k, 0), "go": xc.get(k, 0)}
             for k in keys]

    trunc = sum(len(b.gidx) for b in b_tail)
    trunc_first = gframes[b_tail[0].gidx[0]]["t"] if b_tail else None
    trunc_last = gframes[b_tail[-1].gidx[-1]]["t"] if b_tail else None
    n_missing = sum(len(b.gidx) for b in b_missing)
    n_extra = sum(len(b.xidx) for b in b_extra)
    n_ooo = sum(len(b.gidx) for b in b_ooo)
    n_len = len(b_len)

    counts = {
        "golden_frames": len(gframes), "go_frames": len(xframes),
        "equal": len(pairs), "missing": n_missing, "missing_tail": trunc,
        "missing_real": n_missing - trunc, "extra": n_extra,
        "ooo": n_ooo, "len_diff": n_len, "skipped_blocks": skipped,
    }

    if args.frames_out:
        with open(args.frames_out, "w") as fh:
            fh.write("ts\tdir\top\tlen\tlabel\thex\n")
            for f in xframes:
                fh.write("%s\t%s\t%s\t%d\t%s\t%s\n" % (f["t"], f["dir"], f["op"], f["len"], f["label"], f["hex"]))

    if args.json:
        out = {
            "meta": {"src": src, "since": args.since, "until": args.until,
                     "golden": args.golden, "flow": args.flow, "cap": args.cap,
                     "server_ports": args.server_ports if args.pcap else None},
            "counts": counts, "ack_rule": ack, "stats": stats,
            "truncated_tail": {"n": trunc, "first_golden_t": trunc_first, "last_golden_t": trunc_last},
            "missing": [{"dir": k[0], "op": k[1], "len": k[2], "n": r["n"],
                         "first_t": r["first"], "last_t": r["last"], "note": r["note"]}
                        for k, r in group_rows(b_miss, gframes, "gidx")],
            "extra": [{"dir": k[0], "op": k[1], "len": k[2], "n": r["n"],
                       "first_t": r["first"], "last_t": r["last"]}
                      for k, r in group_rows(b_extra, xframes, "xidx")],
            "out_of_order": [{"n": len(b.gidx), "golden": [fmt_g(gframes[i]) for i in b.gidx],
                              "go": [fmt_x(xframes[j]) for j in b.xidx]} for b in b_ooo],
            "len_diff": [{"golden": fmt_g(gframes[b.gidx[0]]), "go": fmt_x(xframes[b.xidx[0]]),
                          "note": b.note} for b in b_len],
        }
        print(json.dumps(out, indent=1, ensure_ascii=False))
        return

    P = print
    P("# session_diff  src=%s" % src)
    P("# window=%s..%s  golden=%s flow=%s" % (args.since or "-", args.until or "-", args.golden, args.flow))
    P("SRC       frames=%d up=%d down=%d skipped_blocks=%d"
      % (len(xframes), sum(1 for f in xframes if f["dir"] == "up"),
         sum(1 for f in xframes if f["dir"] == "down"), skipped))
    P("GOLDEN    frames=%d flow=%s" % (len(gframes), args.flow))
    P("ALIGN     equal=%d missing=%d (of which golden-tail=%d) extra=%d ooo=%d len_diff=%d"
      % (counts["equal"], n_missing, trunc, n_extra, n_ooo, n_len))
    P("ACK_RULE  golden(up b8.c0 48 -> down 9c.ack 15)=%d ok=%d miss=%d | go b8.c0=%d go ack=%d"
      % (ack["golden_pairs"], ack["ok"], len(ack["miss"]), ack["go_b8c0"], ack["go_ack"]))

    P("")
    P("== MISSING (in golden, absent in Go) ==")
    P("TRUNC   golden tail beyond the log window: %d frames (t=%s..%s) — not a defect"
      % (trunc, trunc_first if trunc_first is not None else "-", trunc_last if trunc_last is not None else "-"))
    rows = group_rows(b_miss, gframes, "gidx")
    for k, r in rows[:args.show]:
        P("MISS  %-4s %-7s %3dB x%-4d golden_t=%s..%s"
          % (k[0], k[1], k[2], r["n"], r["first"], r["last"]))
    if len(rows) > args.show:
        P("MISS  ... %d more groups" % (len(rows) - args.show))

    P("")
    P("== EXTRA (in Go, absent in golden) ==")
    rows = group_rows(b_extra, xframes, "xidx")
    for k, r in rows[:args.show]:
        P("EXTRA %-4s %-7s %3dB x%-4d go_t=%s..%s" % (k[0], k[1], k[2], r["n"], r["first"], r["last"]))
    if len(rows) > args.show:
        P("EXTRA ... %d more groups" % (len(rows) - args.show))

    P("")
    P("== OUT-OF-ORDER ==")
    for b in b_ooo[:args.show]:
        P("OOO   n=%d golden[0]=%s go[0]=%s" % (len(b.gidx), fmt_g(gframes[b.gidx[0]]), fmt_x(xframes[b.xidx[0]])))
    if len(b_ooo) > args.show:
        P("OOO   ... %d more" % (len(b_ooo) - args.show))

    P("")
    P("== SAME OP, DIFFERENT LENGTH ==")
    for b in b_len[:args.show]:
        P("LEN   golden[%s] vs go[%s]" % (fmt_g(gframes[b.gidx[0]]), fmt_x(xframes[b.xidx[0]])))
    if len(b_len) > args.show:
        P("LEN   ... %d more" % (len(b_len) - args.show))

    P("")
    P("== ACK RULE (up b8.c0 48 must be followed by down 9c.ack 15) ==")
    P("ACK   golden_pairs=%d ok=%d miss=%d" % (ack["golden_pairs"], ack["ok"], len(ack["miss"])))
    for a in ack["miss"][:args.show]:
        P("ACK   MISS golden_t=%s go_t=%s  (up b8.c0 48 without 15B ack)"
          % (a["golden_t"] if not isinstance(a["golden_t"], float) else "%.3f" % a["golden_t"],
             a["go_t"] or "-"))

    P("")
    P("== PER (dir,op,len) COUNTS (golden vs go, top %d by delta) ==" % min(25, args.show))
    for s in stats[:min(25, args.show)]:
        P("STAT  %-4s %-7s %3dB golden=%-5d go=%-5d delta=%+d"
          % (s["dir"], s["op"], s["len"], s["golden"], s["go"], s["go"] - s["golden"]))


if __name__ == "__main__":
    main()
