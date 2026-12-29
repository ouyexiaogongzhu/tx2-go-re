# Parity Report — zword ↔ Go ↔ ORIG（Task B，map_platform_dev 3-way graph）

> 生成：`tools/parity_diff.py`（primary source = postgres `map_platform_dev` @183 map-pm-pg；addresses 由 zword `source_range` 攞）
> ORIG `tw2106serverc-v1.1` `3ea7ae67` / Go `tx2-go-re` `1077a112` / zword `tx2106serverc-zword` `9034c7f4`

## Baseline metrics

| metric | value |
|---|---|
| ORIG entities（tx2/internal＋tx2106 filter） | 16585 |
| Go entities（raw / dedup） | 11395 / 11395 |
| zword entities（raw / dedup by name+addr） | 4363 / **2875** |
| **parity metric（matched/unique zword）** | **0.8828**（2538/2875） |
| RENAMED（fuzzy） | 27 |
| STUBBED（Go impl 喺 stubs.go） | 194 |
| MISSING | 310 |
| compiler artifacts（closure/init，unmatched） | 5 |
| **HOT gaps**（missing＋call-graph reachable） | **55** |
| COLD gaps | 443 |
| call edges | 73859（zword-reachable 180、Go-reachable 1713） |

Parity metric = matched/unique zword symbols —— baseline，往後每 wave 重跑呢個 tool 計 progress。

aoci-code cross-check（183:3001 `aoci_search scope=code`）：top hot symbols（onServerIE / startBusiness / dispatchIE / onBaseAppPacketLocked / claimSessionForBaseApp / Space.neighborsLocked / dropdata.load）全部 **0 curated Entries** —— 無现成知識可 link；已記入 PROBLEMS G11 resolved 段落，往後有 Entry 先補 link。

## Per-module matrix

| module | ORIG | zword | zword(real) | Go | matched | RENAMED | STUBBED | MISSING | miss-COLD |
|---|---|---|---|---|---|---|---|---|---|
| server | 8099 | 944 | 942 | 4135 | 933 | 2 | 0 | 9 | 9 |
| unattributed | 0 | 717 | 706 | 0 | 398 | 25 | 8 | 294 | 294 |
| config | 1552 | 199 | 151 | 435 | 196 | 0 | 0 | 3 | 3 |
| protocol | 792 | 180 | 174 | 649 | 180 | 0 | 0 | 0 | 0 |
| store | 873 | 177 | 176 | 455 | 177 | 0 | 0 | 0 | 0 |
| selfcheck | 190 | 93 | 91 | 82 | 93 | 0 | 0 | 0 | 0 |
| cluster | 509 | 84 | 83 | 261 | 83 | 0 | 0 | 1 | 1 |
| remotedb | 337 | 67 | 65 | 114 | 66 | 0 | 0 | 1 | 1 |
| itemdata | 177 | 47 | 42 | 146 | 47 | 0 | 1 | 0 | 0 |
| miniclient | 140 | 37 | 36 | 69 | 37 | 0 | 0 | 0 | 0 |
| guidenpc | 128 | 33 | 32 | 84 | 33 | 0 | 30 | 0 | 0 |
| team | 149 | 33 | 33 | 76 | 33 | 0 | 33 | 0 | 0 |
| skilldata | 113 | 27 | 26 | 75 | 27 | 0 | 18 | 0 | 0 |
| questdata | 88 | 25 | 25 | 84 | 25 | 0 | 23 | 0 | 0 |
| actcode | 76 | 23 | 22 | 45 | 22 | 0 | 0 | 1 | 1 |
| aoi | 120 | 20 | 20 | 48 | 20 | 0 | 0 | 0 | 0 |
| other | 2395 | 17 | 17 | 3734 | 17 | 0 | 0 | 0 | 0 |
| worldclock | 70 | 17 | 17 | 36 | 17 | 0 | 1 | 0 | 0 |
| console | 210 | 16 | 13 | 12 | 15 | 0 | 13 | 1 | 1 |
| boatdata | 44 | 12 | 12 | 43 | 12 | 0 | 10 | 0 | 0 |
| dropdata | 46 | 12 | 12 | 41 | 12 | 0 | 1 | 0 | 0 |
| monsterdata | 45 | 12 | 11 | 53 | 12 | 0 | 7 | 0 | 0 |
| proxy | 48 | 12 | 12 | 29 | 12 | 0 | 0 | 0 | 0 |
| itemrepair | 40 | 10 | 10 | 20 | 10 | 0 | 10 | 0 | 0 |
| dakdata | 32 | 9 | 9 | 27 | 9 | 0 | 8 | 0 | 0 |
| logg | 136 | 8 | 8 | 18 | 8 | 0 | 0 | 0 | 0 |
| npcdata | 26 | 8 | 8 | 18 | 8 | 0 | 7 | 0 | 0 |
| textenc | 32 | 5 | 5 | 8 | 5 | 0 | 4 | 0 | 0 |
| cellmap | 16 | 4 | 4 | 8 | 4 | 0 | 1 | 0 | 0 |
| leveldata | 12 | 4 | 4 | 8 | 4 | 0 | 3 | 0 | 0 |
| navgrid | 17 | 4 | 3 | 86 | 4 | 0 | 1 | 0 | 0 |
| stonedata | 14 | 4 | 4 | 16 | 4 | 0 | 4 | 0 | 0 |
| looks | 11 | 3 | 2 | 17 | 3 | 0 | 2 | 0 | 0 |
| namefilter | 12 | 3 | 3 | 8 | 3 | 0 | 3 | 0 | 0 |
| randprop | 8 | 3 | 3 | 8 | 3 | 0 | 2 | 0 | 0 |
| itemtips | 10 | 2 | 2 | 15 | 2 | 0 | 2 | 0 | 0 |
| mercury | 10 | 2 | 2 | 20 | 2 | 0 | 1 | 0 | 0 |
| session | 8 | 2 | 2 | 128 | 2 | 0 | 1 | 0 | 0 |
| ccpattr | 0 | 0 | 0 | 16 | 0 | 0 | 0 | 0 | 0 |
| cmd-ccpdiff | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-smokerun | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-svclib | 0 | 0 | 0 | 44 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2actcode | 0 | 0 | 0 | 11 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2actcodeq | 0 | 0 | 0 | 9 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2chat | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2cluster | 0 | 0 | 0 | 76 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2ctl | 0 | 0 | 0 | 13 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2dbmgr | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2e2e | 0 | 0 | 0 | 38 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2game | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2gate | 0 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2gm | 0 | 0 | 0 | 20 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2map | 0 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2mini | 0 | 0 | 0 | 12 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2native | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2server | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2team | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-tx2seed | 0 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 |
| dialogdb | 0 | 0 | 0 | 17 | 0 | 0 | 0 | 0 | 0 |

