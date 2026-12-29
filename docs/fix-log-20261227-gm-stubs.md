# fix-log 2026-12-27 — gm-mon server 端 stub 補真（worktree feat/gm-stubs @ 3ea89ee）

Qwen4 審計 `tx2/reports/obs-v3.2/auditgmmon.md`：console mon tab（feat/gm-mon @a223570）
前端接好但 server 端仍是 canned-OK stub，票 2「實頁生成一隻怪並在 canvas 看到標記」不可能過。
本切片只動 server 端；不改前端、不改 tw2gm 代理、不動 protocol.json/golden。
ponytail 最小 diff：全部重用 repo 現成資料源與基建，無新抽象。

## 現成基建（全部重用，未新造）

- 怪目錄：`internal/monsterdata`（`All()/Total()`，data/monsters.json 1912 rows）
- 場景：`LoadZones()/ZoneForSpace()`（server_zone.go；data zones json，fallback defaultZones）
- 世界狀態：全域 `monsters` registry（G12，boot loadSpawnedOnce + gm spawn 都註冊在此）
- 刪除：`removeMonsterEntity`（server_c2r2.go — LeaveAoI broadcast＋registry drop）
- 持久化：`spawnedPersistLoad/Save`（server_core.go — spawned_<space>.json，與 boot 載入同格式）
- 地形高：`terrainYAtSrc`（server_grid.go — wdf → navgrid nearest → 0）

## 各路徑前後行為

| 路徑 | 前（stub） | 後（真） |
|---|---|---|
| `/gm/api/scenes`、`scenemap` | `gmScenes()` 回 `[]` | 本 process ownSpaces 逐 space 一頁：zone roster 命中回 zone no/name，未命中回 `spaceN`（process 確實擁有該 space，非造數） |
| `/gm/api/catalog`、`monsters` | `gmMonsterCatalogRows()` 回 `[]` | `monsterdata.All()` 全量（id/name/lv/prototype） |
| `/gm/api/spawned` | `gmSpawnedRowsJSON()` 回 `[]` | registry 全量非 Dead 怪：eid/space/SpaceName/x,y,z/anchor/patrol(LeashM)/no/name/lv/prototype/persist/createdAt/creator/rest/route，按 eid 排序 |
| `/gm/api/spawn` | 只讀 no/lv，座標欄位丟棄 | 表單欄位 no/lv/space/x/y/z/persist 全接（欄位名對齊 gmmon 前端 monSpawn()）；新 `gmSpawnMonsterEx`：顯式 space/pos、y=terrainYAtSrc、registry＋world entry＋grid.noteCreated、persist=1 寫 spawned_<space>.json |
| `/gm/api/spawn_area` | `Spawned=count`（拿請求數冒充） | rect x1/z1..x2/z2 內以 minGap 隨機撒點（≤200、30×count 嘗試上限），逐隻真 spawn；`Spawned=len(EIDs)`＝registry 實增、`Failed=count-spawned` |
| `/gm/api/spawned/delete` | 無條件 `ok:true count:1` | eid+space 查 registry；removeSpawnedMonster＝persist row 移除＋removeMonsterEntity＋worldDelete；查無 → `ok:false error:not_found` ＋ HTTP 400 |
| `/gm/api/spawned/persist` | 無條件 ok | 設 monsterRec.Persist 並同步 spawned_<space>.json（on 存 row / off 刪 row，同 no+1m 內視為同隻——spawnedPersistRow 無 eid 欄位） |
| `/gm/api/spawned/patrol` | 無條件 ok | LeashM=patrol（≥0 驗證，負值/查無 → 400） |
| `/gm/api/spawned/rest` | 無條件 ok | RestWindow/From/To 寫入 rec，spawned rows 如實回 |
| `/gm/api/spawned/route` | 無條件 ok | points JSON → rec.Route（`SpawnRoutePoint[]`）；空 points＝清路線；壞 json → 400 |
| `/gm/api/spawned/snap_y` | 無條件 ok | 該 space 全怪 Pos[1]=terrainYAtSrc 並同步 world entry；無怪或無地形高 → `ok:false` ＋400（不假成功） |
| `/gm/api/spawned/batch` | 無條件 ok count:1 | action 先驗：僅 `persist_on/persist_off/del`；items=[{eid,space}] 逐隻套用，Count＝實際 done；未知 action → `ok:false error:"unsupported"` ＋ HTTP 400 |

非 OK 統一走新 `gmWriteResult`：HTTP 400 ＋ `{ok:false,msg,error}`，假成功不再發生。

## 仍無法實作／刻意不做

- **boot 載入怪（spawned_*.json）的 createdAt/creator 為空**：boot 路徑不帶這些欄位
  （spawnedPersistRow 有欄位但 G12 boot 載入未填），只對 GM 新生成怪填 now/"gm"。
- **heightManual/TerrainY/HeightSrc/AutoY/Yaw 欄位**：spawned rows 回 0/空——無現成
  per-monster 高度手動狀態，不為面板造數；snap_y 即時算 terrainYAtSrc。
- **monsterdata 在 `go test` cwd 為 internal/server 時載不到 data/monsters.json**
  （init 時 TW2_ROOT 未設、loaded 旗標無法重置）：目錄測試只驗 shape
  （rows==Total、id>0、name 非空）；實機 boot（正確 cwd/TW2_ROOT）回真 rows。

## 測試

- 新增 `server_gm_stubs_test.go`（表驅動＋httptest handler 級）：
  scenes 真清單、catalog shape、spawn 座標/space/creator/createdAt 落 rows＋world entry、
  spawn 缺 no → 400、patrol/rest/route/persist 寫入 rows、persist file roundtrip、
  delete 真移除（registry＋world）、查無 eid 不假成功、spawn_area 實數與 registry 增量一致、
  batch 三 action＋未知 action `error:"unsupported"`＋HTTP 4xx、snap_y 無地形不假成功。
- `go build ./...`：PASS（go1.26.0）
- `go test ./internal/server -run 'GM|Gm' -count=1`：`ok tx2/internal/server`
- 全套 `go test ./internal/server -count=1`：見回報（已知紅 boats 除外）

## 回滾

worktree `tx2-go-re-wt-gmstub`（feat/gm-stubs，base=3ea89ee）：
`git revert <commit>` 或 `git reset --hard 3ea89ee`；無資料檔改動（spawned_*.json 只在
TW2_SPAWNED_DIR 執行期寫，repo 內 data/ 未動）。
