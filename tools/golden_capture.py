#!/usr/bin/env python3
"""Gate-3 golden capture — extract real-client session frames from gate hex logs.

Parses the TW2_LOG_HEX frame log (log/gate.log[.N]) into per-peer frame lists,
groups them into sessions, and extracts the anti-onion golden set:

  D18  48B varlen 0xC0 login token   (b801 | key | c0 00 23 | " "+md5 | seq)
  D16  varlen 0xC3 select frame      (b801 | key | c3 <len u8> <name GBK>)

for account "v" real-machine sessions (peer 192.168.100.183 — tw2.exe on the
VM), writing capture/golden/*.json with hex + decode + replay expectations.

Usage:
  python3 tools/golden_capture.py scan  [--account v] [--logs log/gate.log*]
  python3 tools/golden_capture.py capture --account v --out capture/golden
"""
import argparse, glob, json, os, re, sys

# gate send SRC -> DST N bytes hex=HEX          (s2c; SRC==DST==peer tag)
# gate recv login PEER N bytes hex=HEX          (c2s login port)
# gate recv base  PEER N bytes hex=HEX          (c2s base channel/baseapp port)
FRAME = re.compile(
    r"^(?P<ts>\S+) INFO gate (?P<kind>send|recv login|recv base)\s+"
    r"(?:(?P<src>\S+) -> (?P<dst>\S+)|(?P<peer>\S+)) (?P<len>\d+) bytes hex=(?P<hex>[0-9a-f]+)$")
# new framelog format (D15 go.exe-style):
#   TS INFO gate 收 Login 包 PEER len=N          (c2s login)
#   TS INFO gate 收 BaseApp 包 PEER len=N        (c2s base)
#   TS INFO gate 发 clientInterface(b801) NB → PEER   (s2c b801 envelope)
#   TS INFO gate 发 id=xx <title> NB → PEER           (s2c mercury frame)
#   TS INFO gate     aa bb cc ...                     (16 bytes per line)
NEW_RX = re.compile(r"^(\S+) INFO gate 收 (Login|BaseApp) 包 (\S+) len=(\d+)$")
NEW_TX = re.compile(r"^(\S+) INFO gate 发 (?:clientInterface\(b801\)|id=\S+ .+?) (\d+)B → (\S+)$")
NEW_HEX = re.compile(r"^(\S+) INFO gate     ([0-9a-f]{1,2}(?: [0-9a-f]{1,2})*)$")
NEW_SKIP = re.compile(r"^(\S+) INFO gate (?:收包原文|发 .+ \(\d+B\))")
SESS_OPEN = re.compile(r"^(\S+) INFO gate 建立會話 tag=(\S+) peer=(\S+) loginKey=(\d+)")
LOGIN = re.compile(r'^(\S+) INFO gate login reqID=\d+ account="([^"]*)".*?peer=(\S+)')
SELECT = re.compile(r'^(\S+) INFO gate selectCharacter\(0xC3\): account="([^"]*)" name="([^"]*)"')

GAP_SPLIT_S = 300.0  # per-peer frames separated by more than this = new session


def parse_ts(ts):
    # 2026-12-18T00:55:54.707 (log local time; ordering only needs monotonicity)
    (y, mo, d) = int(ts[0:4]), int(ts[5:7]), int(ts[8:10])
    (h, mi, s) = int(ts[11:13]), int(ts[14:16]), int(ts[17:19])
    ms = int(ts[20:23]) if len(ts) > 19 else 0
    return (((((y * 366 + mo * 31 + d) * 24 + h) * 60 + mi) * 60 + s) * 1000 + ms)


