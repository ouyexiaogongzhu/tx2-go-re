#!/usr/bin/env python3
"""GP-08.1: generate golden/ L1 observation assets (deterministic, stdlib only).

why deterministic: GP-09/GP-10 re-run this script and compare sha256; every
count is recomputed from L0 originals and asserted against the pinned census
numbers, so silent source drift fails loudly instead of publishing wrong
counts. No wall-clock, no dict-order or glob-order leakage into the output.

L0 sources (read-only):
  <worktree>/capture/golden/session-*.json   short_37 sessions (37 files)
  <worktree>/capture/attr-golden/            attr group (2 files)
  <worktree>/protocol.json                   families registry (up 36 / down 145)
  tx2/reports/golden-w1-inventory.json       long_1222 file digests (78 entries)
  tx2/reports/golden-short37-verdict.md      S1 shape-layer criterion (pinned)
  tx2/reports/golden-census-families.json    census meta (cited as source)
  tx2/reports/golden-w3-gp07-state-machine.md  S0-S7 / A1-A6 (transcribed)
  capture/golden-session-1222/analysis/frames.json          (main checkout)
  capture/golden-session-1222/analysis/action-segments.json (main checkout)

Run: python3 tools/golden_assets.py   (from the worktree root)
"""
import collections
import glob
import hashlib
import json
import os

REA = "/home/vincent/rea-work"
WT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REPORTS = os.path.join(REA, "tx2", "reports")
# why: golden-session-1222 L0 lives only in the main checkout (untracked in
# this worktree); read-only access, digests pinned below catch any drift.
MAIN_CAP = os.path.join(REA, "tx2-go-re", "capture")

DATE = "2026-12-26"
RULES_VERSION = "1.3"

# pinned L0 digests / census numbers (re-asserted every run)
FRAMES_SHA = "d8c16d73686a41b97b656434cdbac51528784f4ca982284ea2ca7d145aaa47ad"
GP07_MD_SHA = "7dea2592daea793342c342848fc7ba8dc2f24894d954c6dcc587cae86eb53403"
EXP_FRAMES = (72054, 31087, 40967)
EXP_FAMILIES = (36, 145)
EXP_ACK = 28928
EXP_9C01 = (50, 119, 11572)
EXP_SHORT = (37, 3278, 17, 3)
# S1 shape layer (tx2/reports/golden-short37-verdict.md 最小切片): two-sided
# (dir,prefix,len) counts re-tallied from L0 each run; drift fails loudly.
EXP_S1 = [
    ("down", "00ff", 15, 33, 2),
    ("up", "a100", 163, 87, 1),
    ("down", "0005", 3, 209, 4),
    ("up", "0001", 6, 67, 4),
    ("up", "0100", 20, 32, 2),
    ("down", "0006", 10, 39, 6),
    ("up", "0401", 6, 60, 1),
    ("down", "9801", 10, 78, 386),
    ("down", "9c01", 15, 331, 28928),  # ack form only: len 15 + tail 01
    ("down", "a4ff", 40, 35, 1),
]
EXP_PEERS = {"192.168.100.183": 15, "192.168.100.235": 3, "127.0.0.1": 19}
EXP_SEGMENTS = (14, 14467, 20483, 34950)

REF_FRAMES = "capture/golden-session-1222/analysis/frames.json"
REF_SEGMENTS = "capture/golden-session-1222/analysis/action-segments.json"


def sha256_file(path):
    with open(path, "rb") as f:
        return hashlib.sha256(f.read()).hexdigest()


def load_json(path):
    with open(path, "r", encoding="utf-8") as f:
        return json.load(f)


def dump(obj, path):
    with open(path, "w", encoding="utf-8") as f:
        f.write(json.dumps(obj, ensure_ascii=False, indent=1) + "\n")


def src(ref, path):
    return {"ref": ref, "sha256": sha256_file(path)}


def head(schema, sources):
    return {
        "schema": schema,
        "date": DATE,
        "rules_version": RULES_VERSION,
        "status": "inferred",
        "sources": sources,
    }


def load_frames():
    p = os.path.join(MAIN_CAP, "golden-session-1222/analysis/frames.json")
    sha = sha256_file(p)
    assert sha == FRAMES_SHA, "frames.json drift: %s" % sha
    return load_json(p), sha


