# fix-log｜OBS-L4 Session 黑盒（obs/l4-blackbox @931351d）

MAP task task-828b8761-7875-49b5-a056-4114b9ed8200。基線 integration/w3-20261224 HEAD=931351d。
日期 2026-12-26。範圍依 reports/obs-v3.2/PLAN.md OBS-L4 段與 obs-v2-288744b/design.md（三.6：有界佇列、
丟棄計數、序號缺口、禁止輸出 raw hex／帳號／密鑰；關閉旁路即可回退）。遵守 ponytail：最小 diff。

## 需求 → 實作

| 需求 | 實作 | 位置 |
|---|---|---|
| 1. 有界環形緩衝（每 session 上限、滿了覆寫最舊＋計數；全域上限、超過拒收＋計數） | 每 session 環 `TW2_BLACKBOX_SESSION_CAP`（默認 256）；覆寫計 `overwritten`（環級 drops 記在快照 header）。全域 `TW2_BLACKBOX_TOTAL_CAP`（默認 512）：只擋會成長的寫入，計 `rejected`；覆寫＝替換不超過上限，熱 session 全域滿時仍能留近期事實 | internal/blackbox/blackbox.go（Record） |
| 2. 錄事實摘要（op/dir/len/key-present/anomaly flags）、非全量 raw、不錄密碼/token/key 原值、與 L1 關聯欄位相容 | Event{ts_ms, seq, op, dir, len, key_present, flags, note, request_id, action_id, trace_id}；seq 每 session 單調（缺口可查）；L1 本票不實作，關聯欄位先留契約位 | 同上（Event） |
| 3. 異常快照：異常事件時匯出該 session 環成檔；env 路徑；檔名含 session_id/時間/序號；寫入失敗 log 不 panic | `Snapshot(sessID, reason)`：鎖內只複製，序列化與 I/O 在鎖外（PLAN：避免鎖內 I/O）；`TW2_BLACKBOX_DIR`（默認 run/blackbox）；檔名 `bb-<session>-<UTC>-<序號>.jsonl`；失敗計 `export_fail`、回 error 由呼叫端 slog | blackbox.go（Snapshot）＋各 hook 呼叫端 |
| 4. 按 session 匯出/清除 API、session 結束釋放（避免 leak）、計數可讀 | `Export`／`Release`／`GetStats`；Release 由 hook 端與測試呼叫；另加閒置回收（idleTTL=10min，與 session.TTL 對齊）——session 端釋放點 server_core.go:609 本票禁改，以錄入時 sweep 補 leak | blackbox.go |
| 5. 遮罩：寫入前遮罩已知敏感欄位 | `mask()`：pwd/password/token/key/skey/session_key/digest/secret/account/acct/actcode 的 key=value 與 JSON 形，＋≥8 位 hex run（digest／會話 key 原值）→ `***`；wire-gate 違規摘要刻意不帶 Violation.HexPrefix（幀前 8 bytes 含 channel key） | blackbox.go（mask）；protocol/blackbox_hook.go |

### 異常 hook 點（實際落地）

| 異常類型 | 位置 | 說明 |
|---|---|---|
| wire gate 丢幀 | internal/protocol/wiregate.go:500-511（套件級 CheckOutbound，語意不變）＋ blackbox_hook.go | 事件歸 `_wiregate`（GlobalSession）環；enforce 真丟幀才出快照。session 關聯在此層不可得——呼叫點 server_core.go:453 本票禁改，列為風險 |
| 規則違規 | server_login.go:156（actcode gate 拒絕）；server_gameplay.go:1492（soul locked）、:1500（equip gate）、:1509（qiXing gate）、:1519（skill gate） | bbRecordAnomaly：記事件＋匯出該 session 快照；匯出失敗只 slog 不 panic |
| 解析失敗 | 未掛 | 唯一 datagram 解析 choke 點 handleDatagram 在 server_core.go（禁改）；API 已備，L1 合入後於該處 +1 行可接 |
| panic recover | 未掛 | 本版無 production recover() 點（唯一 recover 在生成測試檔 itemdata--EquipPool.func2.go）；`Snapshot` 即接點，未來 recover handler 一行可接 |

