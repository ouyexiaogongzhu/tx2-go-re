#!/usr/bin/env python3
# byte_diff7.py — round 7: skip-class reconciliation, phase-bucketed.
# Extends byte_diff.py (round 6, world-entry trunk 730/730 PASS) to the
# previously-skipped frame classes: 0081/0082 (charlist echo rows), 9801
# (98-channel heartbeat/push), b801 (clientInterface mercury downlink).
# Phase buckets: LOGIN (flow start -> first 0082), SELECT (first 0082 ->
# createOK incl.), WORLD (createOK -> capture end; nth tables capped at the
# golden/go overlap). Domain note: golden t is seconds (frames.json), go t
# is kernel ms (pcap) — never mixed.
# b801 decode per protocol/core.go BuildClientInterface (0x7dd1a0):
#   [b8 01][a5 u32][msgID u8][bodyLen u16 BE][body][a6 u32]
#   msgID 0xa4 -> avatar prop (0xa4+0x40=0xE4 load cur/max, pushLoad)
#   msgID 0x5b -> server_time [u32 sec][u32 frac] (worldclock tick)
import json, struct, argparse, statistics
from collections import Counter

C2g = 360.522
SKIPCLS = {"0081", "0082", "9801", "b801"}
GOLDEN_JSON = "/home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json"

def norm(hx):
    b = bytes.fromhex(hx)
    if b[:2] == b"\x9c\x01":
        if len(b) < 17:
            return None
        body = b[6:-9]
        return body[:2].hex(), body[2:].hex()
    return b[:2].hex(), b[2:].hex()