def golden_ev(frames_sha):
    return {"kind": "golden", "ref": REF_FRAMES, "sha256": frames_sha}


def ack_count(frames):
    # census keying: 9c01|ack = len 15 + trailer byte 01
    return sum(1 for f in frames if f["dir"] == "down" and f["hex"][:4] == "9c01"
               and f["len"] == 15 and f["hex"][-2:] == "01")


def build_s1_shapes(short_tally, short_ack, frames):
    # why: the S1 shape layer (golden-short37-verdict.md 最小切片) must be
    # machine-checked against BOTH corpora from L0 every run; drift fails
    # loudly instead of publishing stale shape counts.
    long_tally = collections.Counter(
        (f["dir"], f["hex"][:4], f["len"]) for f in frames)
    long_ack = ack_count(frames)
    assert long_ack == EXP_ACK, long_ack
    entries = []
    for d, pre, ln, e_short, e_long in EXP_S1:
        if pre == "9c01":
            # short_37 9c01 is 331/331 ack form (verdict); assert that fully
            total = sum(c for (dd, pp, _), c in short_tally.items()
                        if dd == d and pp == pre)
            assert total == short_ack, ("short_37 9c01 non-ack frames", total, short_ack)
            got = (short_ack, long_ack)
        else:
            got = (short_tally[(d, pre, ln)], long_tally[(d, pre, ln)])
        assert got == (e_short, e_long), ("%s|%d" % (pre, ln), got, (e_short, e_long))
        entries.append({
            "key": "9c01|ack" if pre == "9c01" else "%s|%d" % (pre, ln),
            "dir": d,
            "count_short_37": got[0],
            "count_long_1222": got[1],
        })
    return entries


