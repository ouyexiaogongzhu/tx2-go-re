#!/usr/bin/env python3
"""wirediff scoreboard：黑匣/pcap 幀流 vs golden corpus 的 op 級 scoreboard diff。

輸入兩種（--input 可多個，自動偵測；目錄則吃其下 *.jsonl/*.json）：
  frames   ：frames.json 陣列或含 "hex" 的 JSONL —— 全檢
             （op／長度級／恆定前綴骨架，鏡像 wiregate.go 比對鏈）。
  blackbox ：黑匣 dump bb-*.jsonl（首行 meta，事件只有 op/dir/len 摘要，
             黑匣不錄 raw hex）—— op 級檢（unknown-op/unknown-inner/
             bad-length），前綴欄標 n/a(bb)。

比對規則鏡像 src/internal/protocol/wiregate.go（0b6c7423）：
  - outer op = LE16@0；信封（0x019c down／0x01b8 up，len>=8）inner 先試
    v1 LE16@6:8 key，退試 v2 byte@6 key（gate-fix-wiring #12a 同序）。
  - 命中形 → 恆定前綴比對（信封形 bytes 9..12 eid 位載入時一律遮罩，
    同 Go 側 parseShapePrefix）→ 長度 ∈ 離散集 → 長度 ∈ 公式級（schema 2）。
  - 違規 kind：too-short / unknown-op / unknown-inner / bad-length /
    prefix-mismatch（len 不在級內優先於前綴不符，同 gate switch 序）。
  - 多 length-class（lengths>1 或 min!=max）只標「多類」提示，不因跨級硬判；
    判定仍按離散集／公式級（防 0xd7 兩類這種 corpus 形被硬 diff 偽陽）。

輸出：mismatch 表（op｜live 形｜corpus 形｜length-class｜疑似根因類別）
＋統計（總數／PASS／各 kind／未知 op／多類 op）。--json-out 寫明細 JSON。
"""
import argparse
import glob
import json
import os
import struct
import sys
from collections import Counter

ENVELOPE_OUTER = (0x019C, 0x01B8)
TOO_SHORT_KINDS = ("too-short", "unknown-op", "unknown-inner",
                   "bad-length", "prefix-mismatch", "no-inner(bb)")

ROOT_CAUSE = {
    "too-short": "截斷/殘幀（<2B 無 outer op）",
    "unknown-op": "未入庫家族（新/合成 outer op）",
    "unknown-inner": "inner 未入庫（合成路徑新訊息）",
    "bad-length": "長度組裝偏差（欄位缺失/多補）",
    "prefix-mismatch": "欄位值/序偏差（長度對、骨架不對）",
    "no-inner(bb)": "黑匣摘要無 inner，僅 op 級比對",
}
ROOT_CAUSE["PASS"] = "-"


# ---------------------------------------------------------------- corpus

def parse_prefix(s, inner):
    """prefix hex（'??'=變動）→ (bytes, mask)；信封形 bytes 9..12 eid 遮罩。
    鏡像 wiregate.go parseShapePrefix（v2 檔自帶遮罩，此處再保證一次）。"""
    n = len(s) // 2
    pfx, mask = bytearray(n), [False] * n
    for i in range(n):
        tok = s[i * 2:i * 2 + 2]
        if tok == "??":
            pfx[i] = 0
        else:
            mask[i] = True
            pfx[i] = int(tok, 16)
    if inner is not None:                       # 信封形：eid u32 位遮罩
        for i in range(9, min(13, n)):
            mask[i] = False
    return bytes(pfx), mask


def load_shapes(path):
    doc = json.load(open(path, encoding="utf-8"))
    if doc.get("schema") not in (1, 2):
        raise SystemExit("不支援的形庫 schema: %r" % doc.get("schema"))
    bykey, byouter = {}, {}
    for s in doc["shapes"]:
        inner = s.get("inner_op")
        s["_inner"] = inner
        s["_pfx"], s["_mask"] = parse_prefix(s["prefix"], inner)
        s["_formula"] = s.get("length_formula")
        for k in shape_keys(s["outer_op"], inner):
            bykey.setdefault(k, s)
        byouter.setdefault(s["outer_op"], []).append(s)
    return doc, bykey, byouter


def shape_keys(outer_hex, inner):
    """形 key：與 gate 同——信封形同時註冊 v1 LE16（0x%04x）與 v2 byte
    （0x%02x）兩種 inner 形；非信封只有 outer key。"""
    keys = []
    if inner:
        v = int(inner, 16)
        keys.append("%s|%s" % (outer_hex, inner))          # 檔內原形
        keys.append("%s|0x%02x" % (outer_hex, v & 0xFF))   # v2 byte@6
        keys.append("%s|0x%04x" % (outer_hex, v))          # v1 LE16@6:8
    else:
        keys.append("%s|" % outer_hex)                     # 非信封形
    return keys


