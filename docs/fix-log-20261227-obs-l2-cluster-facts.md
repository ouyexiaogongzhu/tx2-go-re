# fix-log 2026-12-27｜obs-l2 cluster facts 落盤（worktree tx2-go-re-wt-obsl2，分支 fix/l2facts，base 432eb55）

## 根因

- cluster obs-30b456d 環境設 `TW2_FACTS_FILE=run/facts-30b456d.jsonl`，但該檔不存在；只有 `facts-ent-30b456d.jsonl`（240 行，entity facts 走另一條既有機制）。
- `EnableFacts` 全 repo 只在 `src/cmd/tw2server/main.go:74` 被呼叫（實作在 `src/internal/server/server_facts.go:17`）。cluster 實際啟動的 world 服務 `tw2gate`／`tw2map`（及 `tw2e2e`）都是 `server.New(st, lg)` 之後直接 `srv.Start()`，`s.facts` 為 nil → `factCtx` 回零值、`facts.Emit` 為 no-op → 業務事實（login/enter/購買/任務等）從未落盤，檔案也從未建立。
- 對照證據：`run/cluster-manual-30b456d.log` gate frameSummary sess=52661 正常輸出，但 `run/facts-30b456d.jsonl` 缺檔。

## 修法（ponytail 最小 diff：每個 cmd 一行）

- `src/cmd/tw2gate/main.go:65` — `srv.EnableFacts(*name)`（`-name` 預設 `"gate"`）
- `src/cmd/tw2map/main.go:74` — `srv.EnableFacts(*name)`（`-name` 預設 `"map-<space>"`）
- `src/cmd/tw2e2e/main.go:186` — `srv.EnableFacts("e2e")`
- 皆置於 `server.New` 之後、`srv.Start()` 之前，與 tw2server 既有順序一致；service 名沿用各 cmd 的 `-name` 慣例。
- **obs 不動**：`obs.OpenFacts`（`src/internal/obs/facts.go:100`）已是「`TW2_FACTS_FILE` 環境變數優先、未設時預設 `run/facts-<service>.jsonl`、首次 Emit 時 lazy open `O_CREATE|O_WRONLY|O_APPEND`、每行單次 `Write`＋mutex」→ gate/map 多進程 append 同一檔為逐行原子寫，無交錯截行風險，亦無需新 env。
- `EnableFacts` 本身冪等（`s.facts != nil` 直接 return），重複呼叫不重開、不截斷 sink。

## 測試（TDD 紅→綠）

- **紅（重現根因）**：把三個 cmd 的 `EnableFacts` 行 `git stash` 後跑
  `go test ./cmd/tw2gate -run TestClusterCmdsEnableFacts -count=1`
  → FAIL，恰好點名 `tw2gate/main.go`、`tw2map/main.go`、`tw2e2e/main.go`「builds server.New but never calls EnableFacts — obs-l2 facts silent」（tw2server 本來就有，不受影響）；`git stash pop` 還原後同測試 PASS。
- **綠（指定驗證）**：`cd src && export PATH=/home/vincent/go/bin:$PATH TMPDIR=/home/vincent/tmp-go && go build ./... && go test ./internal/obs/... ./internal/server -run Facts -count=1`
  → `BUILD_OK`；`ok tx2/internal/obs`、`ok tx2/internal/obs/entrules [no tests to run]`、`ok tx2/internal/obs/rules [no tests to run]`、`ok tx2/internal/server 1.131s`；另 `go test ./cmd/tw2gate -run TestClusterCmdsEnableFacts -count=1` → `ok tx2/cmd/tw2gate 0.027s`。
- **新增測試**：
  - `TestL2EnableFactsClusterServicesWriteFacts`（`src/internal/server/server_facts_test.go`）：以 gate／map-1 服務名 `EnableFacts` 後呼叫 `stallSellToPlayer`，斷言至少一條 `purchase_requested` 業務 fact 寫進 `TW2_FACTS_FILE`（SessionID 為服務側 session tag），且重複 `EnableFacts` 後 sink 仍可追加（仿既有 `TestL2StallSellFactsDeny` 寫法）。此測試驗證 server 層契約，與 cmd wiring 無關，前後皆綠。
  - `TestClusterCmdsEnableFacts`（`src/cmd/tw2gate/wire_facts_test.go`）：wiring guard——所有 build `server.Server` 的 cmd（tw2gate/tw2map/tw2server/tw2e2e）原始碼必須含 `EnableFacts(`，防回歸。此為本 bug 的紅燈來源。

## 範圍與回滾

- 僅動指定 worktree `../tx2-go-re-wt-obsl2`（分支 `fix/l2facts`，base 432eb55）；未 push、未 merge、未重啟 cluster。
- 回滾：`git revert <本 commit>`，或 `git checkout 432eb55 -- src/cmd/tw2gate/main.go src/cmd/tw2map/main.go src/cmd/tw2e2e/main.go` 加刪除兩個測試檔新增段。
- 已知邊界：guard 測試以源碼文本檢查 wiring（非執行期）；執行期行為契約由 server 層 `TestL2EnableFactsClusterServicesWriteFacts` 覆蓋。cluster 實機（obs-30b456d）需重啟後才能看到 `run/facts-<run>.jsonl` 落盤——本次授權不含重啟，留待獨立授權人執行。
