#!/usr/bin/env python3
"""golden 形庫生成腳本 v2（schema 2）：capture/golden-session-1222/analysis/frames.json
   → data/wire/golden_shapes.v2.json

v2 對 v1（schema 1）三項修正（P4 flag-enforce-candidates-20261230 §4-C1/C3；
lane gate-fix-wiring 2026-12-30）：
  1. 內部 op 分類改真 op byte（inner[0]＝信封 byte@6；91a/91b spec 定案）。
     v1 用 LE16 pkt[6:8]，byte7 混入 movement x-float 低 byte／bodyLen 高
     byte／ack ctr——0x01b8|0x02 movement 一族被拆成 119 個 phantom
     variants（b801_inner_spec.json key_insight），未見過 x-low byte 的
     合法 movement 幀全數 unknown-inner 偽陽性。v2 key =
     (outer, "0x%02x" % byte@6)。
  2. eid 位 prefix 遮罩：信封形 bytes 9..12（body 頭 eid u32）一律 '??'——
     golden-1222 單一 session 玩家 eid=2 的取樣 bias（Lane 87/91 實錘）；
     與 Go 側 parseShapePrefix（wiregate.go）同源，v2 檔自帶遮罩。
  3. 0x8200 變長行改公式化長度級（length_formula：len = 0x23 + name_len，
     Lane 89 實證 T001 39B＝0x23+4；name_len 1..16，observed max 14）。
     0x8000/0x8100 無已證公式（89 §4-C2：0x80 32B 子形未判），維持離散集。

env 覆寫：TX2_GOLDEN_FRAMES（源 frames.json）、TX2_GOLDEN_OUT（輸出檔）。
注意：預設 OUT 仍是 data/wire/golden_shapes.json（v1 正本契約不變）；重生成
v2 用 TX2_GOLDEN_OUT=data/wire/golden_shapes.v2.json，勿覆蓋 v1 正本。
"""
import json
import os
import struct
from collections import defaultdict

BASE = os.path.dirname(os.path.abspath(__file__))            # tools/wire_shapes
ROOT = os.path.dirname(os.path.dirname(BASE))                # repo root
SRC = os.environ.get(
    "TX2_GOLDEN_FRAMES",
    os.path.join(ROOT, "capture", "golden-session-1222", "analysis", "frames.json"))
OUT = os.environ.get(
    "TX2_GOLDEN_OUT", os.path.join(ROOT, "data", "wire", "golden_shapes.json"))

ENVELOPE_OUTER = {0x019C, 0x01B8}   # 9c01 down / b8 up: tag2+key4+payload(inner op@6)
PREFIX_CAP = 16                     # 恆定前綴上限（bytes，自 offset 0 起算）
CONST_MIN_COUNT = 5                 # group 樣本數 <5 → 前綴全遮罩（避免單幀過擬合）
MIN_SHAPE_COUNT = 2                 # count==1 的形不入庫（一次性/噪音幀）
SESS_MASK = {2, 3, 4, 5}            # channel key 位元組一律遮罩（隨 session 變）
EID_MASK = {9, 10, 11, 12}          # 信封形 body 頭 eid u32（Lane 87/91 eid-bias）

# 公式化長度級（P4 §4-C1(b)）——只收已證公式，唔夠窄（無公式證據）不入：
#   0x8200 charlist row：[eid u32][nameLen u8][name GBK][lv][aspect 15B]
#   [physique 9B][final u8]，len = 35 + name_len（Lane 89 實證：T001 4B name
#   → 39B＝0x23+4；golden observed name_len 2/3/12/14 → 37/38/47/49）。
#   max 16 = observed 14 之上限保守延伸。
FORMULA_TIERS = {
    0x8200: {"var": "name_len", "base": 35, "min_var": 1, "max_var": 16},
}


def norm_prefix(frames, is_envelope):
    """回傳 (prefix_hex_with_??, const_n, masked_n)。offset 0 起算。"""
    n = min(min(len(f) for f in frames), PREFIX_CAP)
    out = []
    const_n = masked_n = 0
    for pos in range(n):
        vals = {f[pos] for f in frames}
        if pos not in SESS_MASK and not (is_envelope and pos in EID_MASK) \
                and len(vals) == 1 and len(frames) >= CONST_MIN_COUNT:
            out.append("%02x" % vals.pop())
            const_n += 1
        else:
            out.append("??")
            masked_n += 1
    return "".join(out), const_n, masked_n


def main():
    frames = json.load(open(SRC))
    groups = defaultdict(list)          # (outer, inner_byte|None) -> [bytes]
    flows = defaultdict(set)
    for fr in frames:
        h = bytes.fromhex(fr["hex"])
        if len(h) < 2:
            continue
        outer = struct.unpack("<H", h[:2])[0]
        inner = None
        if outer in ENVELOPE_OUTER and len(h) >= 7:
            inner = h[6]               # 真 op byte（91a/91b spec；非 LE16@6:8）
        groups[(outer, inner)].append(h)
        flows[(outer, inner)].add(fr["flow"])

    shapes = []
    dropped = 0
    for (outer, inner), fs in sorted(groups.items()):
        prefix, const_n, masked_n = norm_prefix(fs, inner is not None)
        lengths = sorted({len(f) for f in fs})
        if len(fs) < MIN_SHAPE_COUNT:
            dropped += 1
            continue
        shape = {
            "outer_op": "0x%04x" % outer,
            "inner_op": (None if inner is None else "0x%02x" % inner),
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
        formula = FORMULA_TIERS.get(outer)
        if formula is not None and inner is None:
            shape["length_formula"] = formula
        shapes.append(shape)

    doc = {
        "schema": 2,
        "desc": "golden wire 形庫 v2：由 ORIG golden session 全量幀抽取的 "
                "(outer op, 內部 op byte, 長度級, 恆定前綴) 集合；wire-shape "
                "gate（src/internal/protocol/wiregate.go）發幀前比對本檔＋"
                "data/wire/*.json spec。v2 修正：真 op byte 分類＋eid 位遮罩＋"
                "0x8200 公式化長度級（見檔頭生成腳本 docstring）。",
        "generated_by": "tools/wire_shapes/gen_golden_shapes.py",
        "inner_op_width": 1,
        "source": os.path.relpath(SRC, ROOT) if SRC.startswith(ROOT) else SRC,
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
        print("  %s inner=%s count=%d lengths=%d..%d const=%d%s"
              % (s["outer_op"], s["inner_op"], s["count"],
                 s["length_class"]["min"], s["length_class"]["max"],
                 s["const_bytes"],
                 " formula=%s" % s["length_formula"] if "length_formula" in s else ""))


if __name__ == "__main__":
    main()
