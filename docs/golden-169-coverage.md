# Golden 169 Build* Coverage — T12 (2026-12-17)

zword 源：`extract/decompiled/protocol--Build*.c`（tw2106serverc v1.0.106 / tw2gate.exe）。
Plan 稱 169 symbols；實際枚举：**98 個 protocol 顶层 Build*/build* 符號**（另有 18 個 `.func` 閉包 → 116 個 protocol build 檔案；全二進位 130 個 build* 檔）。169 = 含閉包+跨套件灌水的估算。

Go 對應：`src/internal/protocol/`（125 個 Build* func，98/98 全覆蓋）＋ config.buildAttrStd →
`internal/config/config_impl.go:1180`、itemdata.buildCatalog/buildLevelRefs → `internal/itemdata/stubs.go`、
miniclient.buildLoginRequest → `internal/miniclient/stubs.go`、mercury.BuildPacket → `internal/mercury/stubs.go`。

Golden tests（本任務後）：`golden169_test.go`（76 builders，61 個 test funcs）＋
`golden169b_test.go`（17 builders，11 個 test funcs）＝ **93/98 直接 byte-exact**；
另 4 個由既有 test 覆蓋（gmchat_golden：AvatarPropUpdate 0xE0；ccp_golden：AttrStream、AttrValues；
login frames.hex #000：LoginReply）；1 個間接（`buildAttrItems`，CCP 內部 helper，經
AttrStream/AttrValues golden 覆蓋）＝ **98/98 全覆蓋**。

Go 側另有 27 個 zword 之外的 Build*（BuildStallOpen/Keep/Semi/Full/Retrieve、BuildCashProp24、
BuildNpcDialog2Text、BuildResInsertAE/AF、BuildChatToGM、BuildCellPlayerFrame 等，port 自老 dial
Python builders，stall_golden/gmchat_golden byte-exact）與 login.go 的 BuildBaseAppLoginReply/
BuildLoginStatus（frames.hex #001 golden）——不在 98 個 zword protocol 符號內，一併列出供對照。

Framing 備忘（core.go，zword 0x7dd1a0/0x7dd4f2）：

```
BuildClientInterface:      [b8 01][a5 u32 LE][msgID u8][len u16 BE][body][a6 u32 LE]
BuildClientInterfaceFixed: a5==0 → [00][msgID][body]；a5!=0 → [b8 01][a5][msgID][body][a6]（無 len）
BuildEntityClientMethod:   body=[eid u32][payload]，frame slots (a6,a5) 對調
BuildEntityClientMethodSub: body=[eid u32][subID u8][payload]
BuildAvatarPropUpdate:     msgID=propType-0x40，body=[eid u32][data]
BuildEntityProperty:       msgID=(propType&0x3f)|0xc0，body=[eid u32][data]
```

Old-dial 對照（tx2_wire.py/tx2_shop_wire.py/tx2_item_wire.py，235 pytest-verified）：stall 0x80-0x85、
cash 0x58、npc_dialog 0xA6、res_insert 0xAE/res_remove 0xAF、charlist 0x06/0x81/0x82、prop channel
0x40|dataID、createEntity 0x0A varlen。Go 採 mercury 0x1b8 frame（zword 真形）；差異處以 binary 為準
（enterAoI msgID 0x00 vs dial 0x0C、vehicle u16+seat vs u32、createBasePlayer 無 account keyname）。

