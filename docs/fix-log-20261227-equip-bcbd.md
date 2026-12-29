# fix-log 2026-12-27 — fix/equip-bcbd：live 換裝路徑補 bc/bb(kind=2)/bd 三行

- 票：tx2-go-re-wt-eqbcbd（worktree @c2aabd1，branch fix/equip-bcbd）；不 push、不合入。
- 依據：equip-state-0x99-evidence.md（§1.5 碼序、§1.6 golden 7 窗）＋
  equip-resinsert-bb-verify.md（§1.2 kind=2 與 kind=0 同形、page=0、pos=裝備槽）。
  frames.json sha256 d8c16d73686a41b97b656434cdbac51528784f4ca982284ea2ca7d145aaa47ad。
- 遵守 ponytail：最小 diff（兩個源碼檔＋一個 builder 拆分＋registry 一行）。

## 變更
1. `protocol/build_stall.go`：`BuildResInsertBB` 拆出 `BuildResInsertBBBody`
   （body 不含 [mid][lenBE16] wrapper），新增 `kind` 參數（0=背包格／2=裝備位）；
   `BuildResInsertBB` 簽名與行為不變（kind=0），既有 caller／golden 測試零改。
2. `protocol/reverse_gate_test.go`：`BuildResInsertBBBody` 入 builderRegistry
   （reverse gate 強制：常規路徑 builder 必須入 registry）。
3. `server/server_sync.go`：`onExchangeInvEqu` 在互換成功後、attr burst 前，
   呼叫新 `sendExchangeItemRows(e, invBefore, equBefore)`，按 evidence §1.5
   ORIG 碼序從 diff 發行：
   - bb kind=0（syncInvCell 行）：收到物品的背包格（win5 第 1 個 bb：弓→pos4）；
   - bc（sendEquipRemove）：被清空的背包格，body=[0][page][pos]
     （golden win1/2/3/6 = 000000/000001/000002/000005）；
   - bb kind=2（sendEquipInsert）：寫入的裝備槽，page=0、pos=slot，cwrap=1；
   - bd（pushEquipDurAt）：[06][slot][mdur u16][mdur u16][rpr u32]。
   `sendOwnAttrRows` doc comment 同步（bc/bb/bd 不再是「NOT emitted」）。
4. `server/equip_bcbd_test.go`（新增）：三測——win2 鞋逐位元組（bc/bb/bd 全
   對 frames.json 真位元組）、win1 真 golden body (5,3,1) 全 14-mid 序列逐
   一致、純卸下模型行（bb kind=0 領頭，無 bc/bd/k2）。

## 已證 / 對位
- bc body byte0：golden 4/4 窗 = 0；sendEquipRemove 反編譯（0x9e1da0，partial、
  低信心）寫 byte0=2 與 golden 矛盾 → 以 golden 為準（store 序重排不可靠）。
- bd 形：golden 6/6 窗 [06][slot][u16 dur][u16 dur][u32 max]；前導 06 與雙
  u16 未直讀 ORIG（g_1725606 間接），形取自 golden。dur=itemdata mdur、
  max=rpr：弓130/62 鞋210/1035 冠210/1552 袍220/2712 劍260/6412 全對上。
- bb kind=2 全欄（type/stype/pr/rpr/wt/lv/mwrap/cwrap/other/str2/page/pos/pad30）
  對 item_attr.json 五件全合。

## CORRECTION（audit eqbcbd 必修 1，2026-12-27）
- 原記「木弓 pr：golden bb=10 vs go-re itemdata=250」為虛報，已刪：golden 實測
  bb pr=250（win1/win5 幀 `fa000000`），與 itemdata、equip-resinsert-bb-verify.md
  §1.2 表（木弓 250/62）三方一致，無資料層差。五件 pr 全等。

## 未覆蓋（inferred 分支，evidence §2；皆不在本票特判）
- win4/7 重複穿戴：無 bc、無 d6（本實作 d6 恆發；此情形在 direct-swap 模型
  下走卸下分支，不重灌 slot）。
- win5 雙 bb 但無 bc：混合形（劍從格出＋弓回格）在本模型會多發一條 bc；
  ORIG 的清格條件語義（0x58-stride 自掃描）缺證，未複刻。
- bc byte1（page）：golden 恆 0；page≠0 背包格被清空時的線形未觀測，本實作
  發實際 page（與反編譯常量 0 的取捨已在上段說明）。
- d6 條件發送（aspect 未變不發）未實作。

## 測試（全部實跑，235 wt-eqbcbd/src，PATH=/home/vincent/go/bin TMPDIR=/home/vincent/tmp-go）
- RED（修前）：TestExchangeInvEquBcbd* 3 測全 FAIL（burst 只有 11 attr 行，
  無 bc/bb/bd）。
- GREEN：go build ./... OK；go vet ./internal/server/ OK；
  go test ./internal/protocol/ -count=1 OK（補 registry 後）；
  go test ./internal/server/ -run 'TestExchangeInvEqu|TestDerived|TestReplayCh0|
  TestReplay0007|TestStall|TestResInsert|TestB8' -count=1 OK。

## 回滾
worktree 內 `git reset --hard c2aabd1`（分支 fix/equip-bcbd 未 push）。
