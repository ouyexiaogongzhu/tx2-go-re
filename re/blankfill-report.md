# BLANKFILL 報告（blankfill-20261221）

任務：掃 extract/decompiled 全隊列偽代碼空白率 → 定向 zword/Ghidra 升級 blank/defer-only → REA-NEEDED 清單。
Gate：`CF gate: rea-blankfill-20261221 count=0 opposing=false`（無前例，屬新問題；依據 pk-2a58e54e gapfill2）

## 總數（4339 個 .c，re/blank-pseudo-inventory.tsv）

| class | 數 | 判定 |
|---|---|---|
| blank（<120 字） | 45 | 全部 analysis_status=complete → TINY-COMPLETE（accessor/空閉包本體就咁大） |
| defer-only | 289 | 全部係 Go deferred Unlock 閉包（sync Mutex Unlock 177／RWMutex Unlock 42／RWMutex RUnlock 41／tracedMutex Unlock 29）→ DEFER-CLOSURE，結構上完整 |
| normal | 4005 | 主函數主體在場（例：aoi Space.Len 主體有 lockSlow+defer 註冊+讀 objects） |
| **可升級（UPGRADED）** | **0（0/334，0%）** | |
| **REA-NEEDED** | **0** | |

## 升級驗證（為何 0%）

1. **跳 cache 重 decompile**：fresh store `.zword-bf`（非原 .zword，排除 cached artifact no-op）＋ `--budget-ms 600000`，334 條入面抽 28 條覆蓋全部 8 個 binary（tw2server/mini/dbmgr/cluster/team/game/gate/map）× 兩類 → **28/28 byte-identical**（`re/blankfill-verify.tsv`）。輸出係 deterministic，同 gapfill2（pk-2a58e54e）結論一致且更強：唔止 cache no-op，重分析本身都 no-op。
2. **獨立 Ghidra headless**（非 zword 路徑）：tw2dbmgr.exe `-import -noanalysis` + `MkFuncDecompile.java`（地址 0x534fc0 blank／0x539ce0 defer-only；ImageBase=0 實測）→ 同 zword 同語義但更差（`return;`／裸 func_0x 命名）。zword（底層 Ghidra）已喺 parity 天花板，無第三級 cheap 升級路。同類失敗兩次即停（rule ⑧），未試第三次。

## 為何 REA-NEEDED=0

- 45 blank：`complete`＋細體積＝analyzer 最終答案，唔係 truncation（例 `Envelop.Err` 回欄位、`tRows.Close` 回 0）。
- 289 defer-only：`defer mu.Unlock()` 編譯出嚟嘅閉包，真身就係 Unlock 調用；ir=partial 只係「arguments inferred」註記，唔係缺主體。
- **review-pilot 嘅「21% 空白／5 條 len=0」前提已過時**：被點名嘅 aoi Space.Stats/Tick/VisibleOf/sortByOrder/sortedSeen 主函數自 12-16 01:53 起就有 1570–3061 字主體（mtime 實測）。pilot 量嘅係 JSON 內 `decompilation.pseudocode`（呢批檔全部係空）而唔係頂層 `pseudocode` 欄。深度閱讀時要用頂層 `pseudocode`。

## 管道定位（對照 zword-ghidra-rea-pipeline 四級）

- 級1（zword 查）與級2（Ghidra 定點補編）：對呢 334 條已證實無增益，唔使再做。
- 級3（REA）：應該留畀「主函數真係缺主體」嘅案例——本次掃描冇發現任何一條（normal 類全部有 substantive body）。下一輪 REA 需求應該由 parity/協議對照（唔係空白率）驅動。
- 訓記：qwen 草稿引用偽代碼時，讀頂層 `pseudocode` 欄；defer-only 判定要語義級（prologue/epilogue 剝離後剩 Unlock），文字級「defer」會漏（zword 輸出係 `sync___Mutex__Unlock(...)` 唔係 `defer`）。

## 產物

- `re/blank-pseudo-inventory.tsv`（4339 行，class＋upgrade_status 欄）
- `re/blankfill-verify.tsv`（28 條 fresh-store no-op 驗證）
- `re/blankfill-pilot/*.new.c`（4 條 pilot 重 decompile 證據）
- `tools/blankfill_scan.py`／`blankfill_pilot.py`／`blankfill_verify.py`（可重跑；scan 冪 Verbatim 分類器）
- 驗證用暫存 `.zword-bf`、ghidra 測試 project `bfblankfill` 已清理
