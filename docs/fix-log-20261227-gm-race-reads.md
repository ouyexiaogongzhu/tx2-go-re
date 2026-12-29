# fix-log 2026-12-27 — GM handler／AI tick 殘餘無鎖讀（auditgmf2b §3 F-A～F-D）

- 分支 `fix/gm-race-reads`（base `4c2d4c0`）；worktree `~/rea-work/tx2-go-re-wt-gmrace2`。
- 依據：`~/rea-work/tx2/reports/obs-v3.2/auditgmf2b.md` §3（4 條殘餘無鎖讀點，should-fix）。

## 變更（ponytail 最小 diff，3 檔）

| ID | 位置 | 修法 |
|---|---|---|
| F-A | `src/internal/server/server_gm.go` `gmSetSpawnedRestQuery` | Unlock 前以 `restWindow := m.RestWindow` 快照，return 改用快照（與 RestFrom/RestTo 同形） |
| F-B | 同檔 `gmSpawnedRowsJSON` | 欄位拷貝（含 `Patrol: m.LeashM`）整段移入 `monstersMu.RLock` 區；排序改對 `[]gmSpawnedRow` 值切片（行為等價：同樣 EID 升冪、同樣過濾 Dead） |
| F-C | 同檔 `removeSpawnedMonster` | `m.Persist` 讀取包 RLock 快照（`removeMonsterEntity` 內部自取 Lock，故先解鎖再呼叫） |
| F-D | `src/internal/server/server_monsterai.go` :174/:357/:446 | 三處 `m.LeashM` 讀取包 `monstersMu.RLock` 取局部值。呼叫圖核對：`monsterAIStep` 僅由 `monsterAITick`（RLock 快照後、鎖外）呼叫，`monsterHomeStep`/`monsterFleeStep` 僅由 `monsterAIStep` 呼叫，無呼叫者持鎖 → 無嵌套死鎖 |

另新增 `src/internal/server/audit_probe_test.go`（探針 `TestGmRaceProbeRestReadUnlocked`／`TestGmRaceProbeListReadUnlocked`，取自 auditgmf2b 附錄 F.1）：pin F-A/F-B，防讀點回歸。

## 驗證（235，go1.26.0 工具鏈，全部實跑）

1. **Base 真紅（修前）**：`go test -race -run TestGmRaceProbe ./internal/server -count=1`
   → 2 FAIL：F-A DATA RACE write :1409 / read :1417；F-B write :1386 / read :1201。
2. **修後探針綠**：同命令 → `ok`。
3. **GM 全集**：`go test -race -run "GM|Gm|Monster" ./internal/server -count=1` → 39/39 PASS（3 連跑一致）。
4. **`go build ./...`** → OK。
5. **全量 `-race`**：`server_gm.go`/`server_monsterai.go` 幀 0；剩餘 22 個 DATA RACE／6 FAIL（BoatsGolden、B8Guide、KeyStamp、C3 等）為審計 §2/§6 已列 base 既有非 GM 項，非本 diff 檔案。
6. **隔離副本還原驗真紅**：`git archive HEAD` → /tmp 副本，還原兩檔為 `4c2d4c0` 版，探針 → 2 FAIL（同 #1 幀）；副本測後已清除。

## 回滾

`git revert <本 commit>`（單 commit）；或 `git checkout 4c2d4c0 -- src/internal/server/server_gm.go src/internal/server/server_monsterai.go && git rm src/internal/server/audit_probe_test.go`。

## 邊界與未解風險

- 未動 protocol.json／golden／測試基準。
- 既有無鎖面未擴大處理（auditgmf2b §3 末段既有備註：`gmSnapSpawnedYQuery` 鎖外寫 `m.Pos[1]`、AI tick 鎖外寫 Pos/Called/CalledAt）——屬既有更大課題，不在本票。
- `gmSpawnedPersistRowRemove` 內部讀 `m.Space`/`m.EID` 等仍鎖外（audit F-C 括註）——本票僅修 `m.Persist` 讀點；其餘欄位（EID/Space/MonsterNo/Home）註冊後不變，Persist 寫側已全上鎖。
- 讀點殘餘揭露：本 fix-log 即審計 §4 注5 建議的「讀點殘餘見 auditgmf2b §3」補述，F-A～F-D 已全數處理。
