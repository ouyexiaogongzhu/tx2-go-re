# fix-log 2026-12-26 replay-pacer（defect(a) pacer 無死線終止 結案＋defect(b) ch=0 golden key verdict）

CF gate: tx2-replay-pacer count=1 opposing=false（支持 pk-4412d070-8426-4bd8-b44e-1abdf06db418；矛盾/證偽：無，無前例）
worktree `tx2-go-re-wt-pacer`，branch `fix/replay-pacer`，基線 `510031e`。

## 邏輯

### defect(b) ch=0 逐字重放帶 golden key —— verdict：不存在（測試鎖定）
- 測試 `TestGolden1222EntryReplayNoSessionKey`（WIP 未提交測試，直接跑）：
  - 對 `data/statics/golden1222-entry.json` 全 729 幀掃 `ba853d8a`／`8a3d85ba`（任一位元組序）→ 0 幀命中；
  - ch=0 幀掃 `9c01` envelope 前綴 → 0 幀命中。
- 首跑即 PASS（無需修產品碼）：資產乾淨，ch=0 裸幀逐字重放不帶外會 key。
- 發送路徑覆核：ch=1 由 `server_login.go:2682-2691` 以當前 `chKey`/`nextSeq()`/`b8echo` 重建 envelope；ch=0 由 `server_login.go:2692-2694` `emitFn→rawSend` 逐字送 raw，不加 envelope。verdict 以測試鎖住（regression guard）。

### defect(a) 重放 pacer/emit 無死線終止 —— verdict：真實（teardown 後續送；非永久等待）
- 「goroutine 永久等待」半項：**不存在**。釋放迴圈每步 `time.After(wait)` 有界，`st.at` 上限 23961ms（資產末幀），迴圈走完即退（`server_login.go:2924-2944`）；另有 `stopCh`（伺服關停）。
- 「斷線/註銷後繼續送」半項：**真實，實測重現**。生產 teardown 鏈 `onDisconnect` 蓋 `C0LogoutAt`（`server_core.go:651-663`）→ `c0LogoutTick` 過寬限（`TW2_C0_LOGOUT_MS` 預設 1200，`server_gameplay.go:935-988`）→ `freeEntry`＝aoiLeave+worldDelete+gridDrop（`server_core.go:1844-1851`）。此鏈**只從 world map 刪除，全程不 nil `e.Sess`**（全 src 樹 grep 無 `Sess = nil`），因此：
  - 迴圈外提升的 `ee` 三項 guard `ee/ee.Sess/ee.SpaceID`（`server_login.go:2933`）結構上永不觸發（註解宣稱「cleaned-up entry nils Sess」與實作不符）；
  - `sessDead` 預設 30s（`TW2_DEAD_CLIENT_SEC`，`server_core.go:635-649`）大於重放窗尾 23961ms ≈ 24s，paced 迴圈壽命內同樣擋不住；
  - 對照：維護 ticker goroutine（`server_login.go:2966-2980`／`3001-3015`）每拍重取 `entryOfSession`，teardown 後返回 nil 而正確停止——只有 paced 迴圈因 round-8 的 `ee` 提升（:2919-2926）失去這道信號。
- 修法（最小，ponytail）：`server_login.go:2936` guard 加一項 `|| s.worldGet(ee.Key) != ee`——每步以 world map 身分複檢驗活（同 `c0LogoutTick:980` 的 `worldGet+pointer identity` 模式；O(1) RLock 查找，`server_core.go:537-542`，不回退 round-8 每步全掃）；並更正 :2919-2926 失實註解。維護 ticker 既有機制正確，不動。
- 紅綠測試 `TestEntryReplayPacerStopsOnTeardown`（golden1222_entry_head9_test.go 附加，走生產 teardown 鏈）：
  - **RED（修前）**：`entry teardown(+1246ms) 後 paced 仍續送 @+2005ms hex=9c01 78563412 3302…`（0x33 selfPos 幀在 freeEntry 之後到達）；
  - **GREEN（修後）**：teardown 後（80ms 排程容差）0 幀。
- 未做（YAGNI）：`ee.Sess` 的 nil-ing 機制（改動面大、已有 world 身分複檢覆蓋）；維護 ticker 改動（現行 guard 已正確）；`sessDead` 閾值調整（黃金實測上行靜默 4.14s，30s 對 ticker 段合理）。

## 數據
- 修改檔：`src/internal/server/server_login.go`（guard +1 條件、註解更正）、`src/internal/server/golden1222_entry_head9_test.go`（WIP 測試＋新增 `TestEntryReplayPacerStopsOnTeardown`，+31 行）。
- 定向測試：`go test ./internal/server/ -run "TestEntryReplayPacerStopsOnTeardown|TestGolden1222EntryReplayNoSessionKey|TestGolden1222EntryReplayHead9Asset" -count=1 -v` → 3/3 PASS。
- `go build ./...` → exit 0。全套 `go test ./internal/server/... -count=1` → 35.8s，唯一 FAIL `TestCheckBoatsLoopBodyGolden`（`empty_npcs: insertion-sort branch = false, want true`）——stash 回乾淨基線 `510031e` 重跑同樣 FAIL，確認**既有紅**（與前票 `fix-log-20261226-uplink-c5.md` 記錄一致），stash pop 已還原。
- commit：code+tests 見 `fix/replay-pacer` 首個新 commit（git log），本 log 為第二 commit；**未 push、未 merge、未重建/重啟**（依派工禁令）。
- 回滾：`git revert <code-commit>`（或 `git reset --hard 510031e` 於未 push 前提下）；單檔回滾 `git checkout 510031e -- src/internal/server/server_login.go`。
- 環境註記：ssh 非登入 shell 內 `export PATH=<go paths> TMPDIR=…` 會蓋掉整個 PATH（grep/tail 127），須寫成 `PATH=<go paths>:$PATH`；TMPDIR 沿用 `/home/vincent/tmp-go`。
