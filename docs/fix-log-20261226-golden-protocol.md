# fix-log 2026-12-26 golden → protocol.json（GP-04～GP-12）

## 邏輯
- 主線：Golden 1222 全量分類賬本＋`protocol.json` v2（families 上行 36／下行 145）＋四份 L1 觀測資產＋防漂移測試與閘。
- 真相四層：L0 原件（sha 鎖 `d8c16d73…`）→ L1 四資產（`golden/golden-inventory|protocol-variants|state-transitions|behavior-cases.json`，生成器 `tools/golden_assets.py`）→ L2 `protocol.json`（只收 long_1222；bc01 缺席）→ L3 `reports/coverage.json`＋sync test。
- 三組分母不相加：long_1222（72,054，主分母）／short_37（3,278，版本未對齊，僅入 inventory）／attr（另計）。
- 口徑 R2 v1.1：上行 `prefix4|len` 36；下行 `9c01` ack 1＋op|len 119 形＝120、`9801|len` 2、22 個 `00xx`（78 幀）＋`a4ff`×1＝23 → 145。
- 審計（Qwen4 GP-09）：PASS（有條件），資料層 0 反例；文字層 2 條（A6 99.8%→99.98%、全場非 b8 2,159）已修；A1 分子不可重現 → 改標 unverified。退修 `46a0200`（D11 `b801|19` handler→enableEnt:886）、`3ec5d58`（資產重生 v1.3）；GP-09.1 delta PASS（0 反例）。
- 閘：`src/internal/server/protocol_families_sync_test.go`（4 測）＋`tools/golden_registry_gate.py`（D2 深核：absent→skip exit 0、sha≠→exit 2、族差→exit 1）。
- 另一修：GP-11 `case 0xc5`（見 `fix-log-20261226-uplink-c5.md`）。

## 數據
- 分支 `chore/golden-census`：`97698d8` → `474f39a` → `46f24dd` → `46a0200` → `3ec5d58` → `cdafc2f`；合併 `35e96e8`（接著 `a8626fe`）；push github。
- census OK：72054 frames（up 31087／down 40967），logical 21209／22863，families 36+145=181。
- 測試（235 實跑）：`TestFrameWireMapSyncWithCode`、`TestProtocolJSONRegistryFields`、`TestProtocolFamiliesShape`、`TestProtocolCrossFileSHA`、`TestGoldenInventoryFileSHA`、`TestGoldenL1Invariants`、`TestGP110xC5SwitchChannelRoute` 全 PASS。
- 報表：`~/rea-work/tx2/reports/{golden-rules-v1.1,1.2,1.3.md, coverage.json, golden-w3-gp09-audit.*, golden-w3-gp09-delta.*, golden-w3-gp11-dispatch-audit.md, golden-w4-gp10-test-design.md, golden-w5-gp12-submission.md}`。
- 缺口：G8（short_37 s2c b801×5 版本漂移）、G9（bc01 golden 僅上行）、A1 分子 unverified、live instances 無 L0、handler 空欄 145、R6 census 註解。