# ---------------------------------------------------------------- inventory
def build_inventory():
    w1_path = os.path.join(REPORTS, "golden-w1-inventory.json")
    w1 = load_json(w1_path)
    assert len(w1) == 78, "W1 inventory count: %d" % len(w1)
    long_files = [e for e in w1 if e["path"].startswith("golden-session-1222/")]
    attr_files = [e for e in w1 if e["path"].startswith("attr-golden/")]
    assert len(long_files) == 18 and len(attr_files) == 2

    # why: L1 must lock L0 — verify W1 digests against disk before publishing
    for e in long_files:
        assert sha256_file(os.path.join(MAIN_CAP, e["path"])) == e["sha256"], e["path"]
    for e in attr_files:
        assert sha256_file(os.path.join(WT, "capture", e["path"])) == e["sha256"], e["path"]

    sessions = []
    tot_frames = tot_bc = bc_files = 0
    peers = collections.Counter()
    short_tally = collections.Counter()  # (up/down, prefix4, len) over short_37 L0
    short_ack = 0
    for p in sorted(glob.glob(os.path.join(WT, "capture", "golden", "session-*.json"))):
        d = load_json(p)
        bc = sum(1 for f in d["frames"] if f["hex"].startswith("bc01"))
        tot_frames += len(d["frames"])
        tot_bc += bc
        bc_files += 1 if bc else 0
        peers[d["peer"].rsplit(":", 1)[0]] += 1
        for f in d["frames"]:
            short_tally[(("up" if f["dir"] == "c2s" else "down"), f["hex"][:4], f["len"])] += 1
            if f["hex"][:4] == "9c01" and f["len"] == 15 and f["hex"][-2:] == "01":
                short_ack += 1
        sessions.append({
            "name": os.path.basename(p),
            "account": d["account"],
            "started": d["started"],
            "ended": d["ended"],
            "frames": len(d["frames"]),
            "bc01": bc,
            "version": d.get("version"),
        })
    assert len(sessions) == EXP_SHORT[0], len(sessions)
    assert (tot_frames, tot_bc, bc_files) == EXP_SHORT[1:], (tot_frames, tot_bc, bc_files)
    assert dict(peers) == EXP_PEERS, dict(peers)

    frames, frames_sha = load_frames()
    s1_entries = build_s1_shapes(short_tally, short_ack, frames)
    up = sum(1 for f in frames if f["dir"] == "up")
    bc1222 = sum(1 for f in frames if f["hex"].startswith("bc01"))
    assert (len(frames), up, len(frames) - up) == EXP_FRAMES
    assert bc1222 == 0, bc1222

    sources = [src("tx2/reports/golden-w1-inventory.json", w1_path),
               # why pinned: shapes_s1 的形狀判準來自此審計報告，漂移即 fail
               src("tx2/reports/golden-short37-verdict.md",
                   os.path.join(REPORTS, "golden-short37-verdict.md"))]
    sources += [src("capture/golden/" + s["name"],
                    os.path.join(WT, "capture", "golden", s["name"])) for s in sessions]
    sources += [src("capture/" + e["path"], os.path.join(WT, "capture", e["path"]))
                for e in attr_files]

    return head("golden-inventory-v1", sources) | {
        "path_base": "capture/",
        "note": "三組分母不可相加，任何 count 必須標 group（rules v1.2 §1）；"
                "files[].path 一律相對於 path_base（capture/）解析（rules v1.3 勘誤 5）；"
                "sha256/size/mtime 取自 W1 inventory 並逐檔對盤重驗",
        "groups": {
            "long_1222": {
                "path": "capture/golden-session-1222/",
                "role": "primary",
                "files": long_files,
                "file_count": len(long_files),
                "frames": {"total": len(frames), "up": up, "down": len(frames) - up},
                "frames_json_sha256": frames_sha,
                "bc01_frames": bc1222,
                "note": "主分母：族統計、protocol.json families、sync test 只鎖這組；proxy 為 phase1/phase2 逐幀鏡像，recorded/logical 並列",
            },
            "short_37": {
                "path": "capture/golden/session-*.json",
                "role": "auxiliary",
                "sessions": sessions,
                "totals": {
                    "sessions": len(sessions),
                    "frames": tot_frames,
                    "bc01_frames": tot_bc,
                    "bc01_files": bc_files,
                },
                "peer_breakdown": dict(sorted(peers.items())),
                "shapes_s1": {
                    "provenance": "short_37",
                    "status": "inferred",
                    "note": "形狀層 shape only（verdict S1 最小切片）：兩組 (dir,prefix,len) 版位/長度一致；不升 verified、不入 sync test、不回灌抽取器，欄位語義不得由 short_37 升格",
                    "entries": s1_entries,
                },
                "note": "輔助：稀有樣本、變體、登入族（a100 87）與角色表變體候選；版本未對齊（會話 json 無 version 欄）→ 不得升 verified、不入 sync test、不回灌抽取器；peer 127.0.0.1×19 會話疑似腳本流量（verdict：uniform 46 幀完整登入序列），入任何語料前須標註來源性質",
            },
            "attr": {
                "path": "capture/attr-golden/",
                "role": "separate",
                "files": attr_files,
                "file_count": len(attr_files),
                "note": "屬性語義候選；不進族統計",
            },
        },
    }


