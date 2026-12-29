# tx2 世界入口停滯 — 靜態根因分析（stall-rca）

- 分支：`proto/stall-rca`（基準 `9021ee3`，wt-stall worktree）
- 日期：2026-12-30（UTC）｜分析者：Hermes 靜態 lane（零撥號、零集群操作）
- 證據源（全部唯讀）：
  - live wire log：`/home/vincent/rea-work/tx2-go-re/run/cluster-manual-obs-b82a238-r1.log`（sess=46995 完整 session）
  - 歷史同形：`/home/vincent/rea-work/tx2/reports/obs-v3.2/f1iso-181b7a8/cluster-stashed.log`（sess=32976）
  - 凍結 fixture：`/home/vincent/rea-work/tx2-go-re-wt-prep/run/cluster-manual-w3.log`（md5 `fa1499234bc35ce3eb14063aca693951`）
  - ORIG 規範（唯源碼證據）：`/home/vincent/rea-work/tx2-go-re/extract/pseudo-text/`（4,339 檔；server 部分實測 33+ 檔/目錄）
  - golden doc：`/home/vincent/rea-work/tx2-go-re-wt-stall/data/statics/golden1222-entry.json`（729 幀，at 1068..23961）
  - Go 源碼：`/home/vincent/rea-work/tx2-go-re-wt-stall/src/internal/server/`
- W2 worker 事實納入：client 資產缺失混淆因素已排除（`C:\game\res/` 還原後 login 復活，CF pk-9ce71b1b）；login+charlist 鏈 6 session 實證打通；停滯點＝world bundle 之後 client 停留 charlist，5m10s–5m35s client-initiated 斷線（CF pk-7b5e6a29）。

---

## ① 觀測幀序列（已證，live sess=46995，2026-12-30 01:18–01:24 UTC）

| 時刻 (01:19:xx) | dir | op | 內容 |
|---|---|---|---|
| 51.288 (前) | rx/tx | 0xa1→0xa4→0xff→0x9801→0x0006(eid=1)→0x82×2→0x81→0x80(flag2) | 登入＋charlist（W2：6 session 全通） |
| 51.560 | rx | 0xc0 (b801…c0, token) | token |
| 59.123 | rx | 0xc3 selectChar seq=114（江南·流雲渡） | 選角 |
| 59.124 | tx | 0x0005 resetEntities `000500` | |
| 00.279 | tx | 0x0006 createBasePlayer **eid=9** `00060006090000000400` | |
| 00.279 | tx | 0x0008 spaceData 93B＋Tod 22B | |
| 00.292 | tx | 0x0007 createCellPlayer 621B（`0007026d…c0c544…`）＋0x0080 **loginReply flag=6** | |
| 00.294 | tx | `9c01/0x33 detailedPosition` 44B（doc@1161 replay，eid 2→9 重寫） | 自身位置錨 |
| 00.434/.468 | rx | **b8 op=02 movement claim ×2（seq136/137，payload `c0c544 0000803f 000097c3…`＝9c33 坐標回聲）** | **client 最後上行** |
| 00.443 | tx | `9c01/0xed` shapeshift 30B | |
| 00.523–02.034 | tx | `9c01/0x0a createEntity ×223`＋`0x0c enterAoI ×223`（doc@1391–2902 原樣，223 body 全相異、零重複） | AoI 風暴完整出線 |
| 03.1–23.1 | tx | e5/e6×18、self-stat c3/c4/cb/cc/e4/e9/c7/8c/da、`0x33` mover 總計 408、9801×9 | 維護幀 |
| ~30.5 | — | gate sessDead（30s 無上行）→ keepalive 停 | tx 計數凍結 |
| 01:21:00.58 | tx | `0x000f` leave-AoI batch ×36（grid tick，非 session 綁定） | |
| ~01:24:xx | rx | 無；client-initiated 斷線（登入後 5m10s–5m35s，W2 實測 5 次） | |

