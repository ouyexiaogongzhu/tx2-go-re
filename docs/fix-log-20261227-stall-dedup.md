# fix-log：stall 購入去重改為確定性（只看 att）— stallflake 票

- 分支：`fix/stall-dedup`（worktree `tx2-go-re-wt-stallflake`，基線 `dafe828`）
- 日期：2026-12-27；執行：GLM（TEAM-A2.1）；狀態：自測完成，待 REVIEW

## Why（根因）

`internal/server/server_stall.go` 0x84 購入去重原條件：

```go
if att == e.lastBuyAtt && now.Sub(e.lastBuyAt) < stallDupWindow // 1s
```

att 相等之外還要求落在 1 秒 wall-clock 窗內。高 IO／慢機下同 att 重送間隔
≥1s 即繞過去重 → 重扣（flake 症狀：`TestStallSellDuplicateResendNoDoubleDebit`
偶發 FAIL cash=4760，solo 10/10 綠）。

**紅（重現）**：新增 RED scaffold 測試，首筆購入後撥 `e.lastBuyAt = now−2s`
再送同一請求 → 現碼重扣：

```
stall sell OK: char="L2DupWin" item=4001 x1 unit=120 total=120 cash=4760
server_facts_test.go:461: dedup must not depend on wall-clock window: cash=4760 want 4880
--- FAIL: TestStallSellDedupAcrossWindow (0.63s)
```

cash=4760 與 suite flake 的失敗值一致。

## 修法

去重只看 `att == e.lastBuyAtt`，完全決定性；刪除時間窗與死碼。

**inferred 誠實欄**：「相同 att 只可能是重送」是推斷機制，非 golden 正例：
Manager 依現有證據判定——每次購入都推 inventory 新格，att 內 destPos 隨之
遞增，故相同 att 只能來自重送。golden 支持側：shop-d5-uplink-verify.md 兩筆
真買 t=1039.142/1039.384 destPos 2/3 不同、att 不同、各扣 6210（0xd8 各扣＋
兩筆 0x9a 賬目）；「完全相同重送」在本 capture 無 golden 正例（NOT_RUN），
沿用既有 inferred 行為。若日後發現 ORIG 存在 destPos 相同的連續兩筆真買
（例如背包滿時格位重用），本去重會誤拒——屬已知風險，需 golden 反例才能翻案。

## 變更清單

| 檔 | 變更 |
|---|---|
| `src/internal/server/server_stall.go` | 去重條件改 `att == e.lastBuyAtt`；刪 `stallDupWindow` const、`now := time.Now()`、`lastBuyAt` 賦值；slog 去 `within %v` |
| `src/internal/server/types.go` | 刪 `lastBuyAt time.Time` 欄位；更新 `lastBuyAtt` 註解 |
| `src/internal/server/stall_shopfix_golden_test.go` | 兩處註解移除 stallDupWindow／1s 窗描述（行為斷言不變） |
| `src/internal/server/server_facts_test.go` | RED scaffold 測試用後即刪（其依賴的 `lastBuyAt` 欄位已移除；同 att 重送行為由既有 `TestStallSellDuplicateResendNoDoubleDebit`、`TestStallSellD5IdenticalResendStillDeduped` 覆蓋） |

## 邊界確認

- 不同 att（destPos 不同）連買 2 筆不誤去重：`TestStallSellD5SameKeyDifferentDestPos`（golden）綠。
- 同 att 重送 1 次不改賬：`TestStallSellDuplicateResendNoDoubleDebit`（1 debit、cash 不變）綠。
- 空/未設 `lastBuyAtt` 不誤拒：首筆購入照扣（上述測試首發均 OK；att 為非空
  attempt id，空串不可能與之相等）。
- `stallDupWindow` 已成死碼 → 已刪；`lastBuyAt` 同刪；`go vet` 乾淨。

## 驗證（同版 dafe828+fix，實跑）

```
for i in 1..5: go test ./internal/server/ -run "TestStall|TestShop|TestResInsert" -count=1
run1 exit=0 ok 7.922s / run2 exit=0 ok 7.726s / run3 exit=0 ok 5.919s
run4 exit=0 ok 6.341s / run5 exit=0 ok 6.286s
go build ./...                 → BUILD_OK
go test ./internal/protocol/ -count=1 → ok 3.404s
go vet ./internal/server/      → clean
```

紅→綠順序：先紅（scaffold 測試 FAIL cash=4760）→ 修 → 5 連跑全綠。
舊測試無 wall-clock 依賴需改（`TestStallSellDuplicateResendNoDoubleDebit`
兩次送出即斷言，新碼下本就決定性）。

## 回滾

`git revert <commit>`（單 commit）或 `git checkout dafe828 -- src/internal/server/`。