# ----------------------------------------------------------------- variants
def build_variants():
    proto = load_json(os.path.join(WT, "protocol.json"))
    proto_sha = sha256_file(os.path.join(WT, "protocol.json"))
    ups = proto["families"]["uplink"]
    downs = proto["families"]["downlink"]
    assert (len(ups), len(downs)) == EXP_FAMILIES, (len(ups), len(downs))

    frames, frames_sha = load_frames()
    ev = golden_ev(frames_sha)

    variants = {"len_variants": [], "9c01_op_len_forms": [],
                "b801_39_sub": [], "b801_inner0_dist": []}

    # plain downlink families: len variants not in key — recount per length
    for fam in downs:
        lv = fam.get("len_variants")
        if not lv:
            continue
        matched = [f for f in frames
                   if f["dir"] == "down" and f["hex"].startswith(fam["key"])]
        by_len = collections.Counter(f["len"] for f in matched)
        assert set(by_len) == set(lv), (fam["key"], sorted(by_len))
        assert sum(by_len.values()) == fam["count_recorded"], fam["key"]
        for v in sorted(lv):
            sample = next(f["hex"] for f in matched if f["len"] == v)
            variants["len_variants"].append({
                "family_key": fam["key"],
                "variant": "len=%d" % v,
                "count": by_len[v],
                "sample_hex": sample,
                "evidence": ev,
            })

    # 9c01 ack vs op|len forms (op byte at hex[12:14], 4B id precedes it)
    ack = sum(1 for f in frames
              if f["dir"] == "down" and f["hex"].startswith("9c01") and f["len"] == 15)
    assert ack == EXP_ACK, ack
    forms = collections.Counter(
        (f["hex"][12:14], f["len"]) for f in frames
        if f["dir"] == "down" and f["hex"].startswith("9c01") and f["len"] != 15)
    ops = {o for o, _ in forms}
    assert (len(ops), len(forms), sum(forms.values())) == EXP_9C01, (
        len(ops), len(forms), sum(forms.values()))
    variants["9c01_op_len_forms"].append({
        "family_key": "9c01|<op>|<len>",
        "variant": "op|len：%d ops／%d 形" % (len(ops), len(forms)),
        "count": sum(forms.values()),
        "sample_hex": next(f["hex"] for f in frames
                           if f["dir"] == "down" and f["hex"].startswith("9c01")
                           and f["len"] != 15),
        "evidence": ev,
    })

    # b801|39 uplink movement: inner0 fixed 03, sub byte 01/02
    fam39 = next(f for f in ups if f["key"] == "b801|39")
    m39 = [f for f in frames if f["dir"] == "up" and f["hex"].startswith("b801")
           and f["len"] == 39]
    sub = collections.Counter(f["hex"][14:16] for f in m39)
    assert sum(sub.values()) == fam39["count_recorded"], sum(sub.values())
    for s in sorted(sub):
        variants["b801_39_sub"].append({
            "family_key": "b801|39",
            "variant": "sub=%s" % s,
            "count": sub[s],
            "sample_hex": next(f["hex"] for f in m39 if f["hex"][14:16] == s),
            "evidence": ev,
        })

    # uplink inner0 distribution: families with more than one inner0 value
    for fam in ups:
        inner0 = fam.get("inner0") or {}
        if len(inner0) <= 1:
            continue
        n = int(fam["key"].split("|")[1])
        matched = [f for f in frames if f["dir"] == "up"
                   and f["hex"].startswith("b801") and f["len"] == n]
        recount = collections.Counter(f["hex"][12:14] for f in matched)
        assert recount == inner0, fam["key"]
        assert sum(inner0.values()) == fam["count_recorded"], fam["key"]
        for v in sorted(inner0):
            variants["b801_inner0_dist"].append({
                "family_key": fam["key"],
                "variant": "inner0=%s" % v,
                "count": inner0[v],
                "sample_hex": next(f["hex"] for f in matched if f["hex"][12:14] == v),
                "evidence": ev,
            })

    sources = [
        src("tx2/reports/golden-census-families.json",
            os.path.join(REPORTS, "golden-census-families.json")),
        src(REF_FRAMES, os.path.join(MAIN_CAP, "golden-session-1222/analysis/frames.json")),
        # why repo@commit not bare filename: the main checkout's protocol.json
        # has a different sha — the pin must resolve to exactly the file whose
        # sha256 follows (rules v1.3 勘誤 4); 46a0200 is the D11 rework commit.
        src("tx2-go-re-wt-gp04@46a0200dd97217c9024ddc38f4f954db8364e568:protocol.json",
            os.path.join(WT, "protocol.json")),
    ]
    return head("golden-protocol-variants-v1", sources) | {
        "group": "long_1222",
        "note": "觀測變體（L1，rules v1.2 §2）；count 口徑 = frames.json recorded（含 proxy 鏡像，與 protocol.json count_recorded 同口徑）。反例另欄 counterexamples（owner Qwen4 GP-09），不得與觀測混放",
        "families_summary": {
            "uplink": len(ups),
            "downlink": len(downs),
            "frames_json_sha256": frames_sha,
            "protocol_json_sha256": proto_sha,
        },
        "variants": variants,
        "counterexamples": [],
    }


