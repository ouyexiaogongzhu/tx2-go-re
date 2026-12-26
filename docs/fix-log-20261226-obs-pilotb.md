# Fix Log — OBS v3.2 Pilot B (進世界與 AOI) 事實事件 + 規則器

- 日期：2026-12-26
- 分支：`obs/pilotb-facts`（worktree `tx2-go-re-wt-obs-pilotb`，base `255f24c` = `integration/w3-20261224` HEAD）
- 任務：MAP task `task-94b6c3ef-bc75-44c8-948a-7d2d926adaa8` 子項「試點 B L2 式實作」
- 規格：`reports/obs-v3.2/pilot-b-rules.md`（12 條 R-ENT＋10 種事件契約＋7 項已知缺陷）
- 邊界：只記不改行為；不改 protocol.json/golden；不 push/merge/restart；與 L2 軸（`obs/l2-facts`）合併隔離（新包 `obs/entrules`＋新檔 `obs/facts_ent.go`，未動 obs 既有檔）

## 1. 新增檔案

| 檔案 | 內容 |
|---|---|
| `src/internal/obs/facts_ent.go` | `FactsWriter`：結構化 JSON 行事實輸出（`TW2_FACTS_B_FILE`，預設 `run/facts-ent.jsonl`，`off` 停用）；每行帶 `EventCtx` 六鍵（obs.Tracker：session_id/session_epoch/character_ref/action_id/attempt_id/event_seq）；character_ref 為 salted digest，帳號/角色名/密碼/key 不落檔；寫入失敗吞掉（觀測不拖垮進程） |
| `src/internal/obs/facts_ent_test.go` | 必填鍵、seq 單調、epoch 穩定、原名不洩漏、路徑 env 三態 |
| `src/internal/obs/entrules/entrules.go` | 純函式規則器 `Check(facts []Fact) → map[string]Verdict{PASS,FAIL,UNKNOWN,NOT_RUN}`，R-ENT-01..12；缺必要事件→UNKNOWN、零樣本→NOT_RUN、已證實 FAIL 不被 UNKNOWN 覆蓋 |
| `src/internal/obs/entrules/entrules_test.go` | 表驅動六組：正控全 PASS／拒控（驗證失敗不進場）／14 例注入故障（缺 own entity、bundle 缺幀、孤兒 leave、雙註冊、NaN pos、seq 跳號、evtAppend 截斷、reconcile 重入、pre_entry 回滾、可見集合越界/跨space/forced 豁免、radius NaN、抑制缺 reason）／缺事件 UNKNOWN＋FAIL 不掩蓋／空流 NOT_RUN／頭 9 幀資產回放 |

## 2. 埋點修改（records-only，無行為分支讀取）

| 檔案 | 事件 | 位置（改後行號近似） |
|---|---|---|
| `server_login.go` | `entry_requested` | `selectCharacterImpl` 入口（defer span.End() 後） |
| `server_login.go` | `entry_decision` deny×4 | blank_name（不回包路徑也記）/no_char/banned/not_your_char |
| `server_login.go` | `entry_poll_no_replay` ×2 | c3_dedupe 抑制、entity_live_poll（D8） |
| `server_login.go` | `entity_registered` | aoiEnter 後（eid/space_id/pos/valid）；valid=finiteness（R-ENT-07 證據） |
| `server_login.go` | `entry_bundle_sent` | autoEnter paced 計畫（frames 標籤 0005/0006/0008/0008_tod/0007/0080_flag6/9c33/9ed；docHasHead 抑制時記 suppressed+reason） |
| `server_login.go` | `pre_entry_done` | `sess.PreEntryDone = true` 處 |
| `server_login.go` | `pos_updated` ×2 | onAvatarUpdate（avatar_update）、onC2SSubSlot（c2s_subslot），before/after/source/valid |
| `server_grid.go` | `aoi_enter`/`aoi_leave` | dispatch 迴圈每 event |
| `server_grid.go` | `dispatch_suppressed` ×4 | pair_dedup/missing_entry/cross_space/pre_entry_done，含 pair+reason |
| `server_grid.go` | `evt_drop` | evtAppend 截斷計數（`evtDropN`，drop 行為本身不變） |
| `server_grid.go` | `reconcile_done` | d1ReentryReconcile（already_done true/false） |
| `server_space.go` | `aoi_visible_snapshot` | aoiEnter reconcile 後（radius/entities[{eid,space,dist2,forced}]）；`sp==nil` 時跳過（最小測試 server 無 Space） |
| `server_space.go` | `world_leave` | aoiLeave persistRoleData 後（eid/watchers） |
| `aoi/space.go` | （API）`IsForced` | 新唯讀 accessor，供 snapshot 標註 forced（不改 SetForced 語義） |

## 3. 規則器語義要點（與規格 §2 對表）

- R-ENT-02：accept 決策後缺 `entity_registered` 或 bundle 缺 0006/0008/0007/0080（或 `head_from_replay`）→ FAIL；有 request 無 decision → UNKNOWN；deny → PASS（預期拒絕可通過）。
- R-ENT-03：非 forced 且 dist2>radius² 或跨 space → FAIL；forced 豁免（NPC storm）。
- R-ENT-05：同 (session,character) 二次 `entity_registered` 前無對應 eid 的 `world_leave` → FAIL。
- R-ENT-07：任何 pos 事實 `valid=false`（非有限值被收進 grid）→ FAIL。
- R-ENT-08：`pre_entry_done value=false`（1→0 回滾）、`pre_entry_done value=true` >1 次、`reconcile_done already_done=true` → FAIL。
- R-ENT-09：任一規則 UNKNOWN → 自身 UNKNOWN；R-ENT-10：無 entry 家族事件 → 全 NOT_RUN。
- R-ENT-11：抑制事實缺 pair/reason → FAIL；有 dispatch 可見流量但零抑制事實 → PASS；無可見流量 → UNKNOWN。
- R-ENT-12：seq 非嚴格 +1（窗內）或 `evt_drop dropped>0` → FAIL（該窗證據無效）。

