# PROTOCOL-SURFACE-AUDIT（D19）— ORIG 協議面 100% 移植審計

- 日期：2026-12-21（183 協調，235 執行）
- ORIG exe：`/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2gate.exe`（25.5MB）/ `tw2server.exe`（28.8MB），Go 1.18.10
- 符號源：GoReSym v3.4.1 全名 100%（`~/rea-work/zword-rescue-scout/out/tw2{gate,server}-goresym.json`，`all14-goresym-sweep.json`：gate tx2_funcs=2763、server=3306）
- 反編譯：Ghidra 12.2 headless `-noanalysis` 導入 + `MkFuncDecompile.java` 定點反編譯 **248/248 函數成功**（`re/decomp/tw2server/*.c`，240 個協議面函數 + 8 分塊日誌）
- 源碼行號：unstrip v2.2.0 `--addr`（ORIG 原始 Go 源 `D:/tx2-go/internal/server/*.go` 行號錨點）
- 可達性：`tw2server-v1.1-unstrip-xrefs.txt` 反向邊 + 反編譯 corpus caller 掃描
- CF gate: d19-proto-surface count=0 opposing=false（無前例，屬新問題）
- 壓縮：原估「全量 40k 函數反編譯數日」→ 鎖協議面 249 函數約 3h｜依據：GoReSym 全名符號 100% + CLIENT-WIRE-CHEATSHEET 幀表錨定
- TW2-RE-SWEEP: findings=8/8 via=contextforge kinds=proto/address/layout/format/behavior/key/patch/deadend（pk-c60098ad ClientInterface 62 條表、pk-f932847d b8/C3 varlen live、pk-f78669a6 覆蓋審計（被 D16-D18 證偽之「用到才補」）、pk-dd07ea02 cheatsheet）
- OLD-DIAL-REF: 老 dial `tx2_translate.py` b8/bc wrapper 解析（server_login.go 註內引 tx2_translate.py:688-724；TX2_* env 不進 dial2，只取位元形）

## 0. 一句結論

**函數名覆蓋 247/249（只欠兩個 Go 自動生成 `-fm` 包裝），但 C→S dispatch key 空間只對齊 ~35%：port `dispatchIE` 一半 case 用 miniclient 慣例 id，真 client raw wire id（ORIG `onBaseAppPacketLocked` bVar3 表）大部分落在 `default: logUnknownIe`——正是 D16/D17/D18 同類「真 client 發未見過包形」剝洋蔥的最大剩餘面。** live 已見實錘：zone-2.log `unknown IE 0x4b len=86`（rate-limit 1/min，只印一次）。

## 1. ORIG C→S 表面總量

| 類別 | 數量 | 備註 |
|---|---|---|
| handler（`onXxx`） | 101 | 全部可達（xref 反向邊證實），無死 handler |
| codec（Parse*/Build*/Encode*） | 145 | C→S Parse 族 12 個直接進 router |
| dispatch/transport | 3 | `playerGrid.dispatch`=AoI grid（非 wire router）、`cluster.ReadFrame`、`handleDown` |
| 合計 | 249 | gate/server 兩 exe 幾乎同構（101 handler 兩邊都有） |

ORIG 三大 router（tw2server VA）：
- `onLoginPacketLocked` 0xa2cea0（login.go:34）：`ParseLoginRequest`(0x801da0) → `onSession` 0xaf56e0（server.go:2977）→ `BuildLoginReply` 0x7fdc80
- `onBaseAppPacketLocked` 0x9502c0（baseapp.go:159）：`ParseBaseAppPacketWith` 0x802ce0 → 前段 move-stream/帳號實體路徑（`ParseMoveStream` 0x803780、`aoiUpdatePos` 0x97ea40、`sendAccountEntity` 0x9628c0、`onBaseAppLogin` 0x95fd60）→ **raw wire id（bVar3）else-if 鏈** 44 分支 → `onC2SSubSlot` 0xa7b3e0（r122.go:253）sub 0x78-0x83 二級表
- 選角：wire 0xc3 → `selectCharacter` 0x9661e0（baseapp.go:4220）→ closure → `onSelectCharacter` 0x966180

