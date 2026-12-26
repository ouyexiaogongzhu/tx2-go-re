# fix-log 2026-12-26 — OBS-L2 業事實事件＋獨立規則器（task-1bc6bf89-3cf1-43b0-a5e5-8c1cbcf47529）

分支 `obs/l2-facts`（worktree `~/rea-work/tx2-go-re-wt-obs-l2`）。
基線 `1292f89`（integration/w3-20261224），已 merge 主線 `255f24c`（OBS-L5 obstrace，span 保留、obstrace 檔未動）。
本票只加觀測（埋點＋規則器），不改業務行為；發現的缺陷只記錄，另開票。

## 邏輯
- `internal/obs/facts.go`：`Facts` 事件寫出器。JSON 行、穩定鍵序（struct 順序＝JSON 鍵序）。
  路徑 `TW2_FACTS_FILE` 優先，否則 `run/facts-<service>.jsonl`；懶開檔（無事件不產檔）；寫出失敗吞掉（best-effort，不影響業務）。
  `rows` 是 `*int64`：null＝未知，未知絕不記成 0。
- 關聯鍵全用 L1 `obs.Tracker`：`session_id`=Tag、`session_epoch`=`BeginSession`（`server_core.go` 兩處 session 建立點各發一次，存 `session.Session.ObsEpoch`）、`character_ref`=`CharRef`（sha256 前 6 bytes，非原名）、`action_id`=`act-<seq>`、`attempt_id`=fnv32a(sess|item|page|pos|count)（重送同一 frame 同 attempt；不同 count/slot 視為新 attempt＝合法重購）。
- 埋點邊界（皆 append-only，不改分支）：
  - `server_stall.go` `stallSellToPlayer`：purchase_requested → purchase_decision(accept|deny+reason+price) → currency_debited(before/after/delta) → inventory_granted(before/after/slot) → response_sent(result_code+frame_ops)。無貨 deny=no_item；餘額不足 deny=insufficient_cash（快照 cash/inv 不變）。
  - `server_gameplay.go` `persistRoleData`：合理跳過→persist_attempted(reason=roleSaveSkipReason)；Store==nil→store_unavailable（帶 covered 快照，不 drain）；正常→persist_attempted(save-N, revision, covered_action_ids)＋每表 persist_result(target, ok, err, rows=null)。
  - `server_gameplay.go` `tradeExecuteSwap`：每側一個 trade_swap(side/ref/delta_cash/items/trade_id)，之後各側 persist round。
  - `server_dialog.go` `shopBuy`：decision(reason=legacy_shopbuy_direct_grant)＋inventory_granted（現況免扣價，只記不改）。
  - `cmd/tw2server/main.go`：`srv.EnableFacts(*name)`（僅 monolith 開；測試不開，不產 run/ 檔）。
- `internal/obs/rules`：純函式 `Check/CheckAll([]obs.Fact) → map[rule]Result{Verdict,Seqs,Detail}`。Verdict∈{PASS,FAIL,UNKNOWN,NOT_RUN}；缺必要證據→UNKNOWN、零樣本→NOT_RUN，不建通用規則引擎（PLAN 明文禁止）。
  R-PUR-01 拒絕不變／02 部分保存藏成功回包後／03 零列假成功／04 無 Store 冒充成功／05 金額溢出或 delta≠-total／06 同 attempt 重複扣款／07 扣款無發物或順序顛倒／08 交易單邊落庫。

## 數據（實跑）
- 先紅後綠：rules 以 stub（全 NOT_RUN）跑紅（`--- FAIL` ×2 組），換實作後轉綠。
- `go build ./...` exit 0（merge 前後各一次；merge 後 go.mod 已升 `go 1.26.0`）。
- `go test ./internal/obs/... -count=1`：`ok tx2/internal/obs`、`ok tx2/internal/obs/rules`。
- `go test ./internal/server/ -count=1`：僅基線既有紅 `TestCheckBoatsLoopBodyGolden`（ticket 預授權），L2 新增 5 測全 PASS：
  TestL2StallSellFactsAccept（含 golden 現金流 5000→4880 斷言）、TestL2StallSellFactsDeny、TestL2PersistFacts、TestL2NilStoreFacts、TestL2TradeSwapFacts。
- rules 表驅動五組：正控（8/8 PASS）／拒控（01 PASS 其餘 NOT_RUN）／注入故障六例（只扣無發物、rows=0、store_unavailable＋成功包、delta 不符、負總價、雙扣——各 FAIL 且定位 event_seq；另附「不同 attempt 重購→PASS」反例）／缺事件六例（全 UNKNOWN）／obs-v2 五歷史案例（zeroRow 判 FAIL＝假成功，nilStore 判 FAIL，normal 全 PASS）。
- golden gate（worktree root，指向主 repo frames.json）：
  `OK: 181 families match ... (sha d8c16d73..., 72054 frames)` exit 0。
- merge：僅 `server_stall.go` import 區衝突（obs vs obstrace，兩行皆留）；span（onStallC2S）與事實事件（stallSellToPlayer）並存。
- 規模：新檔 6 個 1,369 行（facts 151/105、rules 418/293、server_facts 132/270）；修改 7 檔（types.go×2、server_core、server_stall、server_gameplay、server_dialog、tw2server main）；merge 帶入 L5 檔案另計。
- commits：`b7d90e0`（L2 本體）、`6ae701c`（merge 255f24c）。未 push、未重啟。

## 假設
- baseline seed 的 persist 只寫 12 張表（`TW2_SAVE_PP` 預設 off、shortcut 空），故 attempted+12 results；pp/shortcut 開啟時行為隨業務不變。
- rows 欄位：store API 今日只回 error、`sql.Result` 被丟棄，41 個非測試呼叫點，改簽名屬超範圍（ponytail 最小 diff）——rows 恆 null，等獨立票穿透後才可能變已知值。
- attempt_id 雜湊不含時間：同 (sess,item,page,pos,count) 的連續兩次 0x84 視為同 attempt（重複封包語意）；這是有意的保守選擇，規則 06 據此判雙扣。
- live 服務尚未跑過帶事實檔的進程（本票只交付埋點＋單元/整合測試；facts 檔的現場樣本屬後續驗證票）。

## 發現缺陷清單（只記錄，未改）
1. **nilStore 冒充成功**：`persistRoleData` `Store==nil` 直接 `return 0`，與成功不可區分；`roleSaveTick` 據 errs==0 提交 roleSaved 指紋。→ L2 已發 store_unavailable；修復另開票。
2. **零列假成功**：`updateCharCol`（store_impl.go:1806）丟棄 `sql.Result`，0 列 UPDATE 與成功寫入不可區分。→ L2 rows 恒 null；穿透 RowsAffected 另開票。
3. **無 transaction 部分保存**：persist 12+ 條獨立 UPDATE，中途失敗即部分落庫，而回包早已發出（R02 可從事實流判 FAIL）。
4. **legacy shopBuy 免扣價**：`server_dialog.go` shopBuy 直接入包不扣錢（現行路徑繞開，但仍是活碼）。→ 事實流標 reason=legacy_shopbuy_direct_grant。
5. **交易 persist 回傳值被忽略**：`tradeExecuteSwap` 不看兩側 `persistRoleData` 回傳，單邊落庫失敗業務無感（R08 從事實流判）。
6. **0x84 重複請求無去重**：同 frame 重送會雙扣；attempt_id 事後可判，業務端無防護。