def event_keys(outer_hex, inner_val):
    """live 幀的查表 key 序：v1 LE16 先、v2 byte 後（同 gate）。"""
    keys = []
    if inner_val is not None:
        keys.append("%s|0x%04x" % (outer_hex, inner_val))
        keys.append("%s|0x%02x" % (outer_hex, inner_val & 0xFF))
    keys.append("%s|" % outer_hex)
    return keys


# ---------------------------------------------------------------- matching

def len_ok(shape, n):
    if n in shape["lengths"]:
        return True
    f = shape["_formula"]
    if f:
        v = n - f["base"]
        return f["min_var"] <= v <= f["max_var"]
    return False


def length_label(shape):
    lc = shape["length_class"]
    lo, hi = lc["min"], lc["max"]
    vals = shape["lengths"]
    tag = "多類" if (len(vals) > 1 or hi != lo) else "單類"
    out = "%s %d..%d(%d值:%s)" % (tag, lo, hi, len(vals),
                                  ",".join(map(str, vals[:6])) +
                                  ("…" if len(vals) > 6 else ""))
    f = shape["_formula"]
    if f:
        out += " 公式%d..%d(%s)" % (f["base"] + f["min_var"],
                                    f["base"] + f["max_var"], f["var"])
    return out


def prefix_ok(shape, frame):
    pfx, mask = shape["_pfx"], shape["_mask"]
    if len(frame) < len(pfx):
        return False
    return all(frame[i] == pfx[i] for i in range(len(pfx)) if mask[i])


def nearest_shape(frame, shapes):
    """全形庫線性掃描：恆定位不符數最小者；平手取長度距離近者（同 gate）。"""
    best, bd, bld = None, 1 << 30, 1 << 30
    for s in shapes:
        pfx, mask = s["_pfx"], s["_mask"]
        n, dist = min(len(frame), len(pfx)), 0
        if len(frame) < len(pfx):
            dist += len(pfx) - len(frame)
        for i in range(n):
            if mask[i] and frame[i] != pfx[i]:
                dist += 1
        ld = min(abs(l - len(frame)) for l in (s["lengths"] or [len(frame)]))
        if dist < bd or (dist == bd and ld < bld):
            best, bd, bld = s, dist, ld
    return best, bd


def corpus_desc(shape):
    return "len%s %s %s" % (shape["lengths"], shape["prefix"], length_label(shape))


def check_frame(frame, bykey, byouter, all_shapes, src="", idx=0):
    """全檢（有 hex）：鏡像 ValidateFrameShape 的 golden 側判定鏈。"""
    row = {"src": src, "idx": idx, "dir": "-", "hex16": frame[:16].hex(),
           "len": len(frame), "mode": "frames"}
    if len(frame) < 2:
        row.update(op="-", inner="", status="too-short",
                   corpus="", lclass="", root=ROOT_CAUSE["too-short"])
        return row
    outer = struct.unpack("<H", frame[:2])[0]
    op_hex = "0x%04x" % outer
    inner, is_env = None, outer in ENVELOPE_OUTER and len(frame) >= 8
    if is_env:
        inner = struct.unpack("<H", frame[6:8])[0]
    row["op"], row["inner"] = op_hex, ""
    shape = None
    for k in event_keys(op_hex, inner):
        if k in bykey:
            shape = bykey[k]
            break
    row["inner"] = ("0x%04x" % inner) if is_env else ""
    row["corpus"] = corpus_desc(shape) if shape else ""
    row["lclass"] = length_label(shape) if shape else ""
    if shape is None and is_env:
        kind = "unknown-inner"
    elif shape is None:
        kind = "unknown-op"
    elif not len_ok(shape, len(frame)):
        kind = "bad-length"
    elif not prefix_ok(shape, frame):
        kind = "prefix-mismatch"
    else:
        kind = "PASS"
    row["status"] = kind
    row["root"] = ROOT_CAUSE[kind]
    if kind in ("unknown-op", "unknown-inner"):
        ns, nd = nearest_shape(frame, all_shapes)
        row["nearest"] = "%s/%s dist=%d" % (ns["outer_op"],
                                            ns.get("inner_op") or "", nd)
    return row