## 2. ORIG raw wire id → handler 主表（審計基準）


| raw id | ORIG handler（VA） | ORIG 源碼 | port dispatchIE/onB8Channel 現狀 | 風險 |
|---|---|---|---|---|
| 0x08 | onRequestCharList 0x95fa80 | baseapp.go:2927 | case 0x08 onC2SSubSlot(enableEntities→charlist) ✓語義對齊(ORIG onRequestCharList) | 低 |
| 0x09 | onReqEntityUpdate 0x9888c0 | baseapp.go:10254 | port 無 0x09 case | 中 |
| 0x02 | onAvatarUpdate 0x958580 | baseapp.go:1948 | port case 0x02=onSelectCharacter(衝突) | 高 |
| 0x03 | onPoseUpdate 0x9578e0 | baseapp.go:1850 | port case 0x03=onCreateCharacter(衝突) | 高 |
| 0x80 | onAcceptQuestIE + eid:stone/dak/boat/guide/corpse(monsterGet) 0x96ba40 | baseapp.go:5084 | case 0x80 onIE80Use eid-routing(含 acceptQuest tail) ✓ | 低 |
| 0x81 | onQuestCompleteIE + eid:stoneBind/dakAnswer/guideTurnPage/npcPort/corpseCancel 0x96c7a0 | baseapp.go:5209 | case 0x81 onIE81Cancel ✓ | 低 |
| 0x82 | onAttackIE + eid:dakArrive/boatArrive/guideDetail/corpseGet/questNpcTouch 0x9a6b80 | combat.go:1336 | case 0x82 onIE82Detail ✓ | 低 |
| 0x83 | onUseSkill (幕前 isDak/isGuide eid 探測) 0xb16fa0 | skilluse.go:275 | port case 0x83=station(eid) ✗衝突 | 高 |
| 0x85 | onCancelSkill 0xb1b440 | skilluse.go:1066 | port case 0x85=dakDrawIncome ✗衝突 | 高 |
| 0x86 | eid:dakDrawSpecIncome / onSetSignal  | dakbid.go:1561 | case 0x86 onIE86to89 ✓(specIncome/setSignal/guideRepair) | 低 |
| 0x87 | onDakDrawCorpus 0x9cfea0 | dakbid.go:1647 | case 0x87 onIE86to89 ✓ | 低 |
| 0x8b | onChatChannelIE 0x96a820 | baseapp.go:4968 | port 只有 miniclient 0x0C → 落 unknown | 高 |
| 0x8c | onChatIE 0x956000 | baseapp.go:1609 | port 只有 miniclient 0x0C → 落 unknown | 高 |
| 0x8e | onWorldChatIE 0x96db40 | baseapp.go:5364 | port 只有 miniclient 0x0C → 落 unknown | 高 |
| 0x93 | onDiscardItem 0x9d64e0 | discard.go:142 | port 無此 raw case | 中 |
| 0x94 | onDiscardEquipment 0x9d7080 | discard.go:207 | port 無此 raw case | 中 |
| 0x95 | onUseCommonItem 0xb01a60 | skill.go:91 | port 無此 raw case | 中 |
| 0x99 | onExchangeInvEqu 0x9e2560 | equip.go:685 | port 無此 raw case | 中 |
| 0x9a | onExchangeInv 0xa7a6e0 | r122.go:156 | port 無此 raw case | 中 |
| 0x9e | onConsignItem 0x9ae740 | consign.go:261 | port 無此 raw case | 中 |
| 0x9f | onUnconsignItem 0x9b0a60 | consign.go:487 | port 無此 raw case | 中 |
| 0xa0 | onReconsignItem 0x9b2f20 | consign.go:682 | port 無此 raw case | 中 |
| 0xb1/0xb3 | eid? friend 條件族 (friendParse)  | friend.go:491 | port 無此 raw case | 中 |
| 0xba | onFriendApply 0x9ec400 | friend.go:491 | port 無此 raw case | 中 |
| 0xbb | onFriendAccept 0x9edd00 | friend.go:598 | port 無此 raw case | 中 |
| 0xb5/0xcc/0xd0 | onFriendReject 0x9efd20 | friend.go:752 | port 無此 raw case | 中 |
| 0xd4 | onFriendDel 0x9f03e0 | friend.go:785 | port 無此 raw case | 中 |
| 0xd7/0xd8 | friendTeleportAct  | friend.go:907 | port 無此 raw case | 中 |
| 0xb9 | onFriendLeadBy 0x9f3ac0 | friend.go:1191 | port 無此 raw case | 中 |
| 0xbc | onTeamApply 0xb4bb40 | team.go:713 | port 無此 raw case | 中 |
| 0xbd | onC2SSubSlot → sub 0x78-0x83: sit/stand/shapeshift/relive/leaveHorse/emote/backStone/inquireStone/keepSkill/goToHell/kobold/mammon/SB×4/teamSub/tradeSub 0xa7b3e0 | r122.go:253 | port 無 0xbd case → 16-handler 族全落 unknown | 高 |
| 0xc0 | token→onAccountLogin；shortcutPayload→onSaveShortcut  | baseapp.go:3108 | onB8Channel case 0xC0 (D18r2 token→onAccountLogin) ✓部分；saveShortcut 缺 | 中 |
| 0xc2 | onCreateCharacter 0x963fc0 | baseapp.go:3753 | onB8Channel case 0xC2 ✓ | 中 |
| 0xc3 | selectCharacter→onSelectCharacter  | baseapp.go:4220/4208 | onB8Channel case 0xC3 ✓ (D16 varlen) | 中 |
| 0xc4 | onDisconnect 0x96a3a0 | baseapp.go:4917 | port 無此 raw case | 中 |
| 0xc5 | onSwitchChannel 0x96f320 | baseapp.go:5613 | port 無此 raw case | 中 |
| 0xc6 | onChatChannelIE 0x96a820 | baseapp.go:4968 | port 只有 miniclient 0x0C → 落 unknown | 高 |
| 0xda | onModifyConsign 0x9b2000 | consign.go:606 | port 無此 raw case | 中 |
| 0xd9 | onShowConsign 0x9b0720 | consign.go:444 | port 無此 raw case | 中 |
| 0xdf | onCloseConsign 0x9b4560 | consign.go:777 | port 無此 raw case | 中 |
| (0x84/eid) | dakPrice/guideSell (+0x88 family guideRepair)  | dakbid.go:1462 | port 無此 raw case | 中 |

