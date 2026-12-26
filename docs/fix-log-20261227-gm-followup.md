# fix-log 2026-12-27 — GM follow-up（auditgmstub 4 條非阻塞 findings）

- 任務：修 Qwen4 審計 `reports/obs-v3.2/auditgmstub.md` §5 findings 1–4，並處理 §6 INCONCLUSIVE 的 createdAt 項。
- 基線：`17585db`（integration/w3-20261224，feat/gm-stubs 已併入）。
- 分支／worktree：`feat/gm-followup` @ `~/rea-work/tx2-go-re-wt-gmfollow`。
- 遵守 ponytail：最小 diff，重用現成 `spawnedPersistSave`／`gmWriteResult` 慣例，不新增抽象。

## 變更清單

| # | Finding | 修正 | 位置 |
|---|---|---|---|
| F1 | spawn_area 失敗仍回 HTTP 200 | handler 改為 `res.OK==false` 時 `WriteHeader(400)`，body 維持 `ok:false` | `server_gm.go` `gmSpawnAreaHandler` |
| F2 | patrol/rest/route 只改 memory，不回寫 persist row | 新增 `gmPersistSpawnedRow(m)`（Persist 怪才寫），四個變更點（patrol／rest／route set／route clear）同步回寫 `spawned_<space>.json`；失敗在 msg 附 `(persist failed)`；`gmSpawnedPersistRowSave` 改回傳 error 並在失敗時 `slog.Printf`（不再靜默吞） | `server_gm.go` `gmSetSpawnedPatrolQuery`／`gmSetSpawnedRestQuery`／`gmSetSpawnRouteQuery`／`gmSpawnedPersistRowSave` |
| F3 | ownSpaces 守衛被移除（空 slice panic 風險） | `space==0` 時先查 `len(s.ownSpaces)==0` → 回 `ok:false, error:"bad_request"` | `server_entity.go` `gmSpawnMonsterEx` |
| F4 | 顯式 y=0 被地形覆蓋 | `gmSpawnMonsterEx` 新增 `hasY` 參數：`!hasY` 才用 `terrainYAtSrc`，顯式 y（含 0）以請求為準；`gmSpawnHandler` 以 `q.Get("y")!=""` 判定；area spawn 與 legacy `gmSpawnMonster` 傳 `hasY=false`（行為不變，仍貼地） | `server_entity.go`／`server_gm.go` |

## INCONCLUSIVE 項（createdAt/creator）

- `spawnedPersistRow.CreatedAt/Creator` 欄與 `gmSpawnedRowsJSON` 的 rows 回報**在 base 17585db 已存在**
  （types.go:1442-1443、gmSpawnedRowsJSON、gmSpawnedPersistRowSave 均寫入）。
- 未解的只剩 boot 載入怪保留 row.CreatedAt：需改 `server_core.go` `loadSpawnedOnce`
  （從 row 解析 createdAt／creator 填入 monsterRec）。**server_core.go 不在本次授權檔案清單，
  不入本次**，留待後續工單（3 行層級：time.Parse + 兩個欄位賦值）。

## 測試

新增／改（`server_gm_stubs_test.go`，表驅動）：
- `TestGMSpawnAreaHandlerFailureIs400`（F1）
- `TestGMSpawnedOpsPersistRoundtrip`（F2，patrol/rest/route 三子測，驗證 json 回寫）
- `TestGMSpawnedOpsPersistFailureReported`（F2，寫檔失敗 → msg 含 `persist failed`）
- `TestGMSpawnOwnSpacesGuard`（F3）
- `TestGMSpawnExplicitYHonored`（F4，y=5/y=0/未傳 y 三子測＋handler 層 y=0）
- 既有 7 個 `gmSpawnMonsterEx` 呼叫點補 `hasY` 參數（語意不變）。

實跑結果（go1.26.0，235）：
- `go build ./...` → BUILD_OK。
- `go test ./internal/server -run "GM|Gm" -count=1 -v` → 16/16 PASS。
- 全套件 `go test ./internal/server -count=1` → 僅既有紅 `TestCheckBoatsLoopBodyGolden`
  （base 17585db 同紅，非本切片引入）。

## 發現的既有行為（未改，僅記錄）

`config.EnvStr` 會對 env 值 `ToLower`，故 `TW2_SPAWNED_DIR` 大寫路徑會被小寫後另建目錄
（`internal/config/config_impl.go:76`）。測試因此改用小寫路徑構造失敗場景。屬既有行為，
超出本工單範圍，未動。

## 回滾

```
cd ~/rea-work/tx2-go-re/src
git worktree remove ../tx2-go-re-wt-gmfollow --force
git branch -D feat/gm-followup
```
（或 `git checkout 17585db -- src/internal/server/{server_gm.go,server_entity.go,server_gm_stubs_test.go}`）
