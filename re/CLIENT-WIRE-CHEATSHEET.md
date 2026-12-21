# CLIENT-WIRE-CHEATSHEET — tw2.exe 客戶端 wire 對照表（dial2 世界入口翻譯用）

- binary: tw2.exe md5 `c81f260b6079f351428cc8d211959065`（235 `~/rea-work/migrated-from-183/tx2re/tw2.exe`）
- 生成源：dump 提煉（BW-CKS rescue 20261126 → `msg_table.json`[verified mainline id72] ＋ `wire_props.json`[id82/84] ＋ `re_export.json`）
- CF gate: client-cheatsheet-lightswitch count=0 opposing=false（無前例）
- TW2-RE-SWEEP: findings=8/8 via=contextforge kinds=proto/address/layout/format/behavior/key/patch/deadend（覆蓋盤點 pk-f78669a6 → BWCKS-CLIENT-COVERAGE.md）
- 約定：**verified**＝mainline 實跑/byte-level 驗證；**unverified**＝cursor/sub 靜態證據，mainline 重跑後才升級（反哺規則）
- b8 方言以 **live capture 為唯一權威**（pk-f932847d）：dump/本表對 C3 varlen 只有旁證
- loading 閘／2D→3D light-switch 詳解：`~/rea-work/zword-rescue-scout/LOADING-GATE-LIGHTSWITCH.md`


## 1. S→C ClientInterface 訊息表（62 條，id 0x00–0x3D）

- 表位址 `0x9EC790`（RVA 0x5EC790），8B/entry `{handler*, fn}`，index=msg id；註冊 helper 0x83F7E0、介面物件 0x9EBB88（名稱串 ptr 0x9EC78C→"ClientInterface"）
- 來源：`msg_table.json`（id72 verified mainline，byte-level read；部分條目 conf=medium 標 *）