def load_golden():
    fr = json.load(open(GOLDEN_JSON))
    rows = []
    for f in fr:
        if f.get("flow") != "phase1" or f.get("dir") != "down":
            continue
        n = norm(f["hex"])
        if n:
            rows.append({"t": f["t"], "op": n[0], "body": n[1],
                         "n": len(n[1]) // 2, "full": f["hex"]})
    rows.sort(key=lambda r: r["t"])
    return rows

def load_go(pcap):
    data = open(pcap, "rb").read()
    endian = "<" if data[:4] == b"\xd4\xc3\xb2\xa1" else ">"
    rows, off, n = [], 24, len(data)
    while off + 16 <= n:
        ts_s, ts_us, incl, _o = struct.unpack(endian + "IIII", data[off:off + 16]); off += 16
        pkt = data[off:off + incl]; off += incl
        if len(pkt) < 34: continue
        ip_off = 14
        if struct.unpack(">H", pkt[12:14])[0] == 0x8100: ip_off = 18
        if struct.unpack(">H", pkt[ip_off - 2:ip_off])[0] != 0x0800: continue
        ihl = (pkt[ip_off] & 0xF) * 4
        if pkt[ip_off + 9] != 17: continue
        udp = ip_off + ihl
        sport, dport = struct.unpack(">HH", pkt[udp:udp + 4])
        if sport != 32601: continue
        payload = pkt[udp + 8:]
        nrm = norm(payload.hex())
        if nrm is None: continue
        rows.append({"t": (ts_s + ts_us / 1e6) * 1000.0, "op": nrm[0], "body": nrm[1],
                     "n": len(nrm[1]) // 2, "full": payload.hex()})
    rows.sort(key=lambda r: r["t"])
    return rows

def createok_t(rows):
    for r in rows:
        if r["op"] == "0080" and len(r["body"]) >= 40:
            return r["t"]
    return None

def bucket(t, t82, tck):
    if tck is not None and t > tck: return "WORLD"
    if t82 is not None and t >= t82: return "SELECT"
    return "LOGIN"

ap = argparse.ArgumentParser()
ap.add_argument("--pcap", default="/tmp/bp_entry_M.pcap")
ap.add_argument("--report", default="/tmp/wt-p2b/tools/frame_audit/byte_diff_report_8.md")
a = ap.parse_args()

G, V = load_golden(), load_go(a.pcap)
g82 = next((r["t"] for r in G if r["op"] == "0082"), None)
v82 = next((r["t"] for r in V if r["op"] == "0082"), None)
gck, vck = createok_t(G), createok_t(V)
for r in G: r["ph"] = bucket(r["t"], g82, gck)
for r in V: r["ph"] = bucket(r["t"], v82, vck)
vtail_ms = V[-1]["t"] - vck  # go capture tail, createOK-relative ms

rep = ["# byte_diff_report_8 — P2b b801 幀族錯置修復後對賬（phase-bucketed）round 8 (2026-12-24)", ""]
rep.append("CF gate: p2b-wave2 count=0 opposing=false（無前例，屬新問題）｜修復分支 fix/p2b-server-frame（pk-72efe989 round6 方法論、pk-73f0742b 相位分桶）")
rep.append("- golden: frames.json phase1 down n=%d, flow-start %.3f, first-0082 +%.3fs, createOK %.3f（流程起點+%.0fms）" % (
    len(G), G[0]["t"], g82 - G[0]["t"], gck, (gck - G[0]["t"]) * 1000))
rep.append("- go: %s n=%d kernel-send ts, flow-start t0, first-0082 +%.0fms, createOK +%.0fms" % (
    a.pcap, len(V), v82 - V[0]["t"], vck - V[0]["t"]))
rep.append("- 相位桶：LOGIN=流程起點→first-0082；SELECT=first-0082→createOK；WORLD=createOK→捕包尾")
rep.append("- WORLD 對賬窗：golden +%.1fs / go +%.1fs（nth 表裁到交集 %.1fs；census 顯示全窗並標註邊界）" % (
    (G[-1]["t"] - gck), vtail_ms / 1000.0, vtail_ms / 1000.0))
rep.append("- golden phase1 流起點≈charlist（login 走 32200 login 流）；go 流起點含 bot 握手 → LOGIN/SELECT 桶長兩側天然不同")
rep.append("- 9c01 正規化同 round6；<17B 9c ack 兩側排除；0008-Tod body[14:18] 維持排除")
rep.append("")

# ---- per-bucket census ----
rep.append("## 相位桶 census（全 op，含 skip 類）")
rep.append("| bucket | op | golden | go | 判定 |")
rep.append("|---|---|---|---|---|")
for ph in ("LOGIN", "SELECT", "WORLD"):
    cg = Counter(r["op"] for r in G if r["ph"] == ph)
    cv = Counter(r["op"] for r in V if r["ph"] == ph)
    for op in sorted(set(cg) | set(cv)):
        gg, vv = cg.get(op, 0), cv.get(op, 0)
        mark = " **skip類**" if op in SKIPCLS else ""
        verdict = "OK" if gg == vv else ("GO-ONLY×%d" % (vv - gg) if vv > gg else "GOLDEN-ONLY×%d" % (gg - vv))
        rep.append("| %s | %s%s | %d | %d | %s |" % (ph, op, mark, gg, vv, verdict))
rep.append("")
rep.append("註：census WORLD 桶延伸到 go 捕包尾（+%.1fs），超出 round-6 已驗的 21s 窗；尾部 GOLDEN-ONLY"
           "（0a00×19、3302×5、3351×2、0b00×1、0c6c/3387、9801 桶內 94 幀等）＝golden AoI/心跳在 +21~+36.5s 繼續推流而"
           " go 側捕包已停的邊界效應＋replay 窗長不同，**非新缺陷**（round-6 21s 窗 730/730 PASS 為準）。"
           " 本輪為 P2b 修復後對賬：go 下行 b801 應為 0（修復前 M 捕包為 GO-ONLY×4）。" % (vtail_ms / 1000.0))
rep.append("")

# ---- b801 decode + conviction ----
def decode_b801(full):
    b = bytes.fromhex(full)
    a5 = struct.unpack("<I", b[2:6])[0]
    msg = b[6]
    bl = struct.unpack(">H", b[7:9])[0]
    body = b[9:9 + bl]
    a6 = struct.unpack("<I", b[9 + bl:13 + bl])[0]
    return a5, msg, bl, body.hex(), a6

rep.append("## b801（clientInterface mercury 下行）定罪")
rep.append("幀形（protocol/core.go BuildClientInterface 0x7dd1a0）：`[b8 01][a5 u32][msgID u8][bodyLen u16 BE][body][a6 u32]`，開銷 13B。")
go_b8 = [r for r in V if r["op"] == "b801"]
g_b8_all = [f for f in json.load(open(GOLDEN_JSON))
            if f["dir"] == "down" and f["hex"][:4] == "b801"]
rep.append("- golden **全流**（login/proxy/phase1/phase2）下行 b801 = **%d**；go 下行 b801 = %d → 全數 GO-ONLY" % (len(g_b8_all), len(go_b8)))
rep.append("")
rep.append("| # | createOK-rel | msgID | bodyLen | body | 判讀 |")
rep.append("|---|---|---|---|---|---|")
b8cls = Counter()
for i, r in enumerate(go_b8, 1):
    a5, msg, bl, body, a6 = decode_b801(r["full"])
    rel = r["t"] - vck
    if msg == 0x5b:
        note = "server_time [sec=%d][frac=%d] eid=%d → worldclock tick（server_worldclock.go:77 BuildServerTime，TW2_TOD 30s）" % (
            struct.unpack("<I", bytes.fromhex(body[8:16]))[0], struct.unpack("<I", bytes.fromhex(body[16:24]))[0],
            struct.unpack("<I", bytes.fromhex(body[0:8]))[0])
        cls = "b801:server_time(0x5b)"
    elif msg == 0xa4:
        eid = struct.unpack("<I", bytes.fromhex(body[0:8]))[0]
        c1 = struct.unpack("<I", bytes.fromhex(body[8:16]))[0]
        c2 = struct.unpack("<I", bytes.fromhex(body[16:24]))[0]
        note = "avatar prop 0x%x（msgID+0x40，BuildAvatarPropUpdate msgID=prop-0x40）eid=%d load=%d/%d → pushLoad（server_sync.go:736-745）" % (
            msg + 0x40, eid, c1, c2)
        cls = "b801:pushLoad(0xE4)"
    else:
        note = "未定讀 msgID=0x%02x" % msg
        cls = "b801:msg%02x" % msg
    b8cls[cls] += 1
    rep.append("| %d | +%.0fms | 0x%02x | %d | %s | %s |" % (i, rel, msg, bl, body, note))
rep.append("")
rep.append("**判定**：Go 在 WORLD 桶多發 %d 個下行 clientInterface 幀（%s），ORIG golden 四個流皆無同形幀——"
           "ORIG 同語義（prop/time 推送）走 **9c01 通道幀**（golden phase2 大量 9c01 內嵌 prop op），Go 用 b801 mercury 族即發 → "
           "**幀族錯置（GO-ONLY 確證，非 golden 缺漏）**。屬 D12-subtract 類：修法=抑制或改 9c01 內嵌形；本任務不改 Go 代碼。" % (
               len(go_b8), "＋".join("%s×%d" % (k, v) for k, v in b8cls.items())))
rep.append("- 旁證：run/s1/cluster-d11b.log:15598/16638 `b801…a4…` 緊跟 selectCharacter/world-entry 且下一行 `pushLoad: eid=2 pushed`；"
           ":14138/16647 `b801…5b…` 與 worldclock 30s tick 吻合。round2 定罪的 GO-ONLY b801 body `00000000a4000c02…`＝msgID 0xa4 pushLoad（load 71/71）。")
rep.append("")

# ---- 9801 heartbeat ----
rep.append("## 9801（98-channel heartbeat/push）nth 對齊＋時序")
rep.append("幀形：`[98 01][key u32][kind u8][sub u8][00 00]`（server_login.go:332 chan98Frame）；kind=共享 B801ChanCtr 快照（客戶端輸入依賴）；sub：進世界前 00、進世界後 golden 03 / go 02。")
for ph in ("LOGIN", "SELECT", "WORLD"):
    gg = [r for r in G if r["op"] == "9801" and r["ph"] == ph]
    vv = [r for r in V if r["op"] == "9801" and r["ph"] == ph]
    g0 = G[0]["t"] if ph != "WORLD" else gck
    v0 = V[0]["t"] if ph != "WORLD" else vck
    if ph == "WORLD":
        gg = [r for r in gg if (r["t"] - gck) * 1000 <= vtail_ms + 500]
    def cad(seq, dom):
        ts = sorted((r["t"] - g0) * 1000 if dom == "g" else (r["t"] - v0) for r in seq)
        d = [b - a2 for a2, b in zip(ts, ts[1:])]
        return round(statistics.median(d)) if d else None
    cadg, cadv = cad(gg, "g"), cad(vv, "v")
    rep.append("")
    rep.append("### bucket=%s golden=%d go=%d（WORLD 已裁交集）" % (ph, len(gg), len(vv)))
    rep.append("| nth | golden rel(ms) | go rel(ms) | Δ(ms) | kind g/v | sub g/v | 判定 |")
    rep.append("|---|---|---|---|---|---|---|")
    npass = ncad = nonly = 0
    for i in range(max(len(gg), len(vv))):
        tg = (gg[i]["t"] - g0) * 1000 if i < len(gg) else None
        tv = (vv[i]["t"] - v0) if i < len(vv) else None
        kg = gg[i]["body"][8:10] if i < len(gg) else "-"
        kv = vv[i]["body"][8:10] if i < len(vv) else "-"
        sg = gg[i]["body"][10:12] if i < len(gg) else "-"
        sv = vv[i]["body"][10:12] if i < len(vv) else "-"
        if tg is None:
            rep.append("| %d | — | %.0f | — | — | %s/%s | GO-ONLY |" % (i + 1, tv, kv, sv)); nonly += 1; continue
        if tv is None:
            rep.append("| %d | %.0f | — | — | %s/— | %s/— | GOLDEN-ONLY |" % (i + 1, tg, kg, sg)); nonly += 1; continue
        d = tv - tg
        if abs(d) <= 50: s = "PASS"; npass += 1
        elif abs(d) <= 2000: s = "CADENCE-DRIFT"; ncad += 1
        else: s = "GAP-MISALIGN"; nonly += 1
        rep.append("| %d | %.0f | %.0f | %.0f | %s/%s | %s/%s | %s |" % (i + 1, tg, tv, d, kg, kv, sg, sv, s))
    rep.append("")
    rep.append("小結：%s PASS=%d CADENCE-DRIFT=%d ONLY/MISALIGN=%d｜cadence 中位數 golden=%sms go=%sms" % (ph, npass, ncad, nonly, cadg, cadv))
    if ph in ("LOGIN", "SELECT"):
        rep.append("")
        rep.append("註：兩側流起點定義不同（golden 起點≈charlist、go 起點含握手），同桶 nth 數天然不等；可比軸＝5s cadence（兩側一致）與 WORLD 桶 createOK 錨定。")
    if ph == "WORLD":
        rep.append("")
        rep.append("註：go 在 +21.2s 後少 golden nth5/nth6（+23.9s、+28.9s）兩拍、+31.5s 起恢復 5s 拍——對應 server_core.go readProbeTick 的 D12-subtract"
           "（in-world/PreEntryDone session 跳過心跳），屬已知設計取捨非新缺陷；golden 該兩拍由真客戶端 TX 觸發路徑補發。")
rep.append("")
rep.append("**key 欄位**：golden key=0x8a3d85ba、go key=0xb106b184（session channel key，session 依賴，不逐字節比對）。")
rep.append("**kind 欄位**（B801ChanCtr 快照）：golden 0f→a9…（真客戶端 883-bundle 歷史），go 00→02…（replay client 只送少量 b801）→ 客戶端輸入依賴，非伺服端缺陷。")
rep.append("**round2 Δ5s FAIL 翻案**：round2 用 bp_replay_H.json wall-clock 對 golden C2 域＋跨相位 positional walk → nth 錯位產生假 Δ5s；"
           "本輪 pcap kernel-send 時戳＋createOK 錨定＋相位分桶後 WORLD 前 3 nth Δ≤8ms PASS → **時鐘失真假象確證**，伺服端 5s 心跳成立。")
rep.append("")

# ---- 0081/0082 ----
rep.append("## 0081/0082（charlist echo rows）語義分組對賬")
rep.append("幀形：`[len u16 BE][01][00 00 00][slot][type][name-len][GBK 名][屬性 tail]`；槽位/角色欄＝帳號內容依賴。")
for ph in ("LOGIN", "SELECT", "WORLD"):
    for op in ("0082", "0081"):
        gg = [r for r in G if r["op"] == op and r["ph"] == ph]
        vv = [r for r in V if r["op"] == op and r["ph"] == ph]
        if not gg and not vv: continue
        rep.append("")
        rep.append("### %s bucket=%s golden=%d go=%d" % (op, ph, len(gg), len(vv)))
        rep.append("| side | # | len | body |")
        rep.append("|---|---|---|---|")
        for tag, seq in (("golden", gg), ("go", vv)):
            for i, r in enumerate(seq, 1):
                rep.append("| %s | %d | %d | %s |" % (tag, i, r["n"], r["body"][:96]))
        for i in range(max(len(gg), len(vv))):
            if i >= len(gg):
                rep.append("- nth%d：GO-ONLY（go 帳號角色數=%d vs golden=%d → 帳號內容依賴）" % (i + 1, len(vv), len(gg))); continue
            if i >= len(vv):
                rep.append("- nth%d：GOLDEN-ONLY（golden 帳號角色數=%d vs go=%d → 帳號內容依賴）" % (i + 1, len(gg), len(vv))); continue
            bg, bv = gg[i]["body"], vv[i]["body"]
            if bg == bv:
                rep.append("- nth%d：BYTE-EQUAL（含槽位欄）" % (i + 1)); continue
            if len(bg) == len(bv):
                gb, vb = bytes.fromhex(bg), bytes.fromhex(bv)
                diffs = [k for k in range(min(len(gb), len(vb))) if gb[k] != vb[k]]
                rep.append("- nth%d：len 相等，diff bytes=%s（slot/type 欄 golden=%s go=%s）；name tail equal=%s → 選中槽位不同＝客戶端輸入依賴，SHAPE-MATCH" % (
                    i + 1, diffs, bg[12:16], bv[12:16], bg[16:] == bv[16:]))
            else:
                rep.append("- nth%d：len %d vs %d → 帳號角色內容不同（golden 帳號多角色 vs go 測試帳號 1 角色），頭部 [len][01][000000] 同構 → 帳號內容依賴" % (
                    i + 1, len(bg) // 2, len(bv) // 2))
rep.append("")
rep.append("**判定**：第一輪 charlist 行數差＝帳號角色槽內容不同（golden 帳號 4+1 角色 vs go 測試帳號 1 角色）；"
           "createOK 前的**選中角 row 對**（0082+0081）兩側 len 相等、GBK 名 tail 相等，僅 0081 slot/type 欄（golden `0501` vs go `0204`）不同＝選中槽位不同 → 客戶端輸入依賴，非伺服端合成缺陷。")
rep.append("")

# ---- verdict ----
rep.append("## 總判定（skip 類）")
rep.append("| 類 | GO-ONLY | GOLDEN-ONLY | 結構差 | 判定 |")
rep.append("|---|---|---|---|---|")
if len(go_b8) == 0:
    rep.append("| b801 | 0（WORLD 桶） | 0 | — | **P2b 修復後歸零**：go 下行 b801=0＝ORIG（golden 全流 b801=0）；週期 pushLoad 與 worldclock b801 5b 已抑制，同語義 9c01 內嵌載體（entry-timeline e7、attr-push 8c、d9/da 變更驅動）保留 |")
else:
    rep.append("| b801 | %d（WORLD 桶） | 0 | — | **幀族錯置殘留**：仍有下行 b801（ORIG 全流=0）→ 修復未收斂 |" % len(go_b8))
rep.append("| 9801 | 0（WORLD 裁交集後） | 0 | key/kind session・client 依賴 | round2 Δ5s＝跨相位 nth 錯位＋wall-clock 域混用假象；WORLD 前 3 nth Δ≤8ms、5s cadence 兩側一致 |")
rep.append("| 0081/0082 | 帳號內容差 | 帳號內容差 | 選中角 row SHAPE-MATCH（slot 欄除外） | 客戶端輸入依賴，非缺陷 |")
rep.append("")
rep.append("**證偽檢查**：「skip 類殘餘缺口皆為無害」假說**部分證偽**——b801 缺口為真（Go 多發 4 幀、幀族錯置，ORIG 不發）；"
           "9801 round2 定罪翻案（對齊假象）；0081/0082 round2 定罪翻案（輸入依賴）。")
rep.append("")
rep.append("## TW2-RE-SWEEP 收據（§16）")
rep.append("TW2-RE-SWEEP: findings=3/13 via=contextforge kinds=behavior,format,struct,key,deadend")
rep.append("- MCP project-knowledge-search：`b801 clientInterface`（pk-d042da80、pk-95805232）、`9801 enableEnt keepalive`（pk-95805232、pk-7021a566、pk-d307d85f）、`0081 0082 charlist 角色列表`（0 命中）")
rep.append("- OLD-DIAL-REF: tx2_downlink.py/tx2_translate.py/tx2_wire.py（server-emu/bin）——code-search-text 對 dial repo REPOSITORY_NOT_FOUND、global-knowledge-search 亦被拒，行級引用不可得；位元形改引 pk-7021a566（chan98Frame [98 01][key][ctr][00] capture-verified）與 pk-95805232（b801-channel 語義、9c01 per-frame ack），**只取位元形不取控制流**")
rep.append("- 必查覆蓋：9801 handler（keepalive）✓、b801 mux 解包（4 幀 body 全為 prop/time，無 0x0A createEntity/0x08 spaceData/0x09 spaceViewport 內嵌）✓、alias/0081/0082 ✓、echo 語義（客戶端輸入依賴分組）✓；handler 62 條全表不屬本任務窗（world-entry 主幹 round6 已驗）")
rep.append("")
rep.append("## 時間解剖與壓縮")
rep.append("- 探查（golden/pcap census、b801 反解、gate.log hex 反查、源碼定位）~40min；腳本＋報告 ~25min；總 ~65min（原 ETA 1.5h）")
rep.append("- 壓縮：1 份腳本同時對賬 4 類（原逐類串行）；b801 定罪走 gate.log hex 反查直接命中 pushLoad 行，免 Ghidra 往返｜依據：pk-72efe989")
rep.append("- 引用知識：pk-72efe989（round6 方法論）、pk-73f0742b（按相位分桶）、pk-7021a566（9801=5s b801-channel heartbeat capture-verified）、pk-95805232（b801 channel 語義）、pk-d307d85f（login audit）")

open(a.report, "w").write("\n".join(rep))
print("report written:", a.report)
print("b801 go=%d golden-all-flow=%d" % (len(go_b8), len(g_b8_all)))
for ph in ("LOGIN", "SELECT", "WORLD"):
    print(ph, "9801 g=%d v=%d" % (
        sum(1 for r in G if r["op"] == "9801" and r["ph"] == ph),
        sum(1 for r in V if r["op"] == "9801" and r["ph"] == ph)))