# -------------------------------------------------------------- transitions
# why transcribed (not parsed from the md): the md is prose tables; the sha256
# below is re-asserted every run so any md edit fails loudly instead of
# silently diverging from this transcription. Frame evidence only — action
# segments must not be used to infer state transitions (rules v1.2 §2).
STATES = [
    {"id": "S0", "name": "登入",
     "entry": "login 埠 32200：上行 2 幀（163B a1…）＋下行 1 幀",
     "golden_evidence": "login flow 3 幀 t 341.614–341.679",
     "live": "sid=45890 02:10:41.383 onAccountLogin"},
    {"id": "S1", "name": "通道交握",
     "entry": "up 20B 01000008b81f… → down 15B 00ff… → up 6B 0001<sess> ×2 → down 9c01 ACK 15B",
     "golden_evidence": "t 341.680–341.790",
     "live": "每場相同"},
    {"id": "S2", "name": "角色表",
     "entry": "down 0082 ×多（角色行）→ 0080（count）→ 0081（detail）",
     "golden_evidence": "t 341.922–341.996",
     "live": "sid=45890 02:10:41.450 selectCharacter: blank name → 02:10:43.071 sendLoginFail \"select: no char\""},
    {"id": "S3", "name": "進世界",
     "entry": "up ~81（48B）→ down 45B → down 9801 39B（座標）→ 000f → 0005 → 0006 → 0008 ×2 → 0007（625B）→ 0080 status=6",
     "golden_evidence": "t 862.712–862.743",
     "live": "sid=36145 08:03:06 spawn OK（1582, 1, −302）"},
    {"id": "S4", "name": "世界內（phase1）",
     "entry": "進世界後：up inner 03 move ×24,876、02 pos ×2,620、bd 屬性/動作 ×792、07 goto ×56",
     "golden_evidence": "t 341.68–862.712（埠 32301↔53417）",
     "live": "sid=36145 08:03:45 移動 X=1557.25"},
    {"id": "S5", "name": "過圖",
     "entry": "up ~81（48B 8100066c0090000305…）→ down 45B（t 862.715）→ phase1 流停 → phase2 首幀 9801 39B（t 862.722）→ 進世界 bundle（t 862.741–.743）",
     "golden_evidence": "t 862.712 → 862.722",
     "live": "未測（P3）"},
    {"id": "S6", "name": "世界內（phase2）",
     "entry": "同 S4；埠 32302↔65198",
     "golden_evidence": "t 862.722–1309.880",
     "live": "未測"},
    {"id": "S7", "name": "斷線／重連",
     "entry": "踢線 → 重連（新 sid）→ S0；或超時",
     "golden_evidence": "—",
     "live": "sid=45890 02:10:46.44 drop → .51 重連 → 3,173 顆凍結位置幀 1445.56,-1.78,-274.2"},
]

TRANSITIONS = [
    {"from": "*", "to": "S0", "trigger": "連線至 login 埠 32200",
     "frames": "up 163B a1… ×2 → down 1 幀",
     "measured": "3 幀 t 341.614–341.679"},
    {"from": "S0", "to": "S1", "trigger": "up 20B 01000008b81f…",
     "frames": "down 15B 00ff… → up 6B 0001<sess> ×2 → down 9c01 ACK 15B",
     "measured": "t 341.680–341.790"},
    {"from": "S1", "to": "S2", "trigger": "交握完成",
     "frames": "down 0082 ×多（角色行）→ 0080（count）→ 0081（detail）",
     "measured": "t 341.922–341.996"},
    {"from": "S2", "to": "S3", "trigger": "up ~81（48B）",
     "frames": "down 45B → down 9801 39B（座標）→ 000f → 0005 → 0006 → 0008 ×2 → 0007（625B）→ 0080 status=6",
     "measured": "t 862.712–862.743"},
    {"from": "S3", "to": "S4", "trigger": "進世界完成（埠 32301↔53417）",
     "frames": "up inner 03 move／02 pos／bd 屬性/動作／07 goto 世界內流",
     "measured": "t 341.68–862.712；03 ×24,876／02 ×2,620／bd ×792／07 ×56"},
    {"from": "S4", "to": "S5", "trigger": "up ~81（48B 8100066c0090000305…）過圖",
     "frames": "down 45B（t 862.715）→ phase1 流停 → phase2 首幀 9801 39B（t 862.722）→ 進世界 bundle（t 862.741–.743）",
     "measured": "t 862.712 → 862.722"},
    {"from": "S5", "to": "S6", "trigger": "過圖 bundle 完成（埠 32302↔65198）",
     "frames": "同 S3 進世界 bundle",
     "measured": "t 862.722–1309.880"},
    {"from": "*", "to": "S7", "trigger": "踢線 → 重連（新 sid）→ S0；或超時",
     "frames": "—",
     "measured": "golden 1222 無 S7 實測；live sid=45890 02:10:46.44 drop → .51 重連 → 3,173 顆凍結位置幀"},
]

