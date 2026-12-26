# fix-log 2026-12-27 — GM spawned persist createdAt/creator（feat/gm-createdat @191d874）

## 工單
auditgmstub 未驗項：spawned persist row 無 `createdAt`/`creator`，boot 載入怪無法區分 GM 生成與原始世界怪。

## 現況核對（191d874）
- `gmSpawnMonsterEx`（server_entity.go:53）spawn 時已寫 `CreatedAt: time.Now(), Creator: creator`。
- `gmSpawnedRowsJSON`（server_gm.go:1150）與 `gmSpawnedPersistRowSave`（server_gm.go:1210）已回報/寫入兩欄（`"2006-01-02 15:04:05"` 格式，沿用當時碼風）。
- 缺口：(1) `loadSpawnedOnce`（server_core.go:1811）boot 載入不還原兩欄 → rec 永遠零值；(2) HTTP spawn handler creator 寫死 `"gm"`，無參數來源。

## 變更（最小 diff）
1. `server_core.go` loadSpawnedOnce：每列還原 `m.Creator = row.Creator`；`row.CreatedAt` 以 `time.Parse("2006-01-02 15:04:05", …)` 成功才設 `m.CreatedAt`（舊 row 缺欄/空值 → 零值，不報錯，json.Unmarshal 對缺欄自然給零值）。
2. `server_gm.go` gmSpawnHandler：新增 `creator` query 參數，空值回落 `"gm"`（本 server 無 GM 登錄態，參數即 creator 來源）。

## 測試（internal/server/server_gm_createdat_test.go，新增）
- `TestGMSpawnPersistCreatedAtCreator`：handler 帶/不帶 creator → persist row 兩欄正確；`gmSpawnedRowsJSON` 與檔案值不漂。
- `TestGMLoadSpawnedRestoresCreatedAtCreator`：spawned_7.json 含新式 row（兩欄齊）＋舊式 row（缺欄）→ loadSpawnedOnce 後新式 rec 還原 bob/2026-12-27 10:00:00，舊式零值無錯。
- 陷阱備註：`config.EnvStr` 會把 `TW2_SPAWNED_DIR` 值轉小寫，測試目錄須全小寫（不能 `t.TempDir()`，內嵌大寫測名）；全域 `monsters` registry 需清理避免影響 registry-delta 測試。

## 驗證實跑
- `go build ./...` → OK
- `go test -run 'GM|Gm' ./internal/server -count=1` → ok 0.651s
- `go test -race -run 'GM|Gm' ./internal/server -count=1` → ok 7.669s（無 boats、無 data race）

## 回滾
`git revert` 單 commit，或 branch `feat/gm-createdat` 直接棄用（base 191d874 未動）。
