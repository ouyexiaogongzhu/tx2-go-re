# fix-log 2026-12-26 — inworld triage：ParsePoseUpdate 對齊 ORIG、headerless 接任務束、常駐怪帳本播種（D2）

任務：依 ORIG zword 反編譯與 2026-12-26 live 日誌，修 inworld 三缺陷——
(1) ParsePoseUpdate 偏移錯位（GP-06），(2) headerless `[id][len BE16]` 複合束誤切
（0x80 accept 進不了 onAcceptQuestReal），(3) 常駐怪帳本死代碼（D2，
reports/inworld-triage-monsters.md §2/§5）。紅→綠測試逐件附。D1（PreEntryDone
黑洞）本票不做、另開。
分支：`fix/inworld-triage`（worktree `~/rea-work/tx2-go-re-wt-inworld`，基底
`integration/w3-20261224` @ `e8cd465`；主 worktree 未動；未 merge／未 push）。

## 1. 邏輯缺陷

### 1.1 ParsePoseUpdate 偏移錯位（commit c0c5ac3）

- 現狀：`src/internal/protocol/parse.go` 採 0x7e21e0 recovery（`len>=0x14`、
  pos f32x3 @ `data[12/16/20]`），與 ORIG zword 反編譯
  `extract/decompiled/protocol--ParsePoseUpdate.c`（address 0x803520）差 4 bytes：
  ORIG 為 `len < 0x1c → return nil`、EID u32 @0、Lead u32 @4、pos f32x3（widen f64）
  @ `data[8/12/16]`、YawB/PitchB i8 @ `data[0x14]/[0x15]`、tail f32x2 raw @
  `0x14/0x18`，且三顆 pos 有 NaN＋雙界驗證（`g_100f8d8`/`g_100fba0`/`g_100f800`）。
- 症狀：live 12:24:16 39B pose 幀（GP-06：body=packet[7:]，sub@7、X@15/Y@19/Z@23）
  被解成 `(8.47, −249.56, ~0)`，正解 `(1328.78, 8.47, −249.56)`。
- 修法：ParsePoseUpdate 對齊 0x803520；界常數自反編譯取不到 → NaN/Inf 拒絕＋
  ±20000 替代界（golden-1222 census 全座標 |v|<10000，2 倍餘度；註解寫明 why）。
  Kind 留零：ORIG 寫常數 10 字串（g_cd6cb6，內容不在反編譯內），無消費者讀取。
- 連動呼叫者：`d20_dispatch_keys_test.go` d20PoseBody 24B→28B（eid@0、pos@8/12/16、
  Len 28）、`cmd/tw2e2e` poseUpdateBody 同步對齊。
- 測試 `TestParsePoseUpdateORIG`（internal/protocol/parse_pose_orig_test.go）：
  ① live 39B body → pos≈(1328.78, 8.47, −249.56) 且 yaw/pitch=28/−8（@0x14/0x15）；
  ② 27B（len<0x1c）→ error；③ NaN／1e9 → error；④ 同幀改 sub=02 → 同 pos。
  紅態（父 commit）：`pos = (8.47, -249.56, 0.00), want (1328.78, 8.47, -249.56)`。

### 1.2 headerless 複合束誤切（commit ddd62d6，層一）

- 現狀：live sid=34342 12:24:37.342 op=0x80 78B 幀（seq=387，
  run/cluster-manual-a8626fe.log:46670）— 客戶端接任務 tap 走 headerless
  `[id][len u16 BE]` 複合束（ORIG manifest burst 同構）：rec1 `id=0x80 len=6` =
  `[eid u32 LE=1129809][qid u16 LE=1301]`、rec2/rec3 `id=0xbd len=16`、尾 21B 移動記錄。
  `onB8Channel` 寬鬆 `[id][len u8]` walk 切成幻影 `IE{0x80,len=0}`＋overrun
  `IE{0x06,len=81}`，live log 兩行：`onAcceptQuestIE: short body len=0` +
  `unknown IE 0x06 len=81 count=1`，accept payload 進不了 onAcceptQuestReal。
- 修法：`server_login.go` 在 `SplitIEsWith` 之後、legacy 判 strict 之前還原首記錄
  （`ieStart==0 && ieRegion[0:3]=={80,00,06}` → `IE{0x80,len=6,body=ieRegion[3:9]}`、
  `consumed=9`）；rec2/rec3（0xbd sub-slot）維持 legacy 處理，handler 零改動。
- 測試 `TestB8QuestAcceptHeaderless`（b8_quest_accept_test.go，78B 幀原文逐字）：
  紅態（commit 1 之上）重現兩行 live log＋無 accept 下行；綠態＝e.Quests 含 1301、
  下行含 keyed BuildAcceptQuest、無兩行錯誤 log、單一 9c01 ack echo=387 不變。