## HOT gaps（real-client 熱路徑 — feed Task C/D/E）

Seeds: `onBaseApp`, `onBaseAppPacketLocked`, `onLoginPacket`, `dispatchIE`, `onServerIE`, `startBusiness`, `claimSessionForBaseApp` — forward call-graph reachability（zword 15732 edges ＋ Go 16267 edges；ORIG repo 無 edges）。

| # | symbol | module | tag | zword addr | ORIG entity |
|---|---|---|---|---|---|
| 1 | `Session.Expired` | session | STUBBED | 0x81d220 | `tx2/internal/session.(*Session).Expired` |
| 2 | `dakdata.AllNums` | dakdata | STUBBED | 0x7dde20 | `tx2/internal/dakdata.AllNums` |
| 3 | `dakdata.ByNum` | dakdata | STUBBED | 0x7ddc00 | `tx2/internal/dakdata.ByNum` |
| 4 | `dakdata.Spaces` | dakdata | STUBBED | 0x7ddb80 | `tx2/internal/dakdata.Spaces` |
| 5 | `dakdata.load` | dakdata | STUBBED | 0x7dd0e0 | `tx2/internal/itemdata.load` |
| 6 | `guidenpc.OfSpace` | guidenpc | STUBBED | 0x7e3320 | `tx2/internal/guidenpc.OfSpace` |
| 7 | `guidenpc.ShopOf` | guidenpc | STUBBED | 0x7e3a40 | `tx2/internal/guidenpc.ShopOf` |
| 8 | `guidenpc.Spaces` | guidenpc | STUBBED | 0x7e32a0 | `tx2/internal/dakdata.Spaces` |
| 9 | `looks.BirthplaceByClientSpaceNo` | looks | STUBBED | 0x7eb4a0 | `tx2/internal/looks.BirthplaceByClientSpaceNo` |
| 10 | `mercury.BuildPacket` | mercury | STUBBED | 0x7ee7c0 | `tx2/internal/mercury.BuildPacket` |
| 11 | `npcdata.BySpawnID` | npcdata | STUBBED | 0x7ee040 | `tx2/internal/npcdata.BySpawnID` |
| 12 | `npcdata.Spaces` | npcdata | STUBBED | 0x7edea0 | `tx2/internal/dakdata.Spaces` |
| 13 | `questdata.FixedSpawns` | questdata | STUBBED | 0x81c780 | `tx2/internal/questdata.FixedSpawns` |
| 14 | `stonedata.Spaces` | stonedata | STUBBED | 0x82a260 | `tx2/internal/dakdata.Spaces` |
| 15 | `team.Team.Spaces` | team | STUBBED | 0x822bc0 | `tx2/internal/dakdata.Spaces` |
| 16 | `team.Team.Spaces.func1` | team | STUBBED | 0x822e60 | `tx2/internal/dakdata.Spaces` |
| 17 | `worldclock.Describe` | worldclock | STUBBED | 0x8219a0 | `tx2/internal/worldclock.Describe` |
| 18 | `boatdata.load` | boatdata | STUBBED | 0x7dbae0 | `tx2/internal/itemdata.load` |
| 19 | `boatdata.load.func1` | boatdata | STUBBED | 0x7dc420 | `tx2/internal/itemdata.load` |
| 20 | `boatdata.load.func2` | boatdata | STUBBED | 0x7dc3c0 | `tx2/internal/itemdata.load` |
| 21 | `cellmap.Layout.Describe` | cellmap | STUBBED | 0x822420 | `tx2/internal/worldclock.Describe` |
| 22 | `dropdata.load` | dropdata | STUBBED | 0x818960 | `tx2/internal/itemdata.load` |
| 23 | `guidenpc.ByPlaceID` | guidenpc | STUBBED | 0x7e3420 | `tx2/internal/guidenpc.ByPlaceID` |
| 24 | `guidenpc.load` | guidenpc | STUBBED | 0x7e0fe0 | `tx2/internal/itemdata.load` |
| 25 | `guidenpc.load.func1` | guidenpc | STUBBED | 0x7e31a0 | `tx2/internal/itemdata.load` |
| 26 | `guidenpc.load.func2` | guidenpc | STUBBED | 0x7e3140 | `tx2/internal/itemdata.load` |
| 27 | `itemdata.load` | itemdata | STUBBED | 0x7e7c80 | `tx2/internal/itemdata.load` |
| 28 | `itemtips.ByAttrib` | itemtips | STUBBED | 0x7e63e0 | `tx2/internal/itemtips.ByAttrib` |
| 29 | `itemtips.load` | itemtips | STUBBED | 0x7e6180 | `tx2/internal/itemdata.load` |
| 30 | `monsterdata.load` | monsterdata | STUBBED | 0x7ebd80 | `tx2/internal/itemdata.load` |
| 31 | `navgrid.Load` | navgrid | STUBBED | 0x93c320 | `tx2/internal/itemdata.load` |
| 32 | `npcdata.load` | npcdata | STUBBED | 0x7ed2a0 | `tx2/internal/itemdata.load` |
| 33 | `npcdata.loadInto` | npcdata | STUBBED | 0x7ed3e0 | `tx2/internal/npcdata.loadInto` |
| 34 | `npcdata.validateEntity` | npcdata | STUBBED | 0x7edc60 | `tx2/internal/npcdata.validateEntity` |
| 35 | `questdata.BonusExp` | questdata | STUBBED | 0x81b5c0 | `tx2/internal/questdata.BonusExp` |
| 36 | `questdata.BonusItems` | questdata | STUBBED | 0x81bbc0 | `tx2/internal/questdata.BonusItems` |
| 37 | `questdata.BonusMoney` | questdata | STUBBED | 0x81b340 | `tx2/internal/questdata.BonusMoney` |
| 38 | `questdata.GainItems` | questdata | STUBBED | 0x81bb80 | `tx2/internal/questdata.GainItems` |
| 39 | `questdata.HenshinOf` | questdata | STUBBED | 0x81cac0 | `tx2/internal/questdata.HenshinOf` |
| 40 | `questdata.NeedItems` | questdata | STUBBED | 0x81bc00 | `tx2/internal/questdata.NeedItems` |
| 41 | `questdata.load` | questdata | STUBBED | 0x81ae40 | `tx2/internal/itemdata.load` |
| 42 | `skilldata.LevelOf` | skilldata | STUBBED | 0x81dea0 | `tx2/internal/skilldata.LevelOf` |
| 43 | `skilldata.load` | skilldata | STUBBED | 0x81d960 | `tx2/internal/itemdata.load` |
| 44 | `skilldata.load.func1` | skilldata | STUBBED | 0x81d800 | `tx2/internal/itemdata.load` |
| 45 | `skilldata.loadSoul` | skilldata | STUBBED | 0x81dd00 | `tx2/internal/skilldata.loadSoul` |
| 46 | `skilldata.loadSoul.func1` | skilldata | STUBBED | 0x81db80 | `tx2/internal/skilldata.loadSoul` |
| 47 | `stonedata.AllNums` | stonedata | STUBBED | 0x82a4e0 | `tx2/internal/dakdata.AllNums` |
| 48 | `stonedata.ByNum` | stonedata | STUBBED | 0x82a2e0 | `tx2/internal/dakdata.ByNum` |
| 49 | `stonedata.load` | stonedata | STUBBED | 0x829e00 | `tx2/internal/itemdata.load` |
| 50 | `Registry.Do` | team | STUBBED | 0x4fe020 | `tx2/internal/team.(*Registry).Do` |
| 51 | `Rename` | team | STUBBED | 0x505cc0 | `internal/syscall/windows.Rename` |
| 52 | `textenc.DecodeGBK` | textenc | STUBBED | 0x7663c0 | `tx2/internal/textenc.DecodeGBK` |
| 53 | `textenc.decodeWith` | textenc | STUBBED | 0x766520 | `tx2/internal/textenc.decodeWith` |
| 54 | `textenc.encodeBestEffort` | textenc | STUBBED | 0x7668a0 | `tx2/internal/textenc.encodeBestEffort` |
| 55 | `Registry.Rename` | unattributed | STUBBED | 0x505cc0 | `internal/syscall/windows.Rename` |

