# fix-log-20261227-shop-sell — stallBuyFromPlayer 對齊 ORIG onGuideBuy（fix/shop-sell @ dafe828）

- 依據：`reports/obs-v3.2/shop-sell-evidence.md`（sha256 29a06faf…，GLM 唯讀取證票 §1.4/§1.5/§4）。
  CF gate: sellfix count=1 opposing=false（pk-0523c40a-be39-4510-a1a6-b99aad57e96b）。
- 範圍：只修 evidence §4 對質表判「不一致」的已證項；「缺證」項不硬猜（見 TODO）。

## 已證修正（evidence 已證欄）
1. **res_remove mid 0xAF → 0xBC**（§1.3/§1.4：ORIG `BuildResRemove__810200.c` →
   `func_803a60(0xffffffbc, eid, body3B)`；golden 0xBC×23 帶體 7B 同構）。
   新增 `protocol.BuildResRemoveBC`（body 7B `[eid u32][kind][page][pos]` 與 AF 同形），
   `pushStallResRemove` 改用之。0xAF builder（`BuildResRemoveAF`）保留：舊 dial 形，
   `stall_golden_test.go` python-parity 與 dak 路徑沿用，未動。
2. **res_insert mid 0xAE → 0xBB**（§1.4：ORIG `BuildResInsert__80e080.c` →
   `func_803a60(0xffffffbb)`；golden 購入 0xBB×83 幀）。重用既有
   `pushStallResInsertBB`/`BuildResInsertBB`（購入路徑已驗形）。`BuildResInsertAE` 保留
   給 dak 路徑，未動。
3. **cash mid 0x58 → 0xD8**（§1.4：ORIG `BuildCashPropUpdate__811320.c` =
   0xD8；golden cash=0xd8 len26，pk-6fd01888 已判 FAIL 的第二源再證）。
   重用既有 `BuildCashSyncD8`。`BuildCashProp24`（dak 等）未動。
4. **count 解碼 LE 三形 → ORIG BE**（§1.5 :138-144：`page=payload[4]`、`pos=payload[5]`、
   `count=BE(payload[6..len-1])` 寬=len-6；args 為去 eid u32 尾段 ⇒ BE(args[2:])）；
   長度閘 `payload len-7>8` 拒收（:128-129）⇒ args 3..11。`count==0→1`（:147-149）、
   `count>疊量→clamp`（:187-190）、`cash+=total`（:248-249）原本已一致，保留。
5. **刪虛引註釋**（§4 #10：server_stall.go「Golden: 4880→4940」golden 無賣出幀、無本）。
   改為誠實註：ORIG decomp onGuideBuy@0xafc540 依據＋golden 全 session 賣出 0 幀
   （賣出路徑幀序無 golden 對窗，實測 NOT_RUN）。

## 附帶發現（非對質表項，inferred：程式內部一致性）
- `slot := e.Inventory[idx]` 為值拷貝，`slot.Count -= count` 不寫回 bag：
  餘量路徑 bag 永遠不減（清格路徑靠 slice 刪除不受影響）。補一行
  `e.Inventory[idx].Count = slot.Count`。ORIG 語義面未對質，屬 go-re 內部狀態一致性修復。

## 測試（先紅後綠）
- 新 `src/internal/server/stall_sellfix_test.go`（2 測試）：
  - `TestStallBuyFromPlayerResInsertBBCashD8BECount`：餘量路徑 count bytes {00,01}、
    斷言 0xBB→0xD8 序列、cash+=250（BE=1；修前 LE 解 256→clamp 2→+500、清格發 0xAF，紅）。
  - `TestStallBuyFromPlayerRemoveBCAndClamp`：count={05}>疊量 1→clamp、
    0xBC 7B body `[eid][kind][page][pos]`→0xD8（修前 0xAF，紅）。
- 修前 RED：兩測試 FAIL（cash=1500≠1250；frame1 mid=0xaf≠0xBC）——實跑輸出見
  本票執行記錄（2026-12-27）。
- 修後 GREEN：`go build ./...` OK；
  `go test ./internal/protocol/ -count=1` → ok（5.972s）；
  `go test ./internal/server/ -run 'TestStall|TestShop|TestResInsert|TestB8|TestSell' -count=1`
  → ok（15.488s），既有購入/Stall/B8 測試全數通過。
- 環境：src/ 下 `PATH=/home/vincent/go/bin:$PATH TMPDIR=/home/vincent/tmp-go`。

## 缺證／NOT_RUN（不硬猜，留待後票）
- TODO：ORIG onGuideBuy 逐被扣疊的 20B/14B blob（`UNK_00ce7931`/`UNK_00cdc1f2`）
  身分、`func_afe280` 收尾（疑持久化/同步）未追符號（evidence §3 NOT_RUN）。
- TODO：ORIG 賣出輸出幀行集與順序未閉合（evidence §3）⇒ 本修沿用 go-re 既有
  「格級幀→cash」結構順序、只換已證 mid；賣出幀序無 golden 對窗，語義維持 decomp 單源。
- TODO：0x9a 賬目/chat 發射（§4 #11 缺證，購入路徑有先例）賣出路徑未加——無樣本可對窗。
- 真機 tw2.exe 賣出上行欄位序：golden 0 樣本，BE 修法為 ORIG decomp 單源（inferred）。

## 回滾
- 單 commit 於 `fix/shop-sell`；`git revert <hash>` 或 `git reset dafe828` 即還原。