## 3. 表 A「必須補」（高風險先；只寫報告唔掂 src，D18 正改 server_login.go）

| # | gap | ORIG 證據 | port 現狀 | 症狀/claim | 風險 |
|---|---|---|---|---|---|
| A1 | raw 0x02 avatarUpdate 誤入 `onSelectCharacter` | onBaseAppPacketLocked `bVar3==2`→0x958580（baseapp.go:1948）；cheatsheet §3 wire 0x02 avatarUpdateImplicit FIXED 20B | dispatchIE `case 0x02: onSelectCharacter`（server_login.go:691） | 真 client b8 bundle 帶 IE 0x02 → selectCharacter；`ParseSelectCharacter`（parse.go:162）對 20B avatar 形：data[1] 超界→Error=truncated→`name==""`→`sess.Selected` fallback **重發 world-entry burst**；data[1] 細→garbage name→FindCharacterByNameGlobal fail→**sendLoginFail spam** | 高 |
| A2 | raw 0x03 poseUpdate 誤入 `onCreateCharacter` | `bVar3==3`→0x9578e0（baseapp.go:1850） | `case 0x03: onCreateCharacter`（:693） | pose 幀進 createRole 流程（parse guard 擋住但 pose 全失）；port 姿態更新只认 miniclient 0x0B | 高 |
| A3 | raw 0x83 onUseSkill 被 station 三路搶 | `bVar3==0x83`→0xb16fa0（skilluse.go:275） | `case 0x83`→stall/dak/guide eid 三路（server_login.go:755） | 真 client 出技能落 eid 探測 → default logUnknownIe，**戰鬥全啞**；port onUseSkill 只有 miniclient 0x0D 與 bot 呼叫 | 高 |
| A4 | raw 0x85 onCancelSkill 被 dakDrawIncome 搶 | `bVar3==0x85`→0xb1b440（skilluse.go:1066） | `case 0x85`→dakDrawIncome/stall | 取消吟唱 drop | 高 |
| A5 | raw 0xbd sub-slot 16-handler 族 | `bVar3==0xbd`→0xa7b3e0（r122.go:253）sub 表：0x78 sit、0x79 stand、0x80 shapeshift、0x81 confirmRelive、0x82 leaveHorse、0x83 emote、0x7c backStone、inquireStone、keepSkill、goToHell、kobold、mammon、SB×4、teamSub、tradeSub | port 無 0xbd case；sit/emote/shapeshift 只挂 miniclient 0x11/0x12/0x14；keepSkill/goToHell/kobold/mammon/SB×4/relive/leaveHorse/teamSub/tradeSub/backStone/inquireStone **在 port 有函數但 0 caller** | 坐下/起立/變身/復活/寵物指令/隊伍交易邀請全 drop | 高 |
| A6 | chat 族 raw key | 0x8c chatIE、0x8b/0xc6 chatChannelIE、0x8e worldChatIE | port 只认 miniclient 0x0C；onWorldChatIE/onChatChannelIE 0 caller | 真 client 所有聊天 drop | 高 |
| A7 | raw 0x09 onReqEntityUpdate | 0x9888c0（baseapp.go:10254） | 無 case；onReqEntityUpdate 0 caller | client 補現請求 drop → 實體不同步 | 中 |
| A8 | discard/item/exchange/consign 族 | 0x93/0x94 discard、0x95 useCommonItem、0x99/0x9a exchange、0x9e/0x9f/0xa0/0xda/0xd9/0xdf consign | 全部無 raw case（函數存在，0 caller） | 丟物/使用物品/裝備交換/寄售全 drop | 中 |
| A9 | friend 族 + friendTeleportAct | 0xba/0xbb/0xb5+0xcc+0xd0/0xd4/0xb9、0xd7/0xd8 friendTeleportAct（friend.go:907） | 函數存在，0 caller | 好友/密友傳送 drop | 中 |
| A10 | 0xbc onTeamApply、0xc5 onSwitchChannel、0xc4 onDisconnect | team.go:713 / baseapp.go:5613 / baseapp.go:4917 | 無 raw case（onDisconnect 依賴 UDP 超時路徑） | 換線/斷線 IE drop | 中 |
| A11 | 0xc0 onSaveShortcut 分支 | shortcutPayload 0xa7cd20（r122.go:671）→ onSaveShortcut 0xa7d480 | onB8Channel 0xC0 只做 D18 token→onAccountLogin | 快捷鍵保存 drop（D18 範圍，只記唔掂） | 中 |