frameSummary 平台：`sess=46995 rx=143 tx=921`（42 次取樣不變）＝rx=143 停滯平台 ✓。
歷史同形（sess=32976，Dec 26 stashed log）：client 0x02 movement claim **×1204**（約 45s 重試）後同樣全靜；`rx=765 tx=1535` 由 22:24:17 凍結至 log 尾（23:45）。

## ② ORIG enterWorld/選角路徑偽代碼對質（已證，原件定位）

- `extract/pseudo-text/server/__*Server.selectCharacter.func4.c`:
  - :60–73 `BuildLoginStatus(1, 6, …)` → **rawSend flag6**
  - :81 `afterEnterForcedPosition(...)` — **無條件呼叫**
  - :86 `if g_1974320 != 0 → aoiEnter(...)`
- `extract/pseudo-text/server/__*Server.afterEnterForcedPosition.c`:
  - knob `g_19744f8==0` → 僅 log 返回；否則 sanity pos → `if g_19744f9 → aoiSpaceBoot(...)` → `sendForcedPositionSelf(sess,-1)` 無條件
- Go 對應（wt-stall）：`autoEnterAfterCreate` paced goroutine（`server_login.go:2899` 起；docHasHead 分支 :2975–2991；replay 迴圈 :3199+；paced emit :3451+）——**live wire 已逐項驗證全部出線**（上表）。
- **dead-code 分歧**：`server_core.go:1697 afterEnterForcedPosition` 與 `server_space.go:416 aoiSpaceBoot` 在 wt-stall 全 src **零 production 呼叫點**（唯一 caller＝`keyblind_test.go`）。ORIG 是無條件 production 呼叫；Go 用 replay 路徑隱性補了 `0x33`（doc@1161），屬「靠 doc 恰好含幀」的隱性耦合。

## ③ 定位「漏發/抑制」→ 負結果（同樣是已證結論）

world bundle 在 wire 上**不缺、不抑制、形正確**：
- 頭 6 幀＋`0x33`＋`0xed`＋223 對 `0a/0c`＋維護幀全部出線，順序/節奏與 golden doc 一致（ms 級）。
- `9c33` live vs doc@1161 byte-diff 僅 eid byte `02→09`（文檔化重寫，結構同形：`[33][eid u32][00][coords…]`）。
- AoI 223 createEntity body 全相異（無重複發送）。
∴「Go server 漏發/抑制 world bundle 幀」**不成立**。停滯是 client 收到 bundle 後自己凍結（最後上行＝2× movement claim，之後靜默），bundle 完整性／欄位序在 gate 側已達 §16 翻譯責任的可驗證部分。

## ④ 殘留疑點（推論，非已證）

- **推論 A（時間相關）**：client 最後上行 00.468，第一對 `0a/0c` 00.523——凍結與 AoI 風暴開始重合。毒幀假說：風暴中某一 `0a/0c` 令 client 斷言/卡死。
- **推論 B（eid 空間碰撞）**：doc ghost 用 capture eid（210/300/5020…等 223 個）；Go live grid 有自己的 eid 序列（player=9；01:21 `000f` leave batch 出現 0x2930/0x27dd/0x1012 等 live-grid eid）。若任一 ghost eid 與 live grid 已配發 eid 相撞 → client 收到同 eid 雙重 createEntity → 可能 assert。**未做交集審計**。
- **推論 C（movement 應答差異）**：client 0x02（坐標＝9c33 回聲）只收到 bare 9c01 ack。ORIG `onAvatarUpdate`（`__*Server.onAvatarUpdate.c`，0x958580，374 行）語義未逐行解碼，不能排除 ORIG 對「入世界後第一次 movement」有應用層應答而 Go 只 ack。golden client 該窗口上行是 b8 noop（c6–cb）＋`08 d3d3…`，**沒有 0x02**——live client 發 0x02 本身已是與 golden 的行為分歧點。

## ⑤ 缺證