| id | name | dir | handler VA | kind | body | conf |
|---|---|---|---|---|---|---|
| 0x00 | authenticate | both | `` | STRUCT | u32 key |  |
| 0x01 | bandwidthNotification | S2C | `` | STRUCT | u32 bps |  |
| 0x02 | updateFrequencyNotification | S2C | `` | STRUCT | u8 hertz |  |
| 0x03 | tickSync | S2C | `` | STRUCT | u8 |  |
| 0x04 | setGameTime | S2C | `` | STRUCT | u32 gameTime |  |
| 0x05 | resetEntities | S2C | `` | STRUCT | u8 keepPlayerOnBase |  |
| 0x06 | createBasePlayer | S2C | `` | VARLEN | VARLEN: u32 id, u16 typeID, <property block> |  |
| 0x07 | createCellPlayer | S2C | `` | VARLEN | VARLEN: u32 id, u32 spaceID, f32 pos[3], f32 dir[3], <property block> |  |
| 0x08 | spaceData | S2C | `` | VARLEN | VARLEN: u32 spaceID, u64 entryID, u16 key, string value |  |
| 0x09 | spaceViewportInfo | S2C | `` | STRUCT | u32 id, u32 spaceID, u32 viewportID(inferred), u8 |  |
| 0x0a | createEntity* | S2C | `` | VARLEN | VARLEN: u32 id, u16 typeID, f32 pos[3], i8 yaw, i8 pitch, i8 roll, <property block> |  |
| 0x0b | createEntityDetailed* | S2C | `` | VARLEN | VARLEN: u32 id, <detail block> |  |
| 0x0c | enterAoI | S2C | `` | STRUCT | u32 id, u8 alias |  |
| 0x0d | enterAoIThruViewport | S2C | `` | STRUCT | u32 id, u16 (inferred) |  |
| 0x0e | enterAoIOnVehicle | S2C | `` | STRUCT | u32 id, u32 vehicleID, u8 alias |  |
| 0x0f | leaveAoI* | S2C | `` | VARLEN | VARLEN: u32 id, u32 count, <event numbers> |  |
| 0x10 | relativePositionReference | S2C | `` | STRUCT | u8 |  |
| 0x11 | setSpaceViewport | S2C | `` | STRUCT | u8 |  |
| 0x12 | setVehicle | S2C | `` | STRUCT | u32 vehicleID |  |
| 0x13 | avatarUpdateNoAliasFullPosYawPitchRoll | both | `` | STRUCT | u32 id, pos5, i8 yaw, i8 pitch, i8 roll |  |
| 0x14 | avatarUpdateNoAliasFullPosYawPitch | both | `` | STRUCT | u32 id, pos5, i8 yaw, i8 pitch |  |
| 0x15 | avatarUpdateNoAliasFullPosYaw | both | `` | STRUCT | u32 id, pos5, i8 yaw |  |
| 0x16 | avatarUpdateNoAliasFullPosNoDir | both | `` | STRUCT | u32 id, pos5 |  |
| 0x17 | avatarUpdateNoAliasOnChunkYawPitchRoll | both | `` | STRUCT | u32 id, u32 chunkID, i8 yaw, i8 pitch, i8 roll |  |
| 0x18 | avatarUpdateNoAliasOnChunkYawPitch | both | `` | STRUCT | u32 id, u32 chunkID, i8 yaw, i8 pitch |  |
| 0x19 | avatarUpdateNoAliasOnChunkYaw | both | `` | STRUCT | u32 id, u32 chunkID, i8 yaw |  |
| 0x1a | avatarUpdateNoAliasOnChunkNoDir | both | `` | STRUCT | u32 id, u32 chunkID |  |
| 0x1b | avatarUpdateNoAliasOnGroundYawPitchRoll | both | `` | STRUCT | u32 id, pos3, i8 yaw, i8 pitch, i8 roll |  |
| 0x1c | avatarUpdateNoAliasOnGroundYawPitch | both | `` | STRUCT | u32 id, pos3, i8 yaw, i8 pitch |  |
| 0x1d | avatarUpdateNoAliasOnGroundYaw | both | `` | STRUCT | u32 id, pos3, i8 yaw |  |
| 0x1e | avatarUpdateNoAliasOnGroundNoDir | both | `` | STRUCT | u32 id, pos3 |  |
| 0x1f | avatarUpdateNoAliasNoPosYawPitchRoll | both | `` | STRUCT | u32 id, i8 yaw, i8 pitch, i8 roll |  |
| 0x20 | avatarUpdateNoAliasNoPosYawPitch | both | `` | STRUCT | u32 id, i8 yaw, i8 pitch |  |
| 0x21 | avatarUpdateNoAliasNoPosYaw | both | `` | STRUCT | u32 id, i8 yaw |  |
| 0x22 | avatarUpdateNoAliasNoPosNoDir | both | `` | STRUCT | u32 id |  |
| 0x23 | avatarUpdateAliasFullPosYawPitchRoll | both | `` | STRUCT | u8 alias, pos5, i8 yaw, i8 pitch, i8 roll |  |
| 0x24 | avatarUpdateAliasFullPosYawPitch | both | `` | STRUCT | u8 alias, pos5, i8 yaw, i8 pitch |  |
| 0x25 | avatarUpdateAliasFullPosYaw | both | `` | STRUCT | u8 alias, pos5, i8 yaw |  |
| 0x26 | avatarUpdateAliasFullPosNoDir | both | `` | STRUCT | u8 alias, pos5 |  |
| 0x27 | avatarUpdateAliasOnChunkYawPitchRoll | both | `` | STRUCT | u8 alias, u32 chunkID, i8 yaw, i8 pitch, i8 roll |  |
| 0x28 | avatarUpdateAliasOnChunkYawPitch | both | `` | STRUCT | u8 alias, u32 chunkID, i8 yaw, i8 pitch |  |
| 0x29 | avatarUpdateAliasOnChunkYaw | both | `` | STRUCT | u8 alias, u32 chunkID, i8 yaw |  |
| 0x2a | avatarUpdateAliasOnChunkNoDir | both | `` | STRUCT | u8 alias, u32 chunkID |  |
| 0x2b | avatarUpdateAliasOnGroundYawPitchRoll | both | `` | STRUCT | u8 alias, pos3, i8 yaw, i8 pitch, i8 roll |  |
| 0x2c | avatarUpdateAliasOnGroundYawPitch | both | `` | STRUCT | u8 alias, pos3, i8 yaw, i8 pitch |  |
| 0x2d | avatarUpdateAliasOnGroundYaw | both | `` | STRUCT | u8 alias, pos3, i8 yaw |  |
| 0x2e | avatarUpdateAliasOnGroundNoDir | both | `` | STRUCT | u8 alias, pos3 |  |
| 0x2f | avatarUpdateAliasNoPosYawPitchRoll | both | `` | STRUCT | u8 alias, i8 yaw, i8 pitch, i8 roll |  |
| 0x30 | avatarUpdateAliasNoPosYawPitch | both | `` | STRUCT | u8 alias, i8 yaw, i8 pitch |  |
| 0x31 | avatarUpdateAliasNoPosYaw | both | `` | STRUCT | u8 alias, i8 yaw |  |
| 0x32 | avatarUpdateAliasNoPosNoDir | both | `` | STRUCT | u8 alias |  |
| 0x33 | detailedPosition | S2C | `` | STRUCT | u32 id, f32 pos[3], f32 dir[3] |  |
| 0x34 | forcedPosition | S2C | `` | STRUCT | u32 id, u32 spaceID, u32 x, f32 pos[3], f32 dir[3] |  |
| 0x35 | controlEntity | S2C | `` | STRUCT | u32 id, u8 on |  |
| 0x36 | voiceData | both(addr) | `` | VARLEN_ADDR | VARLEN(addr-prefixed) |  |
| 0x37 | restoreClient | S2C | `` | VARLEN | VARLEN: u32 id, u32 spaceID, u32 vehicleID, f32 pos[3], f32 dir[3], <rest> |  |
| 0x38 | switchBaseApp(likely) | S2C | `` | VARLEN | VARLEN: unverified; BW 1.9.1 ClientInterface::switchBaseApp = {Address baseAddr(4+2), bool shouldResetEntities} -> tw2 varlen variant |  |
| 0x39 | versionPointIdentity | S2C? | `` | STRUCT | u32, u32 |  |
| 0x3a | versionPointSummary | S2C? | `` | STRUCT | 34B fixed (u32 fields + payload) |  |
| 0x3b | resourceFragment | S2C | `` | VARLEN | VARLEN: u16 rid, u8 seq, u8 flags (1=first, 2=final, 0x40=?) , u8 data[] |  |
| 0x3c | resourceVersionStatus | S2C | `` | STRUCT | u32, u32 |  |
| 0x3d | resourceVersionTag | S2C | `` | STRUCT | u8 |  |

