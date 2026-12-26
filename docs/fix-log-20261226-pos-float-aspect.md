# fix-log 2026-12-26 pos-float-aspect（重登位置回初始點＋入世界模型≠卡片）

## 缺陷 1：重登後位置回到初始點（remotedb float64 編碼截断）

### 邏輯
- 症狀：實機帳號 v 角色 id=11 重登後回到初始點；`data/tw2.db characters` posX=7.81611851720852e-321、posY=4.94065645841247e-324、posZ=NULL。
- 根因：`src/internal/remotedb/wire.go` `float64bytes(v)` 用 `uint64(v)`（數值截断）而非 `math.Float64bits(v)`；接收端 `getVal` tagFloat 用 `math_Float64frombits` 解。→ 寫 1582.0 變成「整數 1582 的位元型」= denormal 7.816e-321（bits 0x62e=1582）；1.0 → bits 1 = 4.94e-324。任何經 tw2remote/tw2dbmgr 寫回的 REAL 參數都被破壞（store `UPDATE characters SET posX=?,...` 走 remotedb wire，`store_impl.go:1861/1947/1983`）。
- 修法：一行——`binary.LittleEndian.PutUint64(b[:], math.Float64bits(v))`。
- 測試：`TestFloat64EncodeDecodeRoundTrip`（+36 行，`internal/remotedb/wire_roundtrip_test.go`）——1582.0/1.0/-302.5/0.5 經 `encodeStmt→decodeStmt` round-trip 必須位元相等。
- RED（修前）：`got 7.816e-321 bits=0x62e, want 1582 bits=0x4098b80000000000`；`got 5e-324 bits=0x1, want 1`；-302.5 → NaN；0.5 → 0。前兩項與 DB 壞值位元型完全一致（缺陷單元級重現）。
- GREEN（修後）：PASS。

### 數據（受影響列）
- 全庫僅 `characters.posX/posY` 受影響（4 行；posZ 有一列 NULL 不受力）。
- 壞值可逆還原公式（本票未動 DB，只寫方法）：把 REAL 欄 8-byte 位元當 uint64 讀出 → 即原 float 的截断整數（例：7.816e-321 的 bits=1582 → 原 posX=1582.0）；還原需在 live DB 停寫窗口執行，另行派工。
- 風險掃描：remotedb wire 上其他 float64 參數——store 全部 UPDATE 以 int64/string 為主，REAL 欄僅 characters.posX/posY/posZ（`store_impl.go:1242` schema）；讀路徑（fnum→getVal→Float64frombits）本來就正確，不受影響。

## 缺陷 2：角色界面男、遊戲內女（世界入口 d6 aspect 硬編 15 零）

### 邏輯
- 症狀：帳號 v 角色 id=11/12 首選卡片 aspect 由 `aspectFromEquipCharlist(c.Equipment)` 依裝備算出（男模）；世界入口 d6 送 15B 全零 → 客戶端入世界換成默認模。
- 依據：`server_login.go` d6 送出點 `mk(0xd6, make([]byte, 15))`；卡片同源函數 `aspectFromEquipCharlist`（charlistDetailRow 0082 用同一來源）。
- 修法：新 helper `entryAspect15B(appearanceHex, equips)`——stored appearance 有非零 15B 用其，否則 `aspectFromEquipCharlist(e.Equipment)`（`e.Equipment` 型別即 `[]store.EquipSlot`，直接傳，不擴抽象）；d6 送出點改用 helper。
- 測試：`TestEntryAspect15BMatchesCharlistCard`（+35 行，`internal/server/entry_aspect_test.go`）——id=11 裝備 4 件（2197/2198/2196/1089）產出的 15B 必須 == aspectFromEquipCharlist 且 ≠ 15 零；另驗 stored 非零 15B 優先、全零 fallback。
- RED（修前，stub 精確重現舊行為 15 零）：`got 000000000000000000000000000000, want 940895089608000041040000000000`。
- GREEN（修後）：PASS。

### 同源檢查（派工要求）
- `sendAvatarAttributes`（server_core.go:1865 `sendDelayedOwnProps` 活呼叫）只送 158/160|0x40 通道屬性流＋shapeshift(0,0)＋rolename/exp/cash/speed/lv，不含 aspect/d6——無需改。

### 風險（重要）
- **d6 送出點所在函數 `sendOrigWorldAttrPush` 自 D12（2026-12-21，減幀定案）起在主線為 UNUSED（log-only byte-shape 參考；grep 全 src 無呼叫者；部署中的 guide-dialog build `wt-guide-dialog` 同樣無呼叫者）**。本修復使該參考函數與卡片同源一致（依派工規格），但活路徑入口 bundle（`autoEnterAfterCreate`）目前不送 d6——若下次實機覆核「入世界模型」症狀仍在，下一 suspects 是 0xed shapeshift（`BuildChanShapeshift`）與 golden replay 幀，應另開工單。
- 派工單因果（「世界入口属性流 3274 是活路徑」）與源碼現狀不符，已如實記錄；本票不改活路徑（避免擴 diff 觸 golden replay 敏感區）。

## 數據
- 分支 `fix/pos-float-aspect`（自 `integration/w3-20261224` HEAD `4ea0322` 開出，worktree `tx2-go-re-wt-posaspect`）；未 push、未 merge、未重建、未重啟 cluster。
- diff：tracked 2 檔 +23/-4（wire.go 1 行；server_login.go helper + d6 點）；新測試 2 檔 71 行。
- `go build ./...` OK；`go test ./internal/remotedb/... ./internal/server/... -count=1`：唯一 FAIL=`TestCheckBoatsLoopBodyGolden`，已用 `git stash` 在 pristine `4ea0322` 重跑確認為基線紅（與本次無關）。
- `python3 tools/golden_registry_gate.py` EXIT=0。
- 回滾：`git revert <commit>`（單 commit）；或 `git checkout 4ea0322 -- src/internal/remotedb/wire.go src/internal/server/server_login.go` + 刪兩個測試檔。