- ORIG `onAvatarUpdate`/`onBaseAppPacketLocked`(0x9502c0) 對首個 post-entry movement 是否產生應用層下行（偽代碼 374 行未解完）。
- doc ghost 223 eid ∩ live grid 已配發 eid 的交集（靜態可做，本輪 NOT_RUN）。
- client 側實際收到哪些幀／有無斷言（需 client VM pcap/assert log，禁撥號未取）。
- `cluster-manual-w3.log` 凍結 fixture 與 live log 的逐幀 diff（只核了 md5 與 rx 平台同形）。

## ⑥ 修復建議（file:line 級，未實作）

1. `src/internal/server/server_core.go:1697`：把 `afterEnterForcedPosition` 接回 production select 鏈（或在 docHasHead=false 時顯式呼叫），消除「ORIG 無條件呼叫、Go 零 caller」的死碼分歧；依 ORIG :81 無條件語義。
2. `src/internal/server/server_space.go:416`：同上處理 `aoiSpaceBoot`（ORIG :86 鏈、knob g_19744f9 語義）。
3. `src/internal/server/server_space.go:32`（aoiEnter/doc ghost 註冊進 live grid 前）：加 ghost-eid 與 live eid allocator 的碰撞檢查；相撞時走 eid 重寫（同 2→9 模式）而非 verbatim replay。
4. `src/internal/server/server_login.go:647` 附近（movementFramePos 首幀）：對「入世界後第一個 0x02」加專門 log（before/after pos + 是否等於 9c33 錨點坐標），為推論 C 提供判別證據。最小 diff；註解只寫 why。

## ⑦ 證偽測試設計（全部 NOT_RUN）

- **T1（證偽推論 B）**：靜態腳本列 doc 223 個 `0a` eid，與 live grid 該 space 的 eid allocator 狀態取交集。交集空 → 推論 B 死刑；非空 → 直接命中毒幀候選。
  repro：`python3 -` 讀 `data/statics/golden1222-entry.json` 0a 幀 eid + `server_space.go` grid eid 配發區間比對。
- **T2（毒幀定位）**：A/B 兩個 session——(a) 只發 flag6+9c33+9ed 不發 0a/0c 風暴；(b) 全 bundle。若 (a) 仍凍 → 風暴非因；(b) 凍而 (a) 不凍 → 二分風暴幀。需 live 撥號，本輪禁。
- **T3（movement 應答）**：解碼 ORIG 0x958580 應答語義後，對首個 0x02 補 ORIG 等價下行 vs bare-ack A/B 對比。

## ⑧ 重現命令

```bash
# 幀序列（live）
ssh desktop 'grep -a "sid=46995" /home/vincent/rea-work/tx2-go-re/run/cluster-manual-obs-b82a238-r1.log | grep -a "dir=tx" | grep -aE "op=0x9c01/0x33|op=0x9c01/0x0a|op=0x0080" | head -5'
# 歷史同形
ssh desktop 'grep -a "frameSummary sess=32976" /home/vincent/rea-work/tx2/reports/obs-v3.2/f1iso-181b7a8/cluster-stashed.log | tail -2'
# ORIG 鏈
ssh desktop 'grep -n "afterEnterForcedPosition" /home/vincent/rea-work/tx2-go-re/extract/pseudo-text/server/__*Server.selectCharacter.func4.c'
# Go 死碼分歧
ssh desktop 'grep -rn "afterEnterForcedPosition" /home/vincent/rea-work/tx2-go-re-wt-stall/src --include=*.go | grep -v _test'
# 9c33 位元形對比
ssh desktop 'python3 -' < cmp33.py   #（本 worktree 報告附錄附輸出）
```

## 驗證結果欄

- 已證（逐項原件定位）：①表全項（live log 行級）、②偽代碼行級、③wire 位元形對比、frameSummary 平台、歷史同形。
- 推論：④A/B/C。
- 缺證：⑤列。
- NOT_RUN：T1/T2/T3、eid 交集審計、任何修復實作。