## COLD gaps（selfcheck/tooling/remotedb 冷路 — deprioritize）

- **unattributed**（301）: `Registry.RejectAsk`, `Registry.Report`, `Registry.Retreat`, `Registry.RosterOf`, `Registry.SetAssign`, `Registry.unbindLocked`, `attackRoll`, `dakBidBook.dropBidLocked`, `dakBidBook.dropEscrowLocked`, `dakBidBook.incomeCellsForIntervalLocked`, `dakBidBook.persistEscrowLocked`, `dakBidBook.takeCorpusLocked`, `dakBidBook.takeIncomeLocked`, `dakBidBook.takeSpecIncomeLocked`, `main.(*Sup).breakerOpen`, `main.(*Sup).decideDown`, `main.(*Sup).emitStat`, `main.(*Sup).kill`, `main.(*Sup).noteRegFlip`, `main.(*Sup).probeCollect`, `main.(*Sup).reap`, `main.(*adminAPI).audit`, `main.(*adminAPI).handleChar`, `main.(*adminAPI).handleChar-fm`, `main.(*adminAPI).handleChars`, `main.(*adminAPI).handleChars-fm`, `main.(*adminAPI).handleGive`, `main.(*adminAPI).handleGive-fm`, `main.(*adminAPI).passPassword`, `main.(*adminAPI).passWithPassword`, `main.(*adminAPI).passWrite`, `main.(*app).birthScene`, `main.(*app).blit`, `main.(*app).button`, `main.(*app).buttonDim`, `main.(*app).capture`, `main.(*app).charSlot`, `main.(*app).charSlotEmpty`, `main.(*app).createBirthPicks`, `main.(*app).createEdits`, `main.(*app).createEdits.func1`, `main.(*app).createHeader`, `main.(*app).createNameBox`, `main.(*app).createSexPicks`, `main.(*app).createWindow`, `main.(*app).doCreate`, `main.(*app).doLogin`, `main.(*app).doLogin.func1`, `main.(*app).drainEvents`, `main.(*app).drawCharList` ＋251
- **team**（29）: `ApplyCount`, `Registry.AppliesOf`, `Registry.CancelApply`, `Registry.Disband`, `Registry.Forget`, `Registry.Invite`, `Registry.Kick`, `Registry.PickApply`, `Registry.Profile`, `Registry.checkJoinable`, `Registry.effectLocked`, `Registry.keyOfLocked`, `Registry.leaveMemberLocked`, `Registry.migrateLocked`, `Registry.moveApplyLocked`, `Registry.newTeamLocked`, `Registry.refOfLocked`, `Registry.refreshMemberLocked`, `RejectAsk`, `Report`, `Retreat`, `RosterOf`, `SetAssign`, `putProfLocked`, `team.SnapshotOf`, `team.Team.hasKey`, `team.dedupSpaces`, `team.dedupSpaces.func1`, `unbindLocked`
- **guidenpc**（23）: `guidenpc.ApplyOverride`, `guidenpc.ClearOverride`, `guidenpc.DirOf`, `guidenpc.DirOf.func1`, `guidenpc.EntityTypeOfFunction`, `guidenpc.FamilyCapsOf`, `guidenpc.InertOverrides`, `guidenpc.InertOverrides.func1`, `guidenpc.LoadOverrides`, `guidenpc.LoadOverrides.func1`, `guidenpc.ModelCandidates`, `guidenpc.ModelCandidates.func1`, `guidenpc.ModelOfShot`, `guidenpc.ModelOfTypeNo`, `guidenpc.OverrideOf`, `guidenpc.OverrideOf.func1`, `guidenpc.Overrides`, `guidenpc.Overrides.func1`, `guidenpc.Rows`, `guidenpc.TeleporterOf`, `guidenpc.applyOverrideTo`, `guidenpc.loadShops`, `guidenpc.ovSaveLocked`
- **questdata**（15）: `questdata.AllIDs`, `questdata.HenshinAll`, `questdata.HenshinFromList`, `questdata.HenshinQuestName`, `questdata.HenshinTimeLimitOf`, `questdata.NeedMonsters`, `questdata.RewardPairs`, `questdata.SpawnMonsters`, `questdata.loadBonus`, `questdata.loadBonusExp`, `questdata.loadFixed`, `questdata.loadHenshin`, `questdata.loadItems`, `questdata.loadSpawn`, `questdata.questItems`
- **console**（13）: `Registry.Exit`, `console.Enable`, `console.Enable.func1`, `console.Enable.func2`, `console.Exit`, `console.PrintDisclaimer`, `console.PrintDisclaimer.func1`, `console.StartDisclaimer`, `console.StartDisclaimer.func1`, `console.StartDisclaimer.func1.1.1`, `console.disclaimerEnabled`, `console.disclaimerInterval`, `console.stdoutIsTerminal`
- **skilldata**（13）: `skilldata.FormStateIDs`, `skilldata.FormStateOf`, `skilldata.IsFormState`, `skilldata.MagicFieldFidOf`, `skilldata.MagicIDOf`, `skilldata.loadFormSet`, `skilldata.loadFormSet.func1`, `skilldata.loadMutex`, `skilldata.loadMutex.func1`, `skilldata.loadPetBeast`, `skilldata.loadPetBeast.func1`, `skilldata.loadStates`, `skilldata.loadStates.func1`
- **itemrepair**（10）: `CalcRpr`, `itemrepair.ApplySimple`, `itemrepair.CanRepair`, `itemrepair.CanResume`, `itemrepair.EndureLabel`, `itemrepair.EndurePercent`, `itemrepair.Fix`, `itemrepair.MaxOf`, `itemrepair.RepairCostGems`, `itemrepair.gemFactor`
- **server**（9）: `dropBidLocked`, `dropEscrowLocked`, `incomeCellsForIntervalLocked`, `persistEscrowLocked`, `server.terrainResDir`, `server.terrainResDir.func1`, `takeCorpusLocked`, `takeIncomeLocked`, `takeSpecIncomeLocked`
- **boatdata**（7）: `boatdata.AllCities`, `boatdata.ByCity`, `boatdata.FrontOf`, `boatdata.Npcs`, `boatdata.NumSpaces`, `boatdata.Reachable`, `boatdata.Traffic`
- **monsterdata**（6）: `Monster.EffStar`, `monsterdata.ProtoSkills`, `monsterdata.loadDocSkills`, `monsterdata.loadDocSkills.func1`, `monsterdata.loadProtoSkills`, `monsterdata.loadProtoSkills.func1`
- **dakdata**（4）: `dakdata.EdgeSrcs`, `dakdata.OwnTattleStats`, `dakdata.PathsDst`, `dakdata.PathsFor`
- **leveldata**（3）: `leveldata.ApplyExp`, `leveldata.Threshold`, `leveldata.ToLocal`
- **namefilter**（3）: `namefilter.Check`, `namefilter.loadExtra`, `namefilter.loadExtra.func1`
- **npcdata**（2）: `npcdata.BaseTotal`, `npcdata.HellTotal`
- **randprop**（2）: `randprop.CountForStar`, `randprop.ValueForLevel`
- **cluster**（1）: `Registry.register`
- **looks**（1）: `looks.PhysiqueFromCreate`
- **textenc**（1）: `textenc.CanEncodeGBK`

