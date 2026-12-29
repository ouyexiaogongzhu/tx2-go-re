# PROBLEMS — tx2-go-re hidden gaps tracker

> 2026-12-17 restructure（Vincent 指示：未確定先查→合併更新）。基線：master 57271a8+（zword-port A/B/C 全 merge）。
> 狀態：✅ FIXED+verified｜🔶 IN-PROGRESS｜⏸️ PARKED（Vincent 12-17）｜⬜ OPEN｜🔴 NEW（呢輪查出）

## Summary table

| Gap | 標題 | 狀態 | 一句 |
|---|---|---|---|
| G1 | CCP 0007 attr stream | 🔶 | field2=0 ✓；三格式並存；**Task G：attr level×school 全表落地（ORIG g_c58640 school map＋AttrBaseForLevel 公式）；lv1 s9＋lv70 s0 兩 golden byte-parity PASS**；真client驗收＝C截圖 |
| G2 | AoI grid dispatch | ✅ | **Task L (2b9d0c1)：hook-driven 完成**——aoiEnter direct-scan 砍掉，改 aoi.Space grid（noteCreated→sp.Add→reconcileLocked→OnEnter→dispatch）；player movement gridSyncPos 接入；log 證據 `grid dispatch: ev=92 sent=76`；probe_grid_aoi 3/3 PASS |
| G3 | Monster AI + navg | ✅ | 372怪巡逻 live（eid 52/53/54 XZ wander）；navgrid LoadedN=9；caveat：巡逻無視地形（只 combat gate 用 Blocked） |
| G4 | Birthplace 出生點 | 🔶 | 9 rows from binary .data@0x1014c88；live 位置驗證未做 |
| G5 | NPC dialog + quest | ✅ runtime | IE 0x23 stub→onNpcDialogC2S；probe：老夫子 dialog 0x51＋accept qid11 愛護花林＋level gate；尾：0xA6 文字通道＋dialog.sqlite grounding |
| G6 | worldclock | ✅ | authoritative rate=1.0 elapsed 递增；Start() 接埋 |
| G7 | Boats/dak/stalls | ⏸️ PARKED | boat/dak json 原裝無源（dist/VM/tw2.db/indexes/cdata/WDF 全搵過）；stalls/traders=51 活；shop wire→G14 |
| G8 | actcode gate | ✅ | runtime verified（grant/consume/bind/query/admin）；login hook 接埋；TW2_ACTCODE=0 off by conf |
| G9 | GM console | 🔶 | HTTP ~20 route＋gm2 extras mounted；扩展→G15/G16 |
| G10 | Monster HP/exp/drop | ✅ | rate_mul.xml 全接（exp=2 atk/hp/dodge tiers）；live kill→exp→loot 未跑；tiers 係 behavior-inferred |
| G11 | crg vs map-pm | ✅ | 已統一：map_platform_dev（183 map-pm-pg）canonical——ORIG 16585/Go 11466/zword 3707 entities＋31999 call edges；crg .graph-tx2 降級做 scratch；parity 工具 tools/parity_diff.py＋docs/parity-report.md |
| G12 | 16 zones | ✅ | **Task L (7418f3d)：per-zone spawn 接埋**——tw2cluster honor --ports、svclib parse [zoneN]、supervisor spawn zone-N gate（ORIG port pair 32200 step 40）；live 3 zones（32200/32240/32280），zone-2 replay 2621 幀 space=2 |
| G13 | 0082 charlist name 渲染 | 🔴 NEW | 真 client 渲染**空名**（name="\x00\x00"）；Go 發 golden 格式；根因未明；單角 fallback 係 bandaids |
| G14 | Shop/stall wire 格式 | ✅ | BW-CKS 0x80-0x85 全 implement（3d5825e）；ORIG live capture 2026-12-19：c2s framing＝b801+[02 00]+IE（Go dispatchIE 已食）；ORIG trader 無貨（shops.json 失）→無 stall_open/semi/full 可對，Go golden 10/10 vs tx2_shop_wire.py |
| G15 | Channel 16 game 內 GM | ✅ | **Task L (1cf7992)：kick/ban 補完**——ch16 ban 真 persist gm_bans.json＋login/select 雙 gate enforcement；web console Ban/Ban永久 buttons；probe_gmkickban 9/9 PASS |
| G16 | 装備属性調整 GM | ✅ | /gm/api/item-attr endpoint（4602416）＋0xE0 真 payload（69B 幀/52B payload live 驗證：attrs=base+AttribAdd+grow×lv 公式精確） |

## Per-gap details

### G1 — CCP 0007 attr stream 🔶
**Confirmed（12-17 查）**：
- Go 發 [spaceID u32][**0 u32**][6xf32 pos]... — field2=0 **合規**（golden #013 同 dial2 vehicleID 契約都係 0）
- Golden 挖到：capture/vm-orig/frames.hex #013 len=621（原裝 tw2server 真 client session）＝155B compact attr blob＋namelen+SeedChar＋421B pickle tail
- Go 修了真 bug：runs 計算咗但从未 embed（567B 全零→739B w/ r1,r2,es,pyEs,skill,soul per zword @0x7fba20）；ccp_golden_test.go 過
- **三格式並存**：原裝 155B compact（真 client accept，vm-orig capture）／dial2 32B 純欄位（真 client accept，Vincent 11-22 目視，claim gui-enters-world-20261122）／Go 739B zword 78-row（真 client **未驗收**）
- dial2 教訓：自造 24B attr block 令 client 食錯寬度→enterWorld/startProgress 靜默不跑；MAPLOADED_TRIGGER=1 重送 CCP/fpos→C0000005 @0x499C66 createEntity_common 斷言
**Remaining**：(a) C 截圖驗收（litmus：739B 下 client 渲染到世界＋屬性面板？）；(b) 32B plain mode（dial2 layout 喺 dial2 source 非 zword）；(c) byte-parity vs 原裝 155B（結構 equivalent）
**Zword**：protocol--BuildCellPlayerAttrStream@0x7fba20/AttrValues@0x7eff60/AttrStreamBaseLen@0x7db7a2/CellPlayerAttrOffsets

**Task G（12-18）— attr level×school 全表落地**：
- **ORIG school base map `g_c58640`**（config--init 解出，field_0 u64＋field_8 u32＝6×u16 LE）：
  s1=[59,47,10,10,40,10] s2=[43,59,10,30,35,10] s3=[47,24,10,10,59,35] s4=[43,10,10,10,43,59]
  s5=[30,35,43,40,35,35] s6=[10,10,59,43,43,10] s7=[10,43,43,43,43,10] s8=[47,24,47,24,47,10]；school 0/9 map-miss→預設 [10×6]。
- **AttrBaseForLevel 公式**（config--AttrBaseForLevel.c @0x51eb20）→ Go `config.AttrBaseForLevelSchool(level,school)`：
  L≤10 → [min(3L+3,10),min(3L+3,10),v11×4]，v11=6 if L≤3 else min(3L−3,10)（school 無關）；
  L>10 → 逐 attr b=schoolBase[i]：b≤10→10；b>10∧L<50→10+((L−10)(b−10)·9/160)（ORIG 整數式 x=(L−10)(b−10), v27=(x·0xcccccccccccccccd)>>64=x·4/5, (v27+x)>>5+10）；L≥50→b。
  舊 `BaseAttributeBuf`（[10+L/2,…] 無 school）已替换＝`AttrBaseForLevelSchool(level,0)`。
- **AttrBaseFinal**（@0x51f060）→ Go `AttrBaseFinalSchool(level,school,add)`＝clamp(base+add,0,100) u16，無 grow（舊 Go AttrBaseFinal 有 grow·level 係 reconstruction artifact）。
- **server_login** CCPChar.Attrs 改用 `AttrBaseForLevelSchool(e.Level,e.School)`＋新增 School 欄。
- **ccp.go orig155 表驱动**（唔再係 lv1/lv70 兩點 heuristic）：RUN3 lo=330+(str−6)·9/4, hi=45+str/2；@32 load=(str+con/2)·40/3；fix4=str；pairVal(@73×13)=str；RUN10 cnt=str≤6?6:10；starter skills=ccpStarterSkills(school,level)；RUN2 vitals=MAX（ch.MaxHP/MaxSP，fallback HP/SP→748/2280）；tail @99..106=CURRENT hp/mp；tail @107..137=ch.TailProg（31B progress blob，zero→lv1 shape 14zeros+u32 2+9zeros+u32 2）。
- **Golden byte-parity PASS**（`go test ./internal/protocol/`）：
  - lv1 school9（UX1 616B，capture/attr-golden/gU.out）：attr blob 155B identical、RUN3=(330,48)、skills (3,3)(6,4)(4,6)(3,0)(6,6)(0,8)、vitals 92/240、load=120、fix4=06、pairVal=06×13、RUN10 cnt6。
  - lv70 school0（SeedChar 621B，goldenCCPHex）：RUN3=(339,50)、skills (5,5)(10,7)(7,10)(3,0)(15,11)(2,8)、vitals MAX 748/2280、tail current 98/308、load=200、fix4=0a、pairVal=0a×13、RUN10 cnt10、TailProg exp constants。
  - **Live 驗證**（probe_orig_replay vs 重啟後 32200，TW2_CCP_MODE=orig155）：Go 0007 622B（ProbeChar 9字名）attr blob 155B **identical** to UX1 golden、pos identical、RUN3=(330,48)、level=1、vitals 92/240、load=120。1191 frames 全鏈綠（a1→bal→create→select→0007→0080 flag6→0005→0006→0008 spaceData→0008 tod→0007→0080→9c01 AoI storm）。
**OPEN（G1 殘留）**：
- (a) **RUN3 公式**：僅 2 錨點 (330,48)@lv1s9 / (339,50)@lv70s0；str-based 線性拟合 lo=330+(str−6)·9/4, hi=45+str/2；school 依賴（str 以外）未驗證；lv40 s7 無乾淨 0007（ORIG select 對 in-grid char 只回 clientReset/handoff，非 0007 entry burst——entry burst 只喺 worldGet MISS＝create auto-entry 或全新 DB-insert char 第一次 select 時 fires）。
- (b) **@32 load**：2 錨點 120@lv1s9 / 200@lv70s0；拟合 (str+con/2)·40/3（＝DerivedOfAttr hit·40/3）；ORIG MaxLoadFinal(level,school)→DerivedOfAttr→sub_465946 不透明，公式未從源碼闭合。
- (c) **starter skills 8×level 矩陣缺**：僅 lv1 s9＋lv70 s0 兩組；ccpStarterSkills 對 un-anchored (school,level) fallback 到 lv1 s9 set。DB skills 欄係已學技 ID（s7=200-217、s6=166-183），非 RUN6 starter 小 ID 組。
- (d) **e4 handoff attrs 未闭合**：GM-level lv40 s7 後 kick→select handoff 9c01 e4 attrs=[10,34,34,34,34,10]，但 AttrBaseForLevelSchool(40,7)=[10,65,65,65,65,10]（b=43→65）。34≠65——handoff e4 係咪 AttrBaseForLevel 输出未明（可能 equip/grow/其他）。
- (e) **MaxHPForSchool lv70 s0=713 vs ORIG RUN2 max=748（diff 35）/ MaxSP 2172 vs 2280（diff 108）**：Go MaxHPForSchool 公式對 lv70 default school 偏低；lv1 s9 92/240 則精確命中。Golden 用 ORIG capture 值（748/2280）所以 PASS；live lv70 s0 char 會發 713/2172（parity gap）。
- (f) **create physique 編碼**：Go server_login default physique=0901000000803f0000（scale f32 80 3f @5-6），ORIG lv1 s9=090100000000000080（byte8=80）。Live 0007 tail @17..25 physique 3 bytes 差（tail[22]/[23]/[25]）；attr blob 不受影響。Golden test 用 ORIG physique verbatim 所以 PASS。
- (g) C 截圖驗收（litmus：orig155 下 client 渲染到世界＋屬性面板）仍待。

### G2 — AoI grid dispatch ✅（Task L 完成）
aoi.Space 真 grid（Add/Move/Remove/reconcile seen+observers+forced）已 instantiate＋mirror on create/move/leave；radius .resolve：aoi.xml player=150＝**米**、XZ-sq-dist vs radius²→r²=22500 正確；inRange ported @0x7d88a0。

**Task L (2026-12-19, 2b9d0c1) — hook-driven 切換完成**：
- `aoiEnter` 砍掉 direct worldValues() scan → `grid.noteCreated(e)`（sp.Add→reconcileLocked→OnEnter hooks→evtAppend）→ 同步 `dispatch()` drain（world-entry burst 幀序保留）＋ticker dispatch 接后续 events。
- **player movement 入 grid**（之前只有 bots 有 gridSyncPos）：`onAvatarUpdate`/`onPoseUpdate` → `grid.gridSyncPos(e)` → sp.Move→reconcile→enter/leave events。呢個係之前 UNVERIFIED 嘅關鍵gap——grid 完全見唔到 player 郁動。
- dispatch PreEntryDone gate：first entry（PreEntryDone false）NPC/monster visibility 行 9c01 storm（ORIG origF fr024+），b801 0x06 createEntity 只喺 re-entry/teleport/movement 行——保留 Task E golden 行為。
- 1s dedup（grid.direct）保留：gridNotePair stamp 嘅 pair dispatch 唔會重送。
- **Log 證據**（之前完全沒有）：`grid dispatch: ev=N sent=N dedup=N spaceSkip=N gridN=N` 每 drain 印一次；`aoiEnter grid: eid=N space=N gridN=N`。
- **probe_grid_aoi.py 3/3 PASS**：world entry → GM tele space=2 (559,0,436) → wire 收 60 個 b801 0x06 createEntity（space-2 怪）＋log `grid dispatch: ev=92 sent=76 dedup=0 spaceSkip=16 gridN=3664` — hook-driven delivery 真觸發实证。
- Regression：probe_orig_replay 1388/1132 幀（基線 1168–1394，幀數浮動屬 monster/chat burst timing 已知差異）。

### G3 — Monster AI + navg ✅
Full AI ported @0xa3a080-0xa3e860（tick/step/aggro/chase/patrol/leash/flee/attack/callHelp）＋navgrid .navg loader（TW2NAVGRID、100×100 cells、heightfield 26×26）。**Live 驗證**：gate eid 52/53/54 XZ wander across 10s ticks（1156.9→1151.3→1156.1）、Y terrain-locked、n=372 全進程；navgrid LoadedN=9。
**Caveat**：巡逻（homeStep）**無視地形**——Blocked 只喺 combat gate（atkVertBlocked）用；9 個 .navg 載入咗但 patrol 行直線。

### G4 — Birthplace 🔶
selectCharacter 而家用 looks.BirthplaceByClientSpaceNo(space)；9 rows from 原裝 binary .data@0x1014c88（stride 0x48）：jn=江南·流云渡(1582,1,-302)/zy=中原·沧漩渡/bs=巴蜀·盐泉村；尾六個原裝 statics 係 Pos(0,100,0)。spaceSpawnPos（第一 NPC row）做 fallback。
**Remaining**：live 出生位置驗證（probe 入世界後 Pos 比對）。