INVARIANTS = [
    {"id": "A1",
     "claim": "運動族上行（inner 03／02／07／bd）之後 200 ms 內，唯一回應是 15B 9c01 ACK",
     "measured": {"denominator": {"03": 24876, "02": 2620, "07": 56, "bd": 792},
                  "numerator": {"03": 24826, "02": 2605, "07": 54, "bd": 789},
                  "numerator_status": "unverified"},
     "note": "分子窗定義未載明，Qwen4 以 84 種定義×窗口×範圍組合無法重現"
             "（最接近 anyack@200ms 03=24850、bd=788）→ 不得當門檻用"
             "（rules v1.3 勘誤 2）；分母已核精確（GP-09）"},
    {"id": "A2",
     "claim": "進世界 bundle 固定序：000f → 0005 → 0006 → 0008×2 → 0007 → 0080 status=6",
     "measured": {"window": "t 862.741–862.743（phase2 入口）"}},
    {"id": "A3",
     "claim": "過圖 = 上行 ~81 → 新埠首幀 9801 39B → bundle；舊流（phase1）在 862.715 後無幀",
     "measured": {"window": "t 862.712–862.722"}},
    {"id": "A4",
     "claim": "進世界前必須有角色表三件套 0082／0080／0081",
     "measured": {"window": "t 341.922–341.996"}},
    {"id": "A5",
     "claim": "通道交握固定 3 步：up 20B 0100… → down 15B 00ff… → up 6B 0001<sess> ×2",
     "measured": {"window": "t 341.680–341.790"}},
    {"id": "A6",
     "claim": "遊戲通道世界內上行 99.98% 首字節 b8（14,464/14,467）；非 b8 限遊戲通道"
              "（phase1/phase2/proxy）僅 6 幀（S1 握手 0100×1、0001×2、proxy 鏡像×3）；"
              "全場非 b8＝2,159（另含 internal f754|8×2,151、login a100×1、0401×1）",
     "measured": {"game_channel": "14464/14467", "game_channel_non_b8_frames": 6,
                  "session_non_b8_frames": 2159,
                  "recount": "op_histogram：phase1+phase2 上行 14,467 中 14,464 為 b8"
                             "（GP-09 已核）"}},
]

INSTANCES = [
    {"session": "golden-1222（ORIG）", "reached": "S6", "path": "S0→S6 全程",
     "break_point": "—", "root_cause": "—（基準；1,309.9 s 無錯）"},
    {"session": "live sid=45890（02:06–02:11）", "reached": "S7",
     "path": "S0→S1→S2→（假 S3）→S7", "break_point": "02:10:46.44 踢線",
     "root_cause": "已定 43b900a 前：39B 03 01/03 02 誤拆走 dispatchIE → 假 onAccountLogin/onSelectCharacter → sendLoginFail \"select: no char\" → 踢；重連後只回 ACK → 3,173 凍結位置幀",
     "status": "INSUFFICIENT"},
    {"session": "live sid=36145（08:03）", "reached": "S4", "path": "S0→S4→崩",
     "break_point": "08:03:50.316 rx 停（n=730）→ C0000005 @00460CB3",
     "root_cause": "已定 1b9819c 前：31B 位置幀字面 02 00 判別失效（X=1557.25 → float 0x44c2a811 → inner 02 11 …）→ legacy 拆分 → 08:03:48.674 onDiscardEquipment: len=0 → 14B key=0 幽靈幀 ×1449 → client 定格",
     "status": "INSUFFICIENT"},
]

# md §6 (GP-09 audit, Qwen4 2026-12-26): transcribed verdict + the two
# conditions this rework implements; full detail lives in the audit report.
GP09_AUDIT = {
    "date": "2026-12-26", "auditor": "Qwen4",
    "verdict": "PASS（有條件）",
    "data_layer_counterexamples": 0,
    "text_layer_counterexamples": 2,
    "text_layer_fix": "A6 兩條文字層反例已於本檔 invariants A6 修正",
    "a1_numerator": "INSUFFICIENT → 改標 unverified（rules v1.3 勘誤 2）",
    "live_instances": "無 L0 原件，sid=45890／36145 固定 INSUFFICIENT，不得升 verified（rules v1.3 勘誤 6）",
    "report": "tx2/reports/golden-w3-gp09-audit.md（48 行）＋同名 .json（34 項）",
}


