# fix-log 2026-12-27 obs-l5-spans（L5 補埋點：tw2map 業務路徑＋tw2dbmgr 查詢入口；跨服務同 trace 判定＝不改線路）

票面：L5 補埋點（MAP task）。基線 integration/w3-20261224 HEAD=f6c2caa，worktree `tx2-go-re-wt-obsl5`，branch `fix/l5spans`。範圍：在 gate/map 共用的 IE dispatch 與 dbmgr 的 remotedb 查詢入口加 span；並依票面要求實際核對內部 Go↔Go RPC 幀有無 metadata/header 槽位可傳 traceparent。**結論：兩條內部線路（cluster envelope、remotedb 幀）皆為 ORIG decompile/recovered 對齊的固定欄位格式，無可擴展槽位；擴欄即動 golden 對齊的二進位佈局 → 依票面不改線路，全部新 span 皆 root**（詳「跨服務判定」）。不 push、不重啟現行 cluster、客戶端 UDP 協議零改動。

CF gate: obsl5spans count=0 opposing=false（MCP `project-knowledge-search`；支持 pk-546847cc-c71d-4c80-8395-2a15bef73f8b；矛盾/證偽無）

## 邏輯

- **`game.ie_op`**（`internal/server/server_login.go:1076`，`dispatchIE` 頭）：gate/map 共用的每-IE 業務分派點各建一個 root span。屬性：`tx2.ie`（IE id）、`tx2.eid`（`eidOfBody` 取 body 首 u32，負值不加）——只有線路 id，無名稱/帳號/封包原文。採樣沿用既有 parent-based＋ratio（default 0.1）；未採樣 span 在 SDK 層即 non-recording，高頻移動 IE（0x02/0x03/0x0A/0x0B）不會灌爆佇列。
- **`db.query`/`db.exec`**（`internal/remotedb/wire.go:538-548`，`exec` 頭）：tw2dbmgr 的 RPC/查詢入口——每個 remotedb stmt 幀經 `handleFrame` 唯一落到 `exec`；按既有 write 路由（INSERT/UPDATE/DELETE/REPLACE → db.exec，否則 db.query，重用緊鄰的既有 `upperQ`/`isWrite` 判定，零行為碼搬動）。屬性：`tx2.table`（`tableOf`，wire.go:336，取 FROM/INTO/UPDATE 後首個識別字，小寫回報）、`tx2.rows`（查詢回傳列數）；SQL 語句與 bind args 不出進程。錯誤路徑（exec_fail/cols_fail/scan_fail）標 `codes.Error` status。
- **零副作用驗證**：兩處新呼叫點都走既有 `obstrace.StartSpan`——`TW2_OTEL_ENDPOINT` 未設時 lazy init 直接返回 no-op tracer，exporter factory 不被構造。測試 `TestDispatchIENoopWithoutEndpoint`、`TestExecNoopWithoutEndpoint` 逐點斷言（freeze 約束保持）。
- **既有 span 不打擾**：`session.enter_world`、`game.stall_op` 維持自 `context.Background()` 起根，不改 ctx 參數——新 `game.ie_op` 不成為它們的 parent。`TestDispatchIEDoesNotReparentEnterWorld` 以 0xC3 select 同觸發兩 span 並斷言雙雙 root。
- **跨服務判定（票面第 2 點）＝不改線路，證據逐列**：
  1. cluster envelope：`Parse` 只拆 `Type u8 + body`（`internal/cluster/impl.go:396`）；各訊息 Encode/As 皆 decompile-verified 固定欄位（例 `SessionMigrate.Encode` impl.go:815-834，尾欄 HellSlot u32，無保留位）；`internal/cluster/audit_c5_test.go:4` 明文「釘住 ORIG decompile 幀語義（0x579720 Parse / 0x578840 ReadFrame）」。加欄即改被釘死的佈局。
  2. remotedb 幀：`u32 len + [tag][固定 body]`（`internal/remotedb/wire.go:3-20` header 註解「recovered round-2 wire」）；`handleFrame` 對未知 tag 走 Sprintf error 幀（wire.go:469-488），無擴展路徑；stmt body＝query+args，逐位元 recovered。
  3. gate→map 今日**沒有**活的 Go↔Go 業務 RPC：`AdoptMigratedSession`（`server_core.go:771`）全樹零生產呼叫者，cluster Node 的 SessionMigrate/ChatFwd 等業務發送端未接線；客戶端→map 是直連 UDP（golden 對齊，禁碰）。
  4. 因此 traceparent 無槽可搭；在 recovered 佈局上「挖槽」＝碰 golden 對齊幀，違反票面紅線。`InjectW3C`/`ExtractW3C`（`obstrace.go:222/231`）保持可用未接線，待日後授權的 header 槽位出現（新版內部協議或新增訊息型別經獨立批准）再接。

