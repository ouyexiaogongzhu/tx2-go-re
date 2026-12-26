# fix-log 2026-12-26 inworld D1（進場黑洞：PreEntryDone guard 吞怪物 createEntity）

## 邏輯
- 症狀（`reports/inworld-triage-monsters.md` §4，本 run 未觸發的真缺陷）：進世界瞬間
  `PreEntryDone=false`，dispatch guard（server_grid.go:108-110）丟棄同 space AoI 事件，
  但 aoi/space.go `reconcileLocked` 已先標 seen → OnEnter 只在狀態變化觸發 →
  進場 150m 內 spawned 怪（`StormIn=false`，世界入口風暴不補，server_npc.go:40 D10）
  的 createEntity 永久不送。
- 依據：同報告 §5 建議「PreEntryDone=true 後對玩家 entry 強制 re-reconcile（清 seen），
  避免 NPC 風暴重複（pairKey dedup 或只補怪）」。本實作取「只補怪＋精準清 seen」最小切面。
- 修法（3 檔 +55 行，ponytail 最小 diff）：
  - `src/internal/aoi/space.go`：新增 `Unsee(oID, ofID)`（雙向清一對 mutual
    seen/observers 連結，讓下次 reconcile 重觸發 OnEnter；hook 條件查 `o.seen`）+18 行。
  - `src/internal/server/server_grid.go`：新增 `Server.d1ReentryReconcile(p)`——掃 world 內
    `Sess==nil && !StormIn && 同 space && dist2≤aoiR2` 的怪，逐一 Unsee，再對玩家 entry
    同位 `sp.Move`（reconcileLocked 重跑）＋ `dispatch()`（現行 0x06 createEntity 通道，
    與移動路徑同一送出形，走既有 guard/pairKey dedup）+33 行。StormIn 實體跳過
    （風暴已送，重觸發會重複）；已送達對的 seen 保留 → 重入世界（guard 未關）時為
    no-op，天然冪等。
  - `src/internal/server/server_login.go:2855`：`sess.PreEntryDone = true` 後呼叫
    `s.d1ReentryReconcile(e)` +4 行。
  - 不採 `sp.Remove＋Add`：Remove 會對視界內全部實體（含風暴已送的 NPC、其他玩家）
    排 OnLeave/OnEnter → LeaveAoI 噪音與 NPC 重複。
- 順手（coverage.json rework R6「census 註解漏列 dispatchIE:1065 第二呼叫點」）：
  `tools/golden_census.py` HANDLER 錨點註解補一行——dispatchIE(:1027) 兩呼叫點
  onBaseAppPacket :309 ＋ onBaseAppPacketLocked :892（本樹 e8cd465 行號；審計快照寫 :1065）。
  純註解，不影響行為。

## 測試（TDD 紅→綠；harness 仿 parity3_dispatch_test.go＋直建 aoi.Space＋loopback UDP 捕幀）
- T1 `TestD1EntryBlackHoleRepaired`（src/internal/server/d1_inworld_test.go）：
  - 重現（未修，斷言仍 0）：PASS——log "black hole reproduced: monster createEntity
    still unsent after PreEntryDone=true"。
  - 修法契約（斷言恰 1 幀）：未修時 build fail `s.d1ReentryReconcile undefined`（RED）。
  - 修正後：PASS——PreEntryDone=false 相位 sent=0（G2 guard 保持靜默）；true 後
    sent=1，且 UDP 捕得幀與 `BuildCreateEntity(WireEID=101, type=6, 0x06)` 位元組級一致。
- T2 `TestD1HealthyPathMovementDelivers`（健康路徑，修正前後皆 PASS）：PreEntryDone=true、
  怪 200m 入場 sent=0；`gridSyncPos` 移玩家至 100m → sent=1，幀含正確 WireEID。
  佐證報告結論「本 run sent=0 係出生點 150m 內無怪，移動路徑本身健康」。
- `go build ./...` OK。
- `go test ./internal/server/... ./internal/aoi/... -count=1`：唯 FAIL
  `TestCheckBoatsLoopBodyGolden`；`git stash -u` 後於乾淨 e8cd465 重跑同樣 FAIL
  → 既有紅，與本票無關。./internal/aoi 無測試檔。
- gofmt：新增行零差異（server_grid.go/server_login.go 既有非 gofmt-clean 處與基線相同）。

## 數據
- 分支 `fix/inworld-d1`（worktree `tx2-go-re-wt-d1`，基線 e8cd465）；未 push、
  未 merge、未重建/重啟。commit＝本分支唯一 commit
  （`git -C /home/vincent/rea-work/tx2-go-re-wt-d1 log --oneline -1`）。
- 變更：程式/工具 4 檔 +56 行（space.go、server_grid.go、server_login.go、
  golden_census.py）＋新檔 src/internal/server/d1_inworld_test.go＋本檔。
- 風險：`d1ReentryReconcile` 每次世界入口掃 world 一次 O(N)（N=怪+NPC+玩家；
  本 run 3253 怪），成本級別同 `aoiLeave` 既有的 worldValues 掃描；送出幀全走
  dispatch 現行 guard/dedup 路徑，無新幀形。回滾：revert 本分支唯一 commit
  （無資料/協議變更）。
- 環境註記：build 走 `TMPDIR=/home/vincent/tmp-go`（沿 c5 票 quota 對策）。
