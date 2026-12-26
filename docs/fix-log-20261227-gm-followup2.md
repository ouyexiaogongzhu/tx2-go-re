# fix-log 2026-12-27 — gm-followup2（auditgmfollow 5 條 findings）

- 分支：`feat/gm-followup2` @ base `3f934c2`，worktree `/home/vincent/rea-work/tx2-go-re-wt-gmfollow2`
- 依據：Qwen4 審計 `reports/obs-v3.2/auditgmfollow.md` findings 1-5
- 範圍：僅 4 檔（server_core.go、server_gm.go、types.go、server_gm_stubs_test.go）＋本 log；
  不改 protocol.json／golden；不 push、不重啟。
- ponytail：最小 diff，重用既有 spawnedPersistLoad/Save 慣例，無新抽象。

## 修正內容（finding → 位置 → 做法）

| # | finding | 位置（修後行號） | 做法 |
|---|---|---|---|
| 1 | wander 後 patrol 以 no+pos<1m 匹配失敗 → append 重複列（重啟生雙怪）【已重現】 | `spawnedPersistRow` 加 `EID int32`（types.go:1432）；`gmSpawnedPersistRowSave` 寫入 row.EID 並兩段匹配（server_gm.go:1245-1261）：先精確 eid，後 `gmPersistRowLegacyMatches`（server_gm.go:1284-1297）——同 no＋錨點（wander 不改 Home，重啟後 row.EID 過期也靠它）；無錨點舊列保留 no+pos<1m。`gmSpawnedPersistRowRemove` 同步改用同一識別（server_gm.go:1299-1319） | row 存 eid＋錨點 fallback，無 eid 舊列兼容 |
| 2 | `TestGMSpawnExplicitYHonored` 空洞（stub 環境 terrainY=0） | server_gm_stubs_test.go:385-406 | 測試改用 `RegisterTerrainPoints(7, {3,6.5,4})` 造非零地形（6.5），先斷言 fixture 本身 terrainYAtSrc(7,3,4)=6.5；「explicit y=0 kept, not terrain 6.5」子測具識別性 |
| 3 | `loadSpawnedOnce` 不還原 Patrol/Rest/Route/Persist（LeashM 硬編碼 30） | server_core.go:1843-1848 | 載入時還原 `LeashM: row.Patrol`、`RestWindow/RestFrom/RestTo`、`Route`、`Persist: true`（在 persist 檔內即已持久化） |
| 4 | 壞 y（`y=abc`）被當顯式 0 | server_gm.go:74-86 | `hasY` 時 ParseFloat 失敗 → `gmWriteResult(ok:false, bad_request)`＝HTTP 400，不再靜默成 0 |
| 5 | persist 檔 RMW 無鎖、WriteFile 非原子 | server_core.go:2273-2301（`spawnedPersistMu`＋temp+rename）；server_gm.go:1221-1222、1300-1301（兩個 RMW 點上鎖） | 包 mutex 序列化 load-modify-save；存檔改 `path+".tmp"` 寫入後 `os.Rename`，rename 失敗清 tmp 並回 error（既有失敗測試路徑仍會回報） |

## 測試（全部實跑，go1.26.0 @235）

新增／修改（server_gm_stubs_test.go）：
- `TestGMPersistRowEIDStableAfterWander`（F1，即審計附錄 A 反例的正規化）
- `TestGMPersistRowLegacyCompat`（F1 舊列兼容×3：無 eid 有錨點／無錨點／重啟後 eid 過期）
- `TestGMSpawnExplicitYHonored`（F2 改造，見上）
- `TestGMLoadSpawnedRestoresFields`（F3，含載入後 writeback 不重複列）
- `TestGMSpawnBadYRejected`（F4）
- `TestGMPersistSaveAtomicAndLocked`（F5 sanity：16 併發 patrol 後仍 1 列、無 .tmp 殘留）

實跑結果：
- `go build ./...` → BUILD_OK
- `go test ./internal/server -run 'GM|Gm' -count=1` → **22/22 PASS**（含既有 17 條；原寫 16 係筆誤，auditgmfollow2 §4 更正）
- `go test ./internal/server -count=1` → 僅 `TestCheckBoatsLoopBodyGolden` 紅（base 既有紅，非本切片引入）
- `go test -race -run 'GMPersistRow|GMLoadSpawned|GMSpawnBadY|GMSpawnExplicitY'` → PASS
- gofmt：4 個修改檔在 base 3f934c2 即非 gofmt-clean（全 repo 既有狀態），本 diff 未引入新格式問題

隔離副本紅測矩陣（工作樹副本 /tmp/gmf2-red 逐項還原，副本已清）：

| 還原項 | 測試 | 結果 |
|---|---|---|
| R1：row 匹配還原為 no+pos<1m | TestGMPersistRowEIDStableAfterWander | **紅** ✓ |
| R1b：同上 | TestGMPersistRowLegacyCompat | **紅** ✓ |
| R2：`!hasY` → `y == 0` | TestGMSpawnExplicitYHonored | **紅** ✓（F2 修前紅、修後綠，空洞已釘死） |
| R3：boot 還原移除 | TestGMLoadSpawnedRestoresFields | **紅** ✓ |
| R4：y 解析還原為 `y, _ :=` | TestGMSpawnBadYRejected | **紅** ✓ |