| # | zword symbol | Go func | Golden |
|---|---|---|---|
| 1 | BuildAcceptQuest | `BuildAcceptQuest` | golden169_test.go |
| 2 | BuildAcceptQuestProbe | `BuildAcceptQuestProbe` | golden169_test.go |
| 3 | BuildAttackResult | `BuildAttackResult` | golden169_test.go |
| 4 | buildAttrItems | `BuildbuildAttrItems` | 間接（AttrStream/AttrValues golden） |
| 5 | BuildAvatarItemCoolDown | `BuildAvatarItemCoolDown` | golden169_test.go |
| 6 | BuildAvatarKoboldSummon | `BuildAvatarKoboldSummon` | golden169_test.go |
| 7 | BuildAvatarMammonSummon | `BuildAvatarMammonSummon` | golden169_test.go |
| 8 | BuildAvatarOrderCoolDown | `BuildAvatarOrderCoolDown` | golden169_test.go |
| 9 | BuildAvatarOrderWarmUp | `BuildAvatarOrderWarmUp` | golden169_test.go |
| 10 | BuildAvatarPropUpdate | `BuildAvatarPropUpdate` | 既有（ccp/stall/gmchat/login） |
| 11 | BuildAvatarStateAdd | `BuildAvatarStateAdd` | golden169_test.go |
| 12 | BuildAvatarStoneBind | `BuildAvatarStoneBind` | golden169b_test.go |
| 13 | BuildAvatarStoneWhere | `BuildAvatarStoneWhere` | golden169_test.go |
| 14 | BuildAvatarTeamDBID | `BuildAvatarTeamDBID` | golden169b_test.go |
| 15 | BuildAvatarUpdateRel | `BuildAvatarUpdateRel` | golden169_test.go |
| 16 | BuildBoatStationMap | `BuildBoatStationMap` | golden169_test.go |
| 17 | BuildBoatTaggedPropsN | `BuildBoatTaggedPropsN` | golden169b_test.go |
| 18 | BuildCashPropUpdate | `BuildCashPropUpdate` | golden169_test.go |
| 19 | BuildCellPlayerAttrStream | `BuildCellPlayerAttrStream` | 既有（ccp/stall/gmchat/login） |
| 20 | BuildCellPlayerAttrValues | `BuildCellPlayerAttrValues` | 既有（ccp/stall/gmchat/login） |
| 21 | BuildCellPlayerHeaderV | `BuildCellPlayerHeaderV` | golden169_test.go |
| 22 | BuildCharacterCount | `BuildCharacterCount` | golden169_test.go |
| 23 | BuildCharacterDetail | `BuildCharacterDetail` | golden169_test.go |
| 24 | BuildChatByID | `BuildChatByID` | golden169_test.go |
| 25 | BuildChatDirect | `BuildChatDirect` | golden169_test.go |
| 26 | BuildChatToView | `BuildChatToView` | golden169_test.go |
| 27 | BuildClientInterface | `BuildClientInterface` | golden169b_test.go |
| 28 | BuildClientInterfaceFixed | `BuildClientInterfaceFixed` | golden169b_test.go |
| 29 | BuildCountersValue | `BuildCountersValue` | golden169_test.go |
| 30 | BuildCreateBasePlayer | `BuildCreateBasePlayer` | golden169_test.go |
| 31 | BuildCreateEntity | `BuildCreateEntity` | golden169_test.go |
| 32 | BuildDakStationCorpus | `BuildDakStationCorpus` | golden169_test.go |
| 33 | BuildDakStationIncome | `BuildDakStationIncome` | golden169_test.go |
| 34 | BuildDakStationMap | `BuildDakStationMap` | golden169_test.go |
| 35 | BuildDakStationOffer | `BuildDakStationOffer` | golden169_test.go |
| 36 | BuildDakStationPrice | `BuildDakStationPrice` | golden169_test.go |
| 37 | BuildDakTaggedPropsN | `BuildDakTaggedPropsN` | golden169_test.go |
| 38 | BuildDetailedPosition | `BuildDetailedPosition` | golden169_test.go |
| 39 | BuildDispatchClient | `BuildDispatchClient` | golden169_test.go |
| 40 | BuildEmoteProperty | `BuildEmoteProperty` | golden169_test.go |
| 41 | BuildEnterAoI | `BuildEnterAoI` | golden169_test.go |
| 42 | BuildEnterAoIOnVehicle | `BuildEnterAoIOnVehicle` | golden169_test.go |
| 43 | BuildEntityClientMethod | `BuildEntityClientMethod` | golden169b_test.go |
| 44 | BuildEntityClientMethodSub | `BuildEntityClientMethodSub` | golden169b_test.go |
| 45 | BuildEntityProperty | `BuildEntityProperty` | golden169b_test.go |
| 46 | BuildExpPropUpdate | `BuildExpPropUpdate` | golden169_test.go |
| 47 | BuildFinishQuest | `BuildFinishQuest` | golden169_test.go |
| 48 | BuildForcedPosition | `BuildForcedPosition` | golden169_test.go |
| 49 | BuildIntonateStart | `BuildIntonateStart` | golden169_test.go |
| 50 | BuildItemDurUpdate | `BuildItemDurUpdate` | golden169_test.go |
| 51 | BuildLeaveAoIBatch | `BuildLeaveAoIBatch` | golden169_test.go |
| 52 | BuildLoginReply | `BuildLoginReply` | 既有（ccp/stall/gmchat/login） |
| 53 | BuildLoginStatus | `BuildLoginStatus` | golden169b_test.go |
| 54 | BuildMonsterProtectID | `BuildMonsterProtectID` | golden169_test.go |
| 55 | BuildMonsterProtectTeam | `BuildMonsterProtectTeam` | golden169_test.go |
| 56 | BuildMonsterRemoveItem | `BuildMonsterRemoveItem` | golden169_test.go |
| 57 | BuildMonsterSay | `BuildMonsterSay` | golden169_test.go |
| 58 | BuildMonsterShowItem | `BuildMonsterShowItem` | golden169_test.go |
| 59 | BuildMonsterSoulsProperty | `BuildMonsterSoulsProperty` | golden169_test.go |
| 60 | BuildMonsterSoulsValue | `BuildMonsterSoulsValue` | golden169b_test.go |
| 61 | BuildMonsterTaggedPropsFull | `BuildMonsterTaggedPropsFull` | golden169_test.go |
| 62 | BuildNpcDialog | `BuildNpcDialog` | golden169_test.go |
| 63 | BuildNpcDialog2 | `BuildNpcDialog2` | golden169_test.go |
| 64 | BuildOnMonsterKill | `BuildOnMonsterKill` | golden169_test.go |
| 65 | BuildProgressBegin | `BuildProgressBegin` | golden169_test.go |
| 66 | BuildQuestDataUpdate | `BuildQuestDataUpdate` | golden169_test.go |
| 67 | BuildQuestFlagPropUpdate | `BuildQuestFlagPropUpdate` | golden169b_test.go |
| 68 | BuildQuestNpcTaggedPropsEx | `BuildQuestNpcTaggedPropsEx` | golden169_test.go |
| 69 | BuildQuestsPropUpdate | `BuildQuestsPropUpdate` | golden169_test.go |
| 70 | BuildReliveQuest | `BuildReliveQuest` | golden169_test.go |
| 71 | BuildResInsert | `BuildResInsert` | golden169_test.go |
| 72 | BuildResInsertItemArgsKind | `BuildResInsertItemArgsKind` | golden169b_test.go |
| 73 | BuildResInsertKind | `BuildResInsertKind` | golden169b_test.go |
| 74 | BuildRoleNameProperty | `BuildRoleNameProperty` | golden169_test.go |
| 75 | BuildSecondSkillMasterTaggedProps | `BuildSecondSkillMasterTaggedProps` | golden169b_test.go |
| 76 | BuildServerTime | `BuildServerTime` | golden169_test.go |
| 77 | BuildShapeshiftProperty | `BuildShapeshiftProperty` | golden169_test.go |
| 78 | BuildShowItemArgs | `BuildShowItemArgs` | golden169_test.go |
| 79 | BuildSightAlterPos | `BuildSightAlterPos` | golden169_test.go |
| 80 | BuildSkillMasterTaggedProps | `BuildSkillMasterTaggedProps` | golden169_test.go |
| 81 | BuildSkillMemoryOwnValue | `BuildSkillMemoryOwnValue` | golden169b_test.go |
| 82 | BuildSkillResult | `BuildSkillResult` | golden169_test.go |
| 83 | BuildSkillResultHits | `BuildSkillResultHits` | golden169_test.go |
| 84 | BuildSkillsUpdate | `BuildSkillsUpdate` | golden169_test.go |
| 85 | BuildSpaceData | `BuildSpaceData` | golden169_test.go |
| 86 | BuildSpaceDataRemoveEntry | `BuildSpaceDataRemoveEntry` | golden169_test.go |
| 87 | BuildSpaceDataTod | `BuildSpaceDataTod` | golden169_test.go |
| 88 | BuildSpeedPropUpdate | `BuildSpeedPropUpdate` | golden169_test.go |
| 89 | BuildStallSemiArgs | `BuildStallSemiArgs` | golden169_test.go |
| 90 | BuildStoneBound | `BuildStoneBound` | golden169_test.go |
| 91 | BuildStoneQuery | `BuildStoneQuery` | golden169_test.go |
| 92 | BuildStoneTaggedPropsN | `BuildStoneTaggedPropsN` | golden169b_test.go |
| 93 | BuildSummonedBeastPropUpdate | `BuildSummonedBeastPropUpdate` | golden169_test.go |
| 94 | BuildSummonedBeastTaggedProps | `BuildSummonedBeastTaggedProps` | golden169b_test.go |
| 95 | BuildSystemTraderTaggedProps | `BuildSystemTraderTaggedProps` | golden169_test.go |
| 96 | BuildTaggedAvatarProps | `BuildTaggedAvatarProps` | golden169_test.go |
| 97 | BuildTargetIDProp | `BuildTargetIDProp` | golden169_test.go |
| 98 | BuildUpdateEntity | `BuildUpdateEntity` | golden169_test.go |