def check_bb_event(ev, bykey, byouter, src="", idx=0):
    """黑匣摘要（op/dir/len，無 hex）：op 級檢。op 可為 '0xouter' 或
    '0xouter/0xinner'。"""
    op = ev.get("op", "-")
    outer, inner_val, has_inner = op, None, False
    if "/" in op:
        outer, inner_s = op.split("/", 1)
        inner_val, has_inner = int(inner_s, 16), True
    n = ev.get("len", -1)
    row = {"src": src, "idx": idx, "dir": ev.get("dir", "-"),
           "hex16": None, "len": n, "op": outer,
           "inner": ("0x%04x" % inner_val) if has_inner else "",
           "mode": "blackbox"}
    if has_inner:
        shape = None
        for k in event_keys(outer, inner_val):
            if k in bykey:
                shape = bykey[k]
                break
        if shape is None:
            kind = "unknown-inner"
        elif not len_ok(shape, n):
            kind = "bad-length"
        else:
            kind = "PASS"           # 前綴無 hex 可比 → op+len 級 PASS
        if shape:
            row["corpus"], row["lclass"] = corpus_desc(shape), length_label(shape)
    else:
        cands = byouter.get(outer, [])
        if not cands:
            kind = "unknown-op"
        elif any(len_ok(s, n) for s in cands):
            kind = "PASS"
        else:
            kind = "bad-length"
        if cands:
            best = min(cands, key=lambda s: min(
                abs(l - n) for l in (s["lengths"] or [n])))
            row["corpus"] = "（outer 級 %d 形）%s" % (len(cands), corpus_desc(best))
            row["lclass"] = length_label(best)
    row["status"] = kind
    row["root"] = ROOT_CAUSE[kind]
    return row


# ---------------------------------------------------------------- input

def load_rows(path):
    """回 (frames_bytearrays, bb_events)。auto：JSON 陣列→frames；
    JSONL 有 'hex'→frames；有 'op'→blackbox。"""
    frames, events = [], []
    text = open(path, encoding="utf-8", errors="replace").read()
    if path.endswith(".json") and text.lstrip().startswith("["):
        for i, fr in enumerate(json.loads(text)):
            frames.append((bytes.fromhex(fr["hex"]), fr.get("dir", "-"), i))
        return frames, events
    for i, line in enumerate(text.splitlines()):
        line = line.strip()
        if not line:
            continue
        ev = json.loads(line)
        if "hex" in ev:
            frames.append((bytes.fromhex(ev["hex"]), ev.get("dir", "-"), i))
        elif "op" in ev and "session" not in ev:      # meta 行無 op
            ev["_i"] = i
            events.append(ev)
    return frames, events


def expand_inputs(paths):
    out = []
    for p in paths:
        if os.path.isdir(p):
            out += sorted(glob.glob(os.path.join(p, "*.jsonl")))
            out += sorted(glob.glob(os.path.join(p, "*.json")))
        else:
            out.append(p)
    return out


def run(shapes_path, inputs, json_out=None):
    doc, bykey, byouter = load_shapes(shapes_path)
    all_shapes = doc["shapes"]
    rows = []
    for path in expand_inputs(inputs):
        frames, events = load_rows(path)
        src = os.path.basename(path)
        for f, d, i in frames:
            r = check_frame(f, bykey, byouter, all_shapes, src, i)
            r["dir"] = d
            rows.append(r)
        for ev in events:
            rows.append(check_bb_event(ev, bykey, byouter, src, ev["_i"]))
    return report(rows, doc, json_out)