def load_frames(paths):
    frames, logins, selects, sess = [], [], [], []

    def flush(p):
        if p and p["hexbuf"]:
            raw = bytes.fromhex(p["hexbuf"].replace(" ", ""))
            frames.append({
                "ts": p["ts"], "t": parse_ts(p["ts"]), "dir": p["dir"], "ch": p["ch"],
                "peer": p["peer"], "len": len(raw), "hex": raw.hex(),
                "src": p["src"], "line": p["line"],
            })

    for path in paths:
        with open(path, "r", errors="replace") as f:
            pending = None
            for lineno, line in enumerate(f, 1):
                line = line.rstrip("\n")
                if pending:
                    hm = NEW_HEX.match(line)
                    if hm and hm.group(1) == pending["ts"]:
                        pending["hexbuf"] += " " + hm.group(2)
                        raw = bytes.fromhex(pending["hexbuf"].replace(" ", ""))
                        if len(raw) >= pending["declared"]:
                            flush(pending)
                            pending = None
                        continue
                    if NEW_SKIP.match(line):
                        # 收包原文 / (NB) echo line between header and hex block
                        continue
                    flush(pending)
                    pending = None
                m = FRAME.match(line)
                if m:
                    frames.append({
                        "ts": m.group("ts"), "t": parse_ts(m.group("ts")),
                        "dir": "s2c" if m.group("kind") == "send" else "c2s",
                        "ch": "base" if "base" in m.group("kind") else "login",
                        "peer": m.group("src") if m.group("kind") == "send" else m.group("peer"),
                        "len": int(m.group("len")), "hex": m.group("hex"),
                        "src": os.path.basename(path), "line": lineno,
                    })
                    continue
                if NEW_SKIP.match(line):
                    continue
                m = NEW_RX.match(line)
                if m:
                    pending = {"ts": m.group(1), "t": parse_ts(m.group(1)), "dir": "c2s",
                               "ch": "base" if m.group(2) == "BaseApp" else "login",
                               "peer": m.group(3), "declared": int(m.group(4)),
                               "hexbuf": "", "src": os.path.basename(path), "line": lineno}
                    continue
                m = NEW_TX.match(line)
                if m:
                    pending = {"ts": m.group(1), "t": parse_ts(m.group(1)), "dir": "s2c",
                               "ch": "base", "peer": m.group(3), "declared": int(m.group(2)),
                               "hexbuf": "", "src": os.path.basename(path), "line": lineno}
                    continue
                m = LOGIN.match(line)
                if m:
                    logins.append({"ts": m.group(1), "t": parse_ts(m.group(1)),
                                   "account": m.group(2), "peer": m.group(3),
                                   "src": os.path.basename(path), "line": lineno})
                    continue
                m = SELECT.match(line)
                if m:
                    selects.append({"ts": m.group(1), "t": parse_ts(m.group(1)),
                                    "account": m.group(2), "name": m.group(3)})
                    continue
                m = SESS_OPEN.match(line)
                if m:
                    sess.append({"ts": m.group(1), "t": parse_ts(m.group(1)),
                                 "peer": m.group(3)})
            flush(pending)
    frames.sort(key=lambda x: x["t"])
    return frames, logins, selects, sess


def sessions_of(frames):
    """Split per-peer frame streams into sessions on large time gaps."""
    by_peer = {}
    for fr in frames:
        by_peer.setdefault(fr["peer"], []).append(fr)
    out = []
    for peer, frs in by_peer.items():
        cur = []
        for fr in frs:
            if cur and fr["t"] - cur[-1]["t"] > GAP_SPLIT_S * 1000:
                out.append({"peer": peer, "frames": cur})
                cur = []
            cur.append(fr)
        if cur:
            out.append({"peer": peer, "frames": cur})
    out.sort(key=lambda s: s["frames"][0]["t"])
    return out


def account_for(sess, logins):
    peer, t0, t1 = sess["peer"], sess["frames"][0]["t"], sess["frames"][-1]["t"]
    best = ""
    for lg in logins:
        if lg["peer"] == peer and t0 - 5000 <= lg["t"] <= t1 + 5000 and lg["account"]:
            best = lg["account"]
    return best


def decode_frame(fr):
    """Minimal informational decode of a b801-wrapped c2s frame."""
    h = bytes.fromhex(fr["hex"])
    d = {"wrapper": h[:2].hex(), "chan": h[1], "key": h[2:6].hex()}
    inner = h[6:]
    if not inner:
        return d
    d["ie_id"] = "0x%02x" % inner[0]
    d["inner_hex"] = inner.hex()
    if len(inner) >= 3:
        be16 = (inner[1] << 8) | inner[2]
        if 3 + be16 <= len(inner):
            d["varlen_be16"] = be16
            d["body_hex"] = inner[3:3 + be16].hex()
            d["tail_hex"] = inner[3 + be16:].hex()
        elif inner[1] == len(inner) - 2:
            d["varlen_u8"] = inner[1]
            d["body_hex"] = inner[2:].hex()
    return d


