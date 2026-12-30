# Lane 51 ab-live-intbin — int-bin（⑬ integrate-dec30 樹）live A/B canonical session

日期：2026-12-30（UTC）｜執行：Lane 51 live validation（manager 預批重啟台帳 2026-12-30）
Gate：`CF gate: live-ab-intbin count=0 opposing=false`（無前例，屬新問題）
台帳：pk-7f5a83c4（② canonical runbook＋go235 對照 sids 42033/55393/42009）｜pk-9054fe78（stall-rca 環境差異假設）
支持：⑬ `reports/integrate-dec30/ab_rehearsal.md`＋r2 `ab_rehearsal_r2.md`（重啟 SOP＋watchlist 九項）
二進制：`/tmp/int-bin/{tw2cluster,tw2gate,tw2game}`（sha256 7fbe2ae0…／b26038f7…／0cc18f86…，與 ⑬ 台帳逐支核對一致；int-bin2／int-bin3 全程未掂）

## 判定：世界入口全綠（1/1 canonical session，與 go235 基線同形）

session 1（canonical）：schtasks 啟動鏈 tw2launch→boost 0→tw2（183:8201 假 update＋tscon console Active 保活）
→ auth v（07:46:04，sid=41070）→ charlist（t=256s）→ HARD GATE → GO（t=389s）→ **入世界江南·流雲渡（GO 後 6.9s）**
→ 移動 60s（moved=true）→ 觀察 300s → observe_done（t=698s）→ client 結束（gate c0LogoutTick "江南·流雲渡" 07:56:20）。
**全程 ~10.5 分鐘無凍結無斷線；截圖 ×2 確認人物 mesh／原版貼圖／HUD 東：1582 南：302（非色塊）。**

## 幀數對照表（gate framelog，int-bin sid=41070 vs go235 sid=42033［② evidence］）

| 指標 | go235 42033（②） | int-bin 41070（本線） | 判讀 |
|---|---|---|---|
| 總幀數 n | 11,912 | 8,488 | 兩 session 時長不同（② ~17min／本線 ~10.5min） |
| 0x02 movement rx | 20,940 | 7,143 | 雙向流動 ✅（時長正比） |
| 9c01 dn ack 總數 | 21,404 | 14,826 | 正常流動 |
| 9c01/0x0c enterAoI | 446 | **446** | 逐項相同 |
| 9c01/0x0a createEntity | 446 | **446** | 逐項相同 |
| 9c01/0x33 detailedPosition | 408 | **408** | 逐項相同 |
| 0x9801 auth | 304 | 214 | 心跳類，時長正比 |
| 9c01/0xe6／0xe5 | 304／304 | 210／210 | 心跳類，時長正比 |
| 0x08 spaceData | 10 | 4 tx（＋3 rx） | 入口 bundle 同形 |
| 9c01/0xbb（背包族） | ② 判準：入口窗應有 | 2 | ✅ 有（判準 1 滿足） |
| 0x06 createBasePlayer／0x07 createCellPlayer／0x05 resetEntities | 有 | 4／2／2 | 入口鏈完整 |
| dn 0xEF（emote 舊形） | — | 6 | watchlist 8 ✅ 舊形 |
| dn 0xF0／dn 0xBD／dn 0xF1／dn 0xF2／dn 0xE8 | — | **全 0** | watchlist 5/8/9 ✅ ⑬ 樹預期 |

原文：evidence/gate_opcounts_sid41070.txt（299 op×dir 行）＋gate_first/last_sid41070.txt＋gate_sids.txt（**唯一 sid=41070，零殭屍 session**）。

## Watchlist 九項逐項狀態

| # | 項目 | 狀態 |
|---|------|------|
| 1 | entryReplayFrames | ✅ 入口窗 0x0c/0x0a 各 446＝go235 42033 基線逐項相同（⑬ 樹無 ⑯ 每移動增量，0x33=408 亦同） |
| 2 | PreEntryDone（殭屍 session） | ✅ 全 log 唯一 sid，無殭屍 |
| 3 | replayQuiet 26s | ✅ GO→world 僅 6.9s，入口重放無停滯 |
| 4 | e7 cadence | ✅/同缺：dn 無 0xe7 週期幀（僅 client 上行 ×2 入場窗），與 go235 基線同形，無漂移 |
| 5 | f0–f2/e8 缺族 | ✅ dn f0/f1/f2/e8 全 0＝⑬ 樹維持「缺」屬預期（client 上行 10B 0xf0/0xf1/0xf2 各 2 屬 client 心跳族，非 dn push，勿誤判） |
| 6 | movecap ±1 幀 | NOT_RUN（無跑重放閘；⑬ 樹 capture 不可作 r2 基線，per rehearsal §5.4） |
| 7 | f2 補送後 client 反應 | N/A：⑬ 樹無 f2 補送（預期），無 client 反應可觀察；無凍結無斷線 |
| 8 | 0xEF/0xF0 切換 | ✅ dn 0xEF ×6 舊形（pushEmote WireEID,1,0,0,0）、dn 0xF0＝0——符合「未定位 0xEF 語義前不預期切換」 |
| 9 | AvatarStateAdd kind=0 | N/A：driver 無觸發事件；dn 0x5e＝0、dn bd_2c＝0（up 0xbd ×2 係 client 上行），無新形 |

