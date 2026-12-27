# fix-log-20261227-resinsert-bb — 商店購入背包寫入改發 0xBB res_insert（golden 時序）

- 分支 `fix/resinsert-bb`（worktree `~/rea-work/tx2-go-re-wt-resbb`，base = `fix/shop-orig` @ 21f65de）。
  只在此 branch commit；未動 `fix/shop-orig` ref、未 push、未合入、未重啟。
- 依據：`tx2/reports/obs-v3.2/orig-resinsert-bb-evidence.md` §1.1–§1.4（body 逐欄、25/25 byte-exact）、
  `tx2/reports/obs-v3.2/shop-bag-insert-verify.md` §1.2–§1.4（golden 25 幀、時序 up0x84→BB→0x9a→0xd8）。
- 遵守 ponytail：最小 diff（5 檔改 + 1 新測試檔，90+/27−）。

## 變更清單

1. `src/internal/protocol/build_stall.go`：新增 `bbPackedStr`（EncodeItemInfoPayload 尾形
   [len u8 clamp 255][bytes]，非 stallPackedInt 0xFF escape）與 `BuildResInsertBB(eid, itemID,
   nameB, StallItemInfo, page, pos)`——body 逐欄照證據 §1.2：
   `[eid u32][kind u8=0][presence u8=1][name packed_str][id u16][type u8][stype u8][pr u32]
   [rpr u32][wt u16][lv u8][mwrap u16][cwrap u16][other u32][str2 packed_str][page u8][pos u8][pad 30×00]`，
   body 總長 = 63 + len(name)，幀 = stallVarlen(0xBB, body)。
2. `src/internal/server/server_stall.go`：
   - `stallItemInfo` 抽出共用 `stallInfoFields`（itemdata → StallItemInfo + GBK 名）；
   - 新增 `pushStallResInsertBB`；購入路徑 `stallSellToPlayer` 改呼它（0xAE 不再被購入呼叫；
     賣出/取回等其他 callers 的 0xAE 路徑未動，dak 4 處亦未動）；
   - 幀序改為 golden 時序 **BB → 0x9a → 0xd8**（原 AE → d8 → 9a；工單寫「現行 0x9a→0xd8」
     與 branch 實況 d8→9a 不符，以 golden §1.4 順序為準）；
   - `resp.FrameOps` 更新為 `["0xBB res_insert","0x9a ledger","0xd8 cash24"]`（3 幀，誠實反映）。
3. `src/internal/protocol/reverse_gate_test.go`：`BuildResInsertBB` 入 builderRegistry；
   `decompCitedIDs` 增 `0xbb`（BuildResInsert@0x7ECA20 → BuildEntityClientMethod(0xffffffbb)、
   ORIG sendResInsert@0xA22860；golden 25 幀）。
4. `src/internal/protocol/resinsert_bb_golden_test.go`（新）：`TestResInsertBBGoldenFrames`
   對 golden 25 幀樣本逐 byte 驗 3 幀（#8589 木弓 1104/67B、#47505 玄龟真言 4791/71B、
   #52227 伏魔履 2144/69B；frames.json sha d8c16d73…47ad）＋ `TestResInsertBBBodyLenFormula`
   （63+len(name)，含 0/4/8/255 邊界、clamp）。
5. 既有測試對齊 golden：`stall_shopfix_golden_test.go` 三測改期望 `BB,9a,d8`；
   `server_facts_test.go` FrameOps 斷言 2→3。

## 未定欄位填法（工單問項）

- **type / stype**：`itemdata.Get(itemID)` 的 `it.Type/it.Stype`（與 0x83 ITEM_INFO 同源，
  `stallInfoFields` 共用）；三幀 golden（1/0x0a、4/7、2/4）逐 byte 符合。
- **other u32**：golden 25 幀全 0 → 硬編 0。
- **str2**：買入路徑 golden 恆空（len=0 單字節）→ 硬編空 packed_str。
- **page**：golden 全 0 → 呼叫端傳 0；**pos**：inventory 新格 pos（golden pos 鏈 0→1…18
  與 c2s destPos 一致，上下行合證已在前票）。

## 先紅後綠（實跑）

- RED（改測試後、實作前）`go test ./internal/server/ -run "TestStallSellLedger9aAndCashD8|TestStallSellD5|TestL2StallSellFactsAccept"`：
  4 FAIL（frame1 mid=0xae want 0xBB；FrameOps 2 筆；d8 在 9a 前）。
- GREEN（修後同版）：`go build ./...` exit 0；
  `go test ./internal/protocol/ -count=1` → ok（含 reverse_gate、新 golden 測試）；
  `go test ./internal/server/ -run "TestStall|TestShop|TestResInsert" -count=1` → ok；
  `go test ./internal/server/ -run "TestL2StallSellFacts|TestStallSellDuplicate" -count=1` → ok。
  （既有紅 TestCheckBoatsLoopBodyGolden 不在本票 pattern 內，未觸碰。）

## 回滾

`git revert <commit>`（單 commit）；或 worktree 直接刪除：`git worktree remove ../tx2-go-re-wt-resbb`。