## 2. 訊息 id space 規則

| 段 | 規則 | 實例 |
|---|---|---|
| 0x00–0x3D | ClientInterface 固定表（上表） | 0x07 createCellPlayer varlen |
| 0x40–0x7F | `0x40\|propertyDataID`（entity 相對；propertyDataID<61 時 payload `[msgid u8][eid u32][value]`） | 0x41=Avatar.lv(dataID1)、0x56=aspect(22)、0x57=physique(23)、0x58=cash(24)、0x6D=shapeshift(45) |
| 0x80–0xBF | `0x80\|exposedIndex`（cell method；sub-slot 0xBD+u8） | startEntityMessage 0x48FAD0：byte0=arg\|0x80（scratch 0xA75B34） |
| 0xC0–0xFF | `0xC0\|arg`（base proxy entity slot） | startProxyMessage 0x48FA20：byte0=arg\|0xC0（scratch 0xA75B28） |

**C3 例外條註（D16/pk-f932847d，live 為準）**：b801 可靠通道內 10B 形 `[c3][seq]` 的 0xC3 是 **seq byte，不是 msg id**；真選角包是 24B varlen `[b8 01][key u32 LE][c3][00][len BE16][nameLen u8][GBK name][seq u32 LE]`。勿從 dump 反推 C3 形。

## 3. C→S BaseAppExtInterface（17 element，表物件 0x9EAF80）

