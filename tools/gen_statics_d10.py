#!/usr/bin/env python3
"""D10: generate data/statics/space1.json from the ORIG shop world-entry capture.

Source ground truth: capture/orig-live-20261218/orig_shop_world_entry.log
(ORIG tw2106serverc live capture, space 1, 223 AoI storm entities =
65 fam 0x21 NPC + 12 fam 0x20 waypoint-stone + 9 fam 0x30 boundary-stone
+ 1 fam 0x40 boatyard + 136 fam 0x11 monster-table entities).

The emitted runs hex is the ORIG 0x0a avatarUpdate run region verbatim
(name/title GBK blobs) — the Go server replays it byte-exact instead of
padding with d3 garbage (m0v33-era stormBlob).

Usage: python3 tools/gen_statics_d10.py > data/statics/space1.json
"""
import json
import re
import struct
import sys

LOG = "capture/orig-live-20261218/orig_shop_world_entry.log"
NPC_JSON = "data/npc/01-江南.json"

log = open(LOG).read()
frames = []
for m in re.finditer(r"^F(\d+) \[([^\]]+)\] len=(\d+) ([0-9a-f]+)", log, re.M):
    frames.append((int(m.group(1)), bytes.fromhex(m.group(4))))

npc_rows = json.load(open(NPC_JSON))["npc"]
by_namehex = {r["nameHex"].lower(): r for r in npc_rows}

ents = {}
for no, b in frames:
    if b[:2] != b"\x9c\x01" or b[6] != 0x0A or len(b) <= 30:
        continue
    body = b[7:]
    eid = struct.unpack("<I", body[2:6])[0]
    u6 = struct.unpack("<H", body[6:8])[0]
    pos = struct.unpack("<fff", body[8:20])
    u20 = struct.unpack("<I", body[20:24])[0]
    runs = body[25:-9]
    ents[eid] = dict(fam=eid >> 16, u6=u6, pos=[round(p, 2) for p in pos],
                     u20=u20, runs=runs.hex())

KIND = {0x11: "monster", 0x20: "static", 0x21: "npc", 0x30: "static", 0x40: "static"}
out = []
for eid, e in sorted(ents.items()):
    runs = bytes.fromhex(e["runs"])
    kind = KIND[e["fam"]]
    rec = dict(kind=kind, fam=e["fam"], u6=e["u6"], u20=e["u20"],
               pos=e["pos"], runs=e["runs"], rid=0, nameHex="")
    if kind == "npc":
        # Two ORIG run shapes for fam 0x21:
        #   C  (SystemTrader u6=0x7a): [N1][nameGBK][01][N2][titleGBK][02][X][00]
        #   A2 (typed NPC): [u16 rid][01][N1][nameGBK][02][N2][titleGBK]
        # Discriminator: A2 has runs[2]==0x01 (rid high byte / marker) and
        # runs[4+N1]==0x02; C has runs[0]=N1 then GBK name (runs[2] is a GBK
        # lead byte >= 0x81).
        isA2 = (len(runs) > 5 and runs[2] == 0x01
                and runs[3] in (4, 6, 8, 10, 12)
                and 4 + runs[3] < len(runs) and runs[4 + runs[3]] == 0x02)
        if isA2:
            rid = int.from_bytes(runs[0:2], "little")
            n1 = runs[3]
            rec["rid"] = rid
            rec["nameHex"] = runs[4:4 + n1].hex()
        else:
            n1 = runs[0]
            rec["nameHex"] = runs[1:1 + n1].hex()
        row = by_namehex.get(rec["nameHex"])
        if row:
            rec["roleName"] = row["roleName"]
            rec["entityType"] = row["entityType"]
    elif e["fam"] in (0x11, 0x30):
        rec["rid"] = int.from_bytes(runs[0:2], "little")
        n = runs[3]
        rec["nameHex"] = runs[4:4 + n].hex()
    else:  # 0x20/0x40 shape B: [N][blob]
        n = runs[0]
        rec["nameHex"] = runs[1:1 + n].hex()
    out.append(rec)

doc = {
    "space": 1,
    "source": "capture/orig-live-20261218/orig_shop_world_entry.log (D10)",
    "count": len(out),
    "entities": out,
}
json.dump(doc, sys.stdout, ensure_ascii=False, indent=1)
print()