## 揭露與風險

- F5 的紅測限制：鎖與原子寫無法以單機單寫者測試可靠釘紅（丟失更新需多寫者競態、截斷寫需 crash 注入）；
  `TestGMPersistSaveAtomicAndLocked` 為 sanity 綠測，正確性以源碼審查為準（mutex 恰涵蓋 save/remove 兩個 RMW 點，
  save/remove 是 `spawnedPersistSave` 僅有的兩個生產呼叫者）。
- F3 副作用：row.Patrol 現被原樣還原——明確設 patrol=0（still）的列重啟後維持 still（此前會被硬編碼 30 蓋掉）。
  實機 `data/spawned/spawned_1..5.json` 每列都帶 patrol（40/20/…），無 patrol 缺列，無回歸風險。
- F1 邊界：同 no＋同錨點的多隻 persist 怪（同點重 spawn 且都 persist）在無 eid 可比時，fallback 會命中第一列；
  eid 精確匹配優先，正常操作（eid 唯一）不受影響。審計時已存在的重複列檔不會被本修正自動清併（下次以 eid 命中第一列更新）。
- boot 還原後怪 `Persist=true` → 對其 patrol/rest/route 會回寫 persist 檔（auditgmfollow finding 3(b) 的靜默不寫盤一併消除）。
- x/z 非數值輸入仍靜默為 0（既有行為，不在本次 findings 範圍）。

## 退修修正（auditgmfollow2 FAIL：LeashM data race，2026-12-27）

- 審計：`reports/obs-v3.2/auditgmfollow2.md` §4——`go test -race -run 'GM|Gm'` 在
  `TestGMPersistSaveAtomicAndLocked` 觸發 DATA RACE：寫 `server_gm.go:1358`（`m.LeashM = patrol`，無鎖）
  vs 讀 `:1229`（`Patrol: m.LeashM`，`gmSpawnedPersistRowSave` 內）。race 本體為既有缺陷（base 3f934c2 同現）；
  本 slice 交付的併發測試自身必紅，而 fix-log 只報了排除此測試的 -race 子集——本節補記並修復。
- 根因：GM handler 對 `monsterRec` 欄位的寫點全部在 `monstersMu` 之外；F5 的 `spawnedPersistMu`
  只保護檔案 RMW，不涵蓋欄位寫。前審 finding 5 文字已涵蓋「patrol 對 m.LeashM 的寫入…無鎖」，
  原 fix-log 未明文宣告此欄位寫 race 仍存在——於此補正（auditgmfollow2 §5 缺口 3）。
- 修法：`monstersMu.Lock/Unlock` 包住 server_gm.go 全部 GM handler 欄位寫點（22 行新增、4 行改寫，無新抽象）：
  - `gmSetSpawnedPersistQuery`：`m.Persist`（含 save/remove 呼叫）
  - `gmSetSpawnedPatrolQuery`：`m.LeashM`
  - `gmSetSpawnedRestQuery`：`m.RestWindow/RestFrom/RestTo`
  - `gmBatchSpawnedQuery`：`persist_on`/`persist_off` 的 `m.Persist`
  - `gmSetSpawnRouteQuery`：`m.Route`（clear 與 set 兩處）
  - 鎖序安全性：`monstersMu → spawnedPersistMu` 單向，`spawnedPersistMu` 恆為葉鎖（其僅有兩個取得點
    `gmSpawnedPersistRowSave`/`gmSpawnedPersistRowRemove` 內不再取得 `monstersMu`），無反向嵌套、無死鎖。
- 實跑結果（go1.25.11 @235，本次全部實跑）：
  - 修前重現：`go test -race -run 'GM|Gm'` → FAIL（DATA RACE，:1358/:1229，與審計一致）
  - `go build ./...` → BUILD_OK
  - `go test -race -run 'GM|Gm' ./internal/server -count=1` → **PASS（全 GM 集，0 DATA RACE）**
  - `go test -race ./internal/server -count=1` → 仍紅，但紅集全部為**既有**非 GM race
    （server_login.go、server_core.go、server_actcode.go 等；server_gm.go race 幀修前 8 → 修後 0；
    與 base stash 重跑的紅集逐一對照，差異僅運行間 flaky 子集，非本修正引入）
  - 還原驗證：`git stash` 還原本修後同指令重跑 → `TestGMPersistSaveAtomicAndLocked` 復紅（DATA RACE），
    證明紅由本修消除（還原態即修前基準 b53b294）
- 文件出入更正（auditgmfollow2 §1 出入 A）：工單文字列 `server_entity.go`，實際該檔未被改動；
  第 5 檔（F1 的 `EID int32` 欄位）在 **types.go**。

## 未驗證項

- 實機 boot（真 TW2_ROOT、真地形、真 spawned_*.json）端到端「變更 survives 重啟」：未跑（不重啟服務）。
  單元層以 `TestGMLoadSpawnedRestoresFields`＋`TestGMPersistRowLegacyCompat`（restart-stale eid 情境）覆蓋。

## 回滾

```
cd /home/vincent/rea-work/tx2-go-re-wt-gmfollow2
git log --oneline -1          # 找本切片 commit
git revert <commit>           # 或：git reset --hard 3f934c2（分支未 push 前提下）
```
