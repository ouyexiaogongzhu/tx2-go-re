# fix-log 20261229 — gate-red harness 修復＋Fix2 返工統合

版本基線：`8d61ea1`（分支 `fix/zombie-session-reap`）
CF：`pk-4a90d8ee`（FINDING：gate 基線已紅）、`pk-1d2d6cb2`（HANDOFF：Fix2 返工候選）

## §1 TestCheckBoatsLoopBodyGolden — harness sort-branch 公式錯誤

### 邏輯（根因／修法）
- 根因：`GoldencheckBoats_test.go:344` 計算公式
  `wantSort := tc.npcCount > 0 && checkBoatsSortBranch(tc.npcCount)` 的 `npcCount > 0`
  閘門與兩件事矛盾：
  1. ORIG mirror 語義（同檔 :126 註釋）：`if ((int64_t)v11 <= 8) sub_465602(...)`
     —— v11=0 滿足 0<=8，sort branch 照入；
  2. golden 表自身（:313）：`{"empty_npcs", false, 0, ..., true}` wantSort=true。
  `npcs_error_passthrough` 行（npcsErr=true, wantSort=false）證明正確閘門條件是
  「npcsErr early-exit」，而非「count>0」。
- 修法（一行）：`wantSort := !tc.npcsErr && checkBoatsSortBranch(tc.npcCount)`。
  8 條 golden 行全部手工覆核通過。產品碼零改動
  （`checkBoatsSortBranch` 是測試內部 mirror，其實作 `n <= 8` 正確）。

### 數據（證據）
- 修復前失敗（確定性，兩樹相同）：
  `GoldencheckBoats_test.go:346: empty_npcs: insertion-sort branch = false, want true`
  —— 2026-12-28 staging 隔離區＋2026-12-29 11:44 產品樹唯讀診斷跑。
- 血緣：此測試檔 last touched `7fcd001`（自稱 "pass full gate"），為 `64810d5` 祖先；
  公式與表由同檔自相矛盾 → 該測試自我離職以嚟確定性失敗，
  「基線變紅無人知」流程缺口見 `pk-4a90d8ee`。
- 修復後：`--- PASS: TestCheckBoatsLoopBodyGolden (0.00s)`（2026-12-29，產品樹）。

## §2 TestD20A7A11RawKeyFamily — 0x99 handler 升級後測試 body 契約漂移

### 邏輯（根因／修法）
- 根因：equip 四連修（`e7b7920`→`ea5467f`→`5eea003`→`46466ee`，全部晚於測試 last
  touched `968e7d9`，其後至 HEAD 計 122 commits）將 `onExchangeInvEqu` 由
  sig-inferred stub 升級為 decompile-derived handler：`parseExchangeInvEqu`
  （server_sync.go:604） rejects len 4..6（ORIG v6<7 branch；「无法解析（不动手）」
  @0xd16330），reject 路徑在 `e.Signal++` 之前 return。家族測試對所有 key 使用
  合成 body `u32le(1)`（4 bytes）→ 0x99 parse 失敗 → Signal 唔郁。
- 產品端行為有證據支撐（decompile＋golden-1222＋equip golden 測試釘死 parse 形狀）
  → **唔改產品碼**；改測試：0x99 改用受接受的 3B 形 `{0,0,0}`
  （page=0, pos=0, part=0 < 0xa → parse ok → Signal++），恢復家族測試原契約
  「dispatch 可達性」。其後 `exchangeInvEquState` 因背包／裝備皆空而空閘 reject
  （@0xd10218），無 burst、無狀態改動——與 ORIG 一致。
- 其餘 22 個 key 逐一核實仍係 sig-inferred stub（無條件 `Signal++`，無 parse 閘）
  → 0x99 修正後全家族應齊 Pass（已實測驗證）。

### 數據（證據）
- 修復前失敗（確定性）：
  `d20_dispatch_keys_test.go:350: IE 0x99 did not reach its handler (Signal 3->3)`
  —— 0x93/0x94/0x95 已各貢獻 1 次 Signal（3），0x99 無；測試 log 顯示
  `onExchangeInvEqu: tag="" len=4` 有被調用（dispatch 可達，parse 閘擋住）。
- pickaxe 時序：`git log -S "onExchangeInvEqu"` → 四個 equip 修復皆
  `968e7d9` 之後（`git merge-base --is-ancestor` 逐一驗證）。
- 修復後：`--- PASS: TestD20A7A11RawKeyFamily (0.14s)`（2026-12-29，產品樹）。
