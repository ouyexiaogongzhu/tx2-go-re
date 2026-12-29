# fix-log-20261227-a6-seq — H3 順序修正：C3 select 的 0x82 characterDetail 前置到 immediate 0005 之前

日期：2026-12-27｜GLM（TEAM-A2.1）｜worktree `tx2-go-re-wt-a6seq`，branch `fix/a6-seq`，base `30f87b4`
CF gate: a6seq count=0 opposing=false｜上游：`tx2/reports/obs-v3.2/crash491533c-analysis.md`（H3 成立且收窄到順序）

## 根因

live（framelog-obs-30f87b4 / cluster-manual log:10265-10283）：C3(11.068) → **0005 resetEntities(11.073，
B9 immediate RESET，onSelectCharWrapped select 入口路徑 `server_login.go:4313`)** → 0x82(11.079,
`selectCharacterImpl` 內 `server_login.go:2439`)。golden（frames.json #1218 / #1305-1313）0x82 先行、
0005 在後 1.1s。客戶端在 0005 RESET 時消耗/關閉 pending bind record → 0x82 到達時 `[0x21]≠1` →
bind 跳過 → 第一個 own-avatar CM（0xa6 npc dialog）AV@0x491533。
既有 `TestC3SelectEmits82DetailRowBeforeEntry` 以 `n>=4` 判 0005，蓋不住 3B immediate RESET（[00][05][00]），故此順序缺陷漏網。

## 變更（ponytail 最小 diff）

1. `src/internal/session/types.go`：新增 `C3DetailRowSent bool`（沿 `ColdEntryResetSent` 既有 consume-once 慣例）。
2. `src/internal/server/server_login.go` onSelectCharWrapped cold path（~4313）：在
   `sendClientInterfaceFixed(0x05)` 之前送出 `mercFrame(0x82, charlistDetailRowFinal(found,…))` 並置
   `sess.C3DetailRowSent = true`。
3. `src/internal/server/server_login.go` selectCharacterImpl（~2439）：0x82 發送改為 consume-once——
   flag 為真則跳過（不雙送），否則照舊發送（create / account-login 路徑不變）。

wire 順序（cold C3）：0x82 → 0005 immediate RESET → aoiEnter 同步幀 → paced bundle（不變，bundle 內 0005 由 B9 跳過）。

## 測試

- 新增 `src/internal/server/a6_seq_test.go` `TestC3SelectEmits82Before0005`：斷言 0x82（eid=1 行）幀序
  index < 第一個 0005 index，且 0x82 恰 1 次（防雙送）。**base 30f87b4 紅**（0x82 frame #2 > 0005 frame #1，
  實跑重現 live 順序），修後綠。
- 既有 `TestC3SelectEmits82DetailRowBeforeEntry`：綠（無回歸）。
- `go build ./...`：OK。
- `go test ./internal/server -count=1`：僅既存紅 `TestCheckBoatsLoopBodyGolden`（已於未動 base 主工作樹
  重跑確認同樣紅，與本變更無關）。

## 風險／未定訖

- **順序修正未經 VM 重放確認**：crash491533c-analysis §2 列的兩個未定分支未排除——① 0005 是否真使
  record 失效；② 本 0x82 為 3 秒前 charlist 行 n=9 的逐位元組 dup，客戶端可能去重拒收。若 VM 重放仍崩，
  依報告 §3 用 0x48eb90/0x49c780 斷點定讞。
- create / account-login 路徑的 0x82 行為不變（flag 僅在 C3 cold select 置位並立即被 impl 消耗）。

## 回滾

`git revert` 本 commit（單 commit，3 檔：types.go、server_login.go、a6_seq_test.go）；無 protocol.json／
golden／其他 worktree 異動。
