# fix-log 2026-12-26｜OBS v3.2 缺陷第一波修復（購買／保存鏈）fix-w1

- 分支：`fix/obs-defects-w1`（worktree `tx2-go-re-wt-fix-w1`，基線 `integration/w3-20261224` @ `6080891`）
- 來源：`reports/obs-v3.2/pilot-a-rules.md` §1/§5 與 `docs/fix-log-20261226-obs-l2.md`「發現缺陷清單」（兩份均已重驗行號）
- 約束遵守：不改 obs/rules/blackbox 規則器；OBS 事實事件契約只新增、未改舊語義；不碰 protocol.json／golden／標答；未 push

## 邏輯（逐項 D1–D6）

### D1 nilStore 冒充成功
- 事實（重驗）：`server_gameplay.go` persistRoleData `s.Store == nil` 時 `factStoreUnavailable` 後 `return 0`；`roleSaveTick` 以 `persistRoleData()<=0` 判成、提交 roleSaved 指紋 → 從未保存卻被當已保存（指紋抑制後續重試）。
- 修法：nil 分支改 `return 1`（明確失敗）。roleSaveTick 走 `failed++`、不提交指紋，下一輪重試。`store_unavailable` 事件原樣保留（事實語義不變）。
- 呼叫方契約核對：全 repo 19 個 persistRoleData 呼叫點，唯一消費回傳值的是 roleSaveTick（<=0 提交指紋）；其餘（core/corpse/dak/gm3/gmchat/space）忽略回傳值，不受影響。skip 分支（roleSaveSkipReason 命中）維持 `return 0`——那是 ORIG 的合法跳過，不是失敗。
- 測試契約更新：`TestL2NilStoreFacts` 原本鎖定「假成功」回傳契約（obs 只記不改時期的釘 behavior 測試），隨本修反轉為「必須非零」；新增 `TestNilStoreSaveTickNoFingerprintCommit` 證明 tick 不再提交指紋。

### D2 updateCharCol 零列假成功
- 事實（重驗）：`store_impl.go:1806` 丟棄 `sql.Result`，0 列 UPDATE 與成功不可區分。
- 修法（最小衝擊）：不改簽名——`updateCharCol` 內部取 `RowsAffected()`，確認為 0 時回 `sql.ErrNoRows`；driver 不回列數（rerr!=nil）維持原 pass-through（未知≠0，同 OBS 語義）。上層 15 個 SaveCharacter* 經 `saveCharSimple` 自動穿透，persistRoleData 的 `fail()` 自然 errs++、`persist_result` 事件 OK=false err=sql.ErrNoRows。無需改 41 呼叫點。
- 附帶：`factPersistResult`／facts.go 檔頭兩處「updateCharCol 丟 Result，另開票」過時註解更新為現實（fact 層 rows 仍恆 nil=未知，未動判別欄位）。

### D3 persistRoleData 無交易部分保存
- 事實（重驗）：13+ 條獨立 UPDATE 無 transaction；中途失敗部分落庫。
- 修法（任務核可的最小路徑）：`Store`/`Db` 介面無 transaction 設施，包交易需把 *sql.Tx 穿透 15 個 Save 方法（重寫級，違最小 diff）→ 不加交易。改為：fail 迴圈計 `attempted`；`errs>0` 時發新事件 `partially_saved`（save_id、ok=false、count=已存表數、total=嘗試表數、reason=persist_partial）＋回傳 errs（原有）＋roleSaveTick 不提交指紋（原有）。不謊報成功；R-PUR-02 可從事件對判。
- 註明：真「部分列注入」無現成 seam（store API 無 per-table fault 注入點），測試以 st.Close() 關库注入整輪失敗；「部分（部分成部分敗）」的差別只在計數，事件機制同一條碼路徑。

### D4 tradeExecuteSwap 忽略 persist 回傳
- 事實（重驗）：`tradeExecuteSwap` 兩側 persistRoleData 回傳被丟棄，單邊落庫失敗無感。
- 修法：接住 errsA/errsB；>0 時 slog 明確失敗行＋逐側發新事件 `trade_persist_failed`（side=a/b、trade_id、count=errs、reason=persist_failed；action_id=tradeID 與 trade_swap 對齊，R-PUR-08 直接判對）。交易本身不回滾（無補償機制，屬另一票），但失敗不再靜默。

