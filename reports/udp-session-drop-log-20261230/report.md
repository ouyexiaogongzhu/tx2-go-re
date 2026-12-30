# Lane 78 udp-session-drop-log：gate UDP session 斷線 log 補盲區

- date: 2026-12-30
- base: cb749d85f3c686f20990d95c754ed6fb24911a4f（r4 候選）
- branch: proto/udp-session-drop-log
- gate: CF gate: udp-session-drop-log count=0 opposing=false（cfgate 實跑）
- TW2-RE-SWEEP: findings=81 via=contextforge kinds=address,format,key,patch,proto,struct
- 台帳: pk-81135520（73：斷線彈窗＝連線層真斷）

## 1. CORRECTION（盲區事實修正）

盲區說「T01 session 客端彈斷線但 gate log 零斷線紀錄」。**證實為搜索詞缺口，非缺 log**：

- gate 移除路徑**一直有**兩行輸出：`斷線 frameSummary sess=…`（server_core.go dropSessionLocked）
  與 `session dropped <peer>`。盲區掃的詞是 `disconnect/掉线/斷開/close`——
  「斷線」≠「斷開」、「dropped」≠「close」，全部唔中，造成零命中假象。
- **T01 session 當日確有移除發生**：sess=44764（192.168.100.183:44764）於
  08:48:23.722 被 gate 300s zombie reap（ReapIdleSessions→timeout）拆除，
  尾段連續 5s frameSummary（rx=1515 tx=2444 不變＝客端已停）佐證超時路徑正確觸發。
  /tmp/tw2cluster-r4.log:107037-107038。
- 殘餘盲區（本 lane 補的）：舊兩行無 `reason`／`idle_s`／`char` 欄位，
  監控無法按原因歸類、無法對回角色。輸出格式問題（非 log level 過濾），記 CORRECTION。

## 2. Session 生命週期定位（檔:行，base cb749d8）

| 階段 | 位置 | 內容 |
|---|---|---|
| 建立 | src/internal/server/server_core.go:363-380 | handleDatagram 首包建 session；log `建立會話 tag=… peer=… loginKey=…`（:379） |
| 活躍 | src/internal/server/server_core.go:382 | 每 rx 包 `sess.LastSeen = time.Now()`（handleDatagram choke） |
| 移除 | 6 個調用點，全收斂到 `dropSessionLocked`（server_core.go:703） | 見下表 |

移除調用點 → reason 歸類：

| 調用點 | 檔:行 | reason |
|---|---|---|
| ReapIdleSessions（300s gate reap／900s sweep） | server_core.go:764 | timeout |
| kickCharsLocked（GM 全踢） | server_core.go:935 | closed |
| GM ban 踢在線 | server_gm2.go:135 | closed |
| 同帳重登清舊 entry | server_login.go:1928 | closed |
| 客端 0xc4 斷線 notice（ORIG onDisconnect 0x96a3a0） | server_parity3.go:44 | closed |
| releaseSessionStateLocked 包裝（帳戶層釋放，僅測試調用） | server_core.go:891 | closed |

無 error 路徑（UDP 無 conn error 移除點），reason 集合＝{timeout, closed}。

## 3. 補咗邊啲 log 行

dropSessionLocked 內加一行 INFO（server_core.go:730 附近，現有兩行**保留不動**）：

```
session-drop conn=<key> char=<Selected> reason=<timeout|closed> idle_s=<N>
```

- conn＝session 表 key（peer addr，與舊 `session dropped` 同 id）
- char＝sess.Selected（未選角為空串）
- idle_s＝now−LastSeen 整秒（LastSeen 零值為 0，與 reap 零值守則一致）
- 唔加依賴、唔改行為語義、唔掂 protocol.json；簽名 `dropSessionLocked(key, reason string)` 一處收斂。

## 4. 測試（RED→GREEN）

- RED（patch 前）：`TestSessionDropLogTimeoutReap` FAIL——log 只有
  `斷線 frameSummary sess=44764 …`，無 `session-drop` 行。
- GREEN：兩測試 PASS——
  - `TestSessionDropLogTimeoutReap`：ReapIdleSessions 300s 拆 stale session，
    斷言 `session-drop conn=192.168.100.183:44764 char=T01 reason=timeout idle_s=`
  - `TestSessionDropLogClosedReason`：直接 dropSessionLocked(tag,"closed")，
    斷言 `… reason=closed idle_s=` ＋ 表已刪
- 回歸：`go test ./internal/... -count=1` 19 packages ok、0 FAIL。
- gofmt：本 lane 改動行乾淨；server_gm2.go／server_login.go 的 gofmt 提示為
  base 既有（wt-r4 同樣 flagged），唔屬本 diff。
- go vet ./internal/server/ clean。

## 5. 部署候選說明（唔部署，僅合併順序建議）

- 本 diff 只加一行 log＋6 個調用點傳 reason 字串，零行為風險，可與
  76/77/75 任一順序合併；建議排在 observability 族（75/76/77）之後最後合併，
  令 r4 候選一次 build 帶齊監控面。衝突面預期：dropSessionLocked 簽名變更
  只觸 server_core.go:703-735 一段，與 76/77/75 若同時改 server_core.go
  需 rebase 時留意該函數。
- 部署後驗證方法：tail /tmp/tw2cluster-r4.log `grep session-drop`，
  T01 型斷線應出現 `reason=timeout idle_s≈300`（gate reap 常數 300s）。

## NOT_RUN

- 唔 push、唔部署、唔掂在線 r4 服務（cb749d8 在線運行中）
- 唔寫 CF/MCP（契約禁止本 lane 寫）
- error reason 路徑：源碼無此移除路徑，冇補（如實報）

## 檔案

- src/internal/server/server_core.go（dropSessionLocked 簽名＋log 行；2 調用點＋包裝）
- src/internal/server/server_gm2.go、server_login.go、server_parity3.go（各 1 調用點）
- src/internal/server/udp_session_drop_log_test.go（新，2 測試）
