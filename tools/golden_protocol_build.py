#!/usr/bin/env python3
"""GP-08: rebuild protocol.json v2 registry sections from the golden census.

Reads the R2 v1.1 census report (tools/golden_census.py output), then
rewrites protocol.json in the repo root:
  meta.schema_version        -> 2
  meta.golden_baseline       -> W1 baseline primary, families under R2 v1.1
  meta.notes                 -> keying-canon note (W1 83 / GLM 89 historical)
  families.uplink/downlink   -> census records copied 1:1 (all inferred)
  defects[]                  -> b801-ghost-14B moved out of envelopes, evidence
                                rebased on the 1b9819c head-byte discriminator
                                + KEY0 GATE (no longer STRICT-SPLIT)
Every pre-existing key/value is preserved verbatim; no Go code or test
changes (GP-10 owns the machine gate).

Usage: python3 tools/golden_protocol_build.py [frames.json]
       (default canonical capture path, same resolution as golden_census.py)
"""

import hashlib
import json
import os
import sys

EXPECT_SHA = "d8c16d73686a41b97b656434cdbac51528784f4ca982284ea2ca7d145aaa47ad"
SNIFF_SHA = "d95f53290df692e7c19f5fc0ec38016e26d03bb8042248070f612c1e33f90294"
SNIFF_SIZE = 8147443
SRC_REF = "capture/golden-session-1222/analysis/frames.json"
CENSUS = "/home/vincent/rea-work/tx2/reports/golden-census-families.json"
PROTO = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                     "protocol.json")
GHOST = "b801-ghost-14B"

GROUPS = {
    "long_1222": {
        "path": "capture/golden-session-1222/",
        "role": "primary",
        "frames": 72054, "up": 31087, "down": 40967,
        "frames_json_sha256": EXPECT_SHA,
        "note": "主分母：族統計、protocol.json families、sync test 只鎖這組；"
                "proxy 為 phase1/phase2 逐幀鏡像，recorded/logical 並列",
    },
    "short_37": {
        "path": "capture/golden/",
        "role": "auxiliary",
        "sessions": 37, "frames": 3278,
        "bc01_frames": 17, "bc01_files": 3,
        "account": "v", "version_alignment": "unknown",
        "note": "輔助：稀有樣本/登入族（a100 87）/角色表變體（0082 655/0080 412/"
                "0005 209）候選；不入 families、不入 sync test、不回灌抽取器",
    },
    "attr": {
        "path": "capture/attr-golden/",
        "role": "separate",
        "note": "屬性語義候選；不進族統計",
    },
}
GROUPS_NOTE = ("三組禁止相加，任何 count 必須標 group（golden-rules-v1.2.md §1）。"
               "bc01 在 long_1222 觀測為 0，故 families 無 bc01（bc01 特徵全來自 "
               "live 觀測，記 coverage.gaps[]）；short_37 版本未對齊（會話 json 無 "
               "version 欄），其樣本僅 inferred 候選、不得升 verified。families 只收 "
               "long_1222（up 36 / down 145）。")

NOTES = ("W1 83 與 GLM 89 為歷史口徑，正典＝R2 v1.1（up 36 / down 145；"
         "golden-rules-v1.1.md 2026-12-26）。families.* 由 tools/golden_census.py "
         "自 frames.json（sha256 d8c16d73…）重算生成（GP-08），全數 status=inferred"
         "（R4：單側 golden 來源；晉升 verified 須 golden+live 同形＋回歸綠＋"
         "Qwen4 複核）。")

# b801-ghost-14B evidence rebased on 1b9819c: the head-byte discriminator
# (isOpaqueMovementBundle) routes movement heads ack-only BEFORE any IE walk,
# and the KEY0 GATE (dropKeyZeroEnvelope) drops synthesized key=0 envelopes —
# both supersede the STRICT-SPLIT strict-walk framing this defect used to cite.
GHOST_EVIDENCE = [
    "code: src/internal/server/server_sync.go:492 onSaveShortcut (ghost IE 0xC0 "
    "emitter); 1b9819c head-byte discriminator isOpaqueMovementBundle "
    "(src/internal/server/server_login.go:584 — [02|03|05]/bd 00 10 movement "
    "heads route ack-only BEFORE any IE split, OPAQUE MOVEMENT FIX "
    "server_login.go:819) + KEY0 GATE dropKeyZeroEnvelope "
    "(src/internal/server/server_core.go:496 — key=00000000 envelope never "
    "reaches the wire); both supersede the STRICT-SPLIT strict-walk framing",
    "test: src/internal/server/b8_opaque_movement_test.go:155 "
    "TestDropKeyZeroEnvelope (KEY0 GATE truth table: 14B ghost op05 sid=36145 / "
    "18B ghost op0b sid=57190 -> dropped; golden 31B position frame -> kept)",
    "live (defect, pre-fix): run/framelog-c0ack.log sid=45535 — 4 frames; "
    "wire-gate A/B on base a57702f observed 14B `b801000000000500010000000000` "
    "on the wire (fixed binary: 0)",
    "golden (negative): capture/golden-session-1222/analysis/frames.json — "
    "down b801 = 0 in 72054 frames",
    "doc: docs/fix-log-20261225-worldentry-bc01.md §B",
]