def is_d18(fr):
    h = bytes.fromhex(fr["hex"])
    return (fr["dir"] == "c2s" and fr["ch"] == "base" and len(h) == 48
            and h[0] == 0xB8 and h[1] == 0x01 and h[6] == 0xC0
            and h[7] == 0x00 and h[8] == 0x23)


def is_d16(fr):
    h = bytes.fromhex(fr["hex"])
    return (fr["dir"] == "c2s" and fr["ch"] == "base" and h[0] == 0xB8
            and h[1] == 0x01 and h[6] == 0xC3
            and len(h) >= 9 and h[7] == len(h) - 8)


# s2c response-class markers (bare IE frames: id BE16 + len BE16 + body)
RX_CLASS = [
    ("loginreply", "0080"), ("charlist", "0082"), ("charcount", "0081"),
    ("reset", "0005"), ("createok", "0080"),
]


def frame_note(fr):
    if is_d18(fr):
        return "D18 48B varlen C0 login token"
    if is_d16(fr):
        return "D16 varlen C3 selectCharacter"
    return ""


def scan(account, paths):
    frames, logins, selects, _ = load_frames(paths)
    sess_list = sessions_of(frames)
    hits = []
    for s in sess_list:
        acct = account_for(s, logins)
        if account and acct != account:
            continue
        d18 = [f for f in s["frames"] if is_d18(f)]
        d16 = [f for f in s["frames"] if is_d16(f)]
        sel = [x for x in selects if s["frames"][0]["t"] - 5000 <= x["t"] <= s["frames"][-1]["t"] + 5000]
        if not (d18 or d16):
            continue
        hits.append({"peer": s["peer"], "account": acct, "start": s["frames"][0]["ts"],
                     "end": s["frames"][-1]["ts"], "nframes": len(s["frames"]),
                     "d18": len(d18), "d16": len(d16), "select": sel[:1]})
    return hits, sess_list, logins


def write_session(outdir, s, acct, logins):
    t0 = s["frames"][0]["t"]
    # Trim mega-sessions (heartbeat-kept-alive for hours): keep from session
    # start up to 300s past the last golden frame of interest.
    golden_ts = [f["t"] for f in s["frames"] if is_d18(f) or is_d16(f)]
    if golden_ts:
        cut = min(max(golden_ts) + 60_000, s["frames"][-1]["t"])
        raw = [f for f in s["frames"] if f["t"] <= cut]
    else:
        raw = s["frames"][:2000]
    # Shrink probe-flood sessions: keep session head (login handshake),
    # golden frames, milestone c2s frames (skip heartbeat/ack repeats) and
    # class-bearing s2c frames — enough to replay + assert the frame order.
    frames = []
    for i, f in enumerate(raw):
        keep = (i < 40 or is_d18(f) or is_d16(f)
                or (f["dir"] == "c2s" and f["len"] not in (2, 6, 10))
                or (f["dir"] == "s2c" and classes_seen([f])))
        if keep:
            frames.append(f)
    if len(frames) > 900:
        frames = frames[:900]
    name = "session-%s-%s.json" % (acct or "unknown", s["frames"][0]["ts"].replace(":", "").replace("-", "")[:15])
    peer = s["peer"]
    doc = {
        "name": name, "kind": "session",
        "source": "%s:%d" % (frames[0]["src"], frames[0]["line"]),
        "peer": peer, "account": acct,
        "started": frames[0]["ts"], "ended": frames[-1]["ts"],
        "golden": {"d18": [f["hex"] for f in frames if is_d18(f)],
                   "d16": [f["hex"] for f in frames if is_d16(f)]},
        "s2c_classes": [c for c in classes_seen(frames)],
        "frames": [{
            "t_ms": f["t"] - t0, "ts": f["ts"], "dir": f["dir"], "ch": f["ch"],
            "len": f["len"], "hex": f["hex"],
            **({"note": frame_note(f)} if frame_note(f) else {}),
        } for f in frames],
    }
    p = os.path.join(outdir, name)
    with open(p, "w") as f:
        json.dump(doc, f, indent=1, ensure_ascii=False)
    return name