- wire id = element byte0 = 註冊 index；串流首 byte 由 FUN_00848DD0 寫 `**(u8*)(bundle+0x48)`；註冊 helper 0x83F7E0，17 calls 0x89A1D0..0x89A3E0（stride 0x20）
- 來源：re_findings 77/78/79（unverified/cursor，靜態 hex+decompile 證據在案）；conf 欄沿用

| idx | wire id | name | global ptr | lengthStyle | len param | 註冊址 | conf |
|---|---|---|---|---|---|---|---|
| 0 | 0x00 | baseAppLogin | `0xa759dc` | VARLEN | 2 | `0x89a1d0` | high |
| 1 | 0x01 | authenticate | `0xa759e0` | FIXED | 4 | `0x89a1f0` | high |
| 2 | 0x02 | avatarUpdateImplicit | `0xa759e4` | FIXED | 20 | `0x89a210` | high |
| 3 | 0x03 | avatarUpdateExplicit | `0xa759e8` | FIXED | 28 | `0x89a230` | high |
| 4 | 0x04 | avatarUpdateWardImplicit | `0xa759ec` | FIXED | 20 | `0x89a250` | high |
| 5 | 0x05 | avatarUpdateWardExplicit | `0xa759f0` | FIXED | 28 | `0x89a270` | high |
| 6 | 0x06 | ackPhysicsCorrection | `0xa759f4` | FIXED | 0 | `0x89a290` | high |
| 7 | 0x07 | requestEntityUpdate | `0xa759f8` | VARLEN | 2 | `0x89a2b0` | high |
| 8 | 0x08 | enableEntities | `0xa759fc` | FIXED | 8 | `0x89a2d0` | medium |
| 9 | 0x09 | unknown_c2s_09 | `0xa75a00` | FIXED | 8 | `0x89a2f0` | low |
| 10 | 0x0a | unknown_c2s_0a | `0xa75a04` | FIXED | 8 | `0x89a310` | low |
| 11 | 0x0b | restoreClientAck | `0xa75a08` | FIXED | 4 | `0x89a330` | high |
| 12 | 0x0c | unknown_c2s_0c | `0xa75a0c` | VARLEN | 2 | `0x89a350` | low |
| 13 | 0x0d | unknown_c2s_0d | `0xa75a10` | VARLEN | 2 | `0x89a370` | low |
| 14 | 0x0e | baseEntityMethod(template) | `0xa75a14` | VARLEN | 2 | `0x89a390` | high |
| 15 | 0x0f | unknown_c2s_0f | `0xa75a18` | FIXED | 1 | `0x89a3b0` | low |
| 16 | 0x10 | cellEntityMethod(template) | `0xa75a1c` | VARLEN | 2 | `0x89a3d0` | high |

- Nub::send(0x848F90) flush 點 7/17：`0x4899c5`, `0x48d566`, `0x48f0a3`, `0x4d3f9c`, `0x814d13`, `0x84993e`, `0x849ddc`（0x48F0A3 = FUN_0048EFE0 週期 bundle 0x48F074 的 flush）
- Mercury UDP 發送原語 0x4D13E0；sendto call site 0x4D1498；ws2_32 import thunk 0x7688D6

## 4. 屬性 wire id 速查（`0x40|dataID`；iCombatUnit 0–18／Avatar 19–78）

來源：`wire_props.json`（id82/84 verified mainline；948 props / 173 types 全表在 235 `~/rea-work/tx2/exports/property_map.json`）

### iCombatUnit