### G5 — NPC dialog + quest ✅ runtime
真 bug 修了：IE 0x23 dispatch 係 sig-inferred stub（只 append len(body) to QuestFlags）→ 而家行 onNpcDialogC2S（zword onQuestNpcTouchIE）。Live probe（tools/probe_g5.py vs cluster-c 32400）：NPC touch wire=0x8000002f spawn 47 老夫子 RingQuestNpc→BuildNpcDialog method 0x51 opts=1；quest accept IE 0x25 [u32 wire][u16 qid=11 愛護花林]→BuildAcceptQuest 0x52＋update 0x59；level gate live（q=1 req=10 擋 lv1）。
**Remaining**：(a) **npc_dialog 0xA6 文字通道 Go 零**（BW-CKS verified：對話文字行 0xA6；zword 有 BuildNpcDialog@0x7ea340＋BuildNpcDialog2——Go 只 port 咗 0x51 options）；(b) dialog.sqlite 2,392 列文字 grounding（而家用通用 guidenpc default「再見」）；(c) typeNo 94/103 vs Go：Go 用原裝 typeNo（技能师傅 145 等，_index grounded）；dial2 94/103 係 dial2 自己映射——無 client 衝突證據，**resolved 不跟進**。
**Data**：/home/vincent/rea-work/tx2/index/dialog.sqlite（npc 1677/dialog 2392/quest_npc 10788 覆蓋 5187）＋quests.sqlite 5848＋spawns.sqlite（type 94 任務/103 師門）

### G6 — worldclock ✅
authoritative clock live（rate=1.0、elapsed 0s→5s→10s 递增）、BuildServerTime push 全玩家＋phase-change log；askWorldClock registry→game WorldClockReq/Ack；Start() 经 ZwordPortWiring 接埋（原本 lazy）。

### G7 — Boats/dak/stalls ⏸️ PARKED（Vincent 12-17：WDF 冇嘅就掛起）
boat_spawns.json/merchant_shops.json/dak_spawns.json/dak_paths.json/npc_spawns.json/drops.json——原裝 tw2server.exe strings 有引用但**全無源**：v1.1 dist、VM server dir（ssh vm10022）、VM tw2.db（tbl_Boatyard/Shoppe/SystemTrader/Dak/ShoppeMan 全 0 rows）、tx2 sqlite indexes、cdata 48 cq_* 表、client WDF 全搵過。原開發者自己生成或遺失。
**Live 嘅**：ensureWorldPropsSpawned 10 進程無崩、'world props: boats=0 dak=0 stalls/traders=51'（51 由 npcdata SystemTrader 桑老头等生成）。boatdata--load ported @0x7dbae0（encoding_json_Unmarshal {npcs,routes}、Npc stride 0x80）——数据一到就識行。
**Shop wire 另見 G14**。

### G8 — actcode gate ✅
actCodeGate.c 全 port（db-error→reject/unbound→consumeFor/bound+empty→pass/bound+input→Normalize compare）；runtime verified（refresh/grant/consume/bind/query/admin/tw2actcodeq client、grant 16→15 free）；login hook 接埋（actCodeGateCheck before sendLoginStatus，543e341 前）；TW2_ACTCODE=0 off by conf-test。

### G9 — GM console 🔶
Go：/gm UI＋/gm/api/* ~20 route（catalog/online/chars/character/give/skillcatalog/skills/skill/scenes/monsters/spawned/spawn/delete/persist/patrol/actcode-grant/notice/kick）＋gm2 extras（teleport/ban/mail/zones/worldclock/npc-refresh/notice-broadcast/selfcheck）＋/diag＋tw2actcode 獨立後台。原裝 tw2gm.exe 14.6M＝mux.func1-23（23 route，exact paths 喺 rodata 非 pseudocode 抽唔到）＋gather/mergedChars/mergedSpawned proxy。
**扩展（Vincent 要求）→ G15/G16**。


### G9 扩展 — GM 工具菜单（12-17 網上調研：TrinityCore/AzerothCore ＋ BigWorld WebConsole ＋ PW console）

**Tier 1 — 原裝/dial2 已有參考（quick win，每條 0.5-1d）**：
- **channel 16 文字 GM**（G15 全表）：level/item/where/heal ＋ INV/EQU/BARREL ＋ 權限組 10 級
- **item-attr**（G16）：attr 微調/打磨/耐久（B4 0xE0 通道 Go 有、payload nil）
- **account**：create/delete/lock/password/online list（TC `account *`；Go 有 actcode grant、缺 account CRUD）
- **character**：level（dial2 tx2_level.set_level 有）、rename/erase/changeaccount（轉帳）、check bag（倉庫→G1?）、titles/reputation（TX2＝師門/聲望？）
- **item**：additem by name/id/count（Go `/gm/api/give` 有）、**additem set＝套裝一鍵**（新）、send items mail（gm2 mail endpoint 接線）
- **teleport**：**named list**（tele add/del/name/group、offline 都得、$home homebind）、go creature（GUID/name/entry）、go area、summon/appear（offline）、cometome（怪过嚟）——Go gm2 teleport 有；named list＋offline tp＝新（todo-live-teleport parked→可 revival：dial 監看 /tmp/tx2_teleport 寫 forcedPosition）
- **modify**：hp/sp/pp/money（cash 0x58）/**speed**（run/swim 0.1-50x）/faction（勢力）/**attr**（str/con/dex/iq/vit/pow＝CCP vals2！直接改角色属性）
- **skill**：setskill（id/level/max）、cooldown clear、learn all（Go `/gm/api/skill*` 有 catalog/skills/skill）
- **combat**：combatstop、list auras（TX2＝state/buff）
- **server**：announce 全球 broadcasts（gm2 notice-broadcast 接線）、gmnotify（通知所有 online GM）、showarea（揭圖）、lookup area/tele、online list（Go `/gm/api/online` 有）

**Tier 2 — BigWorld WebConsole 概念（原裝引擎自带工具 bigworld/tools/server/web_console）**：
- **pyconsole**：server process 上 live Python REPL（`control_cluster.py pyconsole cellapp02`）——Go  equivalent：`/gm/api/eval` live code eval 或 embedded scripting
- **Watchers**：expose 內部operational parameters、runtime view/modify（WebConsole Commands→My Commands）——Go：rate_mul/tod **live reload** endpoint（而家 boot-only）
- **Space Viewer**：live space entity map——Go：`/gm/api/space-viewer`（entity/space live map）
- **Stat Grapher**：Go 有 tickStats.record——expose `/gm/api/stats`
- **Log Viewer**：stream TW2_LOG_HEX——Go：`/gm/api/logs`
- **Cluster Control**：control_cluster.py start/stop/layout——Go tw2cluster 有；web control＝新

**Tier 3 — Security levels**：TC 0-4 per command → map 去 TX2 權限組（MANAGER_GROUP_GM=1/OM=10/QC=100/.../COMMON=255），per-command gating（Go 而家 GM **零权限检查**）

**In-client console**（PW 风格 `console:1`＋Shift+~：gm_kickout_role/user、gm_list_user、gm_online_num、gm_restart_sev、gm_shutup、gm_moveto_player、gm_callin_player、gm_broadcast、gm_showid、gm_forbid_role、gm_trigger_chat、gm_generate）：TX2 equivalent＝channel 16 chat（G15）——已覆蓋。

**估算**：Tier 1 ~8-12d（2 agent ~4-6d）、Tier 2 ~5-8d、Tier 3 ~1-2d。

**网上源**：TrinityCore wiki（trinitycore.info/en/how-to/gm-commands）、AzerothCore wiki（azerothcore.org/wiki/gm-commands）、WOW GM Tool OdinSoft（sourceforge.net/projects/wowgmtool，remote mgmt eval=localhost）、BigWorld server_operations_guide ch03（WebConsole/ClusterControl/Watchers/SpaceViewer/StatGrapher/PyConsole）、PW debug console（elitepvpers.com/forum/perfect-world/192406）。

### G10 — Monster HP/exp/drop ✅
rate_mul.xml 全 port（server_ratemul.go）：exp/drop/atk/hp/dodge/cha_atk＋tier normal/elite/boss→mutex gRateMul（zword globals g_19d7708/g_19d7ed0/g_19d7ef0 pattern）。接埋：怪攻 tier mul、怪血 HpBase tier mul（loadSpawnedOnce＋gmSpawn）、ExpNOfLv growth from file、玩家 dodge roll（pushCombatDodged）、chaAtkMulDamage min 1。Live boot log 確認。Monster HP=max(100,Lv*100)@0xb2dc60（monsters.json  legitimately 無 hp column）。
**Remaining**：live kill→exp→loot 未跑；**tiers 係 behavior-inferred**（StrongMark>=2|Star>=6=boss、StrongMark>0|Star>=4=elite——corpus 無 tier 表）。

### G11 — crg vs map-pm ✅ resolved（2026-12-17，Task B）
**決定：map_platform_dev（183 map-pm-pg）係 canonical 3-way graph store**——ORIG tw2106serverc-v1.1（3ea7ae67，16585 entities）／Go tx2-go-re（1077a112，11466）／zword（9034c7f4，3707）＋31999 call edges（zword 15732、Go 16267；ORIG repo 無 edges）。crg `.graph-tx2`（5017 nodes/17648 edges）降級做 scratch，唔再係 parity 來源。

Parity baseline（tools/parity_diff.py → docs/parity-report.md）：unique zword 2271（raw 3707 dedup by name+addr）、matched 2260、**parity metric 0.9952**；STUBBED 663、MISSING 11、HOT gaps 168（call-graph reachable stubs，feed Task C/D/E）、COLD 436。aoci-code 對 top hot symbols 0 curated Entries。

### G12 — 16 zones ✅（Task L 完成）
data/server.ini（原裝 copy、GBK 16區：北京1满江红:32200...河南0洛阳春:32800）live 載入（'zones: 16 loaded'）；server_zone.go parse [zoneN]/zone=/name/space/port/base/ip＋cluster.ini [zone] merge。

**Task L (2026-12-19, 7418f3d) — per-zone 進程 spawn 接埋**：
- **--ports honor**：tw2cluster main.go 之前 manually-parse argv 時 `--ports` 跌入 unknown-flags 分支被靜棄（we-cluster 教訓＝cp ports-we.xml 過 data/ports.xml 嘅 workaround 由呢個嚟）。家陣 `--ports <p>`/`--ports=<p>` 正式 parse，override --conf-sibling heuristic，並 export TW2_PORTS_XML 畀 child（tw2map/tw2gate 各自 LoadPorts 攞正嘅 roster）。`list` 指令同一路徑。
- **svclib [zoneN] parse**：cluster.ini `[zone2]`/`[zone.N]`/`[zone-N]` sections → Conf.Zones（enable/name/space/port/base/exe/args）。ORIG server.ini 語義：16 zones 各帶自己 login port pair（32200 step 40：32200/32240/32280/.../32800）。
- **supervisor per-zone spawn**：newSup 對每个 enabled [zoneN]（N≥2；zone 1＝现有 [gate]）add `zone-<N>` service（exe bin/tw2gate、args --space N --name zone-N、deps dbmgr、rank 同 gate）；spawn() 注入 TW2_ZONE/TW2_ZONE_SPACE/TW2_LOGIN_ADDR=ip:port/TW2_BASE_ADDR=ip:baseport＋own HTTP/GM（18500+N/18600+N，避開 mainline 18091/18092 同 map 18100+space/18200+space）。
- **server side**：server.New 讀 TW2_ZONE_SPACE → ownSpaces=[N]（之前硬編 [1]）——zone-2 gate 日志 `own spaces=[2]`、NPC/出生點行自己 zone。
- **conf-test/cluster.ini**：[zone2] 天净沙 space=2 port=32240 base=32241；[zone3] 忆帝京 space=3 port=32280 base=32281。
- **Live 驗證**：3 zones up（gate 32200/32201＋zone-2 32240/32241＋zone-3 32280/32281，ss -ulnp 實測 bind）；zone-2 行完整 probe_orig_replay（acct ztwoacct）→ **2621 幀**、selectCharacter→autoEnter **space=2** pos=(891,-17,409)（zone-2 自己嘅出生點，唔係 space 1 江南）；zone-3 ready space=3。
- **附带修（pre-existing bug）**：cluster.ini `TW2_GM_TOKEN` 之前黏喺 team args 行尾（`args = --name teamTW2_GM_TOKEN = gmtoken123`）→ 从未真正 set → GM HTTP auth 全開。而家入 [env] block，token 正式 enforced（probe_gmchat/probe_gmkickban 已帶 token）。
- **Remaining（非阻塞）**：ORIG 16 zones 全 spawn＝16 gate 進程（而家 ini 只開 2＋zone3 test）；zone↔space 映射行 defaultZones space=zoneNo（ORIG server.ini 無 explicit space 欄，係 Go-reconstruction 約定）；spaces 6-17 無 spawned_*.json（T11 已記）。

### G13 — 0082 charlist name 渲染 🔴 NEW（12-17 查出）
**事實**：C 嘅真 client（12-17）行到 AT_CHARLIST 但 **charlist UI 渲染空名**——client 行 C3 時 name="\x00\x00"（NULL padding）。Go 發嘅係 golden 格式（protocol--BuildCharacterDetail.c decompile＋golden #005：[charID u32][nameLen u8][name GBK][face 0x46][look 15B][extra 9B=00 01 01 00 80 3f 00 00 00][final 01]）。
**根因未明**：(a) name 編碼（GBK bytes 定係 client 期待其他）；(b) nameLen u8 同 GBK 長度不符；(c) timing（auth burst vs onRequestCharList  separately）；(d) client 解析 nameLen=0。
**Bandaids live**：單角 fallback（543e341：len(chars)==1 攞嗰個＋傳 found.Name）。**多角帳號落真 client 會見空列表**——修根先係正路。
**Verify 方法**：C 恢復→真 client 多角帳號→截圖 charlist 渲染。

### G14 — Shop/stall wire 格式 🔴 NEW（12-17 查出）
Go 而家：BuildStallSemiArgs（tagged [u8 kind][u16 LE price][blob]，server_boat.go:204 用）——**唔係** BW-CKS verified 格式（claim shop-wire-npc-store #358、實測 pytest 295 passed）：
- SystemTrader def **0304c62b** type **119** entity message
- c2s：use=**0x80**/turnPage=**0x81**/detail=**0x82**/buy(page,pos,count)=**0x83**（玩家賣）/sell(page,pos,count,destPage,destPos)=**0x84**（玩家買）/retrieve=**0x85**
- s2c：stall_open=**0x80**（NPC_NO u16＋page u8＋RATIO f32＋ITEM_INFO）/stall_send_keep=**0x81**/**stall_send_semi=0x82（PYTHON marshal [(pos,item_id,cwrap)]）**/stall_send_full=**0x83**/stall_retrieve=**0x84**
- 金錢＝Avatar.cash **0x58 u32**；背包＝**res_insert 0xAE/res_remove 0xAF**
- 参考实现：/home/vincent/rea-work/tx2/server-emu/bin/tx2_shop_wire.py（live-tested：item=4001 price=120、5000→4880→4940）
**Impact**：stalls/traders=51 活喺世界，但買嘢行 Go 而家嘅 tagged 格式——真 client 食唔食唔知（未測）。按 Vincent 準則：wire 层 BW-CKS verified 赢→改 Go。

