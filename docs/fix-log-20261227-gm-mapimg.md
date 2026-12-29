# fix-log 2026-12-27 — GM console /gm/mapimg/index.json 404

- branch: `fix/gm-mapimg`（base `7e42506`，worktree `tx2-go-re-wt-mapimg`）
- 觸發：obs-v3.2 GM console 實頁 E2E smoke（`tx2/reports/obs-v3.2/gm-console-e2e.md` 異常 #1）

## 根因

`gmMapImgHandler`（`src/internal/server/server_gm.go`）經 `terrainResDirPath()`
（decompile-verified `terrainResDir @ 0xb50590`）解析目錄：`TW2_TERRAIN_RES` 未設時取
`$TW2_ROOT/res`。實測 cluster（tw2gate pid 1258729）`TW2_ROOT=~/rea-work/tx2-go-re`、
未設 `TW2_TERRAIN_RES`，而 `res/` 不存在，資產實際在 `data/mapimg/`（index.json + webp）。

復現（現行 run，未動 cluster）：
`curl "http://127.0.0.1:18092/gm/mapimg/index.json?token=***"` ->
`404 mapimg: open ~/rea-work/tx2-go-re/res/index.json: no such file or directory`

## 修法（最小 diff，`server_gm.go`）

新增 `gmMapImgDir()`：env 指向存在的目錄 -> 維持原行為；`<root>/res` 缺失時 fallback
`$TW2_ROOT/data/mapimg`（`TW2_ROOT` 也未設則 `data/mapimg`）。handler 只改一行
`dir := gmMapImgDir()`。不動 `terrainResDirPath()` 本體（`server_grid.go:870` 地形
res 仍走原解析）與 obs-run.sh（in-code fallback 對所有啟動路徑生效，選它）。

## 測試

- 新增 `src/internal/server/server_gm_mapimg_test.go`：
  `TestGmMapImgHandlerFallsBackToDataMapimg`（res 缺失 -> data/mapimg fallback 200）、
  `TestGmMapImgHandlerKeepsEnvDir`（TW2_TERRAIN_RES 指向存在目錄 -> 行為不變）。
  `go test ./internal/server/ -run GmMapImg` -> 2/2 PASS。
- 回歸：`go test ./internal/server/` 全包僅 `TestCheckBoatsLoopBodyGolden` FAIL，
  該失敗在 base `7e42506`（stash 後重跑）同樣存在，屬既有 golden 失敗，與本修無關。
- `go build`、`go vet ./internal/server/` OK。

## 生效

現行 run（obs-7e42506）跑舊 binary，curl 仍 404；下次以本分支重建後的 run 生效
（obs-run.sh 不需改）。上線驗證：
`curl "http://127.0.0.1:18092/gm/mapimg/index.json?token=***"` 應回 index.json 內容。

## 回滾

`git revert` 本 commit 即可；改動僅 `server_gm.go`（+20 行 helper）+ 新測試檔。
