# m09-gjson-silent-load ❌ — v7 marker 證據檔

- 問題：item_attr 等靜態數據 ❌零載入日誌
- 所需證據類型：載入路徑的 file:line＋路徑上無 log 的靜態結論
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m09-gjson-silent-load.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `item_attr`, `itemdata` → 193 命中

## 掃描命中（源碼）

- `src/internal/protocol/stall_golden_test.go:8`: `//	build_stall_full(0x1005, 1, 0, 3, 4001, price=120)  [item_attr fields]`
- `src/internal/protocol/stall_golden_test.go:31`: `// item_attr.json 4001: name=红花散 type=4 stype=1 pr=120 rpr=30 wt=20`
- `src/internal/server/charlist_orig_golden_test.go:29`: `// itemdata loads item_attr.json from TW2_ROOT at package init; tests run`
- `src/internal/server/charlist_orig_golden_test.go:35`: `if _, err := os.Stat(filepath.Join(root, "data", "item_attr.json")); err != nil {`
- `src/internal/server/charlist_orig_golden_test.go:36`: `t.Skipf("item_attr.json not reachable from %s: %v", root, err)`
- `src/internal/server/atk_range_orig_test.go:11`: `// the repo root data/item_attr.json.`
- `src/internal/server/server_gmchat.go:343`: `// data/item_attr.json (items[].name / .id).`
- `src/internal/server/server_gmchat.go:348`: `path := config.EnvStr("TW2_ITEM_ATTR", "data/item_attr.json")`
- `src/internal/server/server_gmchat.go:351`: `return 0, fmt.Errorf("item %q not numeric and item_attr.json unreadable", spec)`
- `src/internal/server/server_gmchat.go:360`: `return 0, fmt.Errorf("item_attr.json parse: %v", err)`
- `src/internal/server/server_gameplay.go:3493`: `// data/item_attr.json (9,379 ids) has NO 7000-7999 ids; loot.json`
- `src/internal/itemdata/catalog.go:1`: `// itemdata loads the client item catalog (item_attr.json exports).`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/internal/itemdata/catalog.go:28`
- `src/internal/itemdata/catalog.go:67`
- `src/internal/itemdata/catalog.go:78`
- `src/internal/server/charlist_orig_golden_test.go:29`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- 載入時機：`catalog.go:28` func init() { load() }——package init 靜默載入；`charlist_orig_golden_test.go:29` 註解同證「itemdata loads item_attr.json from TW2_ROOT at package init」。
- 載入路徑：`catalog.go:55-76`（loaded 守衛→候選路徑 item_attr.json/exports/data 逐個 os.ReadFile(:67)，失敗靜默 continue）→ buildCatalog(:78)。
- 負向檢查：src/internal/itemdata 全包 grep log 呼叫 = 0 條 → 載入路徑零日誌屬實（❌零載入日誌 靜態成立）。
- 其他靜態數據同構：dialogdb（m02 lazy）、navgrid（m10）載入路徑同樣無 per-file 載入 log。

**Inference**：
- 「零載入日誌」唔係缺陷證據，係靜默設計（載入失敗亦靜默，靠上游gmchat 錯誤回傳 server_gmchat.go:343-360）；v8 標記語義應讀做「無 observability」而唔係「無載入」。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- 載入成功率實測（235 live 日誌核對）無：NOT_RUN（禁動 live cluster）。

**Verification result**：
- resolve_m09-gjson-silent-load.py 實跑：負向 grep 完成（log=0）；anchor 4/4。
