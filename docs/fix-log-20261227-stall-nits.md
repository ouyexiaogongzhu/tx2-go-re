# fix/stall-nits（2026-12-27）

基線：1d82234（integration/w3-20261224 管理分支 HEAD）。worktree：tx2-go-re-wt-stallnits，分支 fix/stall-nits。不 push、不合入。

## 1. 註解修正（server_stall.go，stallSellToPlayer D5 去重塊）

原註解「each accepted buy lands on a fresh inventory destPos」與實碼不符：destPos 是 c2s 0x84 客戶端幀 args 欄位（destPage/destPos；len 5 取 args[4]、len 6 取 args[5]、len 8 取 args[7]），僅摺入 `factAttemptID` 作去重鍵；入格走 `stallFindSlot`（server_stall.go:702），同 item 且未疊滿時疊入既有舊格，故接受的買入不必然落在新格。改述為：att 重複僅代表同一客戶端幀重放。

## 2. 新增測試（src/internal/server/stall_nits_test.go，只加斷言，0 產品碼變更）

- `TestStallBuyFromPlayerCountZeroToOne`：賣出（0x83 → stallBuyFromPlayer）count bytes {00,00}=0 → 現碼 count=1（賣 1 件，疊量 5 餘 4，0xBB+0xD8）。
- `TestStallBuyFromPlayerArgsLenGate`：len<3 拒（payload 6<7）、len>11 拒（payload 16>15），拒收無幀、cash/背包原樣。
- `TestStallBuyFromPlayerWide5to9Actual`：寬 5..9（args len 7..11）現碼實際行為 — 寬 5 LE=0x100000001 → Go uint32 回繞 count=1（不猜改）；寬 9 邊界解 7。
- `TestStallBuyFromPlayerWidth3Form`：寬 3 形（args len 5，len-6=3）LE 解 7。

clamp 上限（count>疊量→clamp）已由既有 `TestStallBuyFromPlayerRemoveBCAndClamp`（count 5>疊量 1→clamp 1→0xBC）覆蓋，本票重跑確認，不重複造測。

## 3. 發現的 bug

無新 bug。寬 5..9 且值>2^32 時 Go uint32 回繞 vs ORIG 64-bit %rax 累進的分歧為既有已知項（server_stall.go 註解自記「auditsell nits#3」），本票測試僅固化現碼實際行為；若需對齊 ORIG 需另票，本票不動產品碼。

## 4. 驗證（235，同版 1d82234+nits）

```
PATH=/home/vincent/go/bin:$PATH TMPDIR=/home/vincent/tmp-go（src/ 下）
go build ./...                                          → BUILD_OK
go test ./internal/server/ -run "TestStall|TestSell" -count=1  → ok 16.771s
go test ./internal/protocol/ -count=1                   → ok 4.623s
新增 4 測＋clamp 既有測 -v                               → 全 PASS
```

## 回滾

`cd /home/vincent/rea-work/tx2-go-re && git worktree remove ../tx2-go-re-wt-stallnits && git branch -D fix/stall-nits`（無 push、無合入，主工作樹未動）。
