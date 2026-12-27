# fix-log 2026-12-28 — 四缺陷（任務交付 stub／重登任務不重發／重登位置／world entry 洩漏）

基準：HEAD 4682427（integration/w3-1227）；
證據檔 rea-work/tx2-dispatch-evidence/20261228-four-defects.md；
live log run/cluster-manual-obs-07fb8da-r2.log（obs r2，gate pid 113259）。

## 根因

### D1 任務交付 stub（雙層）
- uplink 層：turn-in 幀係 headerless `[81][00 07][7B body]` 複合（live 01:15:33.645，
  log:41630-41660，41B verbatim 見測試 const `questTurnin41`）。headerless-0x80-rescue
  （server_login.go OPAQUE 段）只認 `[80][00 06|04]`，0x81 落入 lenient walk →
  `SplitIEsWith` 用 u8 len 讀到 0x00 → IE len=0。
- 業務層：`server_login_g.go onQuestCompleteIE` 係 sig-inferred 佔位：只 log 並
  `append(e.QuestFlags, uint32(len(body)))`。兩次交付 len=0 → DB id=13
  questFlags=[0,0]（savedAt 2026-12-28T01:20:33.611Z）。真實 handler
  `onQuestCompleteReal`（server_quest.go:222）早已存在但冇接駁。

### D2 重登任務不重發
- ORIG 錨點：`aoiEnter.func14`（extract/pseudo-text/server/__*Server.aoiEnter.func14.c）
  係唯一 enterWorld 任務幀 caller，逐 active quest 調 `repushQuestProgress(e)`。
- Go `server_sync.go repushQuestProgress()` 係空 stub（worldLen()+slog），且 aoiEnter
  冇調用。
- 語義（questProgressPayload @0x9a2500 decompile）：payload 只喺 need 表有行且
  計數為正先至非空；空 payload → return 0 → **唔發幀**。golden entry doc
  （data/statics/golden1222-entry.json 729 幀）0 個任務幀（capture 時 char 冇
  active quest）→ fresh quest 嘅 relogin journal 來源 ORIG 語料無法觀測。

### D3 重登位置返出生點
- golden census（capture/golden-session-1222/analysis/frames.json 全 session）：own
  0x33 detailedPosition 20 次、**0x34 forcedPosition 0 次**——ORIG 入世界位置錨 =
  player 0x33，唔係 0x34。
- Go 有 doc（data/statics/golden1222-entry.json，log:11811 loaded 729）→ docHasHead
  分支行 doc replay；ch=1 幀重組 live key/seq/echo 但 **eid/pos 原樣保留 golden 值**
  （eid=2＋出生點 (1582,1,-302)）。
- live 實證（obs r2）：兩次 select（eid=3 log:31046、eid=4 log:53226）own-eid 0x33
  **零次**（log 內 0x33 全係 NPC mover 0x0011xxxx/0x0021xxxx，log:33183/57098）；
  autoEnter 用正確 pos=(1556.8,-1.0,-256.9)（log:53259）但客戶端收到嘅 33 錨嘅係
  golden eid=2/出生點 → 玩家 avatar 冇 self 錨 → 客戶端返出生點預設。
- 判別法定性：假設 (a) 成立嘅變體——位置幀有發，但帶嘅唔係 live entry 嘅 eid/pos。

### D4 同名 entity 洩漏
- 正常 logout 路徑已正確：onDisconnect → persistRoleData＋C0LogoutAt stamp
  （server_core.go:733-746），c0LogoutTick 1.2s 後 teamForget＋freeEntry
  （server_gameplay.go:958，freeEntry = aoiLeave＋worldDelete＋gridDrop，ORIG
  logout stamp +0xad0 錨點）。
- 側路 1：`leaveStaleAccountEntry`（server_login.go）relogin 清舊 entry 時只
  `aoiLeave`＋`dropSessionLocked`——aoiLeave 冇 worldDelete（ORIG aoiLeave.c:110 有；
  Go 拆咗入 freeEntry）→ 舊 entry 留喺 s.world → 同名雙 entity（obs r2 同名 id=11）。
- 側路 2：`kickCharsLocked`（server_core.go:852）`aoiLeave(e)`＋`freeEntry(e)` —
  freeEntry 內已含 aoiLeave → double LeaveAoI＋double persist。
- idleScan（server_core.go:1691）刻意 aoiLeave-only（註解：teardown stays with
  c0LogoutTick）→ 唔動。

## 修法

### D1（server_login_g.go ＋ server_login.go）
- `onQuestCompleteIE` delegate 去 `onQuestCompleteReal`（accept/abandon 同款 house
  pattern），移除 QuestFlags 污染 append。
- headerless rescue 條件擴至 `[81][00 07]`（與 `[80][00 06|04]` 同 record 形，
  `[id][len u16 BE]`）。精確 len==7 而唔係放寬 walk：41B MovementFrame
  （`b8 01 b8 32 84 33 …`）同 shape，寬鬆版會誤吞（OPAQUE MOVEMENT FIX 先例）。

### D2（server_sync.go ＋ server_space.go）
- `repushQuestProgress(e *aoiEntry)` 照 decompile 實作：逐 e.Quests →
  questProgressPayload → 非空先發 `BuildQuestDataUpdate(state=0, a6 key slot)`。