### D5 0x84 重送雙扣
- 事實（重驗）：`stallSellToPlayer` 無去重；`factAttemptID` 本就是參數決定性雜湊（session|item|page|pos|count），重送同鍵。
- 修法：用既有 attempt 鍵，不新造框架——aoiEntry 加 `lastBuyAtt/lastBuyAt`（單槽，買方 entry 維度）；成功扣款後記 (att, now)；下次同 att 且在 `stallDupWindow=1s` 內 → 扣款前拒絕：發 `purchase_decision deny reason=duplicate_attempt`（含真實快照 SnapKnown，同 F3 規範）、不動 cash/inventory、無新回包（原請求已回）。不同參數（換檔/換數量/合法複購）雜湊不同，不受影響。
- 窗口取捨：1s 足捕連點/網路重送；1s 內故意同參數複購會被擋一次（參數決定性鍵的固有極限，pilot-a-rules R-PUR-06 同款語義）。

### D6 legacy shopBuy 免扣價
- 事實（重驗）：`server_dialog.go:416` shopBuy 直接入包不扣錢（現行無呼叫者、殘留活碼；dialog flag-2 已改走 dialogShopOpen）。
- 修法：與主路徑一致——價格取 `stallByPlace[placeID] → stallShops[eid].Buy[itemID]`（dialogShopOpen 註冊的同一張價表）；`unit<=0`（無註冊價）→ 明確拒絕 `deny no_price`；`Cash<unit` → `deny insufficient_cash`；否則扣款＋`currency_debited`＋grant＋`inventory_granted`（同一 action_id 配對，R-PUR-07 相容）。回包維持原 0x05 client-interface ack（成功與拒絕都回，dialog 流程不變）。
- 事實語義：accept reason `legacy_shopbuy_direct_grant` → `legacy_shopbuy`（舊字串描述的是缺陷本身；已 grep 確認 rules/blackbox 無引用舊字串，rules.go:330 註解明言 legacy 路徑本就不判 grant-without-debit）。

## 數據

- 變更檔（9）：src/internal/server/{server_gameplay.go,server_stall.go,server_dialog.go,server_facts.go,server_facts_test.go,types.go}、src/internal/store/{store_impl.go,store_zero_row_test.go(新)}、src/internal/obs/facts.go
- 規模：+314/−30 行（其中測試 +182）；業務碼約 +130
- 新事件常數：`partially_saved`、`trade_persist_failed`（僅新增）
- 新欄位：aoiEntry.lastBuyAtt/lastBuyAt；新函式 factPersistPartial/factTradePersistFailed；常數 stallDupWindow=1s
- 既有事件（store_unavailable/persist_result/rows=nil 等）判別語義零變更

## 驗證

每項先紅後綠（紅的失敗訊息即缺陷本身）：
| 項 | 紅（修前） | 綠（修後） |
|---|---|---|
| D1 | TestL2NilStoreFacts「got errs=0 (fake success)」＋TestNilStoreSaveTickNoFingerprintCommit「got n=1 fp=10908…」 | PASS |
| D2 | TestUpdateCharColZeroRowsIsError「zero-row UPDATE must fail, got nil (fake success)」（還原修正重跑確認紅因） | PASS |
| D3 | TestPartialSaveMarkedNotFakeSuccess「failed round must emit partially_saved」（13 個 persist_result 全敗無標記） | PASS |
| D4 | TestTradeSwapPersistFailureReported「must be reported for both sides」（兩側全敗無事件） | PASS |
| D5 | TestStallSellDuplicateResendNoDoubleDebit「cash=4760 want 4880」（雙扣重現） | PASS |
| D6 | TestShopBuyChargesLikeMainPath「must debit: cash=5000 want 4880」（免扣重現） | PASS |

全套命令（worktree src/，go1.26）：
- `go build ./...` → OK
- `go test ./internal/... -count=1` → 17 套件 ok；唯一紅 `TestCheckBoatsLoopBodyGolden`（基線既有紅，6080891 上即紅，屬豁免；其餘全綠）
- 主 repo `python3 tools/golden_registry_gate.py` → `OK: 181 families match … (sha d8c16d73…, 72054 frames)`
- 本票相關 11 測（3 既有 L2 + 8 新/改）全 PASS

## 風險與未修項
- D5 窗口（1s）內同參數複購會被擋一次；若日後要「明示合法複購」需事件帶客戶端 nonce（另一票）。
- D3 未加交易（store 介面無 Tx）；部分落庫仍可能，但已可被判（partially_saved＋逐表 persist_result＋指紋不提交）。真交易屬結構性改動，另票。
- D4 無補償/回滾：單邊 persist 失敗會回報（log＋事件），庫內不對稱仍存在待補償機制（另一票）。
- D6 shopBuy 仍無呼叫者；拒絕路徑回包沿用 0x05 ack，若未來接回 dialog 流程需確認客戶端對 deny 的呈現。
- roleSaveTick 以外的 persistRoleData 呼叫方仍忽略回傳值（僅 D4 的 trade 路徑已接）；全面接線屬另一票。
- 未 push／未 merge／未重啟服務。