| dataID | wire | name | type | flags |
|---|---|---|---|---|
| 0 | 0x40 | inCombat | opaque | ALL_CLIENTS |
| 1 | 0x41 | lv | LEVEL | ALL_CLIENTS |
| 2 | 0x42 | ctype | <of UINT8> | CELL_PUBLIC_AND_OWN |
| 3 | 0x43 | mhp | HP | ALL_CLIENTS |
| 4 | 0x44 | msp | SP | ALL_CLIENTS |
| 5 | 0x45 | rhprsp | <of UINT16> | OWN_CLIENT |
| 6 | 0x46 | atk_type | UINT8 | CELL_PUBLIC_AND_OWN |
| 7 | 0x47 | atk_range | FLOAT | CELL_PUBLIC_AND_OWN |
| 8 | 0x48 | bodySize | FLOAT | ALL_CLIENTS |
| 9 | 0x49 | speed | <of UINT16> | CELL_PUBLIC_AND_OWN |
| 10 | 0x4A | skillarg | <of INT16> | CELL_PUBLIC_AND_OWN |
| 11 | 0x4B | phy_magic | <of UINT16> | CELL_PUBLIC_AND_OWN |
| 12 | 0x4C | hit_avoid_cri | <of INT16> | CELL_PUBLIC_AND_OWN |
| 13 | 0x4D | attdef | <of INT16> | CELL_PUBLIC_AND_OWN |
| 14 | 0x4E | counters | <of UINT16> | CELL_PUBLIC_AND_OWN |
| 15 | 0x4F | flags | <of <14b006>> | CELL_PUBLIC_AND_OWN |
| 16 | 0x50 | target_id | OBJECT_ID | OWN_CLIENT |
| 17 | 0x51 | effect | EFFECT_INFO | ALL_CLIENTS |
| 18 | 0x52 | pskills | <of INT16> | CELL_PUBLIC_AND_OWN |

### Avatar

| dataID | wire | name | type | flags |
|---|---|---|---|---|
| 19 | 0x53 | roleName | KEY_NAME | ALL_CLIENTS |
| 20 | 0x54 | petName | PET_NAME | ALL_CLIENTS |
| 21 | 0x55 | petOption | UINT8 | ALL_CLIENTS |
| 22 | 0x56 | aspect | APPEARANCE_INFO | ALL_CLIENTS |
| 23 | 0x57 | physique | PHYSIQUE_INFO | ALL_CLIENTS |
| 24 | 0x58 | cash | MONEY | OWN_CLIENT |
| 25 | 0x59 | currLoad | WEIGHT | OWN_CLIENT |
| 26 | 0x5A | maxLoad | WEIGHT | OWN_CLIENT |
| 27 | 0x5B | spaceNo | SPACE_NO | CELL_PUBLIC_AND_OWN |
| 28 | 0x5C | cityOwnerName | KEY_NAME | OWN_CLIENT |
| 29 | 0x5D | cityOwnerDBID | DB_ID | OWN_CLIENT |
| 30 | 0x5E | boothName | PET_NAME | ALL_CLIENTS |
| 31 | 0x5F | boothStat | STATUS | ALL_CLIENTS |
| 32 | 0x60 | clan | CLAN_PERSON_INFO | ALL_CLIENTS |
| 33 | 0x61 | clanSchemer | UINT8 | OWN_CLIENT |
| 34 | 0x62 | teamDBID | STAMP | ALL_CLIENTS |
| 35 | 0x63 | isAlive | STATUS | ALL_CLIENTS |
| 36 | 0x64 | attrib | ATTRIBUTE_INFO | CELL_PUBLIC_AND_OWN |
| 37 | 0x65 | hp | HP | ALL_CLIENTS |
| 38 | 0x66 | sp | SP | ALL_CLIENTS |
| 39 | 0x67 | pp | PP | OWN_CLIENT |
| 40 | 0x68 | exp | EXPERIENCE | OWN_CLIENT |
| 41 | 0x69 | attrib_point | UINT16 | OWN_CLIENT |
| 42 | 0x6A | pk_flag | opaque | ALL_CLIENTS |
| 43 | 0x6B | pk_crazy | UINT8 | ALL_CLIENTS |
| 44 | 0x6C | monster_souls | MONSTER_SOUL_INFO | OWN_CLIENT |
| 45 | 0x6D | shapeshift | <of UINT16> | ALL_CLIENTS |
| 46 | 0x6E | summoned_beast | OBJECT_ID | ALL_CLIENTS |
| 47 | 0x6F | sspoint | UINT8 | OWN_CLIENT |
| 48 | 0x70 | emote | PY_SIMPLE_TUPLE | ALL_CLIENTS |
| 49 | 0x71 | quests | <of QUEST_NO> | OWN_CLIENT |
| 50 | 0x72 | questFlag | <of DWORD> | OWN_CLIENT |
| 51 | 0x73 | questData | PY_DICT | OWN_CLIENT |
| 52 | 0x74 | schoolQuestFlag | UINT16 | OWN_CLIENT |
| 53 | 0x75 | schoolQuest | UINT16 | OWN_CLIENT |
| 54 | 0x76 | schoolQuestTurn | UINT8 | OWN_CLIENT |
| 55 | 0x77 | schoolQuestDouble | UINT8 | OWN_CLIENT |
| 56 | 0x78 | nextSchoolQuestTime | UINT32 | OWN_CLIENT |
| 57 | 0x79 | schoolQuestData | PY_DICT | OWN_CLIENT |
| 58 | 0x7A | bigRingQuest | UINT16 | OWN_CLIENT |
| 59 | 0x7B | bigRQTurn | UINT16 | OWN_CLIENT |
| 60 | 0x7C | ringQuestTurn | UINT16 | OWN_CLIENT |
| 61 | 0x7D | ringQuestFlag | UINT16 | OWN_CLIENT |
| 62 | 0x7E | ringQuest | UINT16 | OWN_CLIENT |
| 63 | 0x7F | randomRingQuest | UINT16 | OWN_CLIENT |
| 64 | 0x40 | ringQuestData | PY_DICT | OWN_CLIENT |
| 65 | 0x41 | ringQuestDouble | UINT16 | OWN_CLIENT |
| 66 | 0x42 | ringQDAvailable | UINT16 | OWN_CLIENT |
| 67 | 0x43 | nextRingQuestTime | UINT32 | OWN_CLIENT |
| 68 | 0x44 | teamRQTotalBonus | UINT32 | OWN_CLIENT |
| 69 | 0x45 | teamMonsterMark | UINT32 | CELL_PUBLIC_AND_OWN |
| 70 | 0x46 | skillMemory | PY_SIMPLE_ARRAY | OWN_CLIENT |
| 71 | 0x47 | weaponSkills | PY_DICT | OWN_CLIENT |
| 72 | 0x48 | skillFix | <of FLOAT> | OWN_CLIENT |
| 73 | 0x49 | swim | opaque | OTHER_CLIENTS |
| 74 | 0x4A | sitz | opaque | ALL_CLIENTS |
| 75 | 0x4B | henshin | UINT8 | ALL_CLIENTS |
| 76 | 0x4C | signal | DWORD | ALL_CLIENTS |
| 77 | 0x4D | bout_target | OBJECT_ID | CELL_PUBLIC_AND_OWN |
| 78 | 0x4E | formulas | <of DWORD> | BASE_AND_CLIENT |

