# P2b-aoistorm：9c01 AOI byte6 歸因裁決 ＋ 0x0a runs marker 修正（2026-12-24）

worktree：`/tmp/wt-aoistorm`（branch `fix/aoi-storm-seq` @ b2f68ab；共享 worktree 禁切分支約束）
gate 收據：`CF gate: p2b-wave2 count=0 opposing=false`（無前例，屬新問題）；
`CF gate: p2b-aoi-byte6-attrib count=3 opposing=true` → override（pk-ff4b1eaa 同向收斂，非衝突）。

## 1. 爭點

pk-11a36d57 v2 衍生覆核點：`aoi_storm.go:48,85,97,129` 於 byte6 固定 append
0x33/0xed/0x0c/0x0a，而「ORIG 9c01 byte6..9 為 u32 session seq 每幀+1」（引
`0x9502c0:346-378`）——推論長窗（>256 幀）對賬必偏，應對 byte6 改遞增。

## 2. 歸因方法與數據

- corpus：`capture/golden-session-1222/analysis/frames.json`（72,054 幀；phase1
  341.68–862.72s、phase2 862.72–1309.88s）。
- down 9c01 dedup 40,500（proxy 20,250／phase1 10,784／phase2 9,466）；其中
  AOI 四型 5,014 幀、15B keepalive 族 14,464 幀。
- **byte6 分族統計**（不用全流混合——混合統計正是 v2 誤讀成因）：AOI 四型
  byte6 全程恆定（單 0x33 型 2,561 幀同值；u32 遞增計數器低字節不可能停在
  同值）；byte6..9 遞增者全屬 15B 族：A＝9c01+9801 合併通道計數器（pre-inc，
  7,473/7,476 相符，餘 3 為捕包同毫秒交換序）、B＝client echo（全 +1 零破口）。
- **ORIG 源碼定位**：`extract/decompiled/server--__*Server.onBaseAppPacketLocked.c`
  （0x9502c0）:346–378 為 **15B keepalive 建構器**（`makeslice(0xf)`；+2=key
  sess+0x34；+6=sess+0x58 pre-inc 舊值；+0xa=`*(u32*)(v86+0x14)` client echo；
  +0xe=01；:362 v99 分流 rawSend/rawSendQuiet）——與 AOI 構幀無關，v2 引證錯位。
- **AOI seq 槽位址歸因**：0x33@35..39、0xed@21..25、0x0c@12..16、0x0a@n-9..n-5。
  槽值＝單一 session 通道 u32 計數器：首 AOI（t=361.755）seq=208＝其前
  204×9c01＋4×9801 通道幀；burst 交錯（e5/e6 等耗號）與 corpus 一致；
  **過圖不重置**：phase2 首 15B A=10888=phase1 通道總數，phase2 AOI seq
  10897..19507 接續 phase1（~10883 收尾）。
- **Go 對照**：`server_login.go:2325 nextSeq()`／:2786 `chanSeqSend` 走
  `sess.B801ChanCtr` 同構遞增（u32、9801 同耗號）——seq 位形已是遞增，無需修改。

## 3. 裁決（逐位址歸因表）

| 位址 | ORIG 語義 | Go 現況 | 判定 |
|---|---|---|---|
| byte6（四型 op） | 真固定 op | 固定 append | 正確，**不改** |
| seq 槽（上列四位址） | u32 通道計數器 | nextSeq() 遞增 u32 | 正確，**不改** |
| echo 槽（0x33@39／0xed@25／0x0c@16／0x0a@n-5..n-1） | client echo u32 | B8EchoTail | 正確 |
| **0x0a body[24]（runs 前綴 marker）** | 依 eid 族：0x50(u6=0x5a)×18、0x70(u6=0x78)×2 → **0x01**；其餘（0x11×303/0x20×29/0x21×207/0x30×19/0x40×3/0x90×1）→ 0x00 | 硬編碼 0x00 | **缺陷 → 已修** |