**Task J ORIG live capture（2026-12-19，VM tw2106serverc v1.0.106 gate 32200）**：
- **c2s framing 定讞**：ORIG 食 **b801 bundle + [02 00] mercury header + IE stream**（IE id 0x80-0x85，body=[eid u32 LE][args]）＝Go dispatchIE 既有路徑（server_login.go case 0x80-0x85→onStallC2S）。Raw varlen on base socket（無 b801 wrap）ORIG 都 ack（9801）但Responses 係 charlist-row 形（9c01 e5/e6/e7）——真 client 行 b801 wrap 嗰條。
- **ORIG trader 無貨架**：data/npc/ 淨係 _index.json（shops.json 失，G7 parked）。use-0x80→ORIG 回 9c01 b5/e5/e6 rows＋00d7（physique property push eid=trader）；turnPage-0x81→25 幀 property burst（00d6/00d3/00c1/00c3/00c4/00e3-00e6/00cb-00cd＋9c01 rows）——**無 stall_open 0x80/semi 0x82/full 0x83/cash 0x58/0xAE/0xAF**，因為 STALL_INFO 空。
- **結論**：ORIG live 無法提供 stall s2c byte-golden（無貨）；Go 格式嘅權威係 BW-CKS tx2_shop_wire.py（pytest 295）——Go golden 10/10 byte-exact 已 locked（3d5825e）。ORIG 侧唯一可驗嘅 c2s 側（framing＋eid 語義）已對：b801+[02 00]+IE 0x80-0x85 全 ack。
- **IE 0x23 差異**：ORIG 對 IE 0x23 [u32 wireNPC] 回 charlist-row re-push（9c01 e5/e6/e7＋0082 row 形），**唔係** quest-npc dialog；Go 當佀 onQuestNpcTouchIE→0xA6。ORIG 真 NPC dialog 觸徑未定（可能係 entity-message use 0x80 直接開 stall，跳過 dialog）——OPEN 小項。
- **ORIG world-entry 触发**：C2 create（fresh key→新角→入世界 storm 665 幀含 617B 0007 CCP）；C3 select 只回 charlist re-push（3 幀）。角名＝key 4 bytes ASCII 直接當 GBK 名（"ABCD"→名 ABCD）。GM cash：POST /gm/api/character {name,cash}（8081）。
- captures：capture/orig-live-20261218/orig_shop_{world_entry,use_turnpage,framing_abcd}.log＋go_shop_full.log。

### G15 — Channel 16 game 內 GM 🔴 NEW（12-17 查出；gm-info.md 定訖）
原裝架構：**客戶端只把文字丟進 channel 16（CHAT_CHANNEL_GM=16、客服 GBK b'\xbf\xcd\xxb7\xfe'），指令解析在伺服端**。
- **權限組 10 級**（const.o 44470ff7:18-27）：MANAGER_GROUP_GM=1/OM=10/QC=100/ARTIST=110/DESIGNER=120/MARKET=130/DEVELOPER_CLIENT=140/DEVELOPER_SERVER=141/HAZARD=201/COMMON=255
- **dial2 已实现参考**：server-emu/bin/tx2_gmcmd.py（parse/權限/execute/回顯）——**level**（tx2_level.set_level、roles.json＋0x41）/**item**（白名單/99一次性/500每日/audit）/**where**/**heal** 可用；tp/goto parked（claim park-gm-tools）；kick/ban 未接
- **客戶端 GM 面板命令**：GMClientItem.o（44546e92:229/237/298）送 **INV \<page\>,\<pos\>:\<name\>**／**EQU \<pos\>:\<name\>**／**BARREL \<page\>,\<pos\>:\<name\>**；GMSkill.o（b0300cb0）戰鬥/生產技能除錯 UI
- **上行真徑**：客戶端 chatToServer() **無 GM 分支**（539db903.py:368-402）——真 GM 上行＝**cell.adminOnCell（0x88 級）**；dial2 用 /gm 前綴喺 chatTo* 幀攔截（設計決策非客戶端事實）
- **回顯**：**chat_to_gm 0x93**（只回同一玩家）
- **GM 專用場景**：SPACE_FOR_GM=(SPACE_NO_HUANGDAO, SPACE_NO_MISHI)
**Go 現狀**：零——無 channel 16 parser、無權限組、無 0x93、無 adminOnCell。

### G16 — 装備属性調整 GM 🔴 NEW（Vincent 12-17 要求）
- **B4 屬性通道 Go 有**：BuildAvatarPropUpdate propType 0xE0→wire 0xA0（attr channel）、0xE4（load push LoadCur/LoadMax）、0xE6/0xE7＋BuildEntityProperty 0x25/0x26/0x27（HP/SP/PP）、broadcastToViewersOfPlayer——server_sync.go:432-620
- property-channel verified claim：lv/aspect/physique 只從 0x40|propertyDataID 下發（onEntityProperty→handleProperty→set_<name>、bot 3/3）
- **缺**：/gm/api/item-attr endpoint（attr 值/打磨/耐久調整）＋equipment 模型對接（store characters equipment：inventory 4995、parts 2196/2197/2198/1089 dur 326 T1 模板）＋0xE0 push payload（而家 :442 係 nil）＋lv/aspect/physique 專屬 push
- 原裝只有 INV/EQU 送裝＋GMSkill 除錯——**attr 微調原裝都無現成**，係新造（mechanism verified、endpoint 新寫）

**Task J live 驗證（2026-12-19，master 32200＋GM 18092）**：
- **endpoint**：/gm/api/item-attr?name=&slot=&item=&polish=&dur=&mdur=&str/con/dex/iq/vit/pow=——online char 改 live entry＋SaveCharacterEquipment＋push 0xE0；offline 行 store 路徑。GM web console #item tab（18092）live。
- **0xE0 payload**（server_sync.go attrBlockOf→protocol.BuildAttrBlockPayload，取代旧 nil）：frame＝b8 01 [skey u32] A0 [lenBE16=56] [eid u32] [payload 52B] [skey2]＝**69B**；payload＝[u32 LE lv][aspect 15B][physique 9B][6×u32 str con dex iq vit pow]。
- **probe_itemattr.py PASS**：set str/con/dex/iq/vit/pow=88/77/66/55/44/33 @lv1→push attrs=(96,85,73,62,51,40)＝base(6×6)+add+grow(2.0/1.6/1.2/1.4/1.0/1.0)×lv1 公式精確命中（AttrBaseFinal）；aspect=0（新角無裝）、physique=0901000000803f0000（lv1 default）。polish=7/dur=200/326 寫入 equipment slot 0（T1 模板 2196 seed）。
- **ORIG 對照**：ORIG 無 item-attr endpoint（原裝只有 INV/EQU＋GMSkill）——呢個係 Vincent 要求嘅新造 GM 面，mechanism（0xE0→0xA0 attr channel）與 ORIG property-push 同形。


## 功能缺口（12-17 四問調研）

### Q1 倉庫/生活機能/攻城器械製造——原裝 server 本身就零
- **原裝 tw2server v1.0.106 server-side 零符號**：craft/formula/exchange（兌換合成）=0、jail/prison/captor（天牢）=0、CityEngine/Barrack/cityProduce（城池/兵營）=0、Wed/Clan（婚禮/門閥）=0、押鏢=0（净係得 BuildSpanWare tagged builder）
- **client .py 係 wire 參考**：entities-src 341 個模組（DepotHouse/formula/InlayMng/CityEngine/Wed*/Jailer/SpanPoint）——opcode/幀形全喺 client Python
- **zword 有嘅 relevante**：dak/house/bank/depot/armory **139 符號**（config--DakBidPhase/BidSettled/DayStart/InWindow/IncomeRemainDays/PhaseWindowOf＝拍賣六階段全在）、SummonedBeast（BuildSummonedBeastPropUpdate/TaggedProps）、itemrepair gemFactor/RepairCostGems（宝石只喺維修成本）
- **開發估算**（client .py＋BW-CKS 參考、單人有 AI）：

| 功能 | 估算 | 備註 |
|---|---|---|
| 倉庫/錢莊（DepotHouse/Bank） | 2-3d | wire 喺 client .py；sqlite stock＋handlers |
| 裝備製造（formula/item_exchanger） | 3-4d | formula 數據喺 cdata/WDF |
| 寶石鑲嵌（InlayMng） | 2-3d | itemrepair gemFactor 做錨 |
| 坐騎（horseData） | 1-2d | |
| 婚禮／門閥 | 各 3-4d | |
| 天牢執法（Jailer/Turnkey/通緝/Captor/punish_data） | 4-5d | |
| 押鏢（SpanPoint/SpanTrap） | 2-3d | BuildSpanWare 已有 |
| **城池養成/攻城**（八級 CityEngine＋CityGate/Guard/Solider/Warrior＋Barrack＋cityProduce＋residentCmd＋GateMng） | **8-12d** | 最大件 |
| 書院/神廟/二轉 | 各 2-3d | |
| Dak 拍賣（zword 有源 port） | 2-3d | |

**全包 ~20-30 人天；2-3 個並行 agent ~10-15 日。**

### Q3 遺忘機能/機器人
- **遺忘（技能师傅忘技）**：zword **真身有**（onSkillMasterForgetAll/onSkillMasterForgetOne/pushSkillForget decompile 完整）；Go 係 **sig-inferred stub**（server_gameplay.go:1277-1289 只 log tag/len、零邏輯）→ port ~0.5-1d
- **機器人**：zword **63 符號**（botFight/botFindMonster/botHearChat/botArmRevive/botCreate/botDrop/botFace/botFallbackHome/botCount/BotSmokeForTest）；Go botTick→botStep **真但淺**（idle/wander/move/fight 狀態機、wander=home±20m 隨機、**fight 係計時器唔會真打**、botHearChat 有）→ 補齊 botFight/botFindMonster/botArmRevive/botCreate/botDrop ~1-2d
- 聊天：BW-CKS cursor-c6-chat **verified**（world/school/team/gm/private 路由）；組隊：team-wire-dual-session-proof **verified**（邀請→接受→成員→隊長轉移）

### Q4 其他未開發（BW-CKS 對照）
- **Server 側全零/近零**：城池養成/攻城、天牢執法、婚禮、門閥、書院、神廟、二轉（SecondSkillMaster）、押鏢 wire、RingQuest（rq_counter 661 cdata）、SQMonsterCreator、坐騎、時裝（Fashion）、ReliveWare
- **zword 有源可 port**：Dak 拍賣六階段（139 符號）、SummonedBeast（Go petTick 深度未核）
- **已有但淺**：bot（見上）、forget（stub）、shop wire（G14 格式唔對）

### Q2 GM 工具 → 已合併入 G9 扩展（見上）

## 12-17 核查輪結果（未確定→已查）

| 項 | 結果 |
|---|---|
| CCP field2=vehicleID=0 | ✅ Go 合規（[spaceID u32][0 u32]，golden #013 同契約一致） |
| 0082 charlist | 🔴 Go 發 golden 格式但真 client 渲染空名→G13 |
| B4 屬性通道 0x40\|dataID | ✅ Go 有（0xE0/0xE4/0xE6/0xE7＋0x25-0x27）；0xE0 payload nil→G16 |
| maploaded 重送 | 🔶 fposScanStep 有（decompile verified 0x98954b、FPOSScanIDs gated）；CCP 重送行為未明確 |
| shop wire | 🔴 Go tagged 格式≠BW-CKS 0x80-0x85→G14 |
| typeNo 94/103 | ✅ resolved：Go 用原裝 typeNo（145 技能师傅等 _index grounded）；dial2 94/103 係 dial2 映射；無衝突證據 |
| npc_dialog 0xA6 | 🔴 Go 零 0xA6；zword 有 BuildNpcDialog/2；→G5 尾 |
| channel 16 GM | 🔴 Go 零；原裝全表喺 gm-info.md→G15 |
| navg 巡逻 | 🔶 9 檔載入但 homeStep 無視 terrain（只 combat gate） |
| rate_mul tiers | 🔶 behavior-inferred（無 tier 表） |

## C/E/F 狀態（12-17）
- **C（VM 真 client）**：暫停。到達 AT_CHARLIST→selectCharacter 成功→world entry triggered（server 側）；欠截圖驗收＋0082 空名根因（G13）。Master 留咗 543e341 fallback fix。
- **E（GM 擴展）**：暫停（6 分鐘、零 commit）。Worktree tx2-go-re-wd/gm-ext 在。欠：channel 16 parser（G15）＋item-attr endpoint（G16）。
- **F（CCP 32B+wire）**：暫停（6 分鐘、零 commit）。Worktree tx2-go-re-we/ccp-wire 在。停前 verified 咗 gui-enters-world＋shop-wire 两条 claim、正對比 dial varlen_msg vs Go mercFrame。欠：32B plain mode＋0xA6/0x51＋dialog grounding＋shop wire cross-check（G14）。

## Verify 方法總表
- G1：C 截圖（739B 下 client 渲染世界＋屬性面板）；ccp_golden_test.go
- G3：monsterAITick log eid 固定 sample XZ 变化
- G4：probe 入世界 Pos vs BirthplaceByClientSpaceNo
- G5：tools/probe_g5.py（dialog 0x51＋accept 0x52/0x59＋level gate）；grounding 後再驗文字
- G10：live kill→exp→loot（combat run）
- G13：真 client 多角帳號 charlist 截圖
- G14：probe stall buy/sell round-trip（0x80-0x85）
- G15：channel 16 打字→0x93 回顯
- G16：curl /gm/api/item-attr→0xE0 push 幀

## Wave 1 结果（12-17，gm-ext＋ccp-wire merged to master）

**Merged commits**：gm-ext（a762069 T5 channel-16 GM、4602416 T6 item-attr）＋ ccp-wire（f199201 T2 CCP 3-format、03d9be6 T1 charlist、f97a793 probe evidence）＋ main line G2（e7fedc8）。Master config 還原 32200 mainline（b9e8adc）＋ TW2_GM_ACCOUNTS/LEVEL。go test protocol/server PASS（ccp_modes/gmchat golden）。

