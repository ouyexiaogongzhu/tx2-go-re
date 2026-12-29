#!/usr/bin/env python3
# eid 交叉審計（假設 B falsifier T1）— lane ③, 2026-12-30
#
# 抽取規則（全部由 tx2-go-re 源碼核實，見 report.md §2）：
#   9c01 可靠幀（BuildClientInterfaceFixed / BuildClientInterface, protocol/core.go:30,50）：
#     [9c01][key u32 LE][msgID u8][body][trailer 9B = u32,u32,0x01]
#     BuildClientInterface 變體多一個 u16 BE bodyLen（msgID 後）：[9c01][key4][msgID][len2][body][trailer9]
#     len==15 且 b[14]==0x01 → ack（framelog.go isAck9c01），跳過
#   eid 欄位（u32 LE @ body[0:4]）：
#     0x0a createEntity   body=[eid][type u16][3×f32][3 angle][payload]（builders_b.go:208）
#     0x0c enterAoI       body=[eid][flags u8]（builders_a.go:449）
#     0x33 detailedPosition body=[eid][3×f32 pos][3×f32 dir]（builders_a.go:550）
#     0x0f leaveAoI       body=[eid]（builders_a.go:492；bare a5==0 變體 → 頂層 [00][0f][eid]）
#   頂層幀 [00][op][len u16 BE][body]（len+4==total 才當 len-prefixed，framelog.go frameEID 同規）：
#     0x0006 createBasePlayer body=[eid][2B]；0x0007 createCellPlayer body 無 eid 欄（ccp.go G1，
#     body=[spaceID][vehicleID][6×f32]…），自身 eid 由 0x33 載 → 0007 記 op 但不記 eid。
#   未知 op（e5/e6/e9/c3/c4/…）只計數不抽取（layout 未核實 → 不猜）。
#   length-prefix aware（d63ea60 語義，pk-21af7a6d）：全部抽取先驗長度欄再切 body，驗證失敗計入
#   parse_fail，唔會靜默移 byte。
#
# 用法：python3 analyze_eids.py [--out report.json]（預設輸入路徑見 DEFAULTS）
import json, re, sys, struct, hashlib, collections, argparse, time

DEFAULTS = dict(
    frames="/home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json",
    runlog="/home/vincent/rea-work/tx2-go-re/run/cluster-manual-obs-b82a238-r1.log",
    sids="38540,45760,46995,56183,56812,59048",
)
STORM_OPS = {"0a"}  # world bundle 定義：0x0a createEntity（0x0c 成對同 eid，用於配對驗證）
GRID_OPS = {"0006", "000f", "33"}  # live grid / 自身 eid 載體（0007 無 eid）
POISON_OPS = GRID_OPS | {"0a", "0c"}

def le32(b, o=0):
    return struct.unpack_from("<I", b, o)[0]

def be16(b, o=0):
    return struct.unpack_from(">H", b, o)[0]

def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()

def parse_frame(b):
    """回傳 (class, eid|None, eids[list], example_ok)。class: op 名或 'unk:<hex>'。"""
    n = len(b)
    if n >= 2 and b[0] == 0x9C and b[1] == 0x01:
        if n == 15 and b[14] == 0x01:
            return "ack", None, [], True
        if n < 7:
            return "unk:9c01_short", None, [], False
        msg = b[6]
        if msg == 0x0A:  # len-prefixed 變體
            if n < 20:
                return "parse_fail:0a_short", None, [], False
            blen = be16(b, 7)
            if n not in (blen + 18, blen + 17):  # 17 = trailer 變體（8B 尾，末 byte 非 01）
                return "parse_fail:0a_len", None, [], False
            return "0a", le32(b, 9), [], True
        if msg in (0x0C, 0x33, 0x0F):  # Fixed 變體（無 len 欄）
            if n < 16 or b[-1] != 0x01:
                return f"parse_fail:{msg:02x}_len", None, [], False
            body = b[7:-9]
            if len(body) < 4:
                return f"parse_fail:{msg:02x}_body", None, [], False
            return f"{msg:02x}", le32(body, 0), [], True
        return f"9c01/{msg:02x}", None, [], True  # 有 layout 未核實嘅 op，只歸類
    if n >= 2 and b[0] == 0x00:
        op = b[1]
        if op == 0x0F:  # 先 len-prefixed（n+4==len，同 framelog.go frameEID），否則 bare 6B
            if len(b) >= 4 and be16(b, 2) + 4 == len(b) and len(b) >= 8:
                return "000f", le32(b, 4), [], True
            if len(b) == 6:
                return "000f", le32(b, 2), [], True
            return "parse_fail:000f_len", None, [], False
        if n >= 4:
            ln = be16(b, 2)
            if ln + 4 == n:
                body = b[4:]
                if op == 0x06:
                    if len(body) < 4:
                        return "parse_fail:0006_body", None, [], False
                    return "0006", le32(body, 0), [], True
                if op == 0x07:
                    return "0007", None, [], True  # 無 eid 欄（ccp.go G1）
                return f"00{op:02x}", None, [], True
        return f"00{op:02x}", None, [], True
    if n >= 2 and b[0] in (0xB8, 0xBC) and b[1] == 0x01:
        return "b801up", None, [], True
    return f"unk:{b[:2].hex()}", None, [], False