## 4. 表 B「不補」逐項原因

| 項 | 原因 |
|---|---|
| `onBaseAppPacket-fm` 0xb64a00 / `onLoginPacket-fm` 0xb64960 | Go `<autogenerated>:1` method-value 包裝，無 wire 語義；xref 無入邊屬正常 |
| `onDeadMoveBlocked` 0x9d3da0 / `onSitRotateBlocked` 0xb008e0 | 內部 guard（`aoiUpdatePos` 呼叫），非 C→S 入口；port 有同邏輯 |
| ~90 個 `Build*` codec「ORPHAN」 | S→C builder，由 world-entry/屬性流/AoI 路徑呼叫，corpus 只含 249 函數所以顯示 orphan；非 C→S 面 |
| `playerGrid.dispatch` 0x941620 | AoI grid 玩家分派運算，非 wire router |
| `cluster.ReadFrame`/`handleDown` | 叢集內部傳輸 |
| miniclient 慣例 case（0x0A/0x0B/0x0C/0x0D/0x0E/0x10-0x16/0x23/0x25/0x26-0x2E aliases） | 保留：GM/probe/miniclient 流量依賴；建議**雙 key 並存**（raw id 加 case，唔好刪舊 key） |
| 0x07 entity report / 0x08 charlist / 0x80-0x82+0x86-0x89 eid 族 / 0xc0 token / 0xc2 / 0xc3 | 已對齊（0x80-0x89 eid-routing 逐 range 對 ORIG isDak/isGuide/isBoat/isStone/monsterGet 驗證一致） |
| 0x01 authenticate（cheatsheet §3 wire 0x01 FIXED 4B） | ORIG baseapp switch 未見 0x01 分支（走 pre-branch/ack 路徑）；port case 0x01→onAccountLogin 為 miniclient 慣例，維持現狀＋記錄 |
| live `unknown IE 0x4b len=86` | ORIG 同樣無 0x4b 分支（0x40-0x7f 屬性段，ORIG 亦靜默），零修補 |

