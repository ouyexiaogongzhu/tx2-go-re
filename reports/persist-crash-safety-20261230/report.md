# persist-crash-safety（lane 88）— crash 後位置/任務「丟失」取證報告

日期：2026-12-30 ｜ worktree：`~/rea-work/tx2-go-re-wt-persist2` ｜ branch：`fix/persist-crash-safety`（base 53008242ae4b）
線別：純離線取證＋測試；未動在線服務／主 checkout／protocol.json 正本；無 push／部署。
Gate：`CF gate: persist-crash-safety count=0 opposing=false`（無前例）

## 結論（一句）

**前提被證偽（CORRECTION）**：`persistRoleData` 並非 logout-only——Go 已是 ORIG 同款三觸發（per-change + 5s tick + teardown），且 DB 實證 T001 一行 crash 後 level/exp/cash/quests/questProgress/position 全數完好。「位置回出生點／任務重置」是**客戶端顯示層缺口**（世界入口無 active-quest-book push；位置在 ORIG parity 下本來就允許「上次狀態變更後的純走路」回滾），**persist 觸發機制零缺陷、零改動**。

## 觸發時機 ORIG vs Go 對照表

| 觸發點 | ORIG（偽代碼錨點） | Go（wt-persist2 @53008242） | parity |
|---|---|---|---|
| 經驗增長即存 | `applyExpGain @0xa26660` 尾 persist | `server_gameplay.go applyExpGain` 尾 `s.persistRoleData(e)` | ✅ |
| 週期 tick | `roleSaveTick @0xae9ac0`：`g_19d74f8<=0→return`；worldValues 掃描；fingerprint 去重 | `server_gameplay.go:2033 roleSaveTick`：`TW2_ROLE_SAVE_MS<=0→return`（默認 5000ms）；`worldValues()` 掃描；`roleSavedFP` 去重 | ✅ |
| 登出/斷線 | `aoiLeave.c:290` persistRoleData＋c0LogoutTick teardown | `server_core.go:813` onDisconnect persist；`server_core.go:1777` aoiLeave persist | ✅ |
| fingerprint 域 | `roleSaveFingerprint @0xae8d40`：quests/questFlags/killCounters/cash/pp/{hp,sp}/{exp,leveldata_ToLocal(exp,lv)}/inv/equip/skills/skilldata/souls/shortcut——**無 position** | `server_gameplay.go:68 roleSaveFingerprint`：同域列表——**無 position** | ✅ |
| 移動幀落 DB？ | `onPoseUpdate @0x9578e0`／`onAvatarUpdate @0x958580`：只 `aoiUpdatePos`＋throttled log，**零 Store 調用** | `movementFramePos`（`server_login.go:633`）：更新 e.Pos/YawB/grid/廣播，**DB 只靠 tick 鏈** | ✅ |

**含義**：純走路（無殺怪/任務/拾取）期間 ORIG 本來就不會把新位置寫 DB——crash 回滾到「最後一次非 position-only 的保存點」是 ORIG 行為，不是 Go 缺陷。實測 session1：最後狀態變更 10:56:18-23（升級 exp=40＋接 q1303，位置在出生區），之後純走路至 10:58:41 client crash → session2 10:59 載入的位置≈出生區——與用戶「位置回出生點」觀感一致，**數據無丟失**。

## 實證鏈（log＋DB）

- session1 10:55:24 建角 T001 id=2 → 10:55:54 完成 q1301（+10錢+20exp）→ 10:56:15 q1302 → 10:56:18 升級 L2 → 10:56:19 接 q1303 → **10:58:41 client crash**（c0LogoutTick idle=1s）→ 10:58:42 teardown persist errs=0 level=2。
- session2 10:58:59 重登 → `select "T001" level=2`（85 修復生效）→ `repushQuestProgress quests=1 sent=0` → 10:59:30 客戶端**重新接** q1301 `total=2`（客戶端任務書空的 → 重接，DB 未重置）→ 11:02:18 client 停止發包（idle_s=308）→ 11:07:26 timeout reap。
- **DB ground truth**（tw2.db 唯讀副本，id=2 T001）：`level=2 exp=80 cash=40 quests=[1303,1305,1380] questFlags=[…,23068672@39] pos=(1488.44,-0.37,-287.20) spaceID=1 savedAt=11:04:19`——**全數保留**。
- 部署 HEAD 53008242 已含 `movementFramePos`（`git merge-base --is-ancestor`＝真；session log `opaque-b801-movement tag=:40516/:56565` 各 1 條，去重樣式），位置跟蹤在跑。

## RED→GREEN 原件

- RED（丟失重現）：**不可重現**——按任務書模擬「升級+移動+接任務後唔 logout 直接 kill」，讀回無丟失（上述 DB 實證同證）。premise 證偽 → 記 CORRECTION（任務書預案）。
- GREEN（回歸釘死）：`internal/server/persist_crash_safety_test.go` 兩測試 PASS：
  - `TestPersistCrashSafetyNoLogoutKill`：升級+接任務+questProgress+移動 → tick 存 → 直接 Close（無 logout）→ 重開 store 讀回：level/exp/quests/questFlags[39]=23068672/questProgress/pos 全保留。
  - `TestPersistCrashSafetyPosOnlyTickSkipParity`：pos-only 變更不改 fingerprint、tick 去重、DB 不重寫——釘死 ORIG @0xae8d40「無 pos 域」parity，防將來誤「修」。

## 商人交互取證（純取證，未修）

- 10:59:48 一條 195B 上行複合幀被 lenient 切分成 9 條 ghost IE（0x6f/0x67/…/0x19，各 len=195，步長 8）——疑似商人/引導複合幀的錯位切分，**候選缺陷，屬 merchant lane**。
- 10:59:49.924 `onGuideUse tag=:56565 len=4` → 10:59:50 `npc dialog place=135 王得力` 正常應答（dialog.sqlite 文本，opts=1）——**第二次點擊服務端有回應**。
- 11:02:18 起客戶端静默（「無法交互」的後續點擊根本沒到伺服器），11:07:26 idle reap。→ 商人線根因＝客戶端凍結＋首擊複合幀錯位切分，非 persist/quest 後遺症。

## 順帶發現（記錄不修）

1. 世界入口缺 active-quest-book push（僅 `repushQuestProgress` 有 kill counter 才發，`sent=0` 常態）→ 客戶端任務書空 → 重複接任務（q1301 total=2）。屬 quest lane。
2. `questFlags[39]=23068672`（T001 與 id=13 案例 server_login_g.go:530 同型）來源未考，屬 quest lane。
3. session2 的 11:07:26 timeout reap 無 persist 落點（teardown 已於 11:04:19 存過）——reap→persist 鏈依賴 entry 仍在 world，脆弱但本次無損。

## 改動清單

- `internal/server/persist_crash_safety_test.go`（新增，130 行）——唯一改動。

## 回歸

`go build ./...` OK；`go test ./internal/server/ ./internal/store/ -count=1` 全綠（74.3s/4.9s）；`go vet` 0；`gofmt -l` 0。

## NOT_RUN / blocker

- NOT_RUN：真實客戶端 E2E 重登驗證（禁部署）；facts-B sink（`TW2_FACTS_B_FILE` 未設，無 pos_updated 落盤可查）；ORIG 偽代碼 `leveldata_ToLocal` 參數語義（域 7 映射按 {exp, ToLocal(exp,lv)} 解讀，confidence=low 但不影響「無 pos 域」結論）。
- blocker：無。