## Compiler artifacts（closure/init，不計 gap）

config: 3, actcode: 1, remotedb: 1

## RENAMED（fuzzy match — 要 verify）

- `main.(*Sup).decideUp`（unattributed）→ Go `tx2/cmd/tw2cluster.(*Sup).decide`
- `main.(*Sup).probeTick`（unattributed）→ Go `tx2/cmd/tw2cluster.probeTCP`
- `main.(*app).createDIB`（unattributed）→ Go `CreateID`
- `main.(*app).render`（unattributed）→ Go `reader`
- `main.(*game).handle`（unattributed）→ Go `Handoff`
- `main.(*game).onSpawn`（unattributed）→ Go `tx2/internal/miniclient.(*Session).onSpawnIE`
- `main.(*gmServer).postOne`（unattributed）→ Go `posStr`
- `main.(*poemPen).column`（unattributed）→ Go `tx2/internal/remotedb.(*tRows).Columns`
- `main.(*queryServer).handle`（unattributed）→ Go `Handoff`
- `main.(*queryServer).handle-fm`（unattributed）→ Go `Handoff`
- `main.(*scrollBG).loadAsset`（unattributed）→ Go `tx2/cmd/svclib.LoadMaps`
- `main.actCodeOn`（unattributed）→ Go `ActCodeRow`
- `main.clearPID`（unattributed）→ Go `Cleared`
- `main.cmdStart`（unattributed）→ Go `tx2/cmd/tw2cluster.cmdStatus`
- `main.getText`（unattributed）→ Go `tx2/cmd/tw2gm.(*gmServer).getOne`
- `main.handleFwd`（unattributed）→ Go `tx2/cmd/tw2gm.(*gmServer).handleUI`
- `main.inkTrim`（unattributed）→ Go `tx2/cmd/tw2actcode.intPtr`
- `main.openDB`（unattributed）→ Go `pending`
- `main.parseINI`（unattributed）→ Go `tx2/internal/logg.parseInt`
- `main.serveWS`（unattributed）→ Go `tx2/cmd/svclib.ServeTCP`
- `main.serveWS.func1`（unattributed）→ Go `tx2/cmd/svclib.ServeTCP`
- `main.serveWS.func2`（unattributed）→ Go `tx2/cmd/svclib.ServeTCP`
- `main.serveWS.func3`（unattributed）→ Go `tx2/cmd/svclib.ServeTCP`
- `main.spTime`（unattributed）→ Go `tx2/cmd/tw2cluster.(*svcState).uptime`
- `main.statusRecorder.Header`（unattributed）→ Go `Leader`
- `server.terrainNearest`（server）→ Go `terrainNearestAt`
- `server.terrainNearest.func1`（server）→ Go `terrainNearestAt`

## Method

- Name normalize：strip `tx2/internal/<pkg>.`、receiver `(*T).`、`-fm`、尾部 `.funcN`；match key = lowercase alnum（last segment ＋ full joined path 雙key）。
- zword dedup：raw 3707 → unique（norm-name＋addr）；`Session.X` 同 `X` 係 duplicate entries。
- STUBBED = Go impl 喺 `stubs.go`；RENAMED = fuzzy（≤2 edit / prefix，len≥6）。
- HOT = zword/Go entity 由 client-entry seeds forward-reachable（call edges）。
- ARTIFACT = `glob..funcN`/`init.N`/`X.funcN.M` compiler-generated，唔計 gap。
- Addresses：zword `source_range`（`zword:0x…`）；ORIG entity ids 喺 parity.json 畀 graph join。