def build_transitions():
    md_path = os.path.join(REPORTS, "golden-w3-gp07-state-machine.md")
    md_sha = sha256_file(md_path)
    assert md_sha == GP07_MD_SHA, "GP-07 md drift: %s" % md_sha
    frames, frames_sha = load_frames()
    return head("golden-state-transitions-v1",
                [src("tx2/reports/golden-w3-gp07-state-machine.md", md_path),
                 src(REF_FRAMES, os.path.join(MAIN_CAP,
                     "golden-session-1222/analysis/frames.json"))]) | {
        "group": "long_1222（instances 另含 live 對照）",
        "note": "依 GP-07 md 轉 JSON；轉移一律以幀為證，不得用動作切段推狀態轉移（rules v1.2 §2）；proxy 流（32201↔56519）為 phase1/phase2 逐字節鏡像，不另列；live instances 無 L0 原件固定 INSUFFICIENT，不得升 verified（rules v1.3 勘誤 6）",
        "states": STATES,
        "transitions": TRANSITIONS,
        "invariants": INVARIANTS,
        "instances": INSTANCES,
        "gp09_audit": GP09_AUDIT,
    }


# ----------------------------------------------------------------- behavior
def build_behavior():
    seg_path = os.path.join(MAIN_CAP,
                            "golden-session-1222/analysis/action-segments.json")
    seg = load_json(seg_path)
    segs = seg["segments"]
    cov = seg["coverage"]
    up_sum = sum(s["uplink_frames"] for s in segs)
    dn_sum = sum(s["downlink_frames"] for s in segs)
    assert len(segs) == EXP_SEGMENTS[0], len(segs)
    assert (up_sum, dn_sum, up_sum + dn_sum) == EXP_SEGMENTS[1:], (up_sum, dn_sum)
    assert cov["frames_in_segments"] == cov["frames_in_session"] == EXP_SEGMENTS[3]
    for a, b in zip(segs, segs[1:]):
        assert a["t_end"] == b["t_start"], (a["name"], b["name"])

    cases = []
    for i, s in enumerate(segs, 1):
        cases.append({
            "id": "seg-%02d" % i,
            "label": s["name"],
            "t_start": s["t_start"],
            "t_end": s["t_end"],
            "frames": {"uplink": s["uplink_frames"], "downlink": s["downlink_frames"]},
            "count": s["uplink_frames"] + s["downlink_frames"],
            "annotation_coarse": True,
            "status": "inferred",
        })

    short = []
    sess_sources = []
    for p in sorted(glob.glob(os.path.join(WT, "capture", "golden", "session-*.json"))):
        d = load_json(p)
        name = os.path.basename(p)
        short.append({
            "name": name,
            "s2c_classes": d["s2c_classes"],
            "annotation_coarse": True,
            "status": "inferred",
        })
        sess_sources.append(src("capture/golden/" + name, p))
    assert len(short) == EXP_SHORT[0], len(short)

    return head("golden-behavior-cases-v1",
                [src(REF_SEGMENTS, seg_path)] + sess_sources) | {
        "group": "long_1222（action segments）＋ short_37（s2c_classes）",
        "note": "粗粒度語義、非逐幀（rules v1.2 §2）；動作切段不得用於推狀態轉移（見 state-transitions.json）",
        "action_segments": {
            "session": seg["session"],
            "t0_note": seg["t0_note"],
            "coverage": cov,
            "self_check": seg["self_check"],
            "cases": cases,
        },
        "short_window_s2c_classes": short,
    }


def main():
    out = os.path.join(WT, "golden")
    os.makedirs(out, exist_ok=True)
    for name, obj in [
        ("golden-inventory.json", build_inventory()),
        ("protocol-variants.json", build_variants()),
        ("state-transitions.json", build_transitions()),
        ("behavior-cases.json", build_behavior()),
    ]:
        p = os.path.join(out, name)
        dump(obj, p)
        sha = sha256_file(p)
        print("%-28s %7d bytes  sha256 %s" % (name, os.path.getsize(p), sha))


if __name__ == "__main__":
    main()
