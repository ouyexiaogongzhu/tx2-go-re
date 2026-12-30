# Lane 83 — quest-supply-g5g7：任務供應邏輯 G5/G6/G7 修復（2026-12-30）

- **Branch**: `proto/quest-supply-g5g7`
- **Base**: `4bfc4f777ce9839303a243ddb002152a3379b2f3`（lane76 修復批合併樹 head）
- **Worktree**: `~/rea-work/tx2-go-re-wt-g57`（235）
- **Gate**: `CF gate: quest-supply-g5g7 count=0 opposing=false`（無前例；接續 pk-ec9ba573 ＋ pk-c3bb3db7）
- **約束遵守**: 未掂在線服務、未 push、未部署、未重啟；protocol.json 未動；主 checkout 未動。

## 1. 結論一覽

| 缺口 | 結論 | ORIG 錨點 |
|------|------|-----------|
| G5 accept 硬 gate 靜默 | **修了** — 刪 Go 自創 `req_lv > level+2` 靜默 return；ORIG accept 路徑無 req_lv 檢查、亦無拒絕幀（負發現：客端無「拒絕提示幀」可比對，靜默是 ORIG 原生行為，但 ORIG 靜默＝accept 成功，非 Go 的「拒收無回覆」） | `onAcceptQuestIE__96ba40.c` L200-249（無 req_lv 比較；僅 L106-137 兩個 log-only 早退） |
| G6 pushQuestList 分叉 | **修了** — 收斂單一入口：刪 `server_sync.go` 內 `pushQiXingReliveQuest`／`pushQuestList` 兩個 nil-ids＋f2 stub；f2 對移回 ORIG 實際呼叫位（teleport 路徑）；修正 `server_sync.go:1419` 註釋矛盾（aoiEnter 並無 rebuild journal list） | `pushQuestList.c` 單入口 `0xa75540`（真 ids、無 f2）；f2 對屬 `portalTeleport.func3.c:56-58` |
| G7 供應非 per-NPC ＋ premises 零 caller | **修了** — `npcSupplyIDs()`（dialog.sqlite `quest_npc` 接任務 links，join `npcdata Spawn.PlaceID`）限定每 NPC 供應清單；無 links 的 NPC 保留全鏈清單；每項供應加 `questdata.PremisesInChain`（premises 未 stamp done 不供應）；76 的 done-bit 過濾照舊 | `guideNpcPushEx.c:212`（per-NPC tagged props 行） |

## 2. 改動明細（ponytail 最小 diff）

- `src/internal/server/server_quest.go` — G5：刪 questAccept 內 level gate block（`rl > e.Level+2 → slog + return`），換 ORIG-parity 註釋；更新 `pushQuestListReal` 頭註釋（stub 已刪）。
- `src/internal/server/server_sync.go` — G6：刪 `pushQiXingReliveQuest`／`pushQuestList` 兩 stub（合計 -36 行）；`:1419` 區註釋改為「list repush 屬 teleport 路徑，非 aoiEnter」。
- `src/internal/server/server_space.go` — G6：`portalTeleport` func3 尾補 `pushQuestListReal(e)`＋條件 f2 幀（`questFlagsForPush` 全零不送，⑰ c1 規則）。
- `src/internal/server/server_dialog.go` — G7：quest 分支供應改 `npcSupplyIDs(placeID, row)`（空則 fallback `questdata.AllChainIDs()`）；新增 `questPremisesDone()`（`PremisesInChain` 逐項 `questDoneBit`）；helpers `npcSupplyIDs`／`dialogdbSupplyIDs`。
- 測試：`server_quest_key0_test.go`（兩釘更新）＋ 新檔 `quest_supply_g5g7_test.go`（G6/G7 切片測試）。

## 3. RED → GREEN 測試原件

| 測試 | RED（base 4bfc4f7） | GREEN（本分支） |
|------|---------------------|-----------------|
| `TestQuestAcceptNoLevelGate`（G5） | FAIL：`accept frame missing at lv=1 rl=5 (captured 0)` — gate 靜默拒收、零 downlink（log: `quest accept: level gate q=7 req=5 ... lv=1`） | PASS：accept 幀到 loopback、quest 入列、零 key0 幀 |
| `TestPortalTeleportRepushesQuestList`（G6） | FAIL：`portal teleport quest-list repush missing (captured 10 frames)` — teleport 爆發幀中無 a5 清單幀、無 f2 | PASS：真 ids 清單幀＋done 位圖幀都在、零 key0 |
| `TestQuestOffersPerNPCAndPremises`（G7） | 編譯紅：`undefined: npcSupplyIDs / questPremisesDone`（lane76 先例：編譯紅算 RED）；行為面：base 全 NPC 推 `AllChainIDs` 前 8（NPC 2 會供 quest 3） | PASS：NPC 2 供應不含 q3、供應⊆per-NPC 清單；q2 在 premise q1 done 前不供應、stamp 後開放 |
| `TestSyncQuestPushesKeyedDownlinkReachesLoopback`（合約更新） | PASS（舊釘）→ 改釘：`pushQuestListReal` 單幀真 ids `[1301]`（nil-id 舊形不得再現） | PASS |

全量：`go vet ./...` 0；`go test ./... -count=1`：`internal/server` 全綠（80s ok）；25+ 套件其餘 ok。
**新改 gofmt 0**：gofmt -d 對六個改動檔的新增行零輸出（gofmt -l 列出的 47 檔是 go1.26 對全 repo 既有註釋縮排的重排基線，含未改動檔，主 checkout 同樣 47）。

## 4. 部署候選說明（未部署）

- 候選 commit：本分支 head（見 `git log -1`）；只含 `internal/server` 6 檔。
- 上線影響面：accept 不再因低等級靜默吞單（客端會收到 accept 幀＋入列）；cross-space teleport 後 journal／done 位圖即時同步；NPC 對話只供本 NPC 的任務且按鏈序（premises）開放。
- 回滾：revert 本 commit 即回 4bfc4f7 行為；無 schema／data 遷移。
- 風險：G7 依賴 `data/dialog.sqlite` `quest_npc` 資料正確性——若某 NPC 的 cdata links 缺失，fallback 回全鏈清單（不致無供應）；premises gate 依賴 `quest_chain_graph.json` premises_local 完整（5,848 nodes 已驗）。

## 5. NOT_RUN / blocker

- `TestStatJSONParses`（`cmd/tw2cluster`）：環境性 flake — 測試讀 235 在線 dbmgr stat，本輪 `State:stopped PID:164311 Restarts:3`（修復批服務現況）致 FAIL；同命令在主 checkout 與本樹各有一次 PASS 記錄。與本 diff 無關（`cmd/tw2cluster` 未動）。
- ORIG `onQuestCompleteIE.c:350-377/597` 的 complete 供應面（auto-offer）核對：76 已證無 auto-offer，本線未重掃（非本範圍）。
- 真機 T01 session 驗證（客端實際點 NPC 看供應清單）：未跑（不掂在線服務約束）；建議部署候選審批後在 dev 環境跑一次 T01。
- 未動：protocol.json、主 checkout、CF/MCP 寫入。

## 6. 憑據清單

- ORIG 偽代碼：`extract/pseudo-text/server/__*Server.pushQuestList.c`（0xa75540）、`onAcceptQuestIE__96ba40.c`、`portalTeleport.func3.c`、`guideNpcPushEx.c`（⑮ 合規：ORIG/tw2106serverc 證據源）。
- 知識：pk-c3bb3db7（G1-G7 定義）、pk-ec9ba573（76 G1-G4 已修，本線接續）。