### 1.3 quest 下行 key0 槽（commit ddd62d6，層二）

- 現狀：層一修後 handler 有跑（log `quest accept: … total=1`）但三個下行幀
  （BuildQuestsPropUpdate／BuildAcceptQuest／BuildQuestDataUpdate）全被 rawSend 的
  KEY0 GATE 吃掉（server_core.go:449：keyed session 收 key0 envelope 一律丟，
  憑據＝golden-1222 40,967 下行幀 0 攜 key0＋key0 幀 live 曾致客戶端
  C0000005@0x460CB3）。
- 根因：builder 家族把 b801 header key slot（`BuildClientInterface` a5 → 幀 `[2:6]`）
  留 0；且經 `BuildEntityClientMethodSub` 路由的 builder 參數映射為
  `a5_b→a4（丟棄）、a6_b→key slot`，故 key 須放第二個額外參數。
- 修法：`server_quest.go` 三個送幀點填 `e.Sess.ChannelKey`
  （AcceptQuest/DataUpdate 走 a6、QuestsPropUpdate 直連 BuildClientInterface 走 a5）。
  builder 簽名不動。

## 2. 數據缺陷（D2 常駐怪帳本死代碼，commit 610f80f）

- 現狀：`loadSpawnedOnce` 有 registerMonster＋worldSet＋grid.noteCreated，但從未觸達
  `spawnedEnsureCombatRec`（spawnedLive 唯一 seeder；其生產呼叫者僅 spawnedPushTo
  自引／spawnedRespawnNow／零呼叫者的 monsterPush）→ 帳本恆空：live boot log
  `loadSpawned: 3253 monsters spawned` 但 `spawnedTick world=… live=0 taken=0
  pushed=0 swept=0`，進世界玩家永遠收不到常駐怪 push。
- 修法（報告 §5 D2，1 行）：`server_core.go` loadSpawnedOnce 迴圈末加
  `s.spawnedEnsureCombatRec(m)`。
- 測試 `TestSpawnedSeedLedgerPushT3`（server_spawned_seed_test.go）：
  `TW2_SPAWNED_DIR` 指向暫存 spawned_1.json fixture（space 1、(100,0,100)、
  monsterNo 10109），keyless fake session＋d20WorldEntry viewer（141m < 150m aoiR2）；
  紅態（父 commit）重現 live 症狀行 `spawnedTick world=2 live=0 taken=0 pushed=0
  swept=0`（且 `loadSpawned: 1 monsters spawned` 證明 fixture 有讀）；綠態＝帳本有
  該怪、viewer 實收 ≥2 幀（enter+create）、log `spawnedPushTo eid=…`＋`pushed=1`。

## 3. 測試實跑

```
go build ./…                                                        PASS
go test ./internal/protocol/ -run TestParsePoseUpdateORIG           PASS（紅→綠）
go test ./internal/server/ -run "TestD20A2PoseKey|TestD20A1…"       PASS
go test ./internal/server/ -run TestB8QuestAcceptHeaderless         PASS（紅→綠）
go test ./internal/server/ -run "TestB8…|TestC2C3|TestD20"          PASS（回歸）
go test ./internal/server/ -run "TestSpawnedSeedLedgerPushT3|
                     TestSpawnedSeenTakeAndLeave"                   PASS（紅→綠＋回歸）
```

## 4. 未解風險

1. ORIG pose 界常數（g_100f8d8/g_100fba0/g_100f800）自反編譯不可復原，±20000 為
   替代界；語義欄（eid=1129809 wireNPC／qid=1301 quest）僅單一 live 樣本＋handler
   合約自洽（inferred），均待真機回歸。wireNPCIDToSpawn 查表 1129809 會 miss 落
   `npc="?"`（log 已見），不擋 accept。
2. rec2/rec3（0xbd sub-slot 16B×2）本票不派發，維持 legacy。
3. 接任務完成路徑（server_quest.go:272 BuildQuestDataUpdate state=2）仍 key0，
   與其他 entity-method 下行家族同病，屬後續票。
4. spawnedTick 的 push 以 seen snapshot 非空為閘，唯一 binder
   （spawnedSeenBookBindIfAbsent）生產端無呼叫者；且 tick 末 sweep 只留 viewer-key
   條目、monster-key（"space:eid"）條件每 tick 被掃掉——本票 T3 在測試內顯式綁定
   以鏡像 ORIG push-time 行為；sweep/takeAndLeave 語義統一待後續票（報告 §5 風險）。
5. D1（PreEntryDone 黑洞，進世界 instant 事件被 aoi guard 靜默丟）本票不做、另開。
6. 3253 怪全數入帳後的 sweep/takeAndLeave 行為只有單怪 fixture 覆蓋，大量怪＋多
   viewer 的計數與掃除需真機觀察。