**createBasePlayer 屬性區塊最小集**（id83 verified）：dataID 19,22,23,35,36,37,38,45 ＋ OWN 24,39,40,41；shapeshift=45（wire 0x6D，ARRAY<UINT16>，pk-192e8732）。**空 CCP 屬性塊 → onBecomePlayer shapeshift 蓋零 → enterWorld 例外**（pk-354228ba）→ enterAoI 插 CBP 與 CCP 之間。

## 5. 進世界 canonical 幀序（dial2 必須自合成；世界入口翻譯責任在 dial2，claim #932）

### 5.1 b801 可靠通道（登錄→選角；ORIG live 2026-12-18 實錄，pk-95805232）
1. 首幀 `[b8 01][key u32 LE][IEs][seq u32 LE]` → 逐幀回 `9c01` ack `[9c 01][key][ctr][00 00 00][seq LE][01]`（per-session channel ctr 01,02,04..0f,11,12；尾 u32=client send-ring seq，**StripTail，不是 IE**）— verified
2. 0006 account entity（首幀 ack 後即推）— verified
3. enableEntities：client 送 19B b801（內 IE id 0x08，FIXED 8B d3 filler body；⚠️舊稱 0x0b 是誤導，實為 C→S element 08）→ ack + `9801` kind=ctr + charlist burst — verified
4. charlist 純推送：`0082` rows `[eid=1][nameLen][name GBK][lv][aspect15][physique9][final=01]` ×N + `0081` `[eid=1][number][create=6-nchar][nameLen][last]` + `0080` flag=2 + `0005` RESET — verified
5. C2/C3 → 名尾 ack `[9c 01][key][ctr][00 00 00][name last 4B][01]`；C3 varlen 形見 §2 例外條註 — verified（24B 實例 pk-f932847d）
6. C3 選角成功 → 15B 名尾 ack + loginReply(6) + **世界入口 bundle**（下節）；不存在名 → `0080(3)` 角色不存在，不可沉默 — verified（pk-f932847d a6fbfa5）
7. 靜默幀：`040100000001` login keepalive 與 `[00 01 key]` startBusiness 在 ORIG **都不回** — verified
8. baseAppLogin claim 只推一幀 `9801` kind=00 — verified

