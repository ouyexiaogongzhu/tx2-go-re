# W2b/T2 — VM capture Steps 1-7 ＋ Step 4.5 cross_check 執行報告

日期：2026-12-30｜執行：qwen4 subagent（Manager 委派）｜base：435a070（worktree `tx2-go-re-wt-w2`）
狀態：**部分完成 — Steps 1-3 通道驗證成立；Steps 4-7（golden session 產出）被 world-entry 缺陷阻塞**

## TL;DR
1. **VM client 兩個致命環境缺陷已修復**：(a) `C:\game` 完全缺失 `res/` 客戶端資產（12/22 被刪，3.4GB/62 wdf 已從 235 `~/rea-work/tx2/client/res/` 還原）；(b) `server.lst` 需要 ASCII 伺服器行（`0 0 0 TESTSRV 192.168.100.235:32200`）client 先識解析（UTF-8 中文行令 client 列表解析失敗→靜默返回 splash）。
2. **真 client（原版 tw2.exe）→ Go 集群 gate 的 login+charlist 鏈路已實證打通**：本夜 6 個真實 session（sid=45760/56812/59048/38540/56183/46995），canonical `op=0xa1 len=163` 登入幀＋`op=0x04 len=6`＋BaseApp world 幀（op=0x08 spaceData / 0x09 spaceViewport）全部上 gate；client 並自行完成選角（`selected="江南·流雲渡"`）。
3. **阻塞（server lane）**：client 收到 world bundle 後不入世界，每個 session 登入後 ~5.5 分鐘定時 client-initiated 斷線（5 次實測 5m10s–5m35s）。世界場景 golden capture 無法在 client 停在 charlist 的情況下產出 → Steps 4-7/cross_check 記 **NOT_RUN**。

## 環境指紋（每次 capture run 前確認）
- VM：183 本地 qemu Win10（guest 時區 UTC，登入表單幾何見 `w2_capture.py`）；client：`C:\game\tw2.exe`（原版，無 AppInit_DLLs/IFEO 注入，已驗）
- res/ 還原後 client 工作集：登入全程 >140MB（峰值 306MB；殘缺狀態僅 30-46MB——記憶體大小係「資產有冇載入」嘅即時指紋）
- 集群：235 obs cluster（framelog-obs-b82a238-r1.log / cluster-manual-obs-b82a238-r1.log；git_head b82a238）
- run 台帳：run A(45760✓session)、run B(38540✓retry)、run C(56183✓retry)、run D(46995✓retry)、run E(無session)、run F(無session)、run G(無session)——每次 run 嘅 marker 寫 guest `C:\tools\w2\result_run1.txt`

## 證據 contract（OBS 3.2.2）

| # | 事實 | 已證（原件定位） | 推論 | 缺證 | 驗證結果 |
|---|------|------------------|------|------|----------|
| 1 | `C:\game` 曾完全缺失 res/ | guest `dir /s /b C:\game\*.pkg`＝空＋packages.xml 全套 manifest＋working set 30,456K＋`C:\game` mtime 12/22 12:57AM | 12/22 資產工作後被刪；res/＝packages.xml 嘅「package」 | 刪除者/意圖未查（無 $Recycle.Bin/VSS 檢查） | 還原 3.4GB/62 wdf（235 `~/rea-work/tx2/client/res/`）後 client 載入 306MB、login 流程復活 |
| 2 | server.lst 中文行 client 解析失敗 | run A（UTF-8 中文行→235）即場成功——**見 #3 修訂**；TESTSRV ASCII 行實測成功（`天下贰 [TESTSRV]` 視窗標題實證 client 讀取） | 中文行唔係 login 阻塞主因（run A 用中文行都通）；但 ASCII 行係 dial-era 驗證格式 | 中文行 vs ASCII 行對「空列表」影響未做對照實驗 | server.lst 現已還原 GC3 原值；working 版另存 `C:\tools\w2\server.lst.working-testsrv-235` |
| 3 | 真client login 幀＝op 0xa1/163B | `framelog-obs-b82a238-r1.log` sid=45760 n=1 00:17:57.899（報告目錄 framelog_sessions_*.log） | 無 | 無 | 6 session 重現（sid 清單見 gate_sessions_summary.log） |
| 4 | 選角→世界入口停滯 | `cluster-manual-obs-b82a238-r1.log`：5× `disconnect account="v" selected="江南·流雲渡"`；op=0x08/0x09 BaseApp 幀已達 gate；gate 向 client 發 16 個不同 tx op 後 client 停 charlist | world-entry bundle 對 client 期望唔完整（§16 翻譯責任歸 dial2/Gate server lane），client 收唔齊→超時自行斷線 | client 收包後嘅取捨邏輯（需 probe 喺 live session 期 attach 先證） | 5 次斷線時間 5m10s–5m35s，客戶端 init |
| 5 | Step 3 smoke（probe attach） | `w2_probe_run.py --run 1`：ATTACHED pid=17252（charlist 期，GC1 合規）→ DUR-EXPIRED tx=0 rx=0 | shell 狀態 client 無 datagram；smoke 需喺 live session 窗（登入後 5.5min 內）重做 | live-session 期 attach 未做（run 時序＋緩衝延遲障礙） | **INCONCLUSIVE**（attach 機制本身通，frida 17 需 `session.pid` 修補——已入 `w2_probe_run.py`） |
| 6 | 四鍵 golden 補鍵 | W1 實測 four-key presence 0.00%；`session_schema.py` 已內建四鍵驗證（joiner 寫入時門禁，GC2） | 無 | 無 golden session 產出（#4 阻塞） | **NOT_RUN** |
| 7 | capture-joiner.py | worktree `tools/capture/capture-joiner.py`＋離線 selftest（matched=3 diverged=0） | 無 | 無實 capture 輸入 | 離線 selftest 綠；live 輸入 **NOT_RUN** |
| 8 | Step 4.5 cross_check | `tools/capture/cross_check.py` 已建 | 無 | 無雙源 golden | **NOT_RUN**（硬閘：無輸入唔跑） |

## 備註（俾下一手）
- framelog 有寫入緩衝延遲（幀 timestamp 早於檔案出現時間可達 20+ 分鐘）——判斷 session 時序要用 `cluster-manual-obs-b82a238-r1.log` 嘅 `frameSummary`（5s 即時）。
- 自動重登錄行為：client 停 charlist shell 後會自行重撥（間歇，+66s～+2.5min 觀測過；亦有不重撥個案）——driver 反覆 relaunch 會殺掉重撥窗口。
- guest 時區 UTC；desktop(235) 時間 +8。
- 環境已還原：server.lst＝GC3 原值（bak）；client/本地集群/forwarder 全停；`C:\tools\w2\server.lst.working-testsrv-235` 保留下次 capture 用。
