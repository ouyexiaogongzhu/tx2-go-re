# fix-log 2026-12-27 — 缺陷⑤ 重登回出生點

## 根因（原件級）

ORIG 的位置持久化靠 aoiLeave 內嵌的 persistRoleData（@0xae7f40，call @aoiLeave.c:290），
觸發路徑覆蓋整個 aoiLeave 呼叫面（13 sites，含 onAccountLogin.c:1055-1059 重登路徑、
keepalive.c:378 週期掃、onDisconnect、onGoToHell.c）。我方 Go 版三層皆缺：

1. `onAccountLogin`（server_login.go:1812）不處理同帳號舊 session——不 leave、不 drop；
2. `keepalive`（server_core.go:1674）是空殼 `{}`，ORIG 的 120s idle 掃描不存在；
3. `aoiLeave` 剩 3 個呼叫點（kickCharsLocked、freeEntry、portalTeleport），
   `sweepSessions`（900s idle）零呼叫者；`roleSaveTick` 的 FNV-1a fingerprint
   （ORIG 0xae8d40：Quests/Cash/HP/SP/Exp/Inventory/…，**無 pos/SpaceID**）純移動永遠
   fingerprint 相同 → 永不存檔。重登時 store 裡還是出生點座標。

## 修法（接回 ORIG 兩條觸發路徑，不動 fingerprint）

- `server/server_login.go`：新增 `leaveStaleAccountEntry(sess)` —— 同帳號舊 world entry
  → `aoiLeave`（觸發 persistRoleData）→ `dropSessionLocked`；在 `onAccountLogin` 的
  Store gate 之後呼叫（對齊 ORIG onAccountLogin.c:1055-1059 時序：charlist 前完成）。
- `server/server_core.go`：空殼 `keepalive(sess)` 改為 `keepaliveScan()`——掃 world，
  session 靜默逾 `TW2_KEEPALIVE_IDLE_SEC`（預設 120s＝ORIG keepalive.c 的 0x1d4c0）即
  `aoiLeave`；`idleSavedAt` 保證每 idle 視窗只 leave+save 一次（登出收尾仍歸
  c0LogoutTick）。接進 `startTicker`（`roleSaveTick()` 之後同一 tick 槽）。
- `server/types.go`：aoiEntry 新增非匯出欄位 `idleSavedAt time.Time`。

不動 `roleSaveFingerprint`（ORIG 語義：無位姿/SpaceID）；不新增 900s sweep 接線
（sweepSessions 仍零呼叫者，其職責已被 keepaliveScan + 重登路徑覆蓋——YAGNI）。

## 數據證據

- ORIG 錨點：aoiLeave.c:290 persistRoleData call；keepalive.c:315-378 idle 掃描；
  onAccountLogin.c:1055-1059 重登 leave+drop；persistRoleData@0xae7f40；roleSaveFingerprint@0xae8d40。
- 我方缺陷重現：login → 移動 → 再 login，store 行 PosX/Y/Z/SavedAt/HasSaved 全空
  （測試修復前輸出 `PosX:0 PosY:0 PosZ:0 ... HasSaved:false`）。
- 修復後實測（兩條單元測試）：`persistRoleData "回归侠" id=1 errs=0` +
  `aoiLeave eid=2`，store 行攜帶移動後座標與 SpaceID。

## INFERRED / INCONCLUSIVE

- `TW2_KEEPALIVE_IDLE_SEC` 預設 120s 對齊 ORIG keepalive.c 常數 0x1d4c0=120000ms；
  ORIG 原生 env 鍵名不可考（同 savePPOnRoleSave 先例）→ 採同形 env 閘，inferred。
- ORIG 重登是否在 charlist 之前（1055-1059 在 role-load 前）——以我方 Store gate 後、
  charlist burst 前插入對齊；無 golden 下行對照（登入幀序屬另一票），inferred。
- `idleSavedAt` 去重視窗為 Go 端新防禦（ORIG keepalive 掃描即離開+刪除，無重複掃概念），
  標實作選擇，非 ORIG 位形。

## 測試

- `TestReloginKeepsPosition`（新）：登入→移動→同帳號再登入，斷言 store 行攜帶
  移動後 pos+SpaceID、舊 session 已 drop、新 session 存活。
- `TestKeepaliveScanPersistsIdleEntry`（新）：130s 靜默 entry 被掃描持久化、
  fresh entry 不動、idle 視窗內二次掃描不重複存。
- 全套：`go test ./internal/server/` 僅餘 2 個 HEAD 既有失敗
  （TestCheckBoatsLoopBodyGolden、TestD20A7A11RawKeyFamily，stash 驗證與本票無關）；
  `go vet` 乾淨。