## 5. 形狀差異備註（已修/未驗）

- D16（C3 varlen 24B select）、D17（baseAppLogin tail）、D18（C0 token→onAccountLogin）已修，本輪反編譯覆核：ORIG 0xc0 分支=worldHas 探測只閘 token 儲存，`onAccountLogin` 無條件跑——與 port D18r2 一致 ✓（gate exe 0x9469e0 / server exe 0xc0 分支同構）
- ORIG 0x83 分支內 `isDakEIDBody` 0x9bb720／`isGuideEIDBody` 0xa18920 探測先於 useSkill——port 的 0x83 station 三路就是從呢度來，但 ORIG 探測不中時**落到 onUseSkill**，port 落 logUnknownIe——A3 的實錘
- ORIG 0x80 分支 corpse 用 `monsterGet` 0x9a2280（combat.go:385）無條件前置——port `case "corpse"` 註已對齊 ✓
- sub-slot 二級表 sub id 用 `uVar2`（body[0]），port 補 A5 時以 r122.go:253 decompile（`re/decomp/tw2server/server.(_Server).onC2SSubSlot__a7b3e0.c`）為準
- avatar/pose move-stream：ORIG pre-branch `ParseMoveStream` 0x803780 + `aoiUpdatePos`；port 在 server_login.go:2714 有對應 ParseMoveStream 呼叫（經 0x0A/0x0B miniclient path）——A1/A2 補 raw key 時應把 0x02/0x03 導去同一 move-stream 路徑

## 6. 建議移植順序（高風險先）

1. **A1/A2**：dispatchIE raw 0x02/0x03 → onAvatarUpdate/onPoseUpdate（拆除與 select/createChar 的 key 衝突）——world 移動即觸，改動最小（兩個 case 重 key）
2. **A3/A4**：raw 0x83→onUseSkill、0x85→onCancelSkill（station eid 三路搬去 0x84/0x86/0x87 raw key，與 ORIG 對齊）
3. **A5**：0xbd→onC2SSubSlot 框架＋sub 0x78-0x83 表（16 handler 一框架補齊，port 函數已在，只缺 dispatch）
4. **A6**：0x8c/0x8b/0xc6/0x8e chat 族
5. **A7**：0x09 reqEntityUpdate
6. **A8-A10**：consign/friend/exchange/discard/item/switchChannel/disconnect（全部「函數已存在、只缺 raw case」，一個 case 行一個 handler）
7. **A11**：0xc0 saveShortcut（等 D18 收權後）

## 7. 產物

- 本報告：`~/rea-work/tx2-go-re/re/PROTOCOL-SURFACE-AUDIT.md`（可 commit 禁 push）
- 反編譯 corpus：`~/rea-work/tx2-go-re/re/decomp/tw2server/*.c`（248 函數）
- 中間資料：`re/proto-surface-raw.json`（249 函數 VA/映射）、Ghidra 專案 `~/tools/ghidra_proj/tx2srv`（tw2server.exe noanalysis）
- src 零改動（D18 正在 server_login.go；A1-A11 留待 D19 後續或 D18 完工後）

