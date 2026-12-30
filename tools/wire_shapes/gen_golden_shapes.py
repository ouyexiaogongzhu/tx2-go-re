#!/usr/bin/env python3
"""golden 形庫生成腳本：capture/golden-session-1222/analysis/frames.json
   → data/wire/golden_shapes.json

形 key = (outer op u16le@0, 內部標籤)：
  0x019C（down）：len==15 → ack（[9c01][key][ctr][echo][01]，無 op）；
              其他 → data 形，op = u8@6（91b CORRECTION-1：pkt[6:8] LE16 係誤標，
              bodyLen BE16@7..8 高 byte 會污染標籤）。
  0x01B8（up）  ：維持原 u16le@6。
正規化形 = 恆定前綴（group 內全樣本同值的位元組；樣本數 <5 的位組全遮罩，
          信封 sess4@2..6 一律遮罩；上限 16B）＋ 長度級（全長度集合）。

用途：wire-shape gate（src/internal/protocol/wiregate.go）發幀前驗形。
源數據：ORIG golden session（capture/golden-session-1222，72,054 幀 0 壞行）。
"""
import json
import os
import struct
from collections import defaultdict

BASE = os.path.dirname(os.path.abspath(__file__))            # tools/wire_shapes
ROOT = os.path.dirname(os.path.dirname(BASE))                # repo root
SRC_CANDIDATES = [
    os.path.join(ROOT, "capture", "golden-session-1222",
                 "analysis", "frames.json"),
    # wt-d30 樹無 capture 副本；五樹 frames.json md5 全同（953a4888…）
    os.path.join(os.path.dirname(ROOT), "tx2-go-re", "capture",
                 "golden-session-1222", "analysis", "frames.json"),
]
SRC = next(p for p in SRC_CANDIDATES if os.path.exists(p))
OUT = os.path.join(ROOT, "data", "wire", "golden_shapes.v2.json")

ENVELOPE_OUTER = {0x019C, 0x01B8}   # 9c01 down / b8 up: tag2+sess4+payload
ACK_LEN = 15                        # [9c01][key4][ctr4][echo4][01]
PREFIX_CAP = 16                     # 恆定前綴上限（bytes，自 offset 0 起算）
CONST_MIN_COUNT = 5                 # group 樣本數 <5 → 前綴全遮罩（避免單幀過擬合）
MIN_SHAPE_COUNT = 2                 # count==1 的形不入庫（一次性/噪音幀）
SESS_MASK = {2, 3, 4, 5}            # session-id 位元組一律遮罩（隨 session 變）


def norm_prefix(frames):
    """回傳 (prefix_hex_with_??, const_n, masked_n)。offset 0 起算。"""
    n = min(min(len(f) for f in frames), PREFIX_CAP)
    out = []
    const_n = masked_n = 0
    for pos in range(n):
        vals = {f[pos] for f in frames}
        if pos not in SESS_MASK and len(vals) == 1 \
                and len(frames) >= CONST_MIN_COUNT:
            out.append("%02x" % vals.pop())
            const_n += 1
        else:
            out.append("??")
            masked_n += 1
    return "".join(out), const_n, masked_n


def main():
    frames = json.load(open(SRC))
    groups = defaultdict(list)          # (outer, inner) -> [bytes]
    flows = defaultdict(set)
    for fr in frames:
        h = bytes.fromhex(fr["hex"])
        if len(h) < 2:
            continue
        outer = struct.unpack("<H", h[:2])[0]
        inner = None
        if outer == 0x019C:
            if len(h) == ACK_LEN:
                inner = "ack"              # 15B reliable-channel ack，無 op
            elif len(h) >= 8:
                inner = h[6]               # 91b：data 形 op = u8@6
        elif outer in ENVELOPE_OUTER and len(h) >= 8:
            inner = struct.unpack("<H", h[6:8])[0]   # 0x01B8 維持原邏輯
        groups[(outer, inner)].append(h)
        flows[(outer, inner)].add(fr["flow"])

    shapes = []
    dropped = 0
    for (outer, inner), fs in sorted(groups.items(),
                                     key=lambda kv: (kv[0][0], str(kv[0][1]))):
        prefix, const_n, masked_n = norm_prefix(fs)
        lengths = sorted({len(f) for f in fs})
        if len(fs) < MIN_SHAPE_COUNT:
            dropped += 1
            continue
        if outer == 0x019C:
            kind = "ack" if inner == "ack" else "data"
            inner_op = None if inner == "ack" else "0x%02x" % inner
        else:
            kind = None
            inner_op = (None if inner is None else "0x%04x" % inner)
        shape = {
            "outer_op": "0x%04x" % outer,
            "inner_op": inner_op,
            "count": len(fs),
            "flows": sorted(flows[(outer, inner)]),
            "lengths": lengths,
            "length_class": {"min": lengths[0], "max": lengths[-1]},
            "prefix_offset": 0,
            "prefix": prefix,
            "const_bytes": const_n,
            "masked_bytes": masked_n,
            "samples": [fs[0].hex(), fs[-1].hex()],
        }
        if kind:
            shape["kind"] = kind
        shapes.append(shape)

    doc = {
        "schema": 1,
        "desc": "golden wire 形庫 v2：由 ORIG golden session 全量幀抽取的 "
                "(outer op, 內部標籤, 長度級, 恆定前綴) 集合；wire-shape gate "
                "（src/internal/protocol/wiregate.go）發幀前比對本檔＋data/wire/*.json spec。"
                "v2 修正 91b CORRECTION-1：0x019C 15B ack 無 op（inner_op=null, kind=ack），"
                "data 形 op=u8@6；0x01B8 與其他 outer 維持 v1 邏輯。",
        "generated_by": "tools/wire_shapes/gen_golden_shapes.py",
        "source": os.path.relpath(SRC, ROOT),
        "source_md5": "953a488871e0e7f8c4eec1e2d477dc70",
        "v1_file": "data/wire/golden_shapes.json",
        "source_frame_count": len(frames),
        "shape_count": len(shapes),
        "dropped_singleton_groups": dropped,
        "min_shape_count": MIN_SHAPE_COUNT,
        "shapes": shapes,
    }
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w") as f:
        json.dump(doc, f, ensure_ascii=False, indent=1)
    print("shapes=%d frames=%d out=%s" % (len(shapes), len(frames), OUT))
    big = sorted(shapes, key=lambda s: -s["count"])[:10]
    for s in big:
        print("  %s inner=%s count=%d lengths=%d..%d const=%d"
              % (s["outer_op"], s["inner_op"], s["count"],
                 s["length_class"]["min"], s["length_class"]["max"],
                 s["const_bytes"]))


if __name__ == "__main__":
    main()