def classes_seen(frames):
    out = []
    for f in frames:
        if f["dir"] != "s2c":
            continue
        h = f["hex"]
        for cls, mark in RX_CLASS:
            if h.startswith(mark) and cls not in out:
                out.append(cls)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("mode", choices=["scan", "capture"])
    ap.add_argument("--account", default="v")
    ap.add_argument("--logs", default="log/gate.log*")
    ap.add_argument("--out", default="capture/golden")
    ap.add_argument("--limit", type=int, default=0, help="only newest N sessions with golden frames")
    a = ap.parse_args()
    paths = sorted(glob.glob(a.logs))
    if not paths:
        sys.exit("no logs match %s" % a.logs)
    hits, sess_list, logins = scan(a.account, paths)
    if a.mode == "scan":
        for h in hits:
            print("%s .. %s peer=%s acct=%s frames=%d d18=%d d16=%d sel=%s" % (
                h["start"], h["end"], h["peer"], h["account"], h["nframes"],
                h["d18"], h["d16"], h["select"][0]["name"] if h["select"] else "-"))
        print("total sessions with golden frames: %d" % len(hits))
        return
    os.makedirs(a.out, exist_ok=True)
    picked = hits[-a.limit:] if a.limit else hits
    names = []
    by_start = {s["frames"][0]["ts"]: s for s in sess_list}
    for h in picked:
        s = by_start.get(h["start"])
        if not s:
            continue
        names.append(write_session(a.out, s, h["account"], logins))
    # single-frame golden extracts (newest of each kind, account v,
    # real machine peer preferred over 127.0.0.1 bot probes)
    cand = {}
    for s in sess_list:
        acct = account_for(s, logins)
        if a.account and acct != a.account:
            continue
        for f in s["frames"]:
            for kind, pred in (("d18-c0-login", is_d18), ("d16-c3-select", is_d16)):
                if not pred(f):
                    continue
                real = f["peer"].startswith("192.168.100.")
                cur = cand.get(kind)
                rank = (1 if real else 0, f["t"])
                if cur is None or rank > cur[0]:
                    cand[kind] = (rank, f, s, acct)
    index = []
    for kind, (rank, f, s, acct) in sorted(cand.items()):
        sess_name = "session-%s-%s.json" % (acct or "unknown", s["frames"][0]["ts"].replace(":", "").replace("-", "")[:15])
        doc = {
            "name": kind + "-" + (acct or "unknown"), "kind": "frame",
            "source": "%s:%d" % (f["src"], f["line"]), "captured": f["ts"],
            "peer": f["peer"], "account": acct, "dir": f["dir"], "channel": f["ch"],
            "hex": f["hex"], "len": f["len"], "decoded": decode_frame(f),
            "session_file": sess_name,
            "session": "started=%s frames=%d" % (s["frames"][0]["ts"], len(s["frames"])),
            "expect": (["loginreply:flag=6", "reset"]
                       if kind.startswith("d16") else
                       # D18r2 parity: 0xC0 token = onAccountLogin → charlist
                       # machine (BuildLoginStatus + sendCharacterList);
                       # loginReply(6) only fires later on 0xC3 select.
                       ["charlist", "charcount"]),
        }
        p = os.path.join(a.out, doc["name"] + ".json")
        with open(p, "w") as fj:
            json.dump(doc, fj, indent=1, ensure_ascii=False)
        index.append({"file": os.path.basename(p), "kind": kind, "captured": f["ts"], "hex": f["hex"]})
    with open(os.path.join(a.out, "index.json"), "w") as f:
        json.dump({"account": a.account, "logs": [os.path.basename(p) for p in paths],
                   "sessions": names, "frames": index}, f, indent=1, ensure_ascii=False)
    for n in names:
        print("wrote %s/%s" % (a.out, n))
    for i in index:
        print("wrote %s/%s (%s @%s)" % (a.out, i["file"], i["kind"], i["captured"]))


if __name__ == "__main__":
    main()