def report(rows, doc, json_out=None):
    st = {
        "shapes_file": doc.get("generated_by", "?"),
        "shape_count": doc.get("shape_count"),
        "frames_total": len(rows),
        "pass": sum(1 for r in rows if r["status"] == "PASS"),
        "by_kind": dict(Counter(r["status"] for r in rows if r["status"] != "PASS")),
        "unknown_ops": sorted({r["op"] for r in rows
                               if r["status"] in ("unknown-op", "unknown-inner")}),
        "multi_class_ops": sorted({r["op"] for r in rows
                                   if r.get("lclass", "").startswith("多類")}),
    }
    # 同 (op,inner,len,status,corpus) 聚合
    agg = {}
    order = []
    for r in rows:
        k = (r["op"], r["inner"], r["len"], r["status"], r.get("corpus", ""))
        if k not in agg:
            agg[k] = dict(r, count=0)
            order.append(k)
        agg[k]["count"] += 1
    if json_out:
        with open(json_out, "w", encoding="utf-8") as f:
            json.dump({"stats": st, "rows": rows}, f, ensure_ascii=False, indent=1)
    print("== scoreboard stats ==")
    print("  shapes=%s  frames=%d  PASS=%d  mismatch=%d"
          % (st["shape_count"], st["frames_total"], st["pass"],
             st["frames_total"] - st["pass"]))
    for k, v in sorted(st["by_kind"].items()):
        print("  %-16s %d" % (k, v))
    print("  unknown ops : %s" % (", ".join(st["unknown_ops"]) or "無"))
    print("  多類 ops    : %s" % (", ".join(st["multi_class_ops"]) or "無"))
    print()
    print("== mismatch / 多類表（op｜live 形｜corpus 形｜length-class｜疑似根因）==")
    print("%-18s %-6s %-4s %-5s %-16s %-46s %-30s %s"
          % ("op", "inner", "dir", "len", "判定", "corpus 形", "length-class", "疑似根因"))
    for k in order:
        r = agg[k]
        if r["status"] == "PASS" and not r.get("lclass", "").startswith("多類"):
            continue
        live = r["hex16"][:16] if r.get("hex16") else "n/a(bb)"
        print("%-18s %-6s %-4s %-5d %-16s %-46s %-30s %s  x%d"
              % (r["op"], r["inner"] or "-", r["dir"], r["len"],
                 r["status"], live + " " + r.get("corpus", "")[:29]
                 if r["status"] == "PASS" else (live + "|" + r.get("corpus", ""))[:46],
                 (r.get("lclass") or "-")[:30], r["root"], r["count"]))
    return st


# ---------------------------------------------------------------- selftest

