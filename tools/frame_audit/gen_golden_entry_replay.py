#!/usr/bin/env python3
# gen_golden_entry_replay.py — extract the deterministic world-entry segment
# from the ORIG golden-1222 capture (frames.json, phase1 down) into a verbatim
# replay doc for the Go server. Ground truth: capture/golden-session-1222/
# analysis/frames.json (ORIG binary session, wall anchor t=341.700).
#
# Window: C2-relative (1078, 25000] ms — the entry bundle head (two 15B
# channel acks client-echo ca/cb @1140/1203, bare 0006/0008x2/0007/0080,
# 9c 33 mover + 0xed shapeshift) plus everything up to past the last
# maintenance row: the AoI storm (0x0c attr rows / 0x0a avatarUpdates), the
# 33xx mover sweep, and the bare reliable-layer acks. ORIG pacing is
# preserved frame-for-frame. Head-boundary why: window opens above the
# create-tail ack c9 @1076 (belongs to the char-create segment) and below
# the first bundle ack ca @1140 (report golden-g5-worldentry 2026-12-26).
#
# Epoch: atMs = C2_rel − 72  (C3 = C2+818; createOK = C2+63; the Go paced
# goroutine starts ~9ms after createOK ⇒ atMs = createOK_rel − 9).
#
# Frame encoding:
#   ch=1: d = 9c-frame body = datagram[6:len-9] (strip [9c01][key4] head and
#         [entID u32][echo u32][01] tail) — Go rebuilds envelope with its own
#         key/seq/echo, so bytes inside the body are preserved verbatim.
#   ch=0: d = FULL bare datagram hex (mercury reliable-layer frames).
import json, os

FR = "/home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json"
OUT = "/home/vincent/rea-work/tx2-go-re/data/statics/golden1222-entry.json"
C2 = 360.522
WLO, WHI = 1078.0, 25000.0
# Bare ops that depend on session state (client bundle counter echo / slot
# rows) are skipped — Go synthesizes 9801 keepalives itself; 0081/0082 are
# slot-dependent echo rows the comparator excludes anyway.
SKIP_BARE = {"9801", "0081", "0082"}

fr = json.load(open(FR))
rows = []
for f in fr:
    if f.get("flow") != "phase1" or f.get("dir") != "down":
        continue
    rel = (f["t"] - C2) * 1000
    if not (WLO < rel <= WHI):
        continue
    hx = f["hex"]
    b = bytes.fromhex(hx)
    if b[:2] == b"\x9c\x01":
        # 15B [9c01][key][seq][echo][01] acks inside the entry-bundle head
        # zone (rel <= 1390, i.e. before the old storm window) replay as
        # empty-body rows — Go's envelope rebuild turns them back into 15B
        # frames (hexDecodeString("") -> nil body). Acks later in the storm
        # stay skipped: Go's own seq bookkeeping emits them, and both
        # comparator sides exclude <17B.
        if len(b) >= 17 or (len(b) >= 15 and rel <= 1390):
            rows.append({"at": round(rel) - 72, "ch": 1, "d": b[6:-9].hex()})
    else:
        if b[:2].hex() in SKIP_BARE:
            continue
        rows.append({"at": round(rel) - 72, "ch": 0, "d": hx})
rows.sort(key=lambda r: r["at"])
doc = {
    "space": 0,  # NOT a statics doc — loadStatics must ignore (doc.Space==0)
    "note": ("golden-1222 world-entry segment verbatim replay; source capture/"
             "golden-session-1222/analysis/frames.json (ORIG ground truth); "
             "window C2-rel (1078,25000]; atMs = fitted 1000.000*(t-360.594) "
             "(== C2rel-72); ch=1 body=datagram[6:-9] (head 15B acks bodyless); "
             "ch=0 raw bare datagram"),
    "count": len(rows),
    "frames": rows,
}
os.makedirs(os.path.dirname(OUT), exist_ok=True)
json.dump(doc, open(OUT, "w"))
print("frames:", len(rows), "first:", rows[0], "last:", rows[-1])
