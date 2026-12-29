# proposal：入口 props burst 最小補丁方向（本 lane 不改 src，僅提案）

前提：判決＝bb/bd/c7/c1 入口族缺失（builder 已有、入口路徑未觸發）；本提案為最小 diff 方向。

## P1：入口 inventory flush（0xBB）——最高優先

- 落點：`src/internal/server/server_login.go:2583 s.aoiEnter(e)` 完成 AoI storm 後，
  對 own-entry（`e.Sess != nil`）追加 inventory flush。
- 實作：把 `flushInventoryPend`（server_sync.go:302 空殼）填實——迭代 `e.Inventory`
  逐格複用 `sendExchangeItemRows` 內現成的 mk(0xbb, BuildResInsertBBBody(..., kind=0, page, pos))。
- ORIG 依據：`aoiEnter.func9` @0x977400 → `flushInventoryPend` @0xa23d80
  （+0x2f8 pend 旗標、+0x2e0 slice、0x58 stride、空 slice 0 發）；
  實測 4 錨 +0.0s 跟隨 up 08 enableEntities。
- 邊界：空背包不發（錨0 實測 bb=0）；pend 旗標語義暫不需要（直接 flush 一次即可）。

## P2：入口屬性行（c7/bd 06 形）

- 複用 `sendOwnAttrRows`（server_sync.go:769，d6/c3/c4/e5/e6/e4/cb/cc/da/e9/c7）
  於入口後推一次；ORIG 錨：c7 5/5 錨出現（空手 f32=0.0，建議 itemdata 無武器時送 0.0
  而非現行預設 3.0）、bd 0x06 耐久形 ×裝備數（sendExchangeItemRows 現成代碼）。
- 風險：sendOwnAttrRows 序曾按 0x99 換裝 golden 校準；入口窗 ORIG 實際子集
  以本 lane props_ops.csv 統計為準，先送 bb＋c7，bd 只送 0x06 形。

## P3：暫緩

- c1（5B [eid][u8]，語義未定案；凍結窗 ORIG 僅 1–4 例）。
- bd 多形（0x1d/2a/2b/…，47 例未解碼）。
- bb 85B "cdur" pickle 變體（3 例）。
- 0007 tail pickle 條目動態化（421→454/761）：待 c1/bd 多形解碼後另 lane。

## 驗收建議

- 單測：golden 對照 ORIG 錨1 的 4 條 bb（木弓1104/短弓1103/kind2 pos5…）逐欄位
  （props_ops.csv 逐包欄位可直接作 fixture）。
- E2E：真機入世界後 client 持續 ack >60s（對照凍結窗 5m13s 斷線基準）。