結論：pk-11a36d57 v2 的「byte6＝u32 session seq」屬 **15B 族觀察誤外推到 AOI**；
把 byte6 改遞增是錯誤修法。真正的長窗缺口在 0x0a runs 前綴 marker（20/582 幀
各偏 1 byte，長窗對賬首揭：seq=4775 族 0x50 len78、t=1018.085 族 0x70 len94）。

## 4. 修法

- `chanRunMarker(eid)`（`aoi_storm.go`）：`eid>>16 ∈ {0x50,0x70} → 0x01`，否則
  0x00；`BuildChanAvatarUpdate` 內推導（builder 已握 eid）——**簽名、caller
  （server_login.go:2507/3140）、既有測試零改動**（既有全為 00 族，行為不變）。
- 不發明：0x50/0x70 族的 runs 形（corpus 顯示 `02 03 8c000000…`，非 A/B/C）
  呼叫端生成留為開口（Go 生成樹未見該族實體）。

## 5. 長窗測試（TDD）

- `aoi_storm_golden1222_corpus.go`：846 幀 golden 原位（burst seq 208..907
  連續窗 648 幀＋全相抽樣；>256 門檻 ✓；op 混合 0x33×367／0x0c×243／
  0x0a×235／0xed×1；含過圖後 phase2 樣本）。
- `TestGolden1222LongWindowAOIStormWire`：
  ①byte6∈四型＋長度族檢查；②seq 槽值==corpus 記錄之全域通道號（位址歸因鎖）；
  ③幀尾 01；④burst 連續前綴 seq 208..430（AOI-only 段，非 AOI 交錯自 431 起）；
  ⑤opCount[0x33]≥300（固定 op 實證門檻：846/256≈3.3 若為計數器低字節）；
  ⑥逐幀 builder 重建 **byte-exact**；⑦marker 規則鎖 golden==chanRunMarker(eid)
  ＋marker01≥1 覆蓋門檻。
- 初始 RED：seq=4775 一 byte（body[24] got 00 / want 01）→ 修後 GREEN 846/846。
- 突變憑證（teeth）：marker 改回硬編碼 00 → **FAIL**（規則鎖）；
  byte6 0x33→byte(seq)（模擬 v2「修法」）→ **FAIL**（重建於 byte6 爆）。
- `go test ./...`：14 ok，唯一紅 `TestCheckBoatsLoopBodyGolden`（既有基線），
  **無新紅**。

## 6. 殘餘開口（不發明，待後續）

1. 15B keepalive 族（`9c01+key4+ctrA+ctrB+01`）的 Go 對應構幀路徑未見
   （grep 無 15B 建構器；round6/7「<17B 9c ack 兩側排除」使其從未對賬）→ 待 P2c。
2. 0x50/0x70 族的 runs 形與其生成實體。
3. pk-72efe989「72,854 幀 master」疑為 72,054 筆誤（README 三向自驗均 72,054）。
4. map-switch 9801（11B 握手）不耗通道號（A=10888 恰等 phase1 總數）；Go 過圖
   若以 chanSeqSend 送 9801 會多耗一號——單幀容差，無位形風險，僅記錄。

## 7. 引用與時間解剖

- 知識：pk-11a36d57（v2，本裁決訂正其衍生覆核點）、pk-72efe989（round6 長窗
  PASS 基線——本修不讓其退步，byte6 未動）、pk-ff4b1eaa（15B seq 低字節，同向）。
- 源碼引註：`onBaseAppPacketLocked.c:332-378`（0x9502c0）；`aoi_storm.go:124-148`
  （builder）、`:186-201`（chanRunMarker）；`server_login.go:2325,2786`（計數器）。
- 壓縮：原 ETA 2h → 新 ETA 1.5h（依據 pk-11a36d57）；實耗約 2.2h——超出主因：
  Python 切片 bug 一輪（v4 diff 假陽性）、worktree `git checkout` 誤傷未提交修復
  一輪（教訓：worktree 內突變檢查後勿 checkout 未提交修改，改以檔案重推還原）。