# ---- golden frames.json（client 見過 = dir=down）----
def load_golden(path):
    stats = collections.Counter()
    per_flow = collections.defaultdict(lambda: collections.defaultdict(list))  # flow -> op -> [(t,eid)]
    frames = json.load(open(path))
    stats["total_frames"] = len(frames)
    for f in frames:
        if f.get("dir") != "down":
            continue
        flow = f.get("flow", "?")
        raw = bytes.fromhex(f["hex"])
        if len(raw) != f.get("len", len(raw)):
            stats["lenfield_mismatch"] += 1
        cls, eid, _, _ = parse_frame(raw)
        stats["cls:" + cls] += 1
        if eid is not None:
            per_flow[flow][cls].append((f.get("t"), eid))
    return stats, per_flow

# ---- W2 live run log（tx 幀 hex block，逐 sid 分窗）----
HDR = re.compile(r"INFO framelog\s+sid=(\d+) n=(\d+) op=(\S+).*?dir=(tx|rx)")
HEX = re.compile(r"INFO framelog\s{2,}((?:[0-9a-f]{2} )+[0-9a-f]{2})\s*$")

TS = re.compile(r"\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}\.\d{3}")

def load_live(path, sids):
    per_sid = collections.defaultdict(list)  # sid -> [(ts, n, logop, raw)]
    cur = None  # (sid, n, ts, logop, dir, buf)
    with open(path, errors="replace") as fh:
        for line in fh:
            m = HEX.search(line)
            if m and cur is not None:
                cur[5].extend(int(x, 16) for x in m.group(1).split())
                continue
            m = HDR.search(line)
            if m:
                sid, n, logop, d = int(m.group(1)), int(m.group(2)), m.group(3), m.group(4)
                ts = TS.search(line)
                ts = ts.group(0) if ts else "?"
                if sid in sids:
                    if cur is not None:
                        per_sid[cur[0]].append((cur[2], cur[1], cur[3], cur[4], bytes(cur[5])))
                    cur = (sid, n, ts, logop, d, bytearray())
                else:
                    if cur is not None:
                        per_sid[cur[0]].append((cur[2], cur[1], cur[3], cur[4], bytes(cur[5])))
                    cur = None
            # 其他行忽略
    if cur is not None:
        per_sid[cur[0]].append((cur[2], cur[1], cur[3], cur[4], bytes(cur[5])))
    # 按 n 穩定排序、只留 tx、去除重複 title/echo（同 n 同 bytes 只留一份）
    out = {}
    for sid, rows in per_sid.items():
        seen = set()
        keep = []
        for ts, n, logop, d, raw in sorted(rows, key=lambda r: r[1]):
            if d != "tx" or not raw:
                continue
            key = (n, hashlib.sha1(raw).hexdigest()[:8])
            if key in seen:
                continue
            seen.add(key)
            keep.append((ts, n, logop, raw))
        out[sid] = keep
    return out

def is_9c01_0a(raw):
    """storm 幀 = 非 ack 9c01/0x0a（15B ack 嘅 byte6 係 ctr 低位，會假陽性）。"""
    return (len(raw) >= 20 and raw[0] == 0x9C and raw[1] == 0x01
            and not (len(raw) == 15 and raw[14] == 0x01) and raw[6] == 0x0A)