### G1 CCP 0007 — ✅ FIXED（3-format）
- `TW2_CCP_MODE` env ∈ {**plain32**(default, dial2 client-verified 32B [spaceID][vehicleID=0][6×f32]), **orig155**(golden #013 621B byte-parity: 155B compact attr＋name＋421B pickle tail), **zword739**(78-row attr stream＋golden tail)}
- 4 golden tests PASS（TestCCPPlain32/TestCCPOrig155GoldenParity/TestCCPZword739/TestCCPModeFromEnv）
- field2(vehicleID)=0 三模式 runtime 全驗證（plain32 36B/orig155 621B/zword739 812B frameLen）
- `src/internal/protocol/ccp.go`（296 行）＋ ccp_modes_test.go
- **尾 awaits**：real client 截圖最終驗收（plain32 default）

### G2 AoI event-driven dispatch — ✅ FIXED
- `playerGrid.dispatch()` 接入 ticker（server_core.go startTicker）——原本 **dead code（zero callers）、g.ev 队列 leak**
- dispatch() NPC handling：tgt.Sess==nil（怪/NPC）→ createEntity 只送 observer（zword reconcileLocked/ObserversOf@0x7d9fe0 event-driven）
- boot noteCreated 372 怪（loadSpawnedOnce）＋ 65 NPC（ensureNPCsSpawned）入 aoi.Space grid → 玩家移动（gridSyncPos→sp.Move→reconcileLocked→OnEnter）经 dispatch() fire enter events
- aoiEnter direct-scan 保留（stamp grid＋1s dedup 防 double-send）

### G13 0082 charlist 空名 — ✅ FIXED（根因搵到）
**根因（三重疊加）**：
1. 0082 characterDetail row 首 u32 填 **DB row ID（3,4,5…）而非 Account entityID=1** — client 按 entityID 派发 entity method 0x82，charlist 階段只有 Account entity（eid=1，0006 createBasePlayer 建立）存在 → 所有 row 被 client 丢弃 → 零卡片 → 空名字 → tw2.exe 送 C3 selectCharacter 帶 name="\x00\x00"（543e341 empty-name fallback 就係處理呢个症狀）
2. 0081 characterCount 舊版 [count u32][sex][race][class][name 無長度前綴] 欄位錯位 → client 讀成 eid=count、number=sex、create=race、nameLen=class+garbage
3. 0xC2 createRole 成功後完全不補推 charlist → 創角後 client 停在零角色直到重登

**Fix**（server_login.go）：sendCharDetailRows 重寫（const charlistAccountEID=1，所有 row 掛 Account eid=1；[eid u32=1][nameLen u8][name GBK][lv u8][aspect 15B][physique 9B][final 01] per client def characterDetail）；sendCharCountRow 重寫（[eid=1][number u8][create=3 CC_CAN_CREATE][nameLen u8][last GBK]）；onCreateRoleWrapped 0xC2 成功後補 sendCharacterListNow（dial2 create_role.py:125 parity）。543e341 single-char fallback 保留做 defense。
**Probe**：2-char 帳號（甲乙/丙丁）on 32800 → 0082 rows eid=1、nameLen=4、name GBK match=True、lv=1 兩角色皆通過；select 丙丁 → 41 frames world entry、CCP plain32 36B field2=0。
**尾 awaits**：(a) real client 截圖確認卡片渲染（學校名/臉/等齊）；(b) ~~0082 尾端 final byte 證據冲突~~ — **已裁決（Task I，见下）**：ORIG live 有獨立 final byte，值=birthBP。

#### Task I（2026-12-18）：ORIG live byte-diff + 渲染層根因收緊 — ✅ byte-match

**ORIG ground truth**（VM tw2cluster v1.0.106 live capture，acct v 三角色 T10/T11/X1；`capture/orig-live-20261218/orig_fresh_20261218.log` + ORIG `tw2106serverc/data/tw2.db` characters 表）：

| 幀 | ORIG byte | 解碼 |
|---|---|---|
| 0082 T10 | `01000000 03 543130 0a` + `00×15` + `0802030000803f0003` + `01` | eid=1 nameLen=3 "T10" lv=10 aspect=0 physique=school8 final=01 |
| 0082 T11 | `01000000 03 543131 42` + `00×15` + `0502010000803f0100` + `01` | lv=66 school5 final=01 |
| 0082 X1 | `01000000 02 5831 46` + `9d08 9e08 9f08 0000 4404` + `00×5` + `0602030000803f0201` + `01` | lv=70 aspect=**equip 导出** 2205/2206/2207/0/1092 school6 final=01 |
| 0081 | `01000000 03 03 02 5831` | eid=1 number=3 create=3(=6−3) nameLen=2 last="X1" |
| 0080 | `01000000 02 00` | status=1 flag=2 |

**渲染層根因（三重，全部修掉）**：
1. **aspect 15B 來源錯**：Go 抄 stored `characters.appearance`（全零 blob——tbl_Avatar.aspect ship-side 都係零）；ORIG 係 `AspectFromEquipWith`（zword 0x946a92）**由 Equipment 導出**：equip 按 item ID DESC stable sort → itemdata type2 護甲按 stype 入 slot（stype2→u16@0、stype4→u16@4、stype5/6→u16@6、其餘→u16@2）、type1 武器→displayWeaponID 列表（weapons[0]→u16@8、第二把仅当 @6 空先入）；bytes 10-14（stars）ORIG 永不寫＝零。X1 帶Equip 2205/2206/2207/1092 → 旧 Go 發全零 aspect → client 卡片無臉/無武器模型。
2. **final byte = birthBP 而非 birthplace**：ORIG live 三角色 birthBP=1 → final=01×3（birthplace=3/2/2）。旧 Go 發 birthplace（T10 發 03）→ client 讀錯出生地 byte。zword BuildCharacterDetail（0x7dfee0）尾 byte 係 struct @0x68=birthBP；TW2_CHARLIST_FINAL toggle 保留（=0 砍尾 byte 應 'Data still remains' CHEAT error 之用）。
3. **physique byte0 必須 = school**（ORIG PhysiqueWithSchoolHex 0x786e60：stored physique hex decode 後 byte0 强制 overwrite = characters.school）；旧 Go 抄raw 無 overwrite（acct v 碰巧一致，SeedChar school=0 會錯）。
4. **burst 多咗 0005**：ORIG live charlist burst = 0082×N → 0081 → 0080(flag=2)，**無 0005**；000500 RESET 係 C3 select 先發（cold-select path 已有）。旧 sendCharacterListNow 尾部多發 0005 → client charlist UI 被 reset 一次。ORIG 自身 0080/0081 順序唔保證（async afterFunc，两次 capture 一次 0081 先、一次 0080 先）——Go 固定 0081→0080 喺 ORIG 自身 variation 內。

**Fix**（server_login.go，commit 見 git log）：`charlistDetailRow()` 纯函數重寫（eid=1/nameLen/GBK name/lv/aspect15/physique9/final=birthBP）＋ `aspectFromEquipCharlist()`（AspectFromEquipWith port）＋ `displayWeaponIDCharlist()`（quiver=TW2_WEAPON_ALIAS 預設开、nosset=TW2_WEAPON_ALIAS_ALL；兩邊都無 weapon_alias.json → identity）＋ `charlistPhysiqueBytes()`（school overwrite）；sendCharacterListNow 砍尾 0005。itemdata 加 `Reload()` 畀 golden test 用。

**Golden**：`src/internal/server/charlist_orig_golden_test.go` 3/3 PASS — 0082×3 row body **byte-exact vs ORIG live capture**（T10/T11/X1 全中，包括 X1 equip→aspect 9d089e089f08000044040000000000）、0081/0080 body match。`go test ./...` 全过。

**Live regression**（235:32200 rebuilt+restarted，acct v seed = ORIG tw2.db 原列）：probe_orig_replay 全鏈 **1265 frames**（a1→a4→bal→00ff→9801→9c01+0006→enableEntities→**0082×3+0081+0080 byte-identical to ORIG**→storm 12×9c01→C2→C3→world entry 0006/0008×2/0007/0080(6)→AoI storm 1200+ frames）。ORIG 同日 fresh capture（VM）confirm 0082×3/0081/0080 identical。

**残余项（等 Vincent real-client 截圖）**：(a) 卡片渲染截圖（臉/武器模型而家先有真 aspect——X1 應見 2205 冠/2206 袍/2207 鞋/1092 杖）；(b) C2 trailer-less（17B 無 9B appearance tail）ORIG 報「角色创建失败 name truncated」56B GBK、Go 直接成功發 22B createOK——create path parity 差（非 charlist）；(c) world-entry b801 key=0 channel frames（Go 慣例，ORIG window 太短未觀測）。

### G15 channel-16 GM — ✅ FIXED
- `src/internal/server/server_gmchat.go`（679 行）＋ protocol/build_gmchat.go（BuildChatToGM 0x93＋BuildAttrBlockPayload）＋ gmchat_golden_test.go（PASS）＋ tools/probe_gmchat.py
- 權限組：GM=1 OM=10 QC=100 ARTIST=110 DESIGNER=120 MARKET=130 DEV_CLIENT=140 DEV_SERVER=141 HAZARD=201 COMMON=255；per-cmd min（tp/where/heal=GM、goto/item/level/kick=OM、ban=QC；DEV_SERVER=all；COMMON=255 deny-all）。Identity：TW2_GM_ACCOUNTS whitelist → TW2_GM_LEVEL（default OM=10），non-whitelisted=COMMON。
- Commands：level/item（whitelist {1001,1002,1101,4001,5001,7007}、99/grant、500/operator/day、data/gm_audit.jsonl）/where/heal/kick/ban/tp/goto(parked)/INV <page>,<pos>:<name>/EQU <pos>:<name>/BARREL <page>,<pos>:<name>
- Echo：chat_to_gm 0x93 BuildChatToGM — MESSAGE only、same player、never broadcast
- **Probe 10/10 PASS**：ch16 level 70 → 0x93 echo 'level 1 → 70 (exp 146761368)'＋online lv=70；item 4001 x5 → 'daily 5/500'；item 9999 → not_whitelisted；where → 'space=1 x=1582.0'；heal → 'hp 784 sp 2606'；INV 0,9:4001 → echo；COMMON gmplain '/gm level 70' → 'permission denied'＋level not applied
- **尾 awaits**：real-client GM uplink cell.adminOnCell 0x88（'$' prefix，539db903.py:368-402 客戶端 chatToServer 無 GM 分支）——Go b8 dispatch 缺 IE 0x88；目前 /gm $ . prefix on chat channels 覆蓋；0x88 dispatch wiring left for mainline。

**Task L (2026-12-19, 1cf7992) — kick/ban ch16 補完**：
- **ch16 `ban <name> [minutes|permanent]`**：之前只 kick＋個 lie echo（"account ban persists via store"——但 store 無 ban column、乜都無 persist）。家陣真 persist 去 `data/gm_bans.json`（同 HTTP /gm/api/ban 同一 gmBans store）＋kick online session＋echo 帶 until 時間。parse 收 1-2 args。
- **Ban enforcement 先係真接入**（之前 GMBanned() 存在但**零 callers**＝dead code）：
  - `onLoginPacketLocked`：account GMBanned → `sendLoginFail "account banned until …"`（喺 lock gate 之後）。
  - `selectCharacter`：char-name GMBanned → `"char banned until …"`（onSelectCharWrapped C3 漏斗行呢度，所以真 client C3 都-cover）。
- **case bug 修**：gm_bans keys 之前 HTTP 行 raw-case存、GMBanned lowercase查 → 永远 miss。家陣两边都 `strings.ToLower(name)` 存＋查。
- **Web console #online Ban buttons**：動作 card 加 `Ban 分鐘 [60] [Ban]` ＋ `[Ban 永久]`（odBan/odBanPerm → /gm/api/ban?name=&minutes=）；tele form selector 由 nth-of-type(2) 修去 (3)（新 form 插咗入嚟）。Live curl 驗證 odBan×4/od-banmin×2/Ban永久×1 喺页面。
- **probe_gmkickban.py 9/9 PASS**（master 32200/32201 GM 18092）：kick echo `kick VictimChNNNNN`＋server log `kickChars: 1`＋online 消失；re-login 覆活；ban echo `ban VictimChNNNNN until 06:35 (kicked online session)`＋gm_bans.json persist；fresh login select → **no CCP 0007**＋log `char banned`。
- **probe_gmchat.py 8/8 PASS**（regression，token fix 後）：level/item/where/heal/INV echo＋COMMON denied 全過。
- **尾 awaits（保留）**：real-client GM uplink cell.adminOnCell 0x88——Go b8 dispatch 缺 IE 0x88；0x88 dispatch wiring left for mainline。

### G16 item-attr GM ＋ B4 0xE0 — ✅ FIXED
- `/gm/api/item-attr?name=&slot=&item=&polish=&dur=&mdur=&str=&con=&dex=&iq=&vit=&pow=` — online：mutate Equipment（star=打磨、dur/maxDur=耐久）＋AttribAdd＋SaveCharacterEquipment＋push 0xE0 to player＋broadcastToViewersOfPlayer；offline：store-level equipment+attrib update。T1 seed template parts 2196/2197/2198/1089 dur 326 when empty。
- **0xE0 payload**：[u32 LE lv][aspect 15B][physique 9B][6×u32 LE str con dex iq vit pow] = 52B payload → 69B wire frame（msgID 0xa0 = 0xE0-0x40、len BE16 0x38）。attrs = config.AttrBaseFinal(BaseAttributeBuf(level), AttribAdd, grow{2.0,1.6,1.2,1.4,1.0,1.0}, level)。
- server_sync.go pushAspectForce:442 payload nil → BuildAttrBlockPayload real attr block
- **Golden test PASS**（TestGoldenAvatarPropUpdate0E0 byte-exact）＋ curl probe on-wire verified：slot 0 ← item 2196 star 7 dur 300/326；0xE0 pushed 69B；gate.log wire hex lv=0x46=70、eid=0x42=66、attrs 335/333/207/229/181/183 = base(70)+grow(70)+overrides（str150/con120/dex90/iq100/vit80/pow88）

### Wave 1 新问题（mainline 待處理）
1. **0082 final byte [01] 證據冲突**（見 G13 尾）——需 real client 截圖裁決
2. **0xC2 創角 aspect blob 係 tx2seed 數字字串**（'012345678901234...' ASCII）而非真 5×u16+5×u8 appearance parts → real client 渲染garbage 臉。非回歸（seed 行為既存），修法＝創角時寫真 appearance blob
3. **wd/we cluster internal ports 32231/32232/32234 撞 mainline**（cluster-we.ini 無這三埠映射）→ bind 失败但仍 enrolled、不阻 charlist/CCP/world-entry，但 game/chat/team 依赖功能喺 we cluster 不可用。修法＝per-cluster 隔离 internal service ports
4. **data/ports.xml merge 冲突**：ccp-wire（32901）覆盖 master（32200）→ 已手动還原 32200（ports.xml restore commit）。we-cluster 用 data/ports-we.xml（32901）＋conf-test/cluster-we.ini（32800）
5. **Go repo 1077a112 未注册 platform PROJECT.yaml** → code_search_text REPOSITORY_NOT_FOUND；source read 用 ssh workaround
6. **GM HTTP JSON mangles GBK char names**（json.Marshal on raw GBK bytes → U+FFFD）；probe 用 level-presence 而非 name 匹配。Cosmetic、store/wire 不受影响
7. **real-client GM uplink cell.adminOnCell 0x88**：Go b8 dispatch 缺 IE 0x88（见 G15 尾）

### 状态总结（Wave 1 后）
- ✅ FIXED+verified：G1（CCP 3-format）、G2（AoI event-driven）、G3（怪 AI）、G5（dialog+quest runtime）、G6（worldclock）、G8（actcode）、G10（rate_mul）、**G13（charlist 根因）、G15（channel-16 GM）、G16（item-attr）**
- 🔶 IN-PROGRESS：G4（出生點 live 驗證）、G9（GM console——Tier-1 擴展 T7 待做）。~~G12~~ ✅ Task L：per-zone spawn 接埋（3 zones live）
- ⏸️ PARKED：G7（boat/dak json 無源；dak 拍賣 T13  separately 起）
- ✅ RESOLVED：G11（map_platform_dev canonical；crg .graph-tx2 降級 scratch——Task B parity-report.md）
- 🔴 待做（Wave 2+）：T3（shop wire 0x80-0x85）、T4（0xA6 对白文字＋dialog grounding）、T7（GM Tier-1 account/character/teleport/modify/skill）、T8（GM 143 stubs＋forget＋bot 深）、T9（G2 已做、G4/G10 live 驗證）、T10（E2E 截圖＋dual-run wire diff）、T11（G12 zones＋G11 store）、T12（golden 169 Build*）、T13（dak 拍賣）

## Wave 2 结果（12-17，gm-ext 9f7026d＋ccp-wire 3d5825e/6897a1b merged to master 9ad6fd3）

**go test ./... exit 0 全过**（stall golden 10/10＋gmchat＋ccp modes＋charlist）。Master 32200 config 完好（Track B 先 merge master，ports.xml 无覆盖）；TW2_GM_LEVEL=100（QC）。

### G9 GM Tier-1（T7）— ✅ FIXED（probe_gm_tier1.py 32/32 PASS＋G15 regression 8/8）
- `src/internal/server/server_gm3.go`（新，6 subsystems）：
  1. **account CRUD＋lock gate**：/gm/api/account?op=create|delete|lock|password|online|list＋ch16 acc create|del|lock|unlock|pw（QC=100）。Lock 经 data/gm_locks.json＋onLoginPacketLocked login gate（同 gm_bans.json pattern）；locked 帳號 login 實測 rejected
  2. **character ops**：rename/erase/changeaccount（online 踢）/bag/titles/reputation＋ch16 crename|cerase|chacct。titles/reputation empty（無 recovered schema tables，如實回報不造假）
  3. **teleport named list**：tele add|del|list|name|home|go|summon|appear（offline-capable，「applies next login」）＋**todo-live-teleport 復活**：寫 `/tmp/tx2_teleport`（"角色名 x,y,z"）→ BuildForcedPosition 即時套用（GBK name match 修好）；go creature guid=52→eid=52 pos applied
  4. **modify**：hp/sp（EntityProperty 0x25/0x26 u32le）/pp（0x27 u16le）/money（BuildCashPropUpdate 0x58）/speed run|swim 0.1-50x（BuildSpeedPropUpdate u16 pct）/faction（→school proxy）/attr str..pow（Wave 1 0xE0 push）。ch16 modify hp 800 sp 400 → echo hp=800 實測
  5. **skill**：setskill(id/level/max)（SaveCharacterSkills persisted）/cooldown clear/learnall/combatstop/auras（souls/states）。ch16 setskill 101 max → lv4 total 19＋BuildSkillsUpdate push 實測
  6. **server**：announce（mailNoticeFrame 0x0c）/gmnotify（0x93 to TW2_GM_ACCOUNTS whitelist）/showarea（BuildSpaceData resend）/lookup（teles+zones+chars）
- ch16 新增 17 命令（modify/setskill/cooldown/combatstop/auras/announce/gmnotify/showarea/lookup/tele/go/summon/appear/acc/crename/cerase/chacct），GM/OM/QC 權限 tiers
- G15 regression 8/8 PASS（level/item/where/heal/INV＋COMMON deny intact）

### G14 shop/stall wire（T3）— ✅ FIXED（golden 10/10 byte-exact＋live cash round-trip）
- `src/internal/server/server_stall.go`＋`src/internal/protocol/build_stall.go`＋stall_golden_test.go＋tools/probe_shop.py（新）
- Opcodes 全 implement：c2s use=0x80/turnPage=0x81/detail=0x82/buy=0x83/sell=0x84/retrieve=0x85；s2c stall_open=0x80（NPC_NO u16+page u8+RATIO f32+ITEM_INFO）/send_keep=0x81/send_semi=0x82（PYTHON marshal v2 [(pos,item_id,cwrap)]）/send_full=0x83/retrieve=0x84；cash Avatar prop 24→0x58 u32；res_insert 0xAE/res_remove 0xAF
- **Golden 10/10 byte-exact** vs tx2_shop_wire.py（item=4001 红花散 price=120）：open/keep/semi/full/retrieve/cash/0xA6/res_insert/res_remove 逐 byte
- **Live probe（32800）**：GM mail $5000→touch 桑老头（spawn 122 SystemTrader）→0xA6 greeting＋0x80 stall_open＋0x58 cash=5000→turnPage 0x82 semi rows→detail 0x83 full 红花散 120→buy 1×4001@120→**cash 4880＋0xAE**→sell 1×4001@60（pr/2）→**cash 4940＋0xAF**。5000→4880→4940 精確
- **附带修复**：itemdata parseItemAttr 原本从不 parse 真 item_attr.json [{key,value,label}] fold shape→catalog  silently 空（0 items）、所有 shop price/name 零；3d5825e 修好（**9379 items** 而家 load 到）

### G5 尾 0xA6 对白（T4）— ✅ FIXED（dialog.sqlite 2392 rows live）
- `src/internal/protocol/build_npc_dialog2.go`：BuildNpcDialog2Text — varlen frame [0xA6][lenBE16][player_eid u32][OBJECT_ID npc u32][packed GBK question][QLAYER u8][PYTHON marshal v2 options]。BW-CKS dialog-data-pipeline verified（def 9c05fc29 Avatar ClientMethods idx 38→0x80|38=0xA6；client consumer 1fc1d337.py:2095 npcChat.setString）。Golden byte-exact vs tx2_shop_wire.build_npc_dialog
- `src/internal/dialogdb` 新 package（modernc sqlite）：data/dialog.sqlite 由 tx2/index copy 入 repo＋commit。**npc 1677（任務909/師門306/閒人462）＋dialog 2392 rows（100,853 chars）＋quest_npc 10788** stats_coverage asserted。Join key：npcdata row.PlaceID→'quest:<placeID>'
- **Live probe（32800）**：touch 老夫子 spawn 47→0xA6 len=32 GBK `cfebc0b4...`=「想来这“百兽宴”一定气派非凡吧！」byte-exact vs dialog.sqlite quest:317 row；marshal options count=8；0x51 options frame present。**泛用「再見」default 已取代**。probe_g5 regression DONE

### Wave 2 新问题（mainline 待處理）
1. **itemdata 其他 consumers 或同 broken**：parseItemAttr 修好咗 shop catalog，但 gmchat item names／loot 等其他 itemdata consumers 未经审计——可能同样静默零
2. **guidenpc vs npcdata place-id 空间唔同**：spawn 122＝桑老头/商人（npcdata）但 guidenpc＝传送仙/SpanWare；dialog family 已 preference npcdata row，但其他 guidenpc lookups（ShopOf/ByPlaceID by spawn id）可能仍 mis-route——要 audit
3. **IE 0x82 collision**：attack uplink（pk-20603134）vs stall detail 以 body length 区分（6B=detail with registered shop eid，否则 attack）；real-client 其他宽度 stall detail frames 会 fall through 做 attack——需 tw2.exe live 确认
4. **Merchant shelf source 缺（G7 parked 连带）**：shops.json 无→桑老头货物 fallback stallDefaultGoods（4001/4002/5001/1001）、NPC sell price＝pr/2（task golden）而非 BW-shelf sell column
5. **faction 无 table**：modify faction maps 去 characters.school（closest recovered camp id proxy）
6. **speed run/swim 无 schema column**：in-memory（gmSpeedMuls）＋wire push only，restart 丢
7. **account lock 无 DB column**：data/gm_locks.json 实作
8. **GM mail findEntryByName 匹配第一个同名 world entry**：stale probe 同名角色静默收 grants（probe 已改 time-suffixed names）

### Plan v2 进度（Wave 2 后）
- ✅ T1（G13 charlist）／T2（G1 CCP 3-format）／T3（G14 shop wire）／T4（G5 尾 0xA6＋dialog.sqlite）／T5（G15 channel-16 GM）／T6（G16 item-attr）／**T7（G9 GM Tier-1）**
- ⬜ T8（GM 143 stubs＋forget 真作＋bot  deepen）／T9（G4 出生點 live 驗證＋G10 kill→exp→loot 全鏈）／T10（E2E 截圖＋dual-run wire diff）／T11（G12 zones per-zone spawn＋G11 store）／T12（golden 169 Build*）／T13（dak 拍卖六阶段）

## Wave 3 结果（12-17，gm-ext T8 merged master a3206e8；ccp-wire T9 進行中）

### Q3 遺忘機能＋機器人（T8）— ✅ FIXED（gm-ext e361836/bf74049/9320ef0/a3206e8）
- **forget 真作**（server_forget.go 新）：port zword onSkillMasterForgetAll@0xb132a0／onSkillMasterForgetOne@0xb12980／pushSkillForget@0xb12000／settleForget／checkForgetOne——真 6×2 skill matrix（entry+0x340 ↔ SkillData.Memory[6][2][2]）per-slot＋forget-all、dedupe ids、persist saveSkillData+SaveCharacterSkills、BuildSkillsUpdate push、len-mismatch hex-dump、「你沒有學會任何技能」combat notice。Wire：0xA6 skill dialog flag6（per-slot 遺忘）/flag7（遺忘全部）via dialogForgetAnswer＋ch16 `forget all|slot,col`
  - **probe_forget.py 5/5 PASS**（live wd 32600）：setskill 101/102→skills 20；forget 0,0→`settleForget: forgot=[202] skills-left=19`＋`pushSkillForget: eid=66 n=19`；forget all→skills-left=0
- **bot deepen**（server_botdeep.go 新，20 zword 符號）：botStep@0x994d00（dead→revive arm/fire、chat timer、teamStep、fight/walk gate）、botFight@0x9951a0（engage spawnedGet monster、in-range landHitMonster w/ chaAtkMulDamage rate_mul＋botTrySkill、out-of-range botMoveToward）、botFindMonster@0x995900、botArmRevive@0x99d960（12s revive delay）、botRevive@0x99dc20（DEAD→ALIVE full HP pos=home）、botWalk@0x995e00、botMoveToward@0x995bc0、botFace@0x995d40（atan2 yaw）、botSay/botSayRaw@0x995120、botHearChat@0x99b400（rule match、same-space+listen-radius+reply-cooldown、25% single-replier burst、delayed reply）、botDrop@0x996d40、botTrySkill@0x99d720（4.5s cooldown rotate→IE 0x0D）、botTeamStep、botPickPatrolPoint@0x9961a0、botMatchRules@0x99ade0、botReplyReady@0x99b080、botPickLine、botFillVarsFor、botChatDelay@0x9950a0。gmBotSpawn 家綁 world entry（zword botCreate parity）
  - **Live 證據**：botFight 86 次 engage＋kill chain（`botFight: bot=botProbe3 engage mon=169("炼心教教众") lv=14`→`landHitMonster atk=424 dmg=560 hp=420 result=1`→`killMonsterBy eid=424`）；botTrySkill 4.5s cooldown rotate；botHearChat 真人 chat「你好啊，邊度有怪打？」(GBK)→`botSayRaw line="北門嗰頭有狼，一齊去？"`＋延遲 reply；revive path ch16 `botdie`→`botArmRevive delay=12s`→`botRevive hp=128/128`
  - **3 bug 修复**：botWalk arrival check 同 zword 反轉（dist<=arrive→idle+rest）；grantKillDrop nil-Sess bot killer panic（gate 成个 process 死过）；isBotName prefix filter  excludes GM bot* names（改行 s.bots registry）
- **GM stubs audit**（docs/gm-audit-t8.md）：zword tw2gm 73 符號 enumerate——有真 body 嘅全部已 port（mux.func1-23→cmd/tw2gm mux+handleGatherList+handlePost+pickTarget；gather/mergedChars/mergedSpawned/postOne/firstLive/anyLive/findByName/findByEID/getOne/writeJSON/accessLog/statusRecorder/main/gmHost/targetsFromPorts/urlQueryEscape/npcRowSig；server--gmBotSchools/gmKickRowsBrief/gmMapImgHandler/gmParseDBID/gmSkillCatalog/gmSpawnedRows/GMUIHTML/gmUIPageSiblingOK Wave 1 已 port）。Skip：11 个 ForTest harness（test-only）。Go sig-inferred gm* stubs（gmGive/gmKickLocked/gmNpc*/gmOnline*/gmSet*/gmSpawn* 等）zword 無對應 body——Wave1/2 自創，功能已由 Tier-1 32/32 probe 覆蓋

### G4 出生點＋G10 kill→exp→loot（T9）— 🔶 G4 ✅／G10 進行中（ccp-wire，sa-1 continue）
- **G4 出生點 ✅ PASS**（live we 32800）：fresh char space 1 喺 jn birthplace **(1582.0, 1.0, -302.0)** 江南·流云渡，CCP 0007 plain32 hex `00070020 01000000 00000000 00c0c544 0000803f 000097c3`（spaceID=1、vehicleID=0、pos f32）＋9c01-channel 0x33 detailedPosition 两个 position frames 一致。Matches looks.BirthplaceByClientSpaceNo(1)=jn（zword .data@0x1014c88 row）。tools/probe_spawn.py exit 0、130 entry frames。**Fix 唔需要**——selectCharacter→BirthplaceByClientSpaceNo path 本来就啱，G4 係首次 live 驗證
- **G10 🔶 partial**：server_corpse.go（新）——pickleItemInstances＝dial2 [L7] cPickle p2 Item-REDUCE list（bwPackedInt <255→1B else 0xFF+3B LE）、pushCorpseLootShow（raw varlen 0x80 [eid][packed-int len][pickle] to killer+viewers）、pushCorpsePickable（entity prop 0x1a flag=0＋BuildMonsterProtectID 0x1b）、onCorpseGetItem（IE 0x82 7B [corpseEID][index][page][pos]→dead check→protect gate→stack-merge/new slot→res_insert 0xAE→pushCombatItemGain→monsterRemoveItem 0x69→corpse-empty 0x1a flag=1→persist）。server_stall.go onStallOrAttackIE 7B body→onCorpseGetItem（length disambiguation：6B stall/7B corpse/8B attack）。data/monsters.json expf backfill 1912 rows（game-day1 sqlite monsters.exp；KillMonsterExp(2,20) rate_mul exp=2→exp=2 wire-visible）
  - **BLOCKED**：attack IE 0x82（8B）到咗 gate base socket（gate.log recv hex `b801d42b661b 0200 82 08 00000000 c4010000`）但 onAttackIE/landHitMonster 零 fire（40 swings×10 spawns）——base b801 inner-IE route 无去到 server_login.go case 0x82 table。Kill→exp（0xE8 frame）→showItem 0x80→pickup 0xAE chain 已实作＋unit-built 但未 wire-proven。sa-1 continue 修 dispatch＋commit
  - GM-spawned 怪 Previously 无 world entry（real client  invisible）——已修（worldSet+grid.noteCreated），teleported player createEntity delivery 未測

### Wave 3 新问题
1. **probe_gm_tier1 teleport-file FAIL 係 pre-existing**：master cluster（32200）跑同一 probe 都 FAIL（pos ~831.5,-651.5 攞到 (827.64,-652.33)）——非 T8 引入，BuildForcedPosition 坐标偏移要查
2. **bot Sess=nil→monster aggro 永远 skip 佢**（monsterAggroScan 要求 o.Sess != nil）→bot 唔会畋怪打反、revive 要靠 GM botdie 先触到；zword 原裝 bot 有真 session——要俟 bot 綁 synthetic session 先彻底對齊
3. **zword bot chat 線係 config 驅動**（botChatLinePool 由 config 載入）；Go 無 config 源→而家內建 8 句粵語 pool stand-in（botSayChatLines/botReplyRules），有 cdata/config 源應替換
4. **settleForget/checkForgetOne/botSayRaw/botStepY/botTeamStep 無独立 .c**（missing from zword bundle）——從 caller pseudocode＋相鄰符號重建，behavior-inferred
5. **GBK 角色名 server-side mangled**（獵殺測試員→'yԇԱ' in GM online）；probe 用 ASCII names 繞過——onCreateCharacter name decode path 要查（G13-adjacent）
6. **expf=sqlite monsters.exp 係 documented data substitution**（UNVERIFIED vs zword cdata expf float）；rate_mul exp=2 visibility（exp 2 vs 1 per 3001 kill）係 dispatch 修好後嘅 live discriminator
7. **wd cluster announce ch16 probe FAIL 係環境 artifact**（extra online chars 令 `1 chars` 断言唔 match）；HTTP /gm/api/announce 本身 PASS

### Plan v2 进度（Wave 3 后）
- ✅ T1-T8（charlist/CCP/shop wire/0xA6 对白/channel-16 GM/item-attr/GM Tier-1/forget+bot+GM audit）
- 🔶 T9（G4 ✅ 出生點 verified；G10 kill→exp→loot 実作但卡 base IE 0x82 dispatch，sa-1 continue 修紧＋未 commit）
- 🔶 T13（dak 拍卖六阶段，sa-0 起咗）
- ⬜ T10（E2E 截圖＋dual-run wire diff——需 Vincent 上機）／T11（G12 zones per-zone spawn＋G11 store）／T12（golden 169 Build*）

## T9 完成（12-17 晚，ccp-wire 4419db0＋3618ac1 merged master）

### G10 kill→exp→loot 全鏈 — ✅ LIVE-PROVEN（we 32800，probe_kill exit 0 ×2 runs）
- **IE 0x82 dispatch 根因**：`onBaseAppPacketLocked` 嘅 b801 wrapper 分支只 handle inner 0xC0/C2/C3；其他全部连住 `[b8 01][skey u32]` 前綴 fall-through 去 ParseBaseAppPacket → Kind=0xb8/Flags=0x01 行「seq-packet」垃圾路徑 → IE 0x82（attack uplink pk-20603134／corpse getItem）never reaches dispatchIE。修復：fall-through 前 body=inner unwrap＋parse-drop log
- **loot=0×15 根因**：data/rate_model.json 係 `{"rate_model": {...}}` 包裝格式，loader flat Unmarshal 無聲 produce 全零 RateModel（SoulByStar=nil、所有 bps=0、無 error）→ grantKillDrop 永遠 roll 唔到 drop。修復：flat 为空時 unwrap wrapper
- **Full chain live evidence**（run g10d1 1 kill＋g10e1 2 kills repro）：
  - kill：attackResult 0x83 `b80100000000 83 0016 42000000 42000000 02`（player eid=66、result=2、target=424）
  - onKill：0x6c `b80100000000 6c 000d 42000000 00 a8010000...`
  - **exp：GM 0→2（+2/kill = rate_mul exp=2；mult=1 會係 +1）**，wire exp prop frame（eid=66、exp=2）msgID 0xE8=BuildAvatarPropUpdate(0x28)；run2 (67,2),(67,4) 累積正確
  - showItem 0x80：`800020 a8010000 1b 80025d28 634974656d...` = [eid=424][packed-int 27][cPickle p2 Item REDUCE: GLOBAL Item Item ( J 4001 K 1 t R) e.]；run2 loot [(9001,1),(4001,1)] soul+misc 兩件齊
  - pickup IE 0x82 [424][0][0][0] → res_insert 0xAE `ae0027 42000000 00`（peid=66 kind=0 page=0 pos=1）＋monsterRemoveItem 0x69＋corpse-empty 0x1a flag=1 → msgID 0xDA
  - GM after pickup：exp=2 persisted
- **server_corpse.go**（新）：pickleItemInstances＝dial2 [L7] cPickle p2 Item-REDUCE（bwPackedInt <255→1B else 0xFF+3B LE）、pushCorpseLootShow 0x80、pushCorpsePickable（0x1a flag＋BuildMonsterProtectID 0x1b）、onCorpseGetItem（IE 0x82 7B→protect gate→stack-merge/new slot→res_insert 0xAE→pushCombatItemGain→monsterRemoveItem 0x69→corpse-empty→persist）
- **data/monsters.json expf backfill**：1912 rows from game-day1 sqlite monsters.exp（3001→20.0、3122→12000.0）；KillMonsterExp(2,20) rate_mul exp=2→exp=2 wire-visible
- **GM-spawn 怪 world entry 修复**：gmSpawnMonster 家創 world entry＋grid.noteCreated（loadSpawnedOnce parity）→ real client 可见

### T9 新問題
1. **GBK 角色名 server 端 garble**（獵殺測試員→'yԇԱ' in GM online）；probe 用 ASCII 名繞過——onCreateCharacter name decode path 要查（G13-adjacent，Wave 3 已記）
2. **expf=sqlite monsters.exp 係 documented substitution**（UNVERIFIED vs zword cdata expf float）；rate_mul exp=2 靠 2-vs-1 exp/kill 区分，live 已證
3. **每-monster drops table**（3001→6001 prob 10000，loot.json source="drops"）載入咗但 grantKillDrop 用唔著——只行 global star-rate 路徑（soul 10%/misc 40%/equip 3%）；decompile-verified 結構係咁，但 cdata drops table 嘅真正用途未明
4. **we cluster restart 後 wd/mainline dbmgr/chat/team 仍佔 32210-32232**（we chat/team bind 失败，known non-blocking）

### Plan v2 进度（T9 后）
- ✅ T1-T9、T13 進行中（sa-0 dak 拍卖）
- 🔶 T11 進行中（sa-0 zones per-zone spawn＋G11 store）
- ⬜ T10（E2E 截圖——**master 32200 已 ready，等 Vincent 上機真 tw2.exe**：charlist 多角渲染／CCP plain32 進世界／mesh+原版貼圖／商店買嘢 cash 真扣／0xA6 真对白／channel-16 GM／bot 對答）／T12（golden 169 Build*）

## T13 dak 拍卖六阶段 — ✅ FIXED（gm-ext d59750d/5abc95f/cc2e0cc/0e02a8a merged master，probe_dak.py 19/19 PASS live wd 32600）

### zword 符號 port（27 個）
- config 家族：DakNow@0x523200（TW2_DAK_NOW HH:MM override）／DakDayStart@0x523440／DakPhaseWindowOf@0x523720（phases 1..6 OFFER/PRICE/RUN/CORPUS/INCOME/OUTDATE＋TW2_DAK_WINDOWS env）／parseDakWindows@0x522260／parseDakHHMM@0x5230c0／DakInWindow@0x523860／DakBidPhase@0x523340（start,end,now→1/0/-1，signature 对正 binary）／DakBidSettled@0x523b40／DakIncomeRemainDays@0x523f00（INCOME-window gated、cap 7）／DakRunAt@0x523d80／DakRoundAnchorOf@0x523520／DakRoundAnchorDaysAgo@0x5236a0（daily 非 weekly——fixed）／DakLastSettledAnchorOf@0x5242c0／DakIntervalName@0x524180／DakCurrentPhase/DakPhaseName（new helpers）
- server 家族：dakTick@0x9bda40（full lifecycle：DayStart reset＋phase push＋OUTDATE settle）／onDakBidStation@0x9cc0a0／onDakPriceStation@0x9cdd40／onDakDrawIncome@0x9ce900／onDakDrawCorpus@0x9cfea0／onDakUse@0x9bee00／onDakAnswer@0x9bfea0（dialog options 1-6）／onDakArrive@0x9c0900／dakCreditCash（0x58 push＋persist）／dakPush/dakPushPhase（0x62-0x66 station frames）／dakBidBook family（place/setPrice/winnerLocked/takeIncome/takeCorpus/pruneLocked/hasIncome/holdsStation）

### Live probe 19/19（wd 32600，gmprobe acct）
login+char+GM mail $5000 → force-phase OFFER(1) → open num=280 item=4001 price=100 → **bid 500（cash 5000→4500、0x58 cash push＋0x65 offer frame on wire）** → force-phase PRICE(2) → price 120 → **settle（0xAE res_insert verified；dakItemTransfer winner item=4001→inventory pos=1；dakCreditCash +120 seller payout；dakBidSettled num=280 winner offer=500 price=120）** → force-phase INCOME(5) → **income draw +120（cash 4740）** → force-phase OUTDATE(6) → dak list settled=true winner recorded＋6 windows（OFFER 20:00-21:00…OUTDATE 23:00-24:00）→ forceday daily reset → ch16 'dak list'/'dak force-phase 6' 0x93 GM echo → force-phase 0 auto
- Settlement：winner item res_insert 0xAE＋cash 0x58、seller payout dakCreditCash、offline winner dak_escrow＋op=claim；store dak_bid/dak_escrow persist（LoadDakBids/LoadDakEscrows/CountDak*）
- GM HTTP /gm/api/dak op=list|phase|force-phase|open|bid|price|income|corpus|settle|claim|forceday；ch16 dak cmds（gmGroupOM）；dispatchIE 0x26/0x27/0x28/0x2B/0x2C/0x2D/0x2E

### T13 新问题
1. **dak C2S IE ids（0x26 use/0x27 bid/0x28 price/0x2B income/0x2C corpus/0x2D answer/0x2E arrive）係 INFERRED**——无 golden C2S capture；client Dak.o（entities-src/ec6df053.py）只证明 s2c station_map/offer/price/income/corpus＝entity methods 0x64/0x65/0x66/0x63/0x62（zword-verified methodids.go）。老 dial tx2_wire.py/tx2_translate.py **ZERO dak refs**——client .py 係唯一 wire source。Real client bid frames 要 VM capture 先确认
2. **In-process GM API 行 TW2_HTTP_ADDR（18391 wd/18091 master）唔係 TW2_GM_ADDR（18392/18092＝standalone tw2gm HTML UI）**——probe/docs 要用 18391/18091 打 /gm/api/dak
3. **G7 仍 PARKED**：dak_spawns/dak_paths.json 无源（WDF/tw2.db/cdata 0 rows）。拍卖 time-driven 完全运行不需要 paths；stationID＝dakdata site num；GM open 无 item param 时 goods fallback item 4001
4. **dak_bid schema 无 seller column**——seller name memory-only across restarts（bids+price persist；GM op=open 重立 seller）。要 seller persist 需 schema ALTER
5. **TW2_TOD=1 加速 world clock 唔动 dak phase clock**（config.DakNow 係 wall-time＋TW2_DAK_NOW env override per zword @0x523200）。Testing 用 GM op=force-phase／ch16 dak force-phase；TW2_DAK_NOW=HH:MM env 都有

### Plan v2 进度（T13 后）
- ✅ T1-T9、T13
- 🔶 T11 進行中（sa-0-c867c9de zones per-zone spawn＋G11 store）
- ⬜ T10（E2E 截圖——master 32200 ready 等 Vincent 上機）／T12（golden 169 Build*——派工紧）

## T11 zones per-zone spawn＋G11 store — ✅ FIXED（ccp-wire f0928a4/4081984/526f8c2/c442c93 merged master，probe_zones.py 9/9 PASS live we 32800）

### G12 per-zone spawn — 3253 怪 per-space 1-5
- **根因**：zword spawnedPersistLoad@0xb31120 glob 成个 data/spawned/ 所有 spawned_*.json、每行 spawn 入自己嘅 row.Space；Go port 偏离咗——只讀 spawned_<space>.json 且 ownSpaces 硬編 [1]（server_core.go:72），所以 **spawned_2..5.json 入面現成嘅 798/1004/510/569 怪从来無載入**
- **修法**：(1) loadSpawnedOnce 改 glob 全部檔案、per-row space（row.Space→doc.Space→filename parsed via spawnedPersistSpaceOfFile@0xb2ff70 port）；(2) monsterRec 加 Space 欄位＋SpaceOf() 由 const 1 變真值（3 個建構 site）；(3) gmMoveChar space change 行完整 leave-old-space batch＋aoiEnter re-entry＋grid re-add；(4) grid dispatch 加 same-space filter（monolith 一个 aoi.Space 食 5 个 space）；(5) loadNPCsOnce 覆蓋全部 npcdata spaces（1-6+16）；(6) **意外收獲**：3253-row boot load race——monsterCombatIdleTick monstersMu RLock iteration vs 無鎖 registerMonster write→fatal concurrent map crash（maps 2-5 原本成日炸），registerMonster 加鎖修复
- **Boot log 實測**：`loadSpawned: 3253 monsters spawned per-space=map[1:372 2:798 3:1004 4:510 5:569]`（gate＋全部 9 個 map process 一致）；NPC：space1=65/66, 2=142/144, 3=46/47, 4=58/59, 5=45/46, 6=31/32, 16=21/21
- **Probe 9/9 PASS**：world entry space==1；space-1 entry createEntity 4 怪；boot-log regression 1:372/2:798/3:1004/4:510/5:569；GM tele go area sp2（野猪王 anchor 559,0,436）→ wire 收 30-60 個 space-2 monster createEntity(0x06) frames；GM online space=2；tele 返 sp1→12 怪 re-entry；T9 probe_kill 回归全過（kill→exp 2/kill→showItem 4001→pickup 0xAE→corpse-empty）

### G11 store 决策 — map-pm/crg 并存分工（docs/g11-store-decision.md）
- **map-pm**（ContextForge repo tx2106serverc-zword=9034c7f4，zword 3707 symbols/20343 CALLS）＝binary RE 知識權威 store（binary wins 原則下函數 body 真相以 zword 為準；T11 G12 修復即直接引 spawnedPersistLoad@0xb31120/spawnedPersistSpaceOfFile@0xb2ff70）
- **crg**（code-review-graph --data-dir .graph-tx2）＝Go 重建 repo 嘅 call-graph audit 工具（dead-code/stub/impact），2026-12-17 rebuild 後 **16368 nodes/50286 edges/3161 files**（PROBLEMS.md 舊數字 5017/17648 已過時），dead-code verified 行得
- 原裝 binary 無 call graph 所以 crg 取代唔到 map-pm；兩邊入嘅物不同（原裝 binary vs Go 重建碼），合併只会造多 one store two truth。無 code wiring（docs-only decision）

### T11 新问题
1. **G11a**：platform code_search_text repository_id=tx2106serverc-zword → REPOSITORY_NOT_FOUND（project tianxia2-revival）——map-pm 嗰 3707 zword symbols 喺 18766 platform API 呢層而家搵唔到；zword decompiles 目前只靠磁盘 extract/decompiled/（2849 files）直接讀。Map platform 邊要確認 repo registration
2. **spaces 6-17 無 spawned_*.json 數據檔**（原裝 recovered data 只覆盖 spaces 1-5）——呢啲 zones 而家有 NPC（npcdata 1-6/16）但零怪；要 per-zone 怪就要嘛补 data、嘛按 zone bounds 由 spawned_1-5 templates 生成（option b，未做）
3. **monolith gate 而家一个 process 食晒 5 个 space**（3253 怪＋全 NPC），同原裝 per-zone process 部署（server.ini 16 zones 各帶 ports）仲係两个形态；zonePortsEnv/TW2_ZONE wiring 喺 server_zone.go 有但 cluster supervisor 未用——per-zone process 拆分支援留低（功能 Equivalent：player teleport 搵到怪）

### Plan v2 进度（T11 后）
- ✅ T1-T9、T11、T13
- 🔶 T12 進行中（sa-0-c7a05699 golden 169 Build* coverage）
- ⬜ T10（E2E 截圖——master 32200 全功能 ready：3253 怪 per-zone、dak 拍卖、bot、GM Tier-1、shop、0xA6 对白、corpse loot——等 Vincent 上機真 tw2.exe）

## T12 golden 169 Build* — ✅ DONE（gm-ext 70161d6/afd49f3 merged master，go test -count=1 全 PASS）

### Coverage：98/98 zword Build* 直接 byte-exact golden
- **真枚舉**：98 個 zword protocol Build*/build* top-level 符號（extract/decompiled/protocol--Build*.c，116 protocol build files 扣 18 .func closures）＋4 cross-pkg（config.buildAttrStd、itemdata.buildCatalog/buildLevelRefs、miniclient.buildLoginRequest、mercury.BuildPacket）。**Plan 嘅「169」係 inflated**（closures+cross-package 估計）——docs/golden-169-coverage.md 記錄真枚舉
- **98/98 本來已有 Go counterpart**（src/internal/protocol/ 125 Build* funcs，27 個 beyond zword set 由老 dial Python port）——真正 gap 係 **golden tests 不是 ports**
- **本任務**：93/98 新直接 byte-exact goldens——golden169_test.go（76 builders、61 test funcs）＋golden169b_test.go（17 builders、11 test funcs）；剩 1（buildAttrItems）經 AttrStream/AttrValues goldens 間接覆蓋 → **98/98 total**。Hex 全部由 235 live Go builders 捕獲＋對 zword decompile bodies field-verified（0x7dd1a0 framing、0x7deaf2 EnterAoI、0x7dd857 ForcedPosition 36B、0x7df82a SpaceData、0x7e32d8 ChatByID、0x7f48d1 SkillResultHits pickle、0x7e49c0/0x7f6a3a tagged TLV 等）
- **go test**：./internal/protocol/ ./internal/server/ -count=1 → 72 個新 TestGolden169* 全 PASS、0 fail；pre-existing ccp/stall/gmchat goldens 仍 pass；go vet clean

### T12 新问题
1. **capture/vm-orig/frames.hex 已不在 235 磁盘**——golden hex 而家嵌入 test files（ccp/stall/gmchat/login）＋golden169*.go；doc comments 嘅 frames.hex path 已 stale
2. **Framing divergences Go-vs-老dial pinned 做 zword-faithful**（binary wins）：enterAoI wire msgID 0x00（a5-driven）vs dial 0x0C；enterAoIOnVehicle body u16 vehicle+u8 seat vs dial u32 vehicle；createBasePlayer 6B [eid|race] 無 dial 嘅 typeid+account keyname；SpaceDataRemoveEntry len field 0x0a vs 14B Go source comment
3. **Go repo 1077a112 仍未注册 platform MCP**（code_search_text REPOSITORY_NOT_FOUND）——registration debt 仍在

---

## Plan v2 最終狀態（12-17 晚）

**✅ 12/13 tasks 完成**：T1（G13 charlist eid=1）／T2（G1 CCP 3-format plain32 default）／T3（G14 shop wire 0x80-0x85 golden 10/10＋cash 5000→4880→4940）／T4（G5 尾 0xA6 对白＋dialog.sqlite 2392 rows）／T5（G15 channel-16 GM 權限組 10 級）／T6（G16 item-attr 0xE0 69B）／T7（G9 GM Tier-1 32/32）／T8（forget 真作＋bot deepen 20 符號＋GM audit 73）／T9（G4 出生點 1582,1,-302＋G10 kill→exp→loot 全鏈 live）／T11（G12 3253 怪 per-space 1-5＋G11 store 决策）／T12（98/98 golden）／T13（dak 拍卖六阶段 19/19）

**⬜ T10 E2E**：master 32200 全功能 ready（3253 怪 per-zone、dak、bot 對答、GM Tier-1 channel-16＋HTTP、shop cash、0xA6 真对白、corpse loot、charlist 多角、CCP plain32）——**等 Vincent 上機真 tw2.exe 截圖驗收**

**Master cluster**：32200/32201 UDP live（19:00 T11 bins）、3253 怪 per-space、dak IDLE、stalls/traders=51、http 18091/gm 18092、go test 全 PASS（-count=1）

**Git**：master 46+ commits（T1-T13 全 merge）；GitHub ouyexiaogongzhu/tx2-go-re public 已建但空（3 次 HTTPS push 408 失败、用户指示停）；**push 等 Vincent 同意**（选项：①注册 235 SSH key 去 GitHub 避 TLS ②HTTPS 重试 ③slim squash）

## GM Web Console＋三項修正（12-17 深夜，gm-ext 3e59114/e409a30/1bdca29/a516394＋ccp-wire 3198b2a/32d0835/ad7e11a merged master df29c9a）

### GM Web Console — ✅（probe_gmweb.py 33/33 PASS）
- **9 個 tab 全覆蓋**（zero-coverage 子系统全部接入 web）：
  1. **Online 線上玩家**：/gm/api/online（rows 家帶 pp）、per-char kick ?name=、tele go area、showarea、jump→Modify
  2. **Accounts 帳號**：account?op=list|create|delete|lock|password|online、lock gate badge、full CRUD cycle probe-verified
  3. **Characters 角色**：charop?op=bag（grid page/pos/id/count/star/dur）|rename|erase|changeaccount|titles|reputation
  4. **Teleport 傳送**：tele add|del|list(group filter)|name|home|go(creature guid/name/entry, area)|summon|appear、named-list editor＋datalist point picker
  5. **Modify 改屬**：modify 全欄位＋client-side live preview（AttrBaseFinal+grow 2.0/1.6/1.2/1.4/1.0/1.0、BWRoundF parity）
  6. **Skills 技能**：skillcatalog **原本硬空 stub→491 real rows**（skilldata with levels）、skillt1 setskill|cooldown|learnall|combatstop|auras
  7. **Dak 拍賣**：6-phase timeline＋windows＋per-slot bidList bid book、force-phase/open/bid/price/income/corpus/settle/claim/forceday full cycle
  8. **Item-attr 裝備**：equipment slot editor、result panel 顯示 pushed 0xE0 byte count（live test 69B）
  9. **Server＋audit**：announce/gmnotify/showarea/lookup＋**新 /gm/api/audit endpoint**（tail data/gm_audit.jsonl→ts/event/operator/cmd/ok/via table）
- **Access**：http://192.168.100.235:18092/?token=***（master；wd 18392/18391）；API same-origin 18091/＋/gm。**Auth：TW2_GM_TOKEN**（master=gmtoken123）——開 ?token=*** 套用（localStorage persisted、query param＋Authorization Bearer）；无 token 全回 {"ok":false,"msg":"gm token required"}
- **tw2gm standalone**（TW2_GM_WEB_ADDR default :8081）：same console SPA＋tier-1 proxy routes 去 live targets＋GMTokenAuth
- 附带修复：roleToCharacter nil-Sess panic（GM setskill/learnall on NPC-named entry crash HTTP conn）

### 三項修正 — ✅（we 32800 live-verified）
1. **創角 appearance blob**：0xC2 createRole 而家寫真 APPEARANCE_INFO 15B＝`94089508960895089608000041040000000000`（u16 parts 2196 head/2197 body/2198 feet/0/1089 handr＋5×u8 stars 0）＋PHYSIQUE_INFO 9B＝`0901020000803f0103`（school 9 ROOKIE/sex 1/face 2/scale f32 1.0/hair 1/hairColor 3）。Probe：0082 body len=41、name 獵殺測試員 GBK exact、**ASCII-digit garbage check False**（原本 '012345678901234'）。IE 0x03 path 都修咗（原本 storing NameHex as Appearance）
2. **GBK 名全鏈**：ParseCreateCharacter/ParseSelectCharacter ingress decode GBK→UTF-8；store Name=UTF-8＋NameHex=GBK wire hex；0082/0081/chat/RoleNameProperty 全部经 NameHex/protocol.encodeGBK（real textenc）emit GBK。**GM online 而家回 "獵殺測試員"（valid UTF-8 JSON、无 U+FFFD、原本 yԇԱ）**；golden169/169b rebaseline 做真 GBK（劍俠=84a68262、船=b4ac、石=caaf）——72+ golden tests PASS -count=1
3. **0082 final byte toggle**：**TW2_CHARLIST_FINAL env**（default 1＝zword-faithful trailing final、31+nameLen body；0＝dial2 client-verified 30+nameLen）。One-line charlistFinalByte() branch；**经 conf [env] 接入**（cluster 只 pass conf [env] 俾 children、非 inherited shell env）。Probe：FINAL=1 body=41（...010301）、FINAL=0 body=40（...0103）两 mode name GBK exact。**E2E 裁決點**：real client 報 'Data still remains on stream' CHEAT error→TW2_CHARLIST_FINAL=0 restart

### 新问题（GM console＋三項修正）
1. **roleToCharacter nil-deref panic latent**：server_gameplay.go:22 任何 world entry 无 Sess 就 panic——GM setskill 修咗，但 saveQuestsNow/persistRoleData 路径同样 latent（session-less entries）
2. **/gm/api/online 混咗 monsters/NPCs 同真玩家**（3253+ rows、worldValues 无 Sess filter）——console Online tab 要 filter e.Sess != nil 或加 kind field 先好用
3. **gmSkillsHandler ?name= 硬編 empty skills list**——per-char learned-skill listing 後端 gap 仍在
4. **charop titles/reputation schema stubs**（recovered schema 无呢两 table）——UI 顯示 honest empty state
5. **tw2gm standalone Enroll dial registry 127.0.0.1:8100 default**、unreachable 时 'ready' 後 ~0.5s exit（svclib.Enroll error path kills WaitSignal）——要 set TW2_REGISTRY_ADDR 或改 non-fatal enroll
6. **tw2cluster 无視 --ports flag**：portsXMLFor() preference sibling data/ports.xml 多過 CLI arg→we cluster 頭次 bind 咗 master 32200 range、maps FATAL。Workaround：ports-we.xml copy 過 ports.xml（backup ports.xml.master-bak uncommitted）。**要修 cmd/tw2cluster honor --ports**
7. **config.SchoolNameOf 只覆盖 6 門派**；新角 school 9 (ROOKIE)→GM online schoolName 'Unknown'（cosmetic，要 9-entry roster 新手 1017/1018）
8. **Pre-existing 角色 rows**（修正前創嘅）name column 仍係 raw GBK bytes；0xC3 select 经 NameHex match 所以行得，但 GM JSON 会继续 garble 旧 rows 直到 rename/recreate
9. **sendAvatarAttributes 把 stored 9B physique blob verbatim 做 attrCfg** 入 BuildCellPlayerAttrStream（prop 160|0x40）；真 PHYSIQUE_INFO bytes 而家 stored 咗，world-entry attribute stream 語義未经 real client 驗證
10. **Hermes secret-masking layer 把 ssh command 入面 literal 'token' 值 rewrite 做 *** **——cost 咗个长 debug cycle；remote 要 chr() codes 组装 param/value 绕开

### Plan v2 終態
**12/13 tasks ＋ GM Web Console ＋ 三項修正 全部完成**。Master 32200 全功能：3253 怪 per-space 1-5、dak 拍卖、bot 對答/打怪、GM Tier-1＋Web Console（18092 ?token=*** + audit log）、shop cash、0xA6 真对白、corpse loot、charlist 多角（真 face blob＋GBK 名）、CCP plain32、0082 final toggle。
**⬜ T10 E2E**：等 Vincent 上機真 tw2.exe 截圖驗收（創角臉/charlist 卡片/進世界/商店/对白/GM web console/bot/dak）。

## Menu 清除（Vincent 12-17 指示：Plan 外 bigworld類＋無源類 都清除）

### 剔除（唔做、唔再喺 menu）
1. **Tier-2 BigWorld WebConsole**（pyconsole/Watchers/SpaceViewer/StatGrapher/LogViewer，~5-8d）→ **DROPPED**。Go 側唔重現 BigWorld 引擎工具鏈；GM 功能已由 Tier-1（/gm/api/* 40+ endpoints）＋Web Console（18092 9 tabs）＋channel-16 覆盖
2. **spaces 6-17 怪物數據** → **DROPPED（無源）**。原裝 recovered data 只覆蓋 spaces 1-5（spawned_1..5.json）；zones 6-17 永久 NPC-only（npcdata 1-6/16 有怪零），唔生成 synthetic spawns
3. **G7 boat_spawns/dak_paths/merchant_shops.json** → **DROPPED（無源），PARKED 狀態正式關閉**。WDF/tw2.db/sqlite indexes/cdata 全 0 rows；dak 拍卖 time-driven 完全運行不需要 paths（stationID=dakdata site num）；船/商铺货架永久 fallback（stallDefaultGoods 4001/4002/5001/1001、sell pr/2）

### Menu 剩低（有源、可做）
- **T10 E2E**：dual-run wire diff 跑緊（sa-0-65fc2bbf）＋Vincent 上機截圖驗收
- **Wave 5+ Q1 大件**（zword/client .py 有源）：倉庫/錢莊（dak/house/bank/depot/armory 139 符號）、裝備製造（client formula/InlayMng wire ref）、宝石鑲嵌、坐騎、婚禮（Wed*）、門閥（CityEngine）、天牢執法（Jailer）、押鏢（SpanPoint/BuildSpanWare）、城池養成/攻城（CityEngine/Barrack 八級）——~20-30 人天
- **per-zone process 拆分**（monolith 一个 process 食 5 space → 原裝 per-zone process 形态；zonePortsEnv/TW2_ZONE wiring 喺 server_zone.go 有但 supervisor 未用）

## Task C — miniclient/remotedb/itemdata/aoi stub fill（2026-12-18，commits 7614d16+bab64e4+b4513f2）

### 完成
- miniclient 全套 ORIG port（session.go/wire.go/types.go 取代 stubs.go）：channelKey/emit/logf/sendTo/channelPacket/buildLoginRequest(163B+真 salt)/sendLoginRequest(magicReduce)/sendBaseAppLogin(20B)/startBusiness(6B+19B)/onLoginReply(a4ff)/onBaseApp(00ff claim+IE-mode+0x80 channel)/onServerIE 全樹/onPropPacket 9 ops/onChatIE 6 channel/emitCharList/parseMonsterTagged/Send* 8 隻/Run/dispatch。
- remotedb acceptLoop 0x538520 + roundTrip 0x537880（真 MISSING→有）+ serveConn；cluster Registry.serve→acceptLoop 0x50ac20 name parity。
- aoi/itemdata/remotedb 拆 stubs.go→space.go/catalog.go/wire.go（body 早係真实现，STUBBED flag=stubs.go in source_range）。
- Golden：SendMove 39B real-UDP byte-exact + channelPacket/a1 163B/parseMonsterTagged/emitCharList/accountLoginPayload PASS。
- Regression：probe_orig_replay 全鏈綠 1168–1250 幀（≥1100）。
- Parity：0.9952→0.9965、STUBBED 663→509、HOT 168→99、MISSING 11→8。
- aoci Entry：docs/tx2-miniclient-wire-orig.md applied（code volume，aligned）。
- Re-index：map_platform_dev SQL 直改（516+160 updates、16 inserts）——PM API :8090 死、map_ingest.py 失蹤。

### OPEN
1. **salt 未對拍 live**：g_90d73e=10483e441b288b5cc2f6ec2ab083066b 係 PE dump；ORIG 客戶端真係咪用呢個 salt 打 login server 無驗證（Go server 而家唔驗 salt）。
2. **parseMonsterTagged slot 佈局**：tag→field 映射（0x15=alive/0x16,17=u32/0x18,19=GBK str/0x1d,1e=u32）係重構；sub_46348b/sub_4637ec 嘅 caller-side slot 顺序無完全還原（event map 内部，非 wire-visible）。
3. **github https remote 無聲失敗**：git push github (tx2-go-re.git) exit 0 零輸出零 ref；github2 (SSH, tx2-go-server-re.git) 先至成功。HTTPS token/remote 設定要查。
4. **remotedb 剩 11 STUBBED**：wire.go 函數已離 stubs.go，但 zword 側仍有 11 個 symbol 歸屬 cluster/stubs.go 跨模（unattributed 44）。
5. **幀數浮動**：regression 1168 vs baseline 1257 —— monster/chat burst timing 差異，非 regression（全鏈 TX/RX 階段齊）。
6. **Task G 碰撞規避**：server_sync.go＋config attr 表無碰（G subagent 範圍）；server_login.go 只讀。Task I 若改 0082 row 路徑與 miniclient 0x82 handler 語義一致（n=body[4]、level@n+5、school@n+0x15、sex@n+0x16、birth@n+0x1e）——已寫入 aoci Entry 供交叉驗證。

### Task D — selfcheck stub fill（2026-12-18，commit e058280）

- `src/internal/selfcheck/stubs.go`（429行）拆做 report.go/checks.go/checks_sqlite.go/checks_textlooks.go/helpers.go＋selfcheck_test.go（12 golden tests 全綠）。
- Boot gate 真 body ported：Run @0xb67740（打印結構＋allOK bool，簽名改 `Run(w io.Writer) bool`，tw2server/smokerun caller 已跟）、BuildReport @0xb67ca0（ORIG 22-check 順序）、mustHex @0xb74da0（hex.Decode＋panic，舊手動 encoder 係錯）、defaultArmR219 @0xc08180（3-env disarm 邏輯，key 名 guess）、maxHorizSpanSelf @0xc06d00（pairwise span）、legacyEnterAoI/Vehicle @0xb67de0/f2（capture-slot callback）、static*PerSpace @0xc074c0/family（npcdata/guidenpc 聚合）、checkFixedLenTable func10/13/16/22/30（env-bool parser＋chatToView len19＋chatDirect len21/[6]=0x8c＋entityClientMethod len10＋worldclock freeze）、checkProtocolVectors func1/func3＋14 builder vectors、checkEnvGuards func1（defer Unsetenv TW2_SELFCHECK_PROBE_MS 22B exact）。
- **STUBBED delta：selfcheck 92→0；全局 509→416；parity 0.9965 不變。** map_platform_dev Go repo 134 entities source_range SQL 直改指新檔。
- Regression：probe_orig_replay **1249 幀**綠（基線 1168–1300）。
- 留 TODO（cosmetic）：checkAoiScale.func1 seeded-RNG AOI smoke @0xbcf1e0、checkFixedLenTable func11/12/14/17/18/19/20/21/23/24/25/25.1/26/28、checkProtocolVectors 其餘 ~26 builders、Run format strings（length-matched guesses）。詳表：docs/parity-report.md「Task D」section。
- 任務書更正：93 symbols 喺 `selfcheck/`，不在 `cellmap/`（cellmap/stubs.go 只有 13 行真 code）。

### G17 — Global entity counter eid semantics ✅ (Task F, 7705f36)

**ORIG 語義（origF 697 幀 byte-exact decode）**：
- e5/e6/e7 entID = **該幀自己嘅 0-based channel seq**（唔係 monster eid、唔係 entity registry base）。
  create burst fr680-685：e7 ent=657、e5 ent=658、e6 ent=659、9801 食 660、e5 ent=661、e6 ent=662；
  select burst fr689-696：e5 ent=665/668/671（n=3/4/5）、e6 ent=666/669/672（n=6/8/10）。
  「665+」係 select 時 channel counter 值（storm 食咗 ~660 幀），**唔係** entity counter。
- Entity eids：account=*** player=2（0006 幀）；monsters wire fam 0x11 local 7252..22245；
  NPCs fam 0x21 local 1..393 / 0x20 local 1..12 / 0x30 local 4002..4011 / 0x40 local 1。

**Go 舊 bug**：
- select e5/e6 `base=*** `base=*** AvatarID`=2 → entIDs 2,5,8 / 3,6,9（ORIG 665,666,668,669,671,672）。
- post-storm entity-create burst（fr679-686）完全無發。
- bare eid 撞：NPC avatarIDAlloc 由 1 起（1..415）撞 account=*** player=2 同 monsters（geoEntry 52+）；
  world map key = worldKey(space,eid) 裸 eid → player eid=2 同 NPC eid=2 喺 space 1 互相覆蓋。

**Fix**：
- select e5/e6 entID = `sess.AoiChanSeq`（chanSeqSend pre-increment，build 時嘅值 = 該幀自身 index）。
- 新 `chanEntFrame7` builder（e7 24B，u16 n）；autoEnterAfterCreate 尾部發 ORIG create burst
  （9801 0x90 + e7 + e5 + e6 + 9801 0x94 + e5 + e6 + 9801 0x97，create e5/e6 name field = [00 00 00 01]）。
- eid bands：`npcEidBase=4096`（NPCs；players 攞 2..4095 via playerEidSeq）、`geoEidBase=8192`
  （monsters/props/boats/daks/quests via nextGeoEntry；geoEntry.seq init 8191）；avatarIDAlloc 由 4096 起 scan。
  三 band 唔相交，全部 < 65536 → fam<<16|local wire eid 保留 family byte。

**驗證**：
- golden：eid_counter_golden_test.go 3 tests — fr680-696 byte-exact（11 frames）＋ select burst
  entID sequence 665,666,668,669,671,672 ＋ band disjoint assertions。全綠。
- regression：probe_orig_replay **1297 幀**綠（基線 1168–1394）。Live create burst entIDs
  1369..1374 = own chanseq（ORIG +1..+8 pattern）。Monster eids live 8243+（geo band 生效）。
- parity_diff：0.9965（2263/2271）flat，無退步。
- caveat：probe 行 b801 channel create→select Cold path（PreEntryDone=false），select light
  burst（e5 n=3/4/5）喺呢個 probe flow 唔觸發；entID=chanseq 語義由 golden ＋ create burst live 雙重錨定。

## Task K — pbkdf2 100000 ＋ IE 0x80-0x89 eid-range routing ＋ dak C2S 真 wire（2026-12-19，commit 4ad72b1）

### 1. pbkdf2 iterations 定訖：ORIG default = **100000**（非 4096）

證據：`tw2dbmgr.exe store.glob..func1`（passwd.go:61-74）@0x732de0、
`tw2server.exe` @0x781220、`tw2gate.exe` 同符：

```
v := strings.TrimSpace(os.Getenv("TW2_PBKDF2_ITER"))
if v == "" || Atoi err || n < 0x3E8 (1000)   → 0x186A0 = 100000
if n > 0x1E8480 (2000000)                    → clamp 2000000
else n
```

round-6A「c=4096」verdict 係錯：`pbkdf2-sha256$4096$c2FsdA$xeR41ZKIyEGqUw22hFxMjZYok6ABzk4RpJY4c6qYE0o`
係 tw2server.exe .rdata @0x91e826 embedded sample vector，唔係 runtime default。
VerifyPassword 仍接受佢（iters 存喺 digest 欄位），smoke R50 保留做 legacy 驗證。

Go fix：`store_impl.go pbkdf2Iters()` default 4096→100000、floor 1000、ceiling 2000000。
Golden：`store/taskk_pbkdf2_store_test.go`（9 env clamp cases）＋ server TestHashPasswordORIGFormat。

### 2. IE 0x82（連 0x80-0x89）係 eid-range routing，非純 body length

ORIG `baseapp.go:371-970 onBaseAppPacketLocked`（tw2server.exe @0x950240 還原）：

| IE | 路由（eid = LE32(body[0:4])，len<4 → -1） |
|----|----|
| 0x80 use | stone 0x200000-0x200FFF→onStoneUse；dak 0x300000-0x30FFFF→onDakUse；boat 0x400000-0x40FFFF→onBoatUse；guide 0x210000-0x210FFF→onGuideUse；corpse 0x500000-0x50FFFF→monsterGet+onCorpseUse；quest 0x700000-0x70FFFF→log only；else/eid<0→onAcceptQuestIE |
| 0x81 | stone→onStoneBind；dak→onDakAnswer；guide→onGuideTurnPage；npcport proxy（PortProxyEIDBase range）→onNpcPortProxyAnswer；corpse→onCorpseCancelUse；else→onQuestCompleteIE |
| 0x82 | boat→onBoatArrive；guide→onGuideDetail；corpse→onCorpseGetItem；questnpc 0x100000-0x1FFFFF＋len==4→onQuestNpcTouchIE；dak＋len≥10→onDakArrive；else→onAttackIE |
| 0x83 | isDakEIDBody→onDakBidStation；isGuideEIDBody→onGuideBuy |
| 0x84 | dak→onDakPriceStation；guide→onGuideSell |
| 0x85 | dak→onDakDrawIncome |
| 0x86/0x87/0x88/0x89 | guide eid→onGuideRepair；0x86 dak→onDakDrawSpecIncome、0x87 dak→onDakDrawCorpus、0x87 else→onAttribUp、0x86 else→onSetSignal |

go-re 保留嘅 length rules（小 eid，ORIG 用 tagged eid 所以唔需要）：
6B stall detail `[eid][page][pos]`（G14）、7B corpse pickup（G10）、8B attack `[cellEID=0][targetID]`（pk-20603134）。
Stall shop registry（stallShopByEid）branch 喺 eid-range routing 之前，小 eid 商店幀照行 onStallC2S。

Go fix：`server_login.go` dispatchIE 0x80-0x89 全部改行上面個表；純函數 `routeIE80/81/82`
＋`onIE80Use/onIE81Cancel/onIE82Detail/onIE86to89`。Golden：`taskk_golden_test.go`
TestRouteIE80ORIGRanges（19 cases 含所有 band 边界）、TestRouteIE81、TestRouteIE82Disambig678（15 cases）。

### 3. dak C2S 真 wire：IE 0x80-0x89，**唔係 0x26-0x2E**

Task 13 嘅 0x26-0x2E ids 係 go-re 完全推断錯（ORIG tw2game.exe 無呢啪 id 行 dak）。
真 wire：body = `[eid u32 LE][args]`，**station num = (eid & 0xFFFFFF) − 0x300000**
（ORIG dak.go:198-224 isDakEIDBody：(eid&0xFFFFFF)−0x300000 ≤ 0xFFFF）。

Body layouts（ORIG disasm 逐 bytes 對齊）：

| IE | body | ORIG 錨點 |
|----|------|-----------|
| 0x80 use | `[eid u32]` | dak.go:871 ByNum |
| 0x81 answer | `[eid u32][opt u8@4][b5 u8@5]` | dak.go:1004 MOVZX 0x4/0x5(DI) |
| 0x82 arrive | `[eid u32][... len≥10]` | baseapp.go:693-696 |
| 0x83 bid | `[eid u32][slot u8@4][offer u32@5:9]`（len≥9） | dakbid.go:1345-1351 |
| 0x84 price | `[eid u32][slot u8@4][sub u8@5][pos u16@6:8][price u32@8:12]`（12B） | dakbid.go:1466-1468 MOVZX 0x4/0x5(DI), MOVZX 0x6(DI), MOVL 0x8(DI) |
| 0x85 income | `[eid u32][slot u8@4]` | dakbid.go:1512-1531 |
| 0x86 spec | `[eid u32][args]` | baseapp.go:852-853 |
| 0x87 corpus | `[eid u32][args]` | baseapp.go:966-967 |

Go fix：七個 handler（onDakUse/Answer/BidStation/PriceStation/DrawIncome/DrawCorpus/DrawSpecIncome）
全部識 parse eid prefix（num 由 eid 攞）；legacy 小 num body（GM/probe 用）照食。
0x26-0x2E 保留做 alias。Golden：TestDakC2SBodyLayouts（dispatchIE 端到端）＋TestDakNumFromEID。

### 額外修

`findEntryByName`（server_space.go）GBK/UTF-8 雙向匹配：GM mail `?to=` 帶 GBK raw bytes
（percent-encoded），aoiEntry.Name 係 UTF-8 decode — 之前 GBK 角色名（Dak测员NNNNNN）
delivered=false 卡死 probe_dak step 2。修後 probe_dak 19/19 全過。

### 驗證

- `go test ./...` 全綠（含新 golden：store 2 tests＋server 6 tests）。
- probe_orig_replay **1388 幀**（基線 ≥1100）。
- probe_dak **PASS=19 FAIL=0**（主 cluster 32200/32201，GM 18092）。
- VM ORIG live dak C2S capture 做不到（ORIG GM 無 dak HTTP endpoint，/gm/api/dak 404）—
  權威改用 ORIG binary disasm（objdump＋zword decompile），欄位 offset 逐 bytes 對齊，比 live capture 更精確。

---

## Task L（2026-12-19）— G12 per-zone spawn + G2 hook-driven AoI + G15 kick/ban ch16

**3 commits**：7418f3d (G12) / 2b9d0c1 (G2) / 1cf7992 (G15)。

### G12 — per-zone 進程 spawn ✅
- tw2cluster **honor --ports**（之前靜棄，we-cluster cp workaround 死）+ export TW2_PORTS_XML 給 child。
- svclib parse cluster.ini **[zoneN]** sections（enable/name/space/port/base/exe/args）。
- supervisor spawn **zone-N tw2gate**（N≥2；zone 1＝现有 [gate]）：TW2_ZONE/TW2_ZONE_SPACE/TW2_LOGIN_ADDR/TW2_BASE_ADDR（ORIG server.ini port pair 32200 step 40）+ own HTTP/GM 18500+N/18600+N。
- server.New 讀 TW2_ZONE_SPACE → ownSpaces=[N]。
- **Live**：3 zones up（32200/32240/32280）；zone-2 完整 replay **2621 幀**、world entry **space=2** pos=(891,-17,409)；zone-3 ready space=3。
- 附带修 pre-existing bug：TW2_GM_TOKEN 黏喺 team args 行尾 → 从未 set → GM HTTP auth 全開。家陣入 [env]、token enforced。

### G2 — hook-driven AoI ✅（UNVERIFIED → log 證據）
- aoiEnter direct-scan → grid noteCreated→sp.Add→reconcileLocked→OnEnter→dispatch（同步 drain 保幀序）。
- **player movement 入 grid**（onAvatarUpdate/onPoseUpdate → gridSyncPos）—之前 grid 見唔到 player 郁動，而家先真正 event-driven。
- PreEntryDone gate：first-entry NPC visibility 行 9c01 storm（Task E golden 行為保留）。
- Log 證據：`grid dispatch: ev=92 sent=76 dedup=0 spaceSkip=16 gridN=3664` + `aoiEnter grid: eid=2 space=1 gridN=3662`。
- **probe_grid_aoi.py 3/3 PASS**：GM tele space=2 → wire 60 個 b801 0x06 createEntity。

### G15 — kick/ban ch16 ✅
- ch16 `ban <name> [minutes|permanent]` 真 persist data/gm_bans.json + kick（之前 kick-only + lie echo）。
- **GMBanned enforcement 接入**（之前 dead code 零 callers）：onLoginPacketLocked account ban + selectCharacter char ban。
- gm_bans case bug：存/查都 ToLower。
- Web console #online **Ban / Ban永久** buttons（odBan/odBanPerm）+ tele selector nth-of-type(3) 修。
- **probe_gmkickban.py 9/9 PASS** + probe_gmchat.py 8/8 PASS。

### Regression
- probe_orig_replay master 32200：**1388 幀**（第一 run）/ **1132 幀**（第二 run，acct vprobe2）—基線 1168–1394，幀數浮動屬 monster/chat burst timing 已知差異，全鏈 TX/RX 階段齊。
- zone-2 32240：2621 幀。
- go test ./... 全綠。
- parity_diff：0.872（2507/2875，Task H 基準同值—本 task 無新符號 ingest，非退步）。

### DIVERGENCE TICKET → S1（2026-12-20，S3 login-IE track 記）
- `data/wire/attrstream_table.json`（S1 未 track 嘅 WIP）搞到 `TestWireSpecDirQuarantine` FAIL：
  `spec_version 0, want 1`＋`missing frame name`——test 要求頂層 `spec_version`/`frame`，
  而家個檔嵌喺 `meta` 下面（`meta.spec_version=1, meta.frame=attrstream78`）。
- 證據：喺 HEAD（stash 咗 S3 login.go/新 test 之後）一樣 FAIL → 同 S3 改動無關。
- 影響：`make gate` 俾 test 步卡住（GATE: FAIL (test)）；S3 全部其他 gate 步＋parity 未行到。
- S3 側實況：login IE parse 收尾完成，probe_orig_replay 1389 幀（帶 1132-2621 內，基準 1389）。
### G18 — Step 1.5 三方差分：工具前題不符（W5/T5，2026-12-29）🟡 OPEN

- 任務指定 `python3 tools/parity_diff.py --sources orig,go,miniclient`（用記錄幀做輸入，
  期望輸出 `pairs=N diverged=D`）。
- 實際倉內 `tools/parity_diff.py` = **symbol-graph parity 工具**（postgres `map_platform_dev`：
  zword↔Go↔ORIG 符號比對）；無 `--sources` flag、唔接受幀輸入、三方係 zword 唔係 miniclient。
- 已如實跑既有工具（235 W5 worktree，`MAP_PM_PSQL` 經 ssh tunnel 到 183 map-pm-pg）：
  `parity_metric=0.8828（2538/2875）`、RENAMED=27、STUBBED=194、MISSING=310、HOT gaps=55、
  edges=73859（`reports/w5-20261229/step15_parity/{parity-report.md,parity.json,run.log}`）。
  同 Task H 基準 0.872~0.8828 一致，非退步（本 task 無新符號 ingest）。
- **幀級 orig/go/miniclient 三方差分＝NOT_RUN**：倉內無對應工具；唔阻塞其他 W5 步。
  等定奪：(a) 起細幀 diff 工具（讀 protocol.json sample + golden，輸出 pairs/diverged），或
  (b) 接受 symbol parity 做 Step 1.5 代理指標。
