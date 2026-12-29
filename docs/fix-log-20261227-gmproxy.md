# fix-log 2026-12-27：tw2gm 補齊 9 條 ORIG GM proxy 路由（feat/gmproxy @e1fa094）

- 主機／路徑：235 `/home/vincent/rea-work/tx2-go-re-wt-gmproxy`（worktree，分支 `feat/gmproxy`，基線 `e1fa094`）。未 push、未重啟任何服務。GM 復刻切片①（缺口盤點：`reports/obs-v3.2/gm-parity-inventory.md` §4A）。

## 變更清單

1. `src/cmd/tw2gm/main.go`（+9 行，僅 mux() 註冊，無新抽象／旗標）：
   - gather（GET 列表，併入既有 gather 群）：`/gm/api/scenemap` → `handleGatherList("/gm/api/scenemap", "scenes")`。
   - 轉發（handlePost 群，method+path+query+body 原樣轉發）：`/gm/api/spawned/patrol`、`/gm/api/spawned/rest`、`/gm/api/spawned/batch`、`/gm/api/spawned/route`、`/gm/api/spawned/snap_y`、`/gm/api/spawn_area`、`/gm/api/ratemul`、`/gm/api/npc/models`。
   - method 判定依據（inventory 標 inferred 者，以 server 端 handler 實作裁定）：server 端 handler 一律不檢查 method、皆讀 `r.URL.Query()`（`src/internal/server/server_gm.go:362`（npc/models 忽略請求）、`:534-573`（spawned/*、scenemap、spawn_area）、`:572`（ratemul））；語義上 6 條寫入走轉發、ratemul/npc/models 回傳非陣列 JSON（gather 會丟掉資料鍵）故走轉發（沿用既有 `/gm/mapimg/`、`/diag` 以 handlePost 轉發 GET 的慣例），scenemap 回 `{ok,scenes:[…]}` 陣列故走 gather 合併。
2. `src/cmd/tw2gm/proxy_routes_test.go`（新增，96 行）：表驅動 `TestGMProxyRoutesForward`，httptest 假後端記錄命中（method/path/query/body），9 子測試逐一斷言 (a) 非 404 (b) 後端收到同 path／method／query（寫入含 body 原樣）(c) 響應為後端 JSON（scenemap 子測試另驗回傳 JSON 含 `"scenes"` 陣列，即 gather 合併後資料鍵，見 proxy_routes_test.go：91）。

## 驗證（235 實跑，PATH=$HOME/go/bin）

1. 紅（補路由前）：`go test ./cmd/tw2gm -count=1` → FAIL，9 子測試全數 `content-type "text/html; charset=utf-8"`——補前這些路徑落入 `/` → `handleUI`（前綴 `/gm/` 命中）回 console HTML 頁，後端零命中（註：非 404，故測試另以 JSON content-type＋後端命中為實質紅燈）。
2. 綠（補路由後）：`go test ./cmd/tw2gm -count=1 -v` → `--- PASS` 9/9，`ok tx2/cmd/tw2gm 0.064s`。
3. `go build ./...` → exit 0。`git diff --check` → 乾淨。

## 範圍與回滾

- 未動 `server_core.go` GM handlers、`protocol.json`、golden、console 頁（票 2/3 範圍）；原有 45 條註冊與用例不變（總 54＝45＋9）。
- 回滾：worktree 內 `git revert <sha>` 或 `git checkout e1fa094 -- src/cmd/tw2gm/main.go && rm src/cmd/tw2gm/proxy_routes_test.go`。
- 已知限制：ratemul 依 Go server 現行 handler 僅讀（無 ORIG func27 的 SetAllMultipliers 寫入面），proxy 以雙向轉發涵蓋 GET/POST，server 端補寫入時無需再改 proxy。