## 證據契約

| # | 事實 | 原件定位 | 取得方式 |
|---|------|----------|----------|
| 1 | 入世界全綠 sid=41070 n=8488 | 235 `~/rea-work/tx2-go-re/run/framelog-ab-live-intbin-r1.log`（本線專用 log，已留在 run/） | gate framelog |
| 2 | 入世界畫面 mesh／原版貼圖／HUD | evidence/s1_world.png＋s1_move.png（VNC capture；標題「天下貳 [凤求凰.江南.流雲渡]」、東1582南302、NPC 汤贡） | vision 審圖 |
| 3 | driver 全鏈 markers | evidence/markers_run1.json（boost_start→launch→login→charlist→go→world→move_done→observe_done）＋result_run1.txt（entered_world=true, moved=true, done=true） | schtasks＋w2b_capture.py |
| 4 | op 計數 | evidence/gate_opcounts_sid41070.txt | gate framelog awk 統計 |
| 5 | disconnect | evidence/gate_logout.txt（c0LogoutTick 江南·流雲渡 07:56:20） | cluster log |

## 運維插曲（ 重啟環節，值得留檔）

首次 int-bin 啟動：round-1 只 spawn gate（「首轮拉起 1 个服务」），dbmgr／zone-2/3／maps／game 全部 never-started；
supervisor `tick()` 對 never-started 服務直接 `continue`（supervisor.go:375「never started; bootstrap/skip handles it」），
**永不補拉**，3 分鐘後仍全 stopped。成因：上一輪 cluster 的殘留子進程（舊 tw2chat/tw2team）＋stale pidfile 令 bootstrap
採用／跳過判斷失真。處理：全套 SIGTERM→SIGKILL 清零＋刪 run/*.pid→重啟，round-1 即正常按依賴序拉起 16 服務。
**建議（不阻塞）**：bootstrap 對 spawn 失敗／skip 的服務應有重試路徑。

## Teardown 還原確認（全部核實）

- 235 bin 還原：`bak-pre-abint51/` 三支複回 bin/，sha256 8d1f6405…／b203c6d7…／a80a8e97…＝換前原值（go235 435a070 build）
- 235 服務：go235 樹重啟（run id obs-b82a238-r2，新 framelog，**不覆蓋** ② 的 obs-b82a238-r1 證據）；stat 全 16 服務 alive r0；UDP 32200/32201 bound
- VM：tw2.exe/boost.exe/tw2launch.exe/tw2patch.exe 清零；tx2b_run1 schtasks 刪除；tx2b_* 舊 tasks 已全刪；server.ini 全行＝192.168.100.235:32200（go235）；server.lst MD5 7f7519b8… 未動；**ORIG 本地叢集（Vincent 用）原樣行緊全程未 kill**；console session 1 Active
- 183：8201 假 update server 停（ss 無 8201）；w2b_actor 停
- 本線 gate 證據 log `run/framelog-ab-live-intbin-r1.log` 保留在 235 run/（未刪）

## NOT_RUN

1. 表情（emote）操作：driver 無 emote 支援（任務列「如 driver 支援」）；dn 0xEF ×6 為系統側既有行為，非本線觸發
2. movecap 重放閘／m1_check／cross_check Golden 對照（watchlist 6、判準 4）
3. tradeGrant 回歸（判準 3）：無交易操作
4. 判準 2「props 因果判決」：本線為執行線取證，只記「持續 ack ~10.5 分鐘」觀察，判決歸 props lane／manager
5. probe（frida）：未起——② 已實證其 hook 對此 client build 全數 tx=0 rx=0（pk-357df1c6 更新），frames 證據以 gate framelog 頂上，效力等同
6. CF／MCP 寫入：本線約束唔寫，由 manager 代提；push 禁

## Blocker

無。行為終審（可玩性／畫面語義）留 Vincent 視覺判定，本線只取證。