## 檔案與行數

新增 5 檔 691 行：blackbox/blackbox.go(306)、blackbox/blackbox_test.go(232)、protocol/blackbox_hook.go(51)、
protocol/blackbox_hook_test.go(65)、server/blackbox_hooks.go(37)。
修改 3 檔 +14/-1：wiregate.go(+10/-1)、server_gameplay.go(+4)、server_login.go(+1)。
server_core.go、src/internal/logg/、framelog 寫入點：未動。3 個既有檔基線本就非 gofmt 整齊，維持原狀不重排。

## 實跑測試（235 wt-obs-l4，go ~/go/bin，TMPDIR=/home/vincent/tmp-go）

- `go build ./...` → 通過（BUILD-RC=0）。
- `go test ./internal/blackbox/ -count=1 -v` → 7/7 PASS（環滿覆寫與計數、全域上限拒收、快照存在＋內容遮罩
  （alice/密碼/token/digest/skey/8hex 全不出現在檔內）、釋放後零殘留可回收、env 關時零成本（不建目錄）、
  閒置回收、並發 8 goroutine×25＋並行 Snapshot）。
- `go test ./internal/blackbox/ -count=1 -race` → ok（1.083s）。
- `go test ./internal/protocol/ -count=1 -run TestBBWireViolationHook -v` → PASS（observe 入環不出檔＋note 無
  幀 hex；enforce 出 `bb-_wiregate-*.jsonl`）。
- `go test ./internal/server/... ./internal/logg/... -count=1` → server 僅 1 FAIL：
  `TestCheckBoatsLoopBodyGolden`（empty_npcs: insertion-sort branch = false, want true）；已用 `git stash`
  在裸 931351d 重跑同一測試確認同樣紅 → 基線既有紅，與本票無關。logg 無測試檔。

## env 開關與回退

- 關閉（默認）：`TW2_BLACKBOX` 未設 → Enabled()=false；Record/Export/Release 立即返回、Snapshot 回 ErrDisabled、
  不建目錄；hook 首行即檢查 → 零寫入零 I/O。回退＝關 env 或 revert 此分支（無 schema／行為變更：
  wiregate CheckOutbound 回傳值與基線逐位相同）。
- 開啟：`TW2_BLACKBOX=1`；大小 `TW2_BLACKBOX_SESSION_CAP`/`TW2_BLACKBOX_TOTAL_CAP`；路徑 `TW2_BLACKBOX_DIR`。
  不新增配置文件。

## 風險與 L1 可能衝突點

1. **wire-gate 事件無 session 歸屬**（歸 `_wiregate` 環）：要關聯需在 server_core.go rawSend（:453 gate 檢查、
   :609 dropSessionLocked 釋放點）+1 行——該檔屬 L1 禁改；L1 合入後接兩行即可升級為 per-session。
2. **解析失敗／panic recover 兩類 hook 未落地**（見上表）：API 已備，接點在禁改檔。
3. server_login.go:156 與 server_gameplay.go 四處 hook 均為 +1 行呼叫、不在日誌/framelog 寫入點；L1 若改動
   同檔同行區域，merge 時以本分支這 5 行為準人工對齊即可，無邏輯衝突。
4. blackbox 為 stdlib-only 新包，不 import logg/session/server → 與 L1 的 internal/logg 改動零交集。
5. 快照為同步 I/O，只在異常（罕見）路徑觸發；enforce 模式下持續違規會持續出檔（有全域序號，磁碟量與違規數
   線性）——若需限量另開票。
6. mask 的 ≥8 hex run 會把 note 內 8 位 hex（如 request id 的 hex 展示）一併遮掉：寧可過遮不漏 key。

## 回滾

`git revert <commit>` 或 worktree 直接棄用；無資料遷移、無配置文件、無 live cluster 動作（本票未 push／merge／
rebuild／restart）。