def die(msg):
    print("golden_protocol_build: FATAL: " + msg, file=sys.stderr)
    sys.exit(1)


def main():
    frames_path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
        os.path.dirname(PROTO), SRC_REF)
    if not os.path.exists(frames_path):
        die("frames.json not found: %s (capture/ is untracked — pass the "
            "canonical path, e.g. /home/vincent/rea-work/tx2-go-re/%s)"
            % (frames_path, SRC_REF))
    raw = open(frames_path, "rb").read()
    sha = hashlib.sha256(raw).hexdigest()
    if sha != EXPECT_SHA:
        die("frames.json sha256 mismatch: got %s want %s" % (sha, EXPECT_SHA))
    sniff = os.path.join(os.path.dirname(os.path.dirname(frames_path)),
                         "sniff.log")
    if not os.path.exists(sniff):
        die("sniff.log not found beside frames.json: %s" % sniff)
    sraw = open(sniff, "rb").read()
    ssha = hashlib.sha256(sraw).hexdigest()
    if ssha != SNIFF_SHA:
        die("sniff.log sha256 mismatch: got %s want %s" % (ssha, SNIFF_SHA))

    census = json.load(open(CENSUS))
    if census["meta"]["source_sha256"] != EXPECT_SHA:
        die("census source_sha256 mismatch: %s" % census["meta"]["source_sha256"])
    fams = census["families"]
    up = [r for r in fams if r["dir"] == "up"]
    dn = [r for r in fams if r["dir"] == "down"]
    if len(up) != 36 or len(dn) != 145:
        die("census families %d/%d != R2 v1.1 36/145" % (len(up), len(dn)))
    if not all(r["status"] == "inferred" and r.get("evidence") for r in fams):
        die("census has non-inferred status or missing evidence")

    proto = json.load(open(PROTO))
    envelopes = proto.get("envelopes", [])
    ghost = None
    kept = []
    for e in envelopes:
        if e.get("prefix") == GHOST:
            ghost = e
        else:
            kept.append(e)
    if ghost is None:
        # re-run over an already-built v2: the defect now lives in defects[]
        for d in proto.get("defects", []):
            if d.get("prefix") == GHOST:
                ghost = d
                break
    if ghost is None:
        die("%s not found in envelopes" % GHOST)

    defect = dict(ghost)
    defect["golden_seen"] = defect["golden_seen"].replace(
        "STRICT-SPLIT FIX forbids", "KEY0 GATE forbids")
    defect["evidence"] = GHOST_EVIDENCE

    proto["meta"]["schema_version"] = 2
    proto["meta"]["notes"] = NOTES
    proto["meta"]["golden_groups"] = GROUPS
    proto["meta"]["golden_groups_note"] = GROUPS_NOTE
    proto["meta"]["golden_baseline"] = {
        "group": "long_1222",
        "id": "golden-session-1222",
        "root": "capture/golden-session-1222",
        "account": "v",
        "frames_json": {"path": SRC_REF, "size": len(raw), "sha256": EXPECT_SHA},
        "sniff_log": {"path": "capture/golden-session-1222/sniff.log",
                      "size": len(sraw), "sha256": SNIFF_SHA},
        "frames_total": 72054, "up": 31087, "down": 40967,
        "bytes": 2082095, "bad_len_lines": 0,
        "t_range_s": [2.078, 1309.881],
        "flows": {"login": 3, "proxy": 34950, "phase1": 18398,
                  "phase2": 16552, "internal": 2151},
        "logical": {"up": 21209, "down": 22863,
                    "rule": "(t,dir,hex) dedup — proxy 32201<->56519 mirrors "
                            "phase1/phase2 byte-for-byte; flow is not a family "
                            "dimension (golden-rules-v1.1.md §1)"},
        "up_prefixes": {"b801": 28928, "f754": 2151, "0001": 4, "0100": 2,
                        "a100": 1, "0401": 1},
        "down_prefixes_count": 25,
        "down_prefixes_top": {"9c01": 40500, "9801": 388, "0082": 10,
                              "0080": 10, "0008": 8, "0006": 6, "0081": 4,
                              "0005": 4, "0007": 4, "000f": 4},
        "families": {"up": 36, "down": 145,
                     "canon": "R2 v1.1 (golden-rules-v1.1.md); W1 83 / "
                              "GLM 89 are historical keyings"},
        "derived_from": "sniff.log via analysis/parse_frames.py (re-runnable); "
                        "families via tools/golden_census.py (R2 v1.1)",
    }
    proto["families"] = {"uplink": up, "downlink": dn}
    proto["defects"] = [defect]
    proto["envelopes"] = kept

    with open(PROTO, "w") as fh:
        json.dump(proto, fh, ensure_ascii=False, indent=2)
        fh.write("\n")
    print("protocol.json v2 written: envelopes %d (moved %s), families up %d / "
          "down %d, defects %d"
          % (len(kept), GHOST, len(up), len(dn), len(proto["defects"])))


if __name__ == "__main__":
    main()
