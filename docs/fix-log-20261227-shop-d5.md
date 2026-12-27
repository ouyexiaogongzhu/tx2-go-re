# fix-log 2026-12-27 shop D5 去重鍵納入 destPos

票：tx2-go-re-wt-shop `fix/shop-orig`（追加於 51c890d，不 push）
證據：`/home/vincent/rea-work/tx2/reports/obs-v3.2/shop-d5-uplink-verify.md`（frames.json sha256 `d8c16d73…a47ad`）
CF gate: d5fix count=0 opposing=false（支持 pk-e4e80d86-4197-4cef-92ed-787961fe1168）

## 根因

- golden 胡洞兩幀 t=1039.141/1039.384（Δ242ms < `stallDupWindow=1s`）：args=(0,6,1,0,02) vs (0,6,1,0,03)。
  args 欄序 `[page][pos][count][destPage][destPos]` → `(page,pos,count)` 完全同鍵，唯 destPos 異；ORIG 兩筆全額處理（0xd8 各 −6210＋兩筆賬目）。
- go-re 去重鍵 `att=factAttemptID(sessTag,itemID,page,pos,count)`（server_stall.go:446-451）不含 destPos
  → 重放 golden 第二筆同鍵落窗內 → 誤判 `duplicate_attempt` 拒收、只扣一次，與 golden 兩筆全額直接矛盾（D5 uplink 已證）。

## 修法（最小 diff）

- `factAttemptID` 簽名與 hash tuple 加入 `destPos`（server_facts.go:27-38）；兩處呼叫同步（server_stall.go:448、:469）。
- 去重判定本身不動：`att == e.lastBuyAtt && now.Sub(e.lastBuyAt) < stallDupWindow`。
  位元組完全相同的重送（含同 destPos）仍同鍵 → 去重保留。
- destPage（args[3]）**未入鍵**：本 capture args[3] 恆 00，語義未獨立取證，無證據不加入 → **未定（inferred）**。

## 先紅後綠（測試原件）

- RED（修前）：`TestStallSellD5SameKeyDifferentDestPos` FAIL —
  `stall sell DUP: char="D5Buy" att=att-b36c0978 item=1104 count=1 within 1s, no re-charge`；
  `cash=99999750 want 99999500`（第二筆誤拒、只扣一次）。
- GREEN（修後同版）：兩測試 PASS —
  同鍵異 destPos（0,2)/(0,3)：兩筆都扣款＋兩幀 0xd8＋兩筆 0x9a；
  `TestStallSellD5IdenticalResendStillDeduped`：位元組相同重送仍 DUP 拒收、不重複扣款、無第二組下行。

## 驗證結果

- 命令：`PATH=/home/vincent/go/bin:$PATH TMPDIR=/home/vincent/tmp-go go build ./...` → BUILD_OK；
  `go test ./internal/protocol/ ./internal/server/ -count=1` → protocol `ok`；server 唯一 FAIL 為既有紅
  `TestCheckBoatsLoopBodyGolden`（票內明定排除，修前即紅、與本票無關）。
- 測試環境：235 ssh desktop；go test 實跑退出碼 0（聚焦 D5 兩測）/ 1（僅因既有紅）。

## 缺證／NOT_RUN

- ORIG 對「位元組完全相同幀連發」是否去重：capture 無樣本（25 幀 0x84 無位元組級重複）→ NOT_RUN。
  修後保留去重為 **inferred**（`TestStallSellD5IdenticalResendStillDeduped` 固化此推斷行為，非 golden 已證）。
- destPage 語義與是否應入鍵：未定（inferred），待有 args[3]≠00 的 capture 再議。
- go-re 全量回歸：`go build ./...` 已過；僅跑票內指定兩包聚焦回歸，其他包未跑（NOT_RUN）。