def session_window(tx_rows):
    """逐 sid 分窗：pre（world bundle 前）/ storm（0a/0c）/ post（最後 0a 之後）。"""
    storm_n = [n for ts, n, op, raw in tx_rows if is_9c01_0a(raw)]
    first, last = (min(storm_n), max(storm_n)) if storm_n else (None, None)
    windows = collections.defaultdict(list)
    for ts, n, logop, raw in tx_rows:
        if first is None:
            windows["pre"].append((ts, n, logop, raw))
        elif n < first:
            windows["pre"].append((ts, n, logop, raw))
        elif n <= last:
            windows["storm"].append((ts, n, logop, raw))
        else:
            windows["post"].append((ts, n, logop, raw))
    return dict(windows), first, last

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--frames", default=DEFAULTS["frames"])
    ap.add_argument("--runlog", default=DEFAULTS["runlog"])
    ap.add_argument("--sids", default=DEFAULTS["sids"])
    ap.add_argument("--out", default=None)
    args = ap.parse_args()
    sids = {int(s) for s in args.sids.split(",")}

    gsha, rsha = sha256(args.frames), sha256(args.runlog)
    gstats, gflow = load_golden(args.frames)
    live = load_live(args.runlog, sids)

    # golden eid 集合（client 見過，逐 flow）
    golden_eids = {}      # flow -> op -> set(eid)
    for flow, ops in gflow.items():
        golden_eids[flow] = {op: {e for _, e in rows} for op, rows in ops.items()}
    doc_flows = [fl for fl in ("proxy", "phase2", "phase1") if fl in gflow]
    ghost = set()         # doc ghost = golden createEntity/enterAoI eid
    for fl in doc_flows:
        ghost |= golden_eids.get(fl, {}).get("0a", set())
        ghost |= golden_eids.get(fl, {}).get("0c", set())
    # golden proxy flow 嘅 entry doc 窗（第一至最後 0a 之間）— 對質 live 223
    doc223 = set()
    gstorm_0a = gstorm_0c = 0
    if "proxy" in gflow:
        rows0a = gflow["proxy"].get("0a", [])
        if rows0a:
            t1, t2 = rows0a[0][0], rows0a[-1][0]
            for _, e in rows0a:
                doc223.add(e)
            gstorm_0a = len(rows0a)
            gstorm_0c = sum(1 for t, _ in gflow["proxy"].get("0c", []) if t1 <= t <= t2)
            for t, e in gflow["proxy"].get("0c", []):
                if t1 <= t <= t2:
                    doc223.add(e)
    g_lowlevel = set()    # golden 自身/grid eid（0006/33/000f）
    for fl in doc_flows:
        for op in ("0006", "33", "000f"):
            g_lowlevel |= golden_eids.get(fl, {}).get(op, set())

    # W2 逐 sid
    live_report = {}
    for sid in sorted(sids):
        rows = live.get(sid, [])
        windows, first_n, last_n = session_window(rows)
        rep = {"n_tx_frames": len(rows), "storm_first_n": first_n, "storm_last_n": last_n,
               "ops": collections.Counter(), "eids": collections.defaultdict(set),
               "win_ops": {}, "parse_fail": 0, "logop_mismatch": []}
        for win, items in windows.items():
            rep["win_ops"][win] = collections.Counter()
            for ts, n, logop, raw in items:
                cls, eid, _, _ = parse_frame(raw)
                rep["ops"][cls] += 1
                rep["win_ops"][win][cls] += 1
                if cls.startswith("parse_fail"):
                    rep["parse_fail"] += 1
                if eid is not None:
                    rep["eids"][cls].add(eid)
                    # log op 標籤對質（抽取 vs framelog 自身分類）
                    if logop.startswith("0x9c01/") and not cls.startswith("9c01/"):
                        want = "0x9c01/0x" + cls
                        if not logop.startswith(want + "(") and logop != want:
                            rep["logop_mismatch"].append((n, logop, cls, eid))
        rep["ops"] = dict(rep["ops"])
        rep["win_ops"] = {k: dict(v) for k, v in rep["win_ops"].items()}
        rep["eids"] = {k: sorted(v) for k, v in rep["eids"].items()}
        rep["logop_mismatch"] = rep["logop_mismatch"][:10]
        # 碰撞偵測（假設 B 語義：identity 衝突 = create 類 op 撞 eid）
        #   0006 createBasePlayer 係唯一「新 entity identity」op（0007 無 eid 欄）。
        #   000f leaveAoI / 33 detailedPosition 對 ghost eid 係「引用已存在 entity」，
        #   命中 ghost 集屬語義正確（刪走/移動 storm 入場嘅 entity），唔算衝突。
        ghost_set = set(rep["eids"].get("0a", [])) | set(rep["eids"].get("0c", []))
        create_pre, create_post, ref_post, ref_storm = set(), set(), set(), set()
        for win, sink, refsink in (("pre", create_pre, None), ("post", create_post, ref_post),
                                   ("storm", None, ref_storm)):
            for ts, n, logop, raw in windows.get(win, []):
                c, e, _, _ = parse_frame(raw)
                if e is None:
                    continue
                if c == "0006" and sink is not None:
                    sink.add(e)  # 0006 = 唯一 create-identity op
                elif c == "33" and win == "pre":
                    sink.add(e)  # pre 33 = 自身位置錨（stall-rca identity anchor）
                elif c in ("000f", "33") and refsink is not None:
                    refsink.add(e)  # 引用類 op（對已存在 entity 嘅 leave/move）
        storm_0a = [n for _, n, _, raw in windows.get("storm", []) if is_9c01_0a(raw)]
        rep["ghost_count"] = len(ghost_set)
        rep["storm_0a_frames"] = len(storm_0a)
        rep["storm_first_ts"] = next((ts for ts, n, _, raw in windows.get("storm", []) if is_9c01_0a(raw)), None)
        rep["storm_last_ts"] = next((ts for ts, n, _, raw in reversed(windows.get("storm", [])) if is_9c01_0a(raw)), None)
        rep["post_first_ts"] = next((ts for ts, n, _, raw in windows.get("post", [])), None)
        rep["storm_0c_frames"] = rep["win_ops"].get("storm", {}).get("0c", 0)
        rep["pre_0006_frames"] = [[n, le32(raw, 4) if (len(raw) >= 8 and be16(raw, 2) + 4 == len(raw)) else None]
                                  for ts, n, _, raw in windows.get("pre", []) if parse_frame(raw)[0] == "0006"]
        rep["create_pre_eids"] = sorted(create_pre)
        rep["coll_poison"] = sorted(ghost_set & create_pre)     # 毒窗內：ghost eid 撞 client 已有 identity
        rep["coll_post_create"] = sorted(ghost_set & create_post)  # bundle 之後先出現嘅 create 衝突
        rep["ref_post_in_ghost"] = len(ref_post & ghost_set)    # 引用一致性（預期 >0，非衝突）
        rep["ref_post_total"] = len(ref_post)
        rep["ref_storm_in_ghost"] = len(ref_storm & ghost_set)
        rep["ref_storm_total"] = len(ref_storm)
        rep["ghost_min"] = min(ghost_set) if ghost_set else None
        rep["ghost_below_4096"] = sum(1 for e in ghost_set if e < 4096)  # player/NPC band 撞面
        rep["ghost_vs_golden_ghost"] = len(ghost_set & ghost)   # live ghost 應 ⊆ golden ghost
        live_report[sid] = rep

    # golden 自身對質：ORIG 行得通嗰陣有冇同形碰撞
    g_ghost_pre = set()   # golden entry 窗前 client 已見 eid（0006/33/000f，proxy flow 全段 storm 前）— 簡化：全部 lowlevel
    golden_coll = sorted(ghost & g_lowlevel)

    report = {
        "inputs": {"frames": args.frames, "frames_sha256": gsha,
                   "runlog": args.runlog, "runlog_sha256": rsha},
        "golden": {"stats": dict(gstats),
                   "per_flow_eid_ops": {fl: {op: sorted(v)[:400] for op, v in ops.items() if v}
                                        for fl, ops in gflow.items()},
                   "ghost_set_size": len(ghost), "ghost_sample": sorted(ghost)[:30],
                   "doc_window_0a_frames": gstorm_0a, "doc_window_0c_frames": gstorm_0c,
                   "doc_window_ghost_size": len(doc223), "doc_window_ghost_sample": sorted(doc223)[:10],
                   "doc_window_ghost_min": min(doc223) if doc223 else None,
                   "doc_window_ghost_below_4096": sum(1 for e in doc223 if e < 4096),
                   "lowlevel_eids": sorted(g_lowlevel),
                   "golden_colliding_eids": golden_coll},
        "live": live_report,
        "verdict_inputs": {
            "any_poison_collision": any(rep["coll_poison"] for rep in live_report.values()),
            "any_post_create_collision": any(rep["coll_post_create"] for rep in live_report.values()),
        },
    }
    text = json.dumps(report, ensure_ascii=False, indent=1, default=str)
    if args.out:
        open(args.out, "w").write(text)
    print(text)

if __name__ == "__main__":
    main()
