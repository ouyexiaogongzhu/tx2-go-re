# m10-tlnavg-header-only ⚠️ — v7 marker 證據檔

- 問題：tl.navg 僅 24B 疑空圖
- 所需證據類型：檔案實際 bytes＋parser 對 header-only 的行為 file:line
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m10-tlnavg-header-only.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `tl.navg`, `parseNavg` → 12 命中

## 掃描命中（源碼）

- `src/internal/navgrid/navgrid_test.go:66`: `// tl.navg: header only (0 blocks) — pure header, no error.`
- `src/internal/navgrid/navgrid_test.go:67`: `dim, _, grids, err = parseNavg(navData(t, "tl.navg"))`
- `src/internal/navgrid/navgrid_test.go:30`: `dim, cellM, grids, err := parseNavg(navData(t, "jn.navg"))`
- `src/internal/navgrid/navgrid_test.go:51`: `dim, cellM, grids, err = parseNavg(navData(t, "hq.navg"))`
- `src/internal/navgrid/navgrid_test.go:67`: `dim, _, grids, err = parseNavg(navData(t, "tl.navg"))`
- `src/internal/navgrid/navgrid_test.go:75`: `_, _, grids, err := parseNavg(navData(t, "bs.navg"))`
- `src/internal/navgrid/navgrid_test.go:121`: `if _, _, _, err := parseNavg(tc.in); !errors.Is(err, tc.want) && err != tc.want {`
- `src/internal/navgrid/navgrid_test.go:129`: `if _, _, _, err := parseNavg(badIdx); err != errIdx(0x2710) {`
- `src/internal/navgrid/stubs.go:54`: `// parseNavg decodes one .navg image per Load.c. It returns the header dim,`
- `src/internal/navgrid/stubs.go:56`: `func parseNavg(b []byte) (dim int, cellM float64, grids map[[2]int]*Grid, err error) {`
- `src/internal/navgrid/stubs.go:119`: `dim, cellM, grids, err := parseNavg(b)`
- `src/internal/navgrid/stubs.go:153`: `dim, cellM, grids, err := parseNavg(b)`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/internal/navgrid/navgrid_test.go:66`
- `src/internal/navgrid/navgrid_test.go:67`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- 檔案實測：`data/nav/tl.navg` = 24 bytes（與 v7 盤點「僅24B」一致）。
- parser 行為：`navgrid_test.go:66-70` characterization test 釘死——tl.navg header only（0 blocks）、parseNavg 無 error、dim=100、grids=0；即 header-only 係合法輸入，唔會令 map 載入失敗。
- 同族對照：`navgrid_test.go:24-64` jn.navg（590 blocks）/ hq.navg（48 blocks）正常解析——得 tl 一檔係 header-only。

**Inference**：
- 「疑空圖」的靜態判讀：24B＝純 header 無障礙記錄；係 ORIG 資產本身如此（天牢圖無 nav 資料）定導出缺陷，語料外無法判——靜態範圍內結論止於「檔案如此、loader 容忍」。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- ORIG 側 tl 對應原始檔重引無：NOT_RUN；運行時 walkability fallback 行為（G3）實測無：NOT_RUN。

**Verification result**：
- resolve_m10-tlnavg-header-only.py 實跑：檔案 24B ✓；anchor 2/2。
