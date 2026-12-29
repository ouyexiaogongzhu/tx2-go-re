# fix-log 2026-12-26 n1-rowsaffected（7 個直連 globalDB.Exec 丟 Result，0 列 UPDATE 假成功）

## 邏輯
- 症狀：`store_impl.go` 7 個直連 `globalDB.Exec` 的 UPDATE save 丟棄 `sql.Result`，character 列不存在（id 失效／列被刪）時 0 列 UPDATE 回 nil，假成功。同檔 `updateCharCol`（:1806）在 D2（fix-w1）已修為 0 列 → `sql.ErrNoRows`，這 7 處漏網。
- 依據：審計 `rea-work/tx2/reports/obs-v3.2/audit-fix-w1.md:19`；`store_impl.go:1806`（正確模式）；支持 `pk-18b7bba6-ca02-44ab-a733-0a23fab14348`；CF gate `n1-save-zero-rows count=1 opposing=false`。
- 行號勘誤：審計寫 `SaveCharacterRevive :1983`，實際 `:1947` 是 `SaveCharacterRevive`、`:1983` 是 `UpdateCharacterBirthplacePos`（審計行號漂移、且誤把兩行歸給 Quests）。兩處同 defect class，一併修復。
- 修法：新增助函数 `execCharUpdate(query, args...)`（= `updateCharCol` 的零列規則：err 回傳；RowsAffected 可用且 ==0 → `sql.ErrNoRows`；driver 無列數 → pass-through nil）。7 個呼叫點改走它：`SaveCharacterAttrib`、`SaveCharacterDeath`、`SaveCharacterVitals`、`SaveCharacterPosition`、`SaveCharacterQuests`、`SaveCharacterRevive`、`UpdateCharacterBirthplacePos`。SQL 文本、欄位序、參數序、`updateCharCol` 對外行為、SELECT 全不動。
- 測試：`store_n1_zero_row_test.go::TestSaveCharacterZeroRowsIsError`（7 方法不存在 id → `errors.Is(err, sql.ErrNoRows)`；存在 id → nil）。修前紅（7 個 `got nil (fake success)`）、修後綠。
- 未做：不改 protocol.json／golden；不動 `updateCharCol` 本體（保留 D2 原貌）；`saveQuestsNow` 對新浮出的 `sql.ErrNoRows` 只 log 不中斷（既有行為，非本次範圍）。

## 數據
- 分支 `fix/n1-rowsaffected`，base `30b456d`，新 worktree `~/rea-work/tx2-go-re-wt-n1`；未 push／未 merge／未重建 cluster。
- `go build ./...` OK；`go test ./internal/store/... ./internal/server/... -count=1`：store `ok`；server 唯一 FAIL 為 `TestCheckBoatsLoopBodyGolden`，經 stash 法在乾淨 `30b456d` 重跑同樣 FAIL → 基線既有紅，與本修無關。
- `tools/golden_registry_gate.py` EXIT=0（SKIP frames.json untracked，worktree 無 capture 資料）。
- 行為影響面：SQL 與參數逐字未動，資料寫入結果不變；唯一差別是 0 列假成功從「靜默 nil」變「回 `sql.ErrNoRows`」——server 端 `saveQuestsNow`／`saveSkills` 等既有呼叫點本來就 log error 後繼續，流程不受影響（全套件 server 測試佐證）。
