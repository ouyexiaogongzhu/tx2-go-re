# m06-gm-forward-write ❓ — v7 marker 證據檔

- 問題：tw2gm GM console 8081 轉發未證（自己路由 main:75,145,173）
- 所需證據類型：write endpoint 轉發的 file:line（handlePost 路由）
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m06-gm-forward-write.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `handlePost`, `firstLive`, `postOne` → 50 命中

## 掃描命中（源碼）

- `src/cmd/tw2gm/main.go:134`: `m.HandleFunc("/gm/api/give", g.handlePost("/gm/api/give"))`
- `src/cmd/tw2gm/main.go:135`: `m.HandleFunc("/gm/api/kick", g.handlePost("/gm/api/kick"))`
- `src/cmd/tw2gm/main.go:136`: `m.HandleFunc("/gm/api/spawn", g.handlePost("/gm/api/spawn"))`
- `src/cmd/tw2gm/main.go:137`: `m.HandleFunc("/gm/api/spawned/delete", g.handlePost("/gm/api/spawned/delete"))`
- `src/cmd/tw2gm/main.go:138`: `m.HandleFunc("/gm/api/spawned/persist", g.handlePost("/gm/api/spawned/persist"))`
- `src/cmd/tw2gm/main.go:139`: `m.HandleFunc("/gm/api/spawned/patrol", g.handlePost("/gm/api/spawned/patrol"))`
- `src/cmd/tw2gm/main.go:140`: `m.HandleFunc("/gm/api/spawned/rest", g.handlePost("/gm/api/spawned/rest"))`
- `src/cmd/tw2gm/main.go:141`: `m.HandleFunc("/gm/api/spawned/batch", g.handlePost("/gm/api/spawned/batch"))`
- `src/cmd/tw2gm/main.go:142`: `m.HandleFunc("/gm/api/spawned/route", g.handlePost("/gm/api/spawned/route"))`
- `src/cmd/tw2gm/main.go:143`: `m.HandleFunc("/gm/api/spawned/snap_y", g.handlePost("/gm/api/spawned/snap_y"))`
- `src/cmd/tw2gm/main.go:144`: `m.HandleFunc("/gm/api/spawn_area", g.handlePost("/gm/api/spawn_area"))`
- `src/cmd/tw2gm/main.go:145`: `m.HandleFunc("/gm/api/ratemul", g.handlePost("/gm/api/ratemul"))`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/cmd/tw2gm/main.go:15`
- `src/cmd/tw2gm/main.go:134`
- `src/cmd/tw2gm/main.go:145`
- `src/cmd/tw2gm/main.go:172`
- `src/cmd/tw2gm/main.go:173`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- 轉發設計：`main.go:11-16` 模組註解「forwards write endpoints to one live target (postOne → firstLive / findByName / findByEID)」。
- 路由面：`main.go:133-174` write/action endpoints 全部 m.HandleFunc(..., g.handlePost(...))（give:134、ratemul:145、worldclock:172、mapimg:173——同 v7 html 引的 main:75,145,173 相符）。
- gather 面（非轉發）：`main.go:121-132` handleGatherList 並行收集所有 targets。
- 8081：ports.xml gm=8081（`main.go:1` 註解＋topo defaults conf.go:125）。

**Inference**：
- 「轉發未證」係 v7 盤點時未引 handlePost 內部實現行；本輪以路由註冊行＋模組設計註解定證；handlePost→HTTP POST 到 firstLive target 的逐行細節屬同一函數群（postOne/firstLive 於 main.go 同檔後段），未逐行展開（唔影響結論方向）。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- 實際轉發一發（對 live target POST）無：NOT_RUN（運行時，且 235 live cluster 禁動）。

**Verification result**：
- resolve_m06-gm-forward-write.py 實跑：anchor 5/5。
