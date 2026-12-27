# fix-log-20261227-shop — 商店三項 FAIL 修復（fix/shop-orig @31d7790）

依據：`/home/vincent/rea-work/tx2/reports/obs-v3.2/shop-replay-verify.md`（golden frames.json sha256 d8c16d73…a47ad）。
Worktree：`/home/vincent/rea-work/tx2-go-re-wt-shop`（integration/w3-20261224 @31d7790 分支 fix/shop-orig）。無 push、無部署。

## 1. 0x83 cwrap 恆 1（報告 §1.2）

- **根因**：`stallDetail`（server_stall.go）把 `stallPageRows` 的貨架疊放數（=itemdata Mwrap，>0 時）當 cwrap 傳給 `stallItemInfo` → 編出 cwrap=30；golden 32/32 幀 cwrap 恆 1（含 mwrap=30 方玄符咒族）。
- **修法**：`stallDetail` 呼叫點改 `stallItemInfo(r.ItemID, 1, price)`。0x82 semi 行（`stallPageRows`→`BuildStallSemi`）與 0xAE res_insert 路徑不動。
- **證據**：golden §1.2（32 幀切形；反例已試：展示幀未購入品 cwrap 仍 1）。

## 2. 0x9a 賬目發射＋金銀銅格式器（報告 §1.3）

- **根因**：`stallSellToPlayer` 只發 0xAE+cash，全 src 無賬目文本發射（報告 grep 0 命中）；無 0x9a builder。
- **修法**：
  - 新增 `protocol.BuildStallLedger(playerEID, text)`：`[mid 0x9a][lenBE16][playerEID u32 LE][u8 len][GBK]`，無 name/channel 尾欄（golden 25 幀 len 恰等 4+1+文本）。
  - 新增 `server.stallPriceText(n)`：金=10000/银=100/铜=1、零單位省略（250→2银50铜、729000→72金90银、10000000→1000金；0→「0铜」為約定值，golden 無零樣本）。
  - `stallSellToPlayer` 在 0xAE/cash 之後發 `「买下 %s ×%d，花费 %s。」`（GBK，`textenc.EncodeGBK`，失敗退原始 bytes）。品名取 `itemdata.Get(itemID).Name`。
  - 文本對帳：與報告 25/25 pr↔賬目樣本同構（木弓 pr=250→「2银50铜」等）；測試內 GBK hex 逐字硬編碼對比。
- **注意**：報告原文標點為「，花費 。」全形；工單文本中「锛?」為 mojibake，已按報告原文取「银」。

## 3. cash push mid 0x58→0xd8（報告 §1.4）

- **根因**：購入/開窗 cash push 走 `BuildCashProp24`（varlen mid 0x58）；golden 26 幀 body 8B 同形但 mid=0xd8。
- **修法**：新增 `protocol.BuildCashSyncD8(eid, cash)`（body 8B `[eid u32 LE][cash u32 LE]` 不變，mid 0xd8）；`stallOpen`（開窗）與 `stallSellToPlayer`（購入）兩個呼叫點改用。`stallBuyFromPlayer`/`stallRetrieve`（server_stall.go）與 server_dak.go 的 0x58 不動（golden 未証否）。
- **證據**：golden §1.4 算術鏈（135 窗 100,000,000−木弓 250=99,999,750 精確；170/180 窗差值=購入 pr）。

## 4. 先紅後綠

- RED（修前，同 worktree 實跑）：`TestStallDetailCwrapAlwaysOne` FAIL（cwrap=30 want 1）、`TestStallSellLedger9aAndCashD8` FAIL（cash mid=0x58 want 0xd8，且無 0x9a 幀）、`TestStallPriceTextGoldenSamples` 首輪 FAIL 於我測試案例自身錯誤（10100=1金1银，程式對、案例錯；改 10001→1金1铜）。protocol builder 測試在 builder 未存在時編譯失敗（新增 API 的編譯紅）。
- GREEN（修後）：三測 PASS；`TestBuildStallLedger9aShape`、`TestBuildCashSyncD8Body` PASS。

## 5. 反向差集閘（reverse_gate_test.go）合規

- 新 builder 入冊 `builderRegistry`（閘 0 設計要求：「新 builder 必須入冊」）。
- `goldenDownlinkIDs` 增 `0x9a: true`，憑 golden 25 幀（shop-replay-verify.md §1.3，frames.json sha d8c16d73）；0xd8 已有 `decompCitedIDs` 憑據。**此白名單擴充需獨立核對**（非自審）：0x9a 非發明幀，係 golden 直接觀測。

## 6. 測試結果（235，同版實跑）

- `go build ./...` → exit 0；`go vet` 兩包 → exit 0。
- `go test ./internal/protocol/ ./internal/server/ -count=1`：protocol **PASS**（6.4s）；server 僅 `TestCheckBoatsLoopBodyGolden` FAIL — 已於未修改基線 31d7790 重現（git stash 後同測 FAIL），為票面明列既有紅，不計。
- 新增測試：server `stall_shopfix_golden_test.go`（cwrap/0x9a+0xd8 邊界/格式器 8 案例）、protocol `stall_ledger_d8_test.go`（0x9a 形＋空文本、0xd8 形）。

## 7. 未解（不在本票範圍）

- **D5 矛盾**：`stallDupWindow=1s` 會拒收 golden 胡洞窗 242ms 內同品二次扣款（報告 §1.5）；需另一票核 uplink 0x84 兩幀是否同鍵後再定窗。
- rpr 欄逐品比對屬資料檔問題（報告標不可校）；未做實機 replay（golden 對窗驗證僅離線切形）。
- `FrameOps` fact 仍為 2 項（既有測試斷言長度 2），僅更新 mid 標籤 0x58→0xd8，0x9a 幀未入 fact 列表。