## 4. 實作中發現並修正（觀測面，非業務）

1. `s.grid.sp` 在最小測試 server 為 nil → snapshot 加 nil guard（首次實作觸發 `TestC2C3AckLive1218SelectNameTerminated` SIGSEGV，修正後該測試回綠；基線 255f24c 單跑確認本來就綠）。
2. attempt_id 暫為空字串：server 尚無 attempt 分配機制；重試區分靠 event_seq。後續接 attempt infra 時補。

## 5. 業務缺陷發現清單（只記錄，未改行為）

| # | 缺陷 | 位置（worktree 行號） | 規則 | 證據 |
|---|---|---|---|---|
| D-ENT-1 | `evtAppend` 靜默截斷：`len>4096` 時丟最舊 2048 筆 grid 事件，原本無任何計數；進場爆量窗的 AOI 事件會無聲消失 | `server_grid.go` evtAppend（行 449） | R-ENT-12 | 規格 §5-1；本次以 `evtDropN` 計數暴露，行為未改 |
| D-ENT-2 | `inRange` 以 XZ 平面距離對 `RadiusXZ` 比較，但 Y 軸高度不參與（樓層/高低差實體一律算可見範圍內；規格宣稱存在奇異比較，本次未逐行目擊 space.go inRange 區段，以規格為準） | `aoi/space.go` inRange | R-ENT-03 | 規格 §5-2 |
| D-ENT-3 | `Space.Add` 對重複 ID 無聲 remove+re-add：同 ID 二次進場會把舊實體的 seen/observers 全清，等價隱式 unsee 風暴 | `aoi/space.go` Add | R-ENT-05 | 規格 §5-3；Add 區段目擊 |
| D-ENT-4 | `d1ReentryReconcile` 不可重入僅靠 session 旗標 `D1ReconcileDone`；Unsee 清「所有」in-range pair（含已送達者）且 dispatch 送達時不打 direct[] 去重戳，二次呼叫會重發全部 createEntity | `server_grid.go` d1ReentryReconcile（行 340） | R-ENT-08 | 規格 §5-4；註解目擊 |
| D-ENT-5 | `aoiSyncPos` NO-OP（crash-460cb3 修復後留空，行 131-132 註解）：DetailedPosition 不再走此路徑，位置同步只剩 aoiUpdatePos 鏡像 gridSyncPos 一條 | `server_space.go` ~行 132 | R-ENT-01 | 目擊 |
| D-ENT-6 | 客戶端上報位置零驗證：`onAvatarUpdate`/`onC2SSubSlot` 直接 `e.Pos = pos`（行 3616/3557），無 NaN/邊界/chunk 邊界檢查；非有限值可進 grid 並廣播 | `server_login.go` 行 3616/3557 | R-ENT-07 | 目擊；事實流 `valid` 欄位即為此暴露 |
| D-ENT-7 | 入場 bundle 抑制（docHasHead）時 synth 幀整段跳過，原本無任何結構化痕跡，只有 slog 文字；回放 doc 與實際發送的一致性無法從事實流核對（本次以 `entry_bundle_sent suppressed+reason` 暴露，未改行為） | `server_login.go` autoEnterAfterCreate | R-ENT-02/R-ENT-11 | 目擊 |

## 6. 已知限制

- R-ENT-12 的 seq 檢查假定單一 Tracker 寫單一檔案；多進程共寫同一 `facts-ent.jsonl` 會交錯 seq 而誤報 FAIL（試點 B 為單實例測試，不受影響）。
- R-ENT-11 零抑制＋零可見流量時無法區分「真無抑制」與「路徑未觀測」→ UNKNOWN（保守）。
- 頭 9 幀資產回放測試在 `data/statics/golden1222-entry.json` 缺檔時 SKIP（資產存在，實跑已驗）。

## 7. 測試與驗收紀錄（2026-12-26，235 實跑）

- `go build ./...` → BUILD_OK
- `go test ./internal/obs/... -count=1` → ok ×2（obs、obs/entrules 全綠）
- `go test ./internal/obs/... ./internal/server/... -count=1` → 僅餘基線紅 `TestCheckBoatsLoopBodyGolden`（於 /tmp/wt-baseline-check @255f24c 單跑確認本來就紅，可擸）；`TestC2C3AckLive1218SelectNameTerminated` 綠
- `python3 tools/golden_registry_gate.py`（主 repo）→ `OK: 181 families match ... sha d8c16d73..., 72054 frames`
- gofmt：`server_space.go`、`aoi/space.go` 無 diff；`server_login.go`/`server_grid.go` 的 gofmt 不合規為基線既有（/tmp/wt-baseline-check 同樣列出）

## 8. 回滾

```
cd /home/vincent/rea-work/tx2-go-re
git worktree remove --force ../tx2-go-re-wt-obs-pilotb   # 或
git -C tx2-go-re-wt-obs-pilotb reset --hard 255f24c
```
