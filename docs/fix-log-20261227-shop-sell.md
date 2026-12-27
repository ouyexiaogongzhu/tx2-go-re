# fix-log-20261227-shop-sell — stallBuyFromPlayer 對齊 ORIG onGuideBuy（fix/shop-sell @ dafe828）

- 依據：`reports/obs-v3.2/shop-sell-evidence.md`（sha256 29a06faf…，GLM 唯讀取證票 §1.4/§1.5/§4）。
  CF gate: sellfix count=1 opposing=false（pk-0523c40a-be39-4510-a1a6-b99aad57e96b）。
- 範圍：只修 evidence §4 對質表判「不一致」的已證項；「缺證」項不硬猜（見 TODO）。

## 已證修正（evidence 已證欄）
1. **res_remove mid 0xAF → 0xBC**（§1.3/§1.4：ORIG `BuildResRemove__810200.c` →
   `func_803a60(0xffffffbc, eid, body3B)`；golden 0xBC×23 帶體 7B 同構）。
   新增 `protocol.BuildResRemoveBC`（body 7B `[eid u32][kind][page][pos]` 與 AF 同形），
   `pushStallResRemove` 改用之。0xAF builder（`BuildResRemoveAF`）保留：舊 dial 形，
   僅 `stall_golden_test.go` python-parity 引用（返工更正：生產碼 0 callers，
   原註「dak 路徑沿用」不實），未動。
2. **res_insert mid 0xAE → 0xBB**（§1.4：ORIG `BuildResInsert__80e080.c` →
   `func_803a60(0xffffffbb)`；golden 購入 0xBB×83 幀）。重用既有
   `pushStallResInsertBB`/`BuildResInsertBB`（購入路徑已驗形）。`BuildResInsertAE` 保留
   給 dak 路徑，未動。
3. **cash mid 0x58 → 0xD8**（§1.4：ORIG `BuildCashPropUpdate__811320.c` =
   0xD8；golden cash=0xd8 len26，pk-6fd01888 已判 FAIL 的第二源再證）。
   重用既有 `BuildCashSyncD8`。`BuildCashProp24`（dak 等）未動。
4. **count 解碼三形 → ORIG 連續寬 LE**（返工更正：原寫「ORIG BE」係誤引迴圈方向，見文末
   返工章節。§1.5 :138-144：`page=payload[4]`、`pos=payload[5]`、count 累進迴圈
   :141-143 遞減 ⇒ `count=LE(payload[6..len-1])` 寬=len-6；args 為去 eid u32 尾段
   ⇒ LE(args[2:])）；長度閘 `payload len-7>8` 拒收（:124-125）⇒ args 3..11。
   `count==0→1`（:147-148）、`count>疊量→clamp`（:199-201）、`cash+=total`（:248-249）
   原本已一致，保留。
5. **刪虛引註釋**（§4 #10：server_stall.go「Golden: 4880→4940」golden 無賣出幀、無本）。
   改為誠實註：ORIG decomp onGuideBuy@0xafc540 依據＋golden 全 session 賣出 0 幀
   （賣出路徑幀序無 golden 對窗，實測 NOT_RUN）。

## 附帶發現（非對質表項，inferred：程式內部一致性）
- `slot := e.Inventory[idx]` 為值拷貝，`slot.Count -= count` 不寫回 bag：
  餘量路徑 bag 永遠不減（清格路徑靠 slice 刪除不受影響）。補一行
  `e.Inventory[idx].Count = slot.Count`。ORIG 語義面未對質，屬 go-re 內部狀態一致性修復。

## 測試（先紅後綠）
- 新 `src/internal/server/stall_sellfix_test.go`（2 測試）：
  - `TestStallBuyFromPlayerResInsertBBCashD8LECount`（返工更名＋wire 更正）：餘量路徑
    count bytes {01,00}（LE=1）、斷言 0xBB→0xD8 序列、cash+=250（修前 BE 誤解
    256→clamp 2→+500、清格發 0xBC，紅）。
  - `TestStallBuyFromPlayerCountWidthLE`（返工新增）：args 3/4/6 形（寬=len-6＝1/2/4）
    連續寬 LE 皆解 count=7（price=1 ⇒ cash=7）；BE 誤解寬 2 解 0x0700，紅。
  - `TestStallBuyFromPlayerRemoveBCAndClamp`：count={05}>疊量 1→clamp、
    0xBC 7B body `[eid][kind][page][pos]`→0xD8（修前 0xAF，紅）。
- 修前 RED（返工版，2026-12-27 實跑）：Test1 cash=1500≠1250（BE 誤解 {01,00}=256→clamp 2）、
  寬度測試 case1 cash=1000≠7；Test2 綠（寬 1 BE==LE）。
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
- 真機 tw2.exe 賣出上行欄位序：golden 0 樣本，LE 修法為 ORIG decomp＋objdump 雙證、真機 NOT_RUN（inferred）。

## 回滾
- commits 於 `fix/shop-sell`（6c80841 原票＋返工 commit）；`git revert <hash…>` 或 `git reset dafe828` 即還原。

## 返工更正（auditsell FAIL @6c80841f，2026-12-27）
- 根因：原票把 decomp onGuideBuy count 累進迴圈誤引為遞增形（evidence :46
  `count=count<<8|payload[6+i]`）而結論 BE；正本 :141-143 實為**遞減迴圈**
  （uVar3 起於 :124 `len-7` 遞減至 0），objdump afc771-afc788（rdx 遞減、
  `movzbl 0x6(%rsi,%rdx,1)`、jge 回跳）同證 ⇒ **連續寬 LE**。屬誤讀正本，非捏造（auditsell 判定）。
- 反例（同版 6c80841f 機器重現）：count wire bytes `{01,00}` — ORIG LE 解 1；
  BE 誤解 256→clamp 疊量→整疊售出（RED 實跑 cash=1500≠1250、清格發 0xBC）。
- 修正：server_stall.go 迴圈改 `for i := len(args)-1; i >= 2; i--`（連續寬 LE，寬=len-6）；
  測試 wire bytes 更正為 LE＋新增寬度覆蓋 `TestStallBuyFromPlayerCountWidthLE`。
- 附帶更正（auditsell nits）：`build_stall.go` 刪「dak 等路徑沿用」不實說法
  （BuildResRemoveAF 生產碼 0 callers，僅 stall_golden_test python-parity）；
  引註行號偏移更正（長度閘 :124-125、clamp :199-201）；注 uint32 回繞
  （ORIG binary 以 64-bit %rax 累進，寬 5..9 且值>2^31 時與 go-re uint32 分歧）。
- 修後 GREEN（2026-12-27 實跑，exit 0）：`go build ./...`；
  `go test ./internal/protocol/ -count=1` → ok 4.153s；
  `go test ./internal/server/ -run 'TestStall|TestShop|TestResInsert|TestB8|TestSell' -count=1`
  → ok 16.030s；`go vet ./internal/server/ ./internal/protocol/` → OK。
- evidence 更正：`shop-sell-evidence.md` 文末 CORRECTION（原文不改，僅追加）。