def _selftest():
    shapes_doc = {
        "schema": 2, "shape_count": 3,
        "shapes": [
            {"outer_op": "0x00d7", "inner_op": None, "count": 9,
             "flows": [], "lengths": [10, 39],
             "length_class": {"min": 10, "max": 39},
             "prefix_offset": 0, "prefix": "d700ba853d8a",
             "const_bytes": 4, "masked_bytes": 2, "samples": []},
            {"outer_op": "0x8200", "inner_op": None, "count": 10,
             "flows": [], "lengths": [37],
             "length_class": {"min": 37, "max": 49},
             "length_formula": {"var": "name_len", "base": 35,
                                "min_var": 1, "max_var": 16},
             "prefix_offset": 0, "prefix": "0082????????0000",
             "const_bytes": 4, "masked_bytes": 4, "samples": []},
            {"outer_op": "0x019c", "inner_op": "0xf1", "count": 5,
             "flows": [], "lengths": [21, 34],
             "length_class": {"min": 21, "max": 34},
             "prefix_offset": 0,
             # 位 9..12 故意放恆定「02000000」（舊 eid bias），載入須被遮罩
             "prefix": "9c01????????f10002" + "02000000" + "??",
             "const_bytes": 8, "masked_bytes": 5, "samples": []},
        ],
    }
    import tempfile
    tmp = tempfile.mkdtemp()
    sp = os.path.join(tmp, "shapes.json")
    json.dump(shapes_doc, open(sp, "w"))
    doc, bykey, byouter = load_shapes(sp)
    ash = doc["shapes"]
    checks = []

    def ck(name, cond):
        checks.append((name, bool(cond)))

    d7 = bytes.fromhex("d700ba853d8a") + b"\x01" * 4          # len 10
    ck("d7 離散集 PASS", check_frame(d7, bykey, byouter, ash)["status"] == "PASS")
    bad = b"\xd7\x00" + b"\xff" * 4 + b"\x01" * 4             # const 位壞
    ck("d7 prefix-mismatch", check_frame(bad, bykey, byouter, ash)
       ["status"] == "prefix-mismatch")
    d7b = d7 + b"\x02" * 10                                    # len 20 離散外
    r = check_frame(d7b, bykey, byouter, ash)
    ck("d7 len20 bad-length", r["status"] == "bad-length")
    ck("d7 標多類", r["lclass"].startswith("多類"))
    b82 = bytes.fromhex("0082000000000000") + b"\x00" * 35     # len 43 公式內
    ck("8200 公式 PASS", check_frame(b82, bykey, byouter, ash)["status"] == "PASS")
    b82x = b82 + b"\x00" * 17                                  # len 60 公式外
    ck("8200 len60 bad-length", check_frame(b82x, bykey, byouter, ash)
       ["status"] == "bad-length")
    # 信封：byte8=const 0x02，bytes 9..12=eid u32（遮罩位，換值須 PASS）
    env = bytes.fromhex("9c0100000000f100") + b"\x02" + b"\x05\x00\x00\x00" + b"\xaa" * 8
    ck("env len21 PASS(eid 遮罩)", check_frame(env, bykey, byouter, ash)
       ["status"] == "PASS")
    env34 = env[:-1] + b"\xaa" * 14                            # len 34 也在集內
    ck("env len34 PASS", check_frame(env34, bykey, byouter, ash)["status"] == "PASS")
    env_bad = bytes.fromhex("9c0100000000f200") + b"\x02" + b"\x05\x00\x00\x00" + b"\xaa" * 8
    ck("env inner 0xf2 unknown-inner", check_frame(env_bad, bykey, byouter, ash)
       ["status"] == "unknown-inner")
    ck("1B too-short", check_frame(b"\x9c", bykey, byouter, ash)
       ["status"] == "too-short")
    unk = struct.pack("<H", 0x1234) + b"\x00" * 18
    ck("0x1234 unknown-op", check_frame(unk, bykey, byouter, ash)
       ["status"] == "unknown-op")

    # blackbox 摘要路徑
    ck("bb d7 len10 PASS", check_bb_event(
        {"op": "0x00d7", "len": 10, "dir": "tx"}, bykey, byouter)["status"] == "PASS")
    r = check_bb_event({"op": "0x00d7", "len": 20, "dir": "tx"}, bykey, byouter)
    ck("bb d7 len20 bad-length", r["status"] == "bad-length")
    ck("bb d7 標多類", r["lclass"].startswith("多類"))
    ck("bb 8200 len43 公式 PASS", check_bb_event(
        {"op": "0x8200", "len": 43, "dir": "tx"}, bykey, byouter)["status"] == "PASS")
    ck("bb 0x1234 unknown-op", check_bb_event(
        {"op": "0x1234", "len": 40, "dir": "tx"}, bykey, byouter)
       ["status"] == "unknown-op")
    r = check_bb_event({"op": "0x019c/0x00f1", "len": 21, "dir": "tx"},
                       bykey, byouter)
    ck("bb 019c/f1 len21 PASS", r["status"] == "PASS")
    r = check_bb_event({"op": "0x019c/0x00f2", "len": 21, "dir": "tx"},
                       bykey, byouter)
    ck("bb 019c/f2 unknown-inner", r["status"] == "unknown-inner")
    r = check_bb_event({"op": "0x019c", "len": 21, "dir": "tx"}, bykey, byouter)
    ck("bb 019c 無inner 仍可 outer 級 PASS", r["status"] == "PASS")

    # meta 行跳過 + 檔案輸入
    fp = os.path.join(tmp, "bb-x.jsonl")
    with open(fp, "w") as f:
        f.write(json.dumps({"session": "s", "count": 1}) + "\n")
        f.write(json.dumps({"op": "0x00d7", "len": 10, "dir": "tx"}) + "\n")
    fr, ev = load_rows(fp)
    ck("bb meta 跳過", len(ev) == 1 and not fr)
    fj = os.path.join(tmp, "frames.json")
    json.dump([{"hex": d7.hex(), "dir": "up"}], open(fj, "w"))
    fr, ev = load_rows(fj)
    ck("frames.json 陣列載入", len(fr) == 1 and not ev)

    fails = [n for n, ok in checks if not ok]
    for n, ok in checks:
        print("  %s %s" % ("PASS" if ok else "FAIL", n))
    print("selftest: %d/%d PASS" % (len(checks) - len(fails), len(checks)))
    if fails:
        sys.exit(1)


# ---------------------------------------------------------------- main

def main(argv=None):
    ap = argparse.ArgumentParser(
        description="黑匣/pcap 幀流 vs golden corpus op 級 scoreboard diff")
    ap.add_argument("--shapes", help="golden_shapes.v2.json 路徑"
                    "（預設 <repo>/data/wire/golden_shapes.v2.json）")
    ap.add_argument("--input", action="append",
                    help="frames.json / bb-*.jsonl／目錄（可多次）")
    ap.add_argument("--json-out", help="明細 JSON 輸出路徑")
    ap.add_argument("--selftest", action="store_true", help="內建自檔")
    a = ap.parse_args(argv)
    if a.selftest:
        _selftest()
        return
    shapes = a.shapes or os.path.join(
        os.path.dirname(os.path.dirname(os.path.dirname(
            os.path.abspath(__file__)))), "data", "wire", "golden_shapes.v2.json")
    if not a.input:
        ap.error("需要 --input（或 --selftest）")
    if not os.path.exists(shapes):
        sys.exit("形庫不存在：%s" % shapes)
    run(shapes, a.input, a.json_out)


if __name__ == "__main__":
    main()