- aoiEnter 尾（questKillsSeed 後）調用，ORIG func14 位置。**刻意唔發** 0xf1
  journal list：pushQuestList 冇 ORIG enterWorld caller（callers = accept/complete/
  abandon/portalTeleport.func3），且 aoiEnter 靜默係 G2 pre-entry guard 契約
  （d1_inworld_test）。q1301 冇 need rows → repush 靜默，與 ORIG decompile 一致。
- 污染前科排除：本 commit 前曾試放 pushQuestListReal 入 aoiEnter，撞 G2 契約
  （TestD1EntryBlackHoleRepaired/HealthyPath fail，乾淨 HEAD 對照 pass）→ 撤。

### D3（server_login.go doc replay ch=1）
- doc ch=1 幀重組處加 self-33 rewrite：`op==0x33 && eid==2`（capture player eid）
  → eid 改 live `e.WireEID`、pos 改 live `e.Pos`（f32 LE）。mover 33（fam-prefix
  eid）原樣。head-window count 保持 1（"replay only head once" 契約不變，
  TestGolden1222EntryReplayHeadLiveWindow 恢復 pass）。
- 前科排除：曾試 (i) selectCharacterImpl 接 afterEnterForcedPosition（golden 0×
  0x34 → 發散，撤）及 (ii) selfPos 無條件 emit（head-window family 33 count=2，
  撞 replay-only-head-once，撤）。

### D4（server_login.go ＋ server_core.go）
- `leaveStaleAccountEntry`：aoiLeave → **freeEntry**（恰好一次 teardown：broadcast
  ＋persist＋worldDelete＋gridDrop）。
- `kickCharsLocked`：刪 aoiLeave，留 freeEntry（解 double-leave）。

## 數據

### 測試（235，同版 4682427＋本 commit）
- `go test ./...`（src）：exit=1，唯二 FAIL = `TestCheckBoatsLoopBodyGolden`、
  `TestD20A7A11RawKeyFamily`（A/B 證實 pre-existing，非本票 regress）；23 個
  package ok。本票新測 `four_defects_20261228_test.go`：
  - `TestD1TurninHeaderless81`：live 41B 幀（log:41630-41660 verbatim）過
    onB8Channel → quest complete、QuestFlags 零污染、0xf1 count=0 下行、
    無 "short body len=0"。PASS。
  - `TestD2AoiEnterRepushQuestJournal`：aoiEnter 零 journal-list 幀（G2 契約）＋
    log `repushQuestProgress: char="D20Tester" quests=1 sent=0`。PASS。
  - `TestD4LeaveStaleEntryTeardown`：同帳雙 entry → leaveStaleAccountEntry 後
    worldLen==1、舊 entry worldGet nil、LeftOnce=true。PASS。
- regress 對照：乾淨 HEAD（git stash）跑
  `TestD1EntryBlackHoleRepaired|TestD1HealthyPathMovementDelivers` = pass；本票
  初版（journal-list 放 aoiEnter）令兩測 fail → 改取 ORIG 錨點方案後恢復 pass。
- e2e inprocess（隔離埠 32330/32331，tw2e2e）：本票 vs 乾淨 HEAD 同為
  `total=26 pass=24 fail=2`（唯二 fail = account entity createBasePlayer eid=1
  not seen ＋ charlist frame not seen，baseline 同 fail → pre-existing）。
- **D3 判別幀**（e2e frames.hex #14，同 doc 同幀位）：
  - baseline：`33 02000000 | 00c0c544 | 0000803f | 000097c3` = eid=2 pos=(1582,1,-302)
    出生點（洩漏重現）。
  - 本票：`33 02000000 | 0000c842 | 00000000 | 0000c842` = eid=2 pos=(100,0,100) =
    live e.Pos（SeedChar 此 e2e 帶 eid=2，rewrite eid 等值；production eid=3/4 場景
    將改寫為 live eid）。

### parity
- `tools/parity_diff.py`：NOT_RUN——235 無 `map-pm-pg` 容器（docker ps -a 無此
  container，docker start 報 No such container），entities 表不可達；且前輪已實證
  map_platform_dev public schema 0 tables（12-28）。baseline 0.9952 無從比對，
  push 後由 Qwen4 補跑。

### 未驗證項
- live cluster（obs r2 gate pid 113259）未重啟 → D1/D3 修復喺生產進程未實跑；
  inprocess e2e＋單測為準。D2 嘅 fresh-quest journal 客戶端來源仍未定位
  （INCONCLUSIVE：ORIG decompile 語義下 fresh quest repush 靜默，golden capture
  char 冇 active quest 無法觀測），需要 ORIG 端再取證（slot-3 need 表／其他幀型）。
- e2e 兩個 pre-existing fail（account entity eid=1／charlist）未查因，非本票範圍。

### 運維事故（誠實申報）
- 本票期間 3 次 `tw2e2e -inprocess`（01:48/01:50/02:10）用預設埠 32200/32201——
  inprocess server bind 失敗後 client 打咗入生產 gate（account e2euser/SeedChar，
  select eid=5/6/7，run 3 令 SeedChar id=14 persist 入生產 DB）。01:09:58 有同型
  前科（上一輪 session 嘅 e2e，sid=55128 eid=2）——「inprocess 唔佔 UDP 埠」嘅
  前提不成立。gate 無異常（frameSummary 02:11:56 各 sess unacked=0/1）；e2euser
  下次登入時 leaveStaleAccountEntry（本票已改 freeEntry）會清走殘留 entry。
  之後 e2e 一律用 `-login-port/-base-port` 隔離埠。
