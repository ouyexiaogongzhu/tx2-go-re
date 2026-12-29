# m02-dialog-open-timing ❓ — v7 marker 證據檔

- 問題：dialog.sqlite 開啟時機❓，無顯式 Open 呼叫點
- 所需證據類型：sqlite 開啟呼叫鏈的 file:line（lazy load 路徑）
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m02-dialog-open-timing.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `dialogdb`, `dialog.sqlite` → 21 命中

## 掃描命中（源碼）

- `src/internal/dialogdb/dialogdb.go:1`: `// Package dialogdb loads index/dialog.sqlite (BW-CKS dialog-data-pipeline`
- `src/internal/dialogdb/dialogdb.go:11`: `package dialogdb`
- `src/internal/server/server_dialog.go:22`: `"tx2/internal/dialogdb"`
- `src/internal/server/server_dialog.go:153`: `if t := dialogdb.Greeting(placeID); t != "" {`
- `src/internal/server/server_dialog.go:158`: `if n := dialogdb.Name(placeID); n != "" && n != roleName {`
- `src/internal/dialogdb/dialogdb.go:1`: `// Package dialogdb loads index/dialog.sqlite (BW-CKS dialog-data-pipeline`
- `src/internal/dialogdb/dialogdb.go:4`: `// tx2/tools/dialog/build_dialog_sqlite.py from cdata_rows.`
- `src/internal/dialogdb/dialogdb.go:7`: `// 老夫子=317) maps to dialog.sqlite npc.id 'quest:<placeID>' /`
- `src/internal/dialogdb/dialogdb.go:47`: `filepath.Join(root, "dialog.sqlite"),`
- `src/internal/dialogdb/dialogdb.go:48`: `filepath.Join(root, "data", "dialog.sqlite"),`
- `src/internal/dialogdb/dialogdb.go:49`: `filepath.Join(root, "index", "dialog.sqlite"))`
- `src/internal/dialogdb/dialogdb.go:52`: `"data/dialog.sqlite",`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/internal/dialogdb/dialogdb.go:62`
- `src/internal/dialogdb/dialogdb.go:65`
- `src/internal/dialogdb/dialogdb.go:73`
- `src/internal/dialogdb/dialogdb.go:184`
- `src/internal/server/server_dialog.go:153`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- dialogdb.Load 是唯一開檔點：`dialogdb.go:62-68`（loaded 單次守衛）＋`dialogdb.go:73` sql.Open(mode=ro)；候選路徑 `dialogdb.go:42-58`（TW2_ROOT 三式＋相對四式＋絕對 fallback）。
- 開啟時機＝lazy：Greeting/Name 每次先 Load()（`dialogdb.go:183-184`、`:191-192`）；生產呼叫鏈 `server_dialog.go:153`（npc dialog 查詢）→ dialogdb.Greeting → Load → sql.Open。
- 「無顯式 Open 呼叫點」係查詞錯位：Open 喺 dialogdb 包內，server 側只見 Greeting/Name。

**Inference**：
- 首查失敗容忍（first miss tolerated → empty DB，dialogdb.go:61 註解）：開檔失敗唔會 crash，dialog 退回 npcdata role name greeting（server_dialog.go:146-157）。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- 運行時證明（DB 實際載入 row 數）無：NOT_RUN（屬執行期驗證，非本靜態標記範圍）。

**Verification result**：
- resolve_m02-dialog-open-timing.py 實跑：anchor 5/5 命中。