## 數據

- diff：2 個 tracked 檔修改＋3 個新檔。`server_login.go` +10（dispatchIE span）；`wire.go` +40（imports 4、span 15、status 4、tx2.rows 1、tableOf 16... 實際 +40/−0 內含）；新檔 `internal/obstrace/exporttest.go`（12 行，導出版 exporterFactory seam，供跨包測試注入 mem exporter，生產零呼叫）、`internal/server/obs_l5_spans_test.go`、`internal/remotedb/obspans_test.go`。golden/、protocol.json、客戶端路徑零改動。
- 測試（實跑，235 worktree `tx2-go-re-wt-obsl5/src`，go1.25.11）：
  - `go build ./...` → OK。
  - `go test ./internal/obstrace/ ./internal/remotedb/ -count=1` → `ok` ×2（obstrace 既有 10 測＋remotedb 既有 round-trip 全過；remotedb 新增 TestExecSpanNamesAndTable／TestExecSpanErrorStatus／TestExecNoopWithoutEndpoint／TestTableOf）。
  - `go test ./internal/server/ -run 'TestDispatchIE|TestD20|TestWriteFrame' -count=1 -v` → 新 3 測（TestDispatchIESpanCaptured／TestDispatchIEDoesNotReparentEnterWorld／TestDispatchIENoopWithoutEndpoint）＋D20 dispatch 鍵位回歸 7 測全 PASS。
  - `go test ./internal/server/ -count=1`（全包回歸）→ 唯一 FAIL `TestCheckBoatsLoopBodyGolden`（empty_npcs insertion-sort branch）＝**基線既有紅**：在未改動的主 worktree（HEAD=f6c2caa2801b，src 樹乾淨）跑同一測試同訊息 FAIL；且 fix-log-20261226-obs-l5 已記載該紅自 931351d 起存在（「基線紅可擺」）。與本票無關，本票零新增失敗。
- 端到端寫 Jaeger 未做（與 L5 前票同門檻）：啟用路徑導出行為由 mem exporter 測試覆蓋；跨服務同 trace 因線路無槽位而不可能，Jaeger 上新 span 呈獨立 root trace。

## 影響與風險

1. `game.ie_op` 每-IE 一個 root：採樣 0.1 下高頻移動 IE 約 90% 於建立即棄（non-recording），其餘走既有有界佇列＋丟棄計數；佇列滿的行為與 L5 前票設計一致（`Dropped()` 可觀測）。
2. `tx2.table` 是字串前綴掃描的近似值（子查詢/奇形 SQL 回 ""），僅屬性糖，不參與行為；表名本身進了無認證 Jaeger（freeze R1 原樣，未擴大——值層面與既有 stall op/`tx2.op` 同一暴露面）。
3. remotedb `exec` 的 db.exec/db.query 命名按首判 write 形狀；query 失敗回退 Exec 的邊角案例 span 名仍是 db.query（status error 可辨）。
4. 跨服務關聯仍是缺口（風險⑦維持）：要出 gate→map→dbmgr 同一 trace，需獨立授權人批准內部協議擴欄（新訊息型別或 header 槽），屆時接 `InjectW3C`/`ExtractW3C` 即可，本票已備妥測試 seam。

## 回滾

`cd /home/vincent/rea-work/tx2-go-re-wt-obsl5 && git revert <commit>`（或 `git reset --hard f6c2caa`，branch 未 push）；worktree 可整棵刪除：`cd ~/rea-work/tx2-go-re && git worktree remove ../tx2-go-re-wt-obsl5`。無基礎設施改動。