### 5.2 世界入口 bundle（S→C 62-表 wire id；順序＝ORIG 實錄＋dial2 補訊號）
| 序 | 幀 | 內容要點 | 憑據 |
|---|---|---|---|
| 1 | `0005` resetEntities | keepPlayerOnBase u8 | pk-95805232 verified |
| 2 | `0006` createBasePlayer | u32 id + u16 typeID + **非空屬性塊**（最小集 §4） | pk-95805232 verified |
| 3 | `0008` spaceData ×2 | u32 spaceID + u64 entryID + u16 key + s…（幾何/chunk mapping） | pk-1294fd78/pk-ec288725 |
| 4 | `0009` spaceViewportInfo | fixed 13B | verified（dump handlers） |
| 5 | `000D` enterAoIThruViewport(玩家) | `000d000602000000ff00` 形，插 CBP 與 CCP 之間 | pk-41533699/pk-354228ba（unverified→D8 實測有效） |
| 6 | `0007` createCellPlayer | 622B 全形（ORIG origF byte-parity）：u32 id/u32 spaceID/pos[3]/dir[3]+**非空屬性塊+1B 00 tail**；空塊→shapeshift 蓋零→loading 0% | pk-41533699 verified 實測 |
| 7 | `0034` forcedPosition | fixed 36B（⚠️外源文檔 49B 是錯的） | id41 verified |
| 8 | `0080(6)` | flag=6 | pk-95805232 verified |
- 抑制規則：空名 C3 重播不得觸發 loginReply+入口重播（重播洪水＝loading 重置根因，D8 實證）；BW 重複入口幀由 dial2 抑制
- **CCP 622B 之後 loading bar 由 client 本地 chunk 載入驅動（§7 light-switch）；server 冇「開始載入」包好推**——推論，unverified

## 6. 載入閘監視點（client 內部，配合 LOADING-GATE-LIGHTSWITCH.md）
| 變數 | 寫入者 | 意義 |
|---|---|---|
| ServerConnection+0x1DDC wrapper | 0x48F54C（F3F0 reply cb 成功路徑）/ 0x48F1C8（switchBaseApp 0x48F150） | 週期送包總閘 |
| +0x1DE5 creation flag | FUN_004817D0 ctor 寫 1 | 建立即置，恆真 |
| +0x1DE4 sticky latch | processInput 0x48FCC0/0x48FCD0 置位；FUN_0048A4E0 0x48A543 清 0 | 有包到即黏住，停週期包 |
| +0x0F0/+0x0F8 last/interval | +0x0F0 每 tick 自 [ent+0xE4] 時鐘刷新（0x48EFE0 尾段）；+0x0F8 interval 寫入者未定位 | interval 檢查在全域 tick 0x442730 |

## 7. 2D→3D light-switch（一句話版）
**client 由登錄/角色畫面切去 3D 世界載入＝`BigWorld.loadingWorld(True)`（loading screen 進場），切返 3D＝`spaceLoadStatus(spaceMaxLoadPath()) >= 1.0` 後腳本 `_onLoaded` 置 GameState=GS_PLAYGAME。** 全鏈詳解與 0x43E12F crash 判讀見 `~/rea-work/zword-rescue-scout/LOADING-GATE-LIGHTSWITCH.md`。

