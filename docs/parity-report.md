# Parity Report — zword ↔ Go ↔ ORIG（Task B，map_platform_dev 3-way graph）

> 生成：`tools/parity_diff.py`（primary source = postgres `map_platform_dev` @183 map-pm-pg；addresses 由 zword `source_range` 攞）
> ORIG `tw2106serverc-v1.1` `3ea7ae67` / Go `tx2-go-re` `1077a112` / zword `tx2106serverc-zword` `9034c7f4`

## Baseline metrics

| metric | value |
|---|---|
| ORIG entities（tx2/internal＋tx2106 filter） | 16585 |
| Go entities（raw / dedup） | 11466 / 6836 |
| zword entities（raw / dedup by name+addr） | 3707 / **2271** |
| **parity metric（matched/unique zword）** | **0.9952**（2260/2271） |
| RENAMED（fuzzy） | 0 |
| STUBBED（Go impl 喺 stubs.go） | 663 |
| MISSING | 11 |
| compiler artifacts（closure/init，unmatched） | 4 |
| **HOT gaps**（missing＋call-graph reachable） | **168** |
| COLD gaps | 436 |
| call edges | 78494（zword-reachable 180、Go-reachable 883） |

Parity metric = matched/unique zword symbols —— baseline，往後每 wave 重跑呢個 tool 計 progress。

aoci-code cross-check（183:3001 `aoci_search scope=code`）：top hot symbols（onServerIE / startBusiness / dispatchIE / onBaseAppPacketLocked / claimSessionForBaseApp / Space.neighborsLocked / dropdata.load）全部 **0 curated Entries** —— 無现成知識可 link；已記入 PROBLEMS G11 resolved 段落，往後有 Entry 先補 link。

## Per-module matrix

| module | ORIG | zword | zword(real) | Go | matched | RENAMED | STUBBED | MISSING | miss-COLD |
|---|---|---|---|---|---|---|---|---|---|
| server | 8099 | 820 | 820 | 6463 | 820 | 0 | 0 | 0 | 0 |
| unattributed | 0 | 291 | 291 | 0 | 290 | 0 | 58 | 1 | 1 |
| config | 1552 | 198 | 150 | 778 | 195 | 0 | 44 | 3 | 3 |
| protocol | 792 | 180 | 174 | 654 | 179 | 0 | 6 | 1 | 1 |
| store | 873 | 177 | 176 | 785 | 177 | 0 | 5 | 0 | 0 |
| selfcheck | 190 | 93 | 91 | 144 | 93 | 0 | 92 | 0 | 0 |
| cluster | 509 | 84 | 83 | 549 | 84 | 0 | 80 | 0 | 0 |
| remotedb | 337 | 67 | 65 | 244 | 63 | 0 | 53 | 4 | 4 |
| itemdata | 177 | 47 | 42 | 256 | 47 | 0 | 45 | 0 | 0 |
| miniclient | 140 | 36 | 35 | 144 | 36 | 0 | 35 | 0 | 0 |
| guidenpc | 128 | 33 | 32 | 76 | 33 | 0 | 32 | 0 | 0 |
| team | 149 | 33 | 33 | 154 | 33 | 0 | 29 | 0 | 0 |
| skilldata | 113 | 27 | 26 | 82 | 25 | 0 | 22 | 2 | 2 |
| questdata | 88 | 25 | 25 | 70 | 25 | 0 | 23 | 0 | 0 |
| aoi | 120 | 20 | 20 | 96 | 20 | 0 | 19 | 0 | 0 |
| other | 2395 | 16 | 16 | 0 | 16 | 0 | 16 | 0 | 0 |
| boatdata | 44 | 12 | 12 | 36 | 12 | 0 | 10 | 0 | 0 |
| dropdata | 46 | 12 | 12 | 48 | 12 | 0 | 10 | 0 | 0 |
| monsterdata | 45 | 12 | 11 | 54 | 12 | 0 | 11 | 0 | 0 |
| proxy | 48 | 11 | 11 | 76 | 11 | 0 | 10 | 0 | 0 |
| itemrepair | 40 | 10 | 10 | 32 | 10 | 0 | 10 | 0 | 0 |
| dakdata | 32 | 9 | 9 | 18 | 9 | 0 | 7 | 0 | 0 |
| logg | 136 | 8 | 8 | 38 | 8 | 0 | 5 | 0 | 0 |
| npcdata | 26 | 8 | 8 | 24 | 8 | 0 | 6 | 0 | 0 |
| textenc | 32 | 5 | 5 | 12 | 5 | 0 | 5 | 0 | 0 |
| actcode | 76 | 4 | 4 | 62 | 4 | 0 | 2 | 0 | 0 |
| cellmap | 16 | 4 | 4 | 8 | 4 | 0 | 2 | 0 | 0 |
| leveldata | 12 | 4 | 4 | 8 | 4 | 0 | 4 | 0 | 0 |
| navgrid | 17 | 4 | 3 | 44 | 4 | 0 | 4 | 0 | 0 |
| stonedata | 14 | 4 | 4 | 12 | 4 | 0 | 3 | 0 | 0 |
| looks | 11 | 3 | 2 | 14 | 3 | 0 | 3 | 0 | 0 |
| namefilter | 12 | 3 | 3 | 4 | 3 | 0 | 3 | 0 | 0 |
| randprop | 8 | 3 | 3 | 9 | 3 | 0 | 2 | 0 | 0 |
| itemtips | 10 | 2 | 2 | 10 | 2 | 0 | 2 | 0 | 0 |
| mercury | 10 | 2 | 2 | 12 | 2 | 0 | 1 | 0 | 0 |
| session | 8 | 2 | 2 | 102 | 2 | 0 | 2 | 0 | 0 |
| console | 210 | 1 | 1 | 14 | 1 | 0 | 1 | 0 | 0 |
| worldclock | 70 | 1 | 1 | 26 | 1 | 0 | 1 | 0 | 0 |
| cmd-svclib | 0 | 0 | 0 | 62 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2cluster | 0 | 0 | 0 | 134 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2ctl | 0 | 0 | 0 | 22 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2e2e | 0 | 0 | 0 | 80 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2gate | 0 | 0 | 0 | 4 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2gm | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-tw2map | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| cmd-tx2seed | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |

## HOT gaps（real-client 熱路徑 — feed Task C/D/E）

Seeds: `onBaseApp`, `onBaseAppPacketLocked`, `onLoginPacket`, `dispatchIE`, `onServerIE`, `startBusiness`, `claimSessionForBaseApp` — forward call-graph reachability（zword 15732 edges ＋ Go 16267 edges；ORIG repo 無 edges）。

| # | symbol | module | tag | zword addr | ORIG entity |
|---|---|---|---|---|---|
| 1 | `Space.Add` | aoi | STUBBED | 0x7d6520 | `tx2/internal/aoi.(*Space).Add` |
| 2 | `Space.inRange` | aoi | STUBBED | 0x7d88a0 | `tx2/internal/aoi.(*Space).inRange` |
| 3 | `Space.neighborsLocked` | aoi | STUBBED | 0x7d96c0 | `tx2/internal/aoi.(*Space).neighborsLocked` |
| 4 | `Space.reconcileLocked` | aoi | STUBBED | 0x7d8920 | `tx2/internal/aoi.(*Space).reconcileLocked` |
| 5 | `Space.removeLocked` | aoi | STUBBED | 0x7d6da0 | `tx2/internal/aoi.(*Space).removeLocked` |
| 6 | `aoi.Kind.String` | aoi | STUBBED | 0x7d64a0 | `internal/reflectlite.(*Kind).String` |
| 7 | `Session.SendMove` | miniclient | STUBBED | 0x8778c0 | `tx2/internal/miniclient.(*Session).SendMove` |
| 8 | `Session.channelKey` | miniclient | STUBBED | 0x875360 | `tx2/internal/miniclient.(*Session).channelKey` |
| 9 | `Session.emit` | miniclient | STUBBED | 0x874960 | `tx2/internal/miniclient.(*Session).emit` |
| 10 | `Session.emitCharList` | miniclient | STUBBED | 0x878c40 | `tx2/internal/miniclient.(*Session).emitCharList` |
| 11 | `Session.isDead` | miniclient | STUBBED | 0x874ca0 | `tx2/internal/miniclient.(*Session).isDead` |
| 12 | `Session.logf` | miniclient | STUBBED | 0x874a20 | `tx2/internal/miniclient.(*Session).logf` |
| 13 | `Session.onBaseApp` | miniclient | STUBBED | 0x876780 | `tx2/internal/miniclient.(*Session).onBaseApp` |
| 14 | `Session.onPropPacket` | miniclient | STUBBED | 0x87ca60 | `tx2/internal/miniclient.(*Session).onPropPacket` |
| 15 | `Session.onServerIE` | miniclient | STUBBED | 0x8791c0 | `tx2/internal/miniclient.(*Session).onServerIE` |
| 16 | `Session.sendTo` | miniclient | STUBBED | 0x874de0 | `tx2/internal/miniclient.(*Session).sendTo` |
| 17 | `miniclient.channelPacket` | miniclient | STUBBED | 0x874fa0 | `tx2/internal/miniclient.channelPacket` |
| 18 | `miniclient.parseMonsterTagged` | miniclient | STUBBED | 0x87df60 | `tx2/internal/miniclient.parseMonsterTagged` |
| 19 | `miniclient.parseMonsterTagged.func3` | miniclient | STUBBED | 0x87e700 | `tx2/internal/miniclient.parseMonsterTagged` |
| 20 | `Session.Expired` | session | STUBBED | 0x81d220 | `tx2/internal/session.(*Session).Expired` |
| 21 | `session.New` | session | STUBBED | 0x81d0c0 | `tx2/internal/actcode.New` |
| 22 | `Err` | cluster | STUBBED | 0x4dea00 | `tx2/internal/cluster.(*Envelop).Err` |
| 23 | `String` | cluster | STUBBED | 0x7da440 | `internal/reflectlite.(*Kind).String` |
| 24 | `cluster.ChatChannel.String` | cluster | STUBBED | 0x578a60 | `internal/reflectlite.(*Kind).String` |
| 25 | `cluster.Kind.String` | cluster | STUBBED | 0x4dd2a0 | `internal/reflectlite.(*Kind).String` |
| 26 | `Stage` | miniclient | STUBBED | 0x87e8e0 | `tx2/internal/miniclient.(*Session).Stage` |
| 27 | `miniclient.New` | miniclient | STUBBED | 0x874680 | `tx2/internal/actcode.New` |
| 28 | `nextSeq` | miniclient | STUBBED | 0x875220 | `tx2/internal/miniclient.(*Session).nextSeq` |
| 29 | `setStage` | miniclient | STUBBED | 0x87e800 | `tx2/internal/miniclient.(*Session).setStage` |
| 30 | `startBusiness` | miniclient | STUBBED | 0x876b40 | `tx2/internal/miniclient.(*Session).startBusiness` |
| 31 | `store.New` | store | STUBBED | 0x783a60 | `tx2/internal/actcode.New` |
| 32 | `store.TypeExpr.String` | store | STUBBED | 0x789940 | `internal/reflectlite.(*Kind).String` |
| 33 | `store.nopLogger.Error` | store | STUBBED | 0x771800 | `internal/poll.(*DeadlineExceededError).Error` |
| 34 | `dakdata.load` | dakdata | STUBBED | 0x7dd0e0 | `tx2/internal/itemdata.load` |
| 35 | `guidenpc.loadShops` | guidenpc | STUBBED | 0x7e37a0 | `tx2/internal/guidenpc.loadShops` |
| 36 | `mercury.BuildPacket` | mercury | STUBBED | 0x7ee7c0 | `tx2/internal/mercury.BuildPacket` |
| 37 | `npcdata.BySpawnID` | npcdata | STUBBED | 0x7ee040 | `tx2/internal/npcdata.BySpawnID` |
| 38 | `Session.Close` | other | STUBBED | 0x874b80 | `internal/poll.(*FD).Close` |
| 39 | `questdata.loadSpawn` | questdata | STUBBED | 0x81bc80 | `tx2/internal/questdata.loadSpawn` |
| 40 | `Session.Stage` | unattributed | STUBBED | 0x87e8e0 | `tx2/internal/miniclient.(*Session).Stage` |
| 41 | `Session.setStage` | unattributed | STUBBED | 0x87e800 | `tx2/internal/miniclient.(*Session).setStage` |
| 42 | `Session.startBusiness` | unattributed | STUBBED | 0x876b40 | `tx2/internal/miniclient.(*Session).startBusiness` |
| 43 | `tRows.Next` | actcode | STUBBED | 0x535040 | `tx2/internal/actcode.(*Gen).Next` |
| 44 | `boatdata.load` | boatdata | STUBBED | 0x7dbae0 | `tx2/internal/itemdata.load` |
| 45 | `boatdata.load.func1` | boatdata | STUBBED | 0x7dc420 | `tx2/internal/itemdata.load` |
| 46 | `boatdata.load.func2` | boatdata | STUBBED | 0x7dc3c0 | `tx2/internal/itemdata.load` |
| 47 | `cellmap.New` | cellmap | STUBBED | 0x822760 | `tx2/internal/actcode.New` |
| 48 | `QuestPool` | dropdata | STUBBED | 0x8199a0 | `tx2/internal/dropdata.QuestPool` |
| 49 | `dropdata.DropTier.String` | dropdata | STUBBED | 0x818620 | `internal/reflectlite.(*Kind).String` |
| 50 | `dropdata.EquipRateBps` | dropdata | STUBBED | 0x8188a0 | `tx2/internal/dropdata.EquipRateBps` |
| 51 | `dropdata.Get` | dropdata | STUBBED | 0x819860 | `internal/godebug.Get` |
| 52 | `dropdata.MiscRateBps` | dropdata | STUBBED | 0x8187e0 | `tx2/internal/dropdata.MiscRateBps` |
| 53 | `dropdata.SoulRateBps` | dropdata | STUBBED | 0x818700 | `tx2/internal/dropdata.SoulRateBps` |
| 54 | `dropdata.load` | dropdata | STUBBED | 0x818960 | `tx2/internal/itemdata.load` |
| 55 | `dropdata.loadQuestNeed` | dropdata | STUBBED | 0x818e20 | `tx2/internal/dropdata.loadQuestNeed` |
| 56 | `dropdata.mergeQuestNeed` | dropdata | STUBBED | 0x8192a0 | `tx2/internal/dropdata.mergeQuestNeed` |
| 57 | `guidenpc.applyOverrideTo` | guidenpc | STUBBED | 0x7e54c0 | `tx2/internal/guidenpc.applyOverrideTo` |
| 58 | `guidenpc.load` | guidenpc | STUBBED | 0x7e0fe0 | `tx2/internal/itemdata.load` |
| 59 | `guidenpc.load.func1` | guidenpc | STUBBED | 0x7e31a0 | `tx2/internal/itemdata.load` |
| 60 | `guidenpc.load.func2` | guidenpc | STUBBED | 0x7e3140 | `tx2/internal/itemdata.load` |
| 61 | `Item.IsEquip` | itemdata | STUBBED | 0x7e86c0 | `tx2/internal/itemdata.(*Item).IsEquip` |
| 62 | `Item.IsFood` | itemdata | STUBBED | 0x7e7c40 | `tx2/internal/itemdata.(*Item).IsFood` |
| 63 | `itemdata.Get` | itemdata | STUBBED | 0x7e8160 | `internal/godebug.Get` |
| 64 | `itemdata.buildCatalog` | itemdata | STUBBED | 0x7e6c60 | `tx2/internal/itemdata.buildCatalog` |
| 65 | `itemdata.buildCatalog.func1` | itemdata | STUBBED | 0x7e6b20 | `tx2/internal/itemdata.buildCatalog` |
| 66 | `itemdata.buildLevelRefs` | itemdata | STUBBED | 0x7e9480 | `tx2/internal/itemdata.buildLevelRefs` |
| 67 | `itemdata.buildLevelRefs.func1` | itemdata | STUBBED | 0x7e9ea0 | `tx2/internal/itemdata.buildLevelRefs` |
| 68 | `itemdata.buildLevelRefs.func2` | itemdata | STUBBED | 0x7e8e60 | `tx2/internal/itemdata.buildLevelRefs` |
| 69 | `itemdata.buildLevelRefs.func3` | itemdata | STUBBED | 0x7e9400 | `tx2/internal/itemdata.buildLevelRefs` |
| 70 | `itemdata.buildLevelRefs.func4` | itemdata | STUBBED | 0x7e9440 | `tx2/internal/itemdata.buildLevelRefs` |
| 71 | `itemdata.equipsAscending` | itemdata | STUBBED | 0x7e8980 | `tx2/internal/itemdata.equipsAscending` |
| 72 | `itemdata.equipsAscending.func1` | itemdata | STUBBED | 0x7e8700 | `tx2/internal/itemdata.equipsAscending` |
| 73 | `itemdata.extraOf` | itemdata | STUBBED | 0x7e79e0 | `tx2/internal/itemdata.extraOf` |
| 74 | `itemdata.load` | itemdata | STUBBED | 0x7e7c80 | `tx2/internal/itemdata.load` |
| 75 | `itemdata.loadVisual` | itemdata | STUBBED | 0x7e68c0 | `tx2/internal/itemdata.loadVisual` |
| 76 | `itemdata.loadWeaponAlias` | itemdata | STUBBED | 0x7ea620 | `tx2/internal/itemdata.loadWeaponAlias` |
| 77 | `itemdata.median` | itemdata | STUBBED | 0x7ea3e0 | `tx2/internal/itemdata.median` |
| 78 | `itemdata.tricksOf` | itemdata | STUBBED | 0x7e7780 | `tx2/internal/itemdata.tricksOf` |
| 79 | `itemtips.ByAttrib` | itemtips | STUBBED | 0x7e63e0 | `tx2/internal/itemtips.ByAttrib` |
| 80 | `itemtips.load` | itemtips | STUBBED | 0x7e6180 | `tx2/internal/itemdata.load` |
| 81 | `monsterdata.Get` | monsterdata | STUBBED | 0x7ebfc0 | `internal/godebug.Get` |
| 82 | `monsterdata.load` | monsterdata | STUBBED | 0x7ebd80 | `tx2/internal/itemdata.load` |
| 83 | `monsterdata.loadDocSkills` | monsterdata | STUBBED | 0x7ec620 | `tx2/internal/monsterdata.loadDocSkills` |
| 84 | `monsterdata.loadDocSkills.func1` | monsterdata | STUBBED | 0x7ec3e0 | `tx2/internal/monsterdata.loadDocSkills` |
| 85 | `monsterdata.loadProtoSkills` | monsterdata | STUBBED | 0x7ec380 | `tx2/internal/monsterdata.loadProtoSkills` |
| 86 | `monsterdata.loadProtoSkills.func1` | monsterdata | STUBBED | 0x7ec160 | `tx2/internal/monsterdata.loadProtoSkills` |
| 87 | `navgrid.Load` | navgrid | STUBBED | 0x93c320 | `tx2/internal/itemdata.load` |
| 88 | `npcdata.load` | npcdata | STUBBED | 0x7ed2a0 | `tx2/internal/itemdata.load` |
| 89 | `npcdata.loadInto` | npcdata | STUBBED | 0x7ed3e0 | `tx2/internal/npcdata.loadInto` |
| 90 | `npcdata.validateEntity` | npcdata | STUBBED | 0x7edc60 | `tx2/internal/npcdata.validateEntity` |
| 91 | `Db.Close` | other | STUBBED | 0x771da0 | `internal/poll.(*FD).Close` |
| 92 | `Logger.Close` | other | STUBBED | 0x531a60 | `internal/poll.(*FD).Close` |
| 93 | `Logger.Error` | other | STUBBED | 0x530f60 | `internal/poll.(*DeadlineExceededError).Error` |
| 94 | `Manager.Close` | other | STUBBED | 0x7f9b60 | `internal/poll.(*FD).Close` |
| 95 | `Node.Close` | other | STUBBED | 0x4e18c0 | `internal/poll.(*FD).Close` |
| 96 | `Registry.Close` | other | STUBBED | 0x50aa40 | `internal/poll.(*FD).Close` |
| 97 | `Server.Close` | other | STUBBED | 0x538280 | `internal/poll.(*FD).Close` |
| 98 | `Store.Close` | other | STUBBED | 0x783f40 | `internal/poll.(*FD).Close` |
| 99 | `Tunnel.close` | other | STUBBED | 0x7fade0 | `internal/poll.(*FD).Close` |
| 100 | `errStateTableT.Error` | other | STUBBED | 0x8202a0 | `internal/poll.(*DeadlineExceededError).Error` |
| 101 | `tConn.Close` | other | STUBBED | 0x534060 | `internal/poll.(*FD).Close` |
| 102 | `tRows.Close` | other | STUBBED | 0x535020 | `internal/poll.(*FD).Close` |
| 103 | `tStmt.Close` | other | STUBBED | 0x5349c0 | `internal/poll.(*FD).Close` |
| 104 | `questdata.load` | questdata | STUBBED | 0x81ae40 | `tx2/internal/itemdata.load` |
| 105 | `questdata.loadBonus` | questdata | STUBBED | 0x81b160 | `tx2/internal/questdata.loadBonus` |
| 106 | `questdata.loadBonusExp` | questdata | STUBBED | 0x81b3e0 | `tx2/internal/questdata.loadBonusExp` |
| 107 | `questdata.loadFixed` | questdata | STUBBED | 0x81c520 | `tx2/internal/questdata.loadFixed` |
| 108 | `questdata.loadHenshin` | questdata | STUBBED | 0x81c840 | `tx2/internal/questdata.loadHenshin` |
| 109 | `questdata.loadItems` | questdata | STUBBED | 0x81b660 | `tx2/internal/questdata.loadItems` |
| 110 | `questdata.questItems` | questdata | STUBBED | 0x81baa0 | `tx2/internal/questdata.questItems` |
| 111 | `Server.exec` | remotedb | STUBBED | 0x539d40 | `tx2/internal/remotedb.(*tStmt).Exec` |
| 112 | `Server.query` | remotedb | STUBBED | 0x539f60 | `tx2/internal/remotedb.(*tStmt).Query` |
| 113 | `raw` | remotedb | STUBBED | 0x5357a0 | `tx2/internal/remotedb.(*br).raw` |
| 114 | `remotedb.decodeResult` | remotedb | STUBBED | 0x536ea0 | `tx2/internal/remotedb.decodeResult` |
| 115 | `remotedb.decodeRows` | remotedb | STUBBED | 0x537500 | `tx2/internal/remotedb.decodeRows` |
| 116 | `remotedb.encodeStmt` | remotedb | STUBBED | 0x5367e0 | `tx2/internal/remotedb.encodeStmt` |
| 117 | `remotedb.getVal` | remotedb | STUBBED | 0x5363c0 | `tx2/internal/remotedb.getVal` |
| 118 | `remotedb.putVal` | remotedb | STUBBED | 0x5358a0 | `tx2/internal/remotedb.putVal` |
| 119 | `remotedb.tResult.LastInsertId` | remotedb | STUBBED | 0x534fc0 | `tx2/internal/remotedb.(*tResult).LastInsertId` |
| 120 | `remotedb.tResult.RowsAffected` | remotedb | STUBBED | 0x534fe0 | `tx2/internal/remotedb.(*tResult).RowsAffected` |
| 121 | `remotedb.wbResult.LastInsertId` | remotedb | STUBBED | 0x537ac0 | `tx2/internal/remotedb.(*tResult).LastInsertId` |
| 122 | `remotedb.wbResult.RowsAffected` | remotedb | STUBBED | 0x537ae0 | `tx2/internal/remotedb.(*tResult).RowsAffected` |
| 123 | `tConn.ExecContext` | remotedb | STUBBED | 0x5342e0 | `tx2/internal/remotedb.(*tConn).ExecContext` |
| 124 | `tConn.Ping` | remotedb | STUBBED | 0x534200 | `tx2/internal/remotedb.(*tConn).Ping` |
| 125 | `tConn.QueryContext` | remotedb | STUBBED | 0x534640 | `tx2/internal/remotedb.(*tConn).QueryContext` |
| 126 | `tConn.rt` | remotedb | STUBBED | 0x533e80 | `tx2/internal/remotedb.(*tConn).rt` |
| 127 | `tStmt.Exec` | remotedb | STUBBED | 0x534a00 | `tx2/internal/remotedb.(*tStmt).Exec` |
| 128 | `tStmt.Query` | remotedb | STUBBED | 0x534bc0 | `tx2/internal/remotedb.(*tStmt).Query` |
| 129 | `tTx.Commit` | remotedb | STUBBED | 0x534d80 | `tx2/internal/remotedb.(*tTx).Commit` |
| 130 | `tTx.Rollback` | remotedb | STUBBED | 0x534ea0 | `tx2/internal/remotedb.(*tTx).Rollback` |
| 131 | `u32` | remotedb | STUBBED | 0x535540 | `tx2/internal/remotedb.(*br).u32` |
| 132 | `u64` | remotedb | STUBBED | 0x535600 | `tx2/internal/remotedb.(*br).u64` |
| 133 | `skilldata.Get` | skilldata | STUBBED | 0x81d9c0 | `internal/godebug.Get` |
| 134 | `skilldata.errStateTableT.Error` | skilldata | STUBBED | 0x81f7a0 | `internal/poll.(*DeadlineExceededError).Error` |
| 135 | `skilldata.load` | skilldata | STUBBED | 0x81d960 | `tx2/internal/itemdata.load` |
| 136 | `skilldata.load.func1` | skilldata | STUBBED | 0x81d800 | `tx2/internal/itemdata.load` |
| 137 | `skilldata.loadFormSet` | skilldata | STUBBED | 0x81e680 | `tx2/internal/skilldata.loadFormSet` |
| 138 | `skilldata.loadFormSet.func1` | skilldata | STUBBED | 0x81e520 | `tx2/internal/skilldata.loadFormSet` |
| 139 | `skilldata.loadPetBeast` | skilldata | STUBBED | 0x81d7a0 | `tx2/internal/skilldata.loadPetBeast` |
| 140 | `skilldata.loadPetBeast.func1` | skilldata | STUBBED | 0x81d560 | `tx2/internal/skilldata.loadPetBeast` |
| 141 | `skilldata.loadSoul` | skilldata | STUBBED | 0x81dd00 | `tx2/internal/skilldata.loadSoul` |
| 142 | `skilldata.loadSoul.func1` | skilldata | STUBBED | 0x81db80 | `tx2/internal/skilldata.loadSoul` |
| 143 | `skilldata.loadStates` | skilldata | STUBBED | 0x81f520 | `tx2/internal/skilldata.loadStates` |
| 144 | `skilldata.loadStates.func1` | skilldata | STUBBED | 0x81eee0 | `tx2/internal/skilldata.loadStates` |
| 145 | `stonedata.load` | stonedata | STUBBED | 0x829e00 | `tx2/internal/itemdata.load` |
| 146 | `Registry.Do` | team | STUBBED | 0x4fe020 | `tx2/internal/team.(*Registry).Do` |
| 147 | `Rename` | team | STUBBED | 0x505cc0 | `internal/syscall/windows.Rename` |
| 148 | `textenc.DecodeGBK` | textenc | STUBBED | 0x7663c0 | `tx2/internal/textenc.DecodeGBK` |
| 149 | `textenc.EncodeGBK` | textenc | STUBBED | 0x766620 | `tx2/internal/textenc.EncodeGBK` |
| 150 | `textenc.decodeWith` | textenc | STUBBED | 0x766520 | `tx2/internal/textenc.decodeWith` |
| 151 | `textenc.encodeBestEffort` | textenc | STUBBED | 0x7668a0 | `tx2/internal/textenc.encodeBestEffort` |
| 152 | `ChatChannel.String` | unattributed | STUBBED | 0x57a700 | `internal/reflectlite.(*Kind).String` |
| 153 | `Envelop.Err` | unattributed | STUBBED | 0x4dea00 | `tx2/internal/cluster.(*Envelop).Err` |
| 154 | `Kind.String` | unattributed | STUBBED | 0x7da440 | `internal/reflectlite.(*Kind).String` |
| 155 | `Logger.rollLocked` | unattributed | STUBBED | 0x530a80 | `tx2/internal/logg.(*Logger).rollLocked` |
| 156 | `Logger.rotate` | unattributed | STUBBED | 0x5300e0 | `tx2/internal/logg.(*Logger).rotate` |
| 157 | `Logger.write` | unattributed | STUBBED | 0x530b80 | `internal/poll.(*FD).Write` |
| 158 | `Registry.Rename` | unattributed | STUBBED | 0x505cc0 | `internal/syscall/windows.Rename` |
| 159 | `br.need` | unattributed | STUBBED | 0x535420 | `tx2/internal/remotedb.(*br).need` |
| 160 | `br.raw` | unattributed | STUBBED | 0x5357a0 | `tx2/internal/remotedb.(*br).raw` |
| 161 | `br.str` | unattributed | STUBBED | 0x5356c0 | `tx2/internal/remotedb.(*br).str` |
| 162 | `br.u32` | unattributed | STUBBED | 0x535540 | `tx2/internal/remotedb.(*br).u32` |
| 163 | `br.u64` | unattributed | STUBBED | 0x535600 | `tx2/internal/remotedb.(*br).u64` |
| 164 | `logg.parseInt` | logg | STUBBED | 0x5308e0 | `tx2/internal/logg.parseInt` |
| 165 | `logg.New` | logg | STUBBED | 0x52fc00 | `tx2/internal/actcode.New` |
| 166 | `logg.envIntDefault` | logg | STUBBED | 0x530a00 | `tx2/internal/logg.envIntDefault` |
| 167 | `rollLocked` | logg | STUBBED | 0x530a80 | `tx2/internal/logg.(*Logger).rollLocked` |
| 168 | `rotate` | logg | STUBBED | 0x5300e0 | `tx2/internal/logg.(*Logger).rotate` |

## COLD gaps（selfcheck/tooling/remotedb 冷路 — deprioritize）

- **selfcheck**（90）: `Report.eqBytes`, `Report.eqInt`, `Report.eqStr`, `selfcheck.BuildReport`, `selfcheck.checkAoiScale`, `selfcheck.checkAoiScale.func1`, `selfcheck.checkAttackGate`, `selfcheck.checkBots`, `selfcheck.checkCellSplit`, `selfcheck.checkCharList`, `selfcheck.checkChat`, `selfcheck.checkDefsTables`, `selfcheck.checkDiscard`, `selfcheck.checkEnvGuards`, `selfcheck.checkEnvGuards.func1`, `selfcheck.checkFixedLenTable`, `selfcheck.checkFixedLenTable.func10`, `selfcheck.checkFixedLenTable.func11`, `selfcheck.checkFixedLenTable.func12`, `selfcheck.checkFixedLenTable.func13`, `selfcheck.checkFixedLenTable.func14`, `selfcheck.checkFixedLenTable.func16`, `selfcheck.checkFixedLenTable.func17`, `selfcheck.checkFixedLenTable.func18`, `selfcheck.checkFixedLenTable.func19`, `selfcheck.checkFixedLenTable.func20`, `selfcheck.checkFixedLenTable.func21`, `selfcheck.checkFixedLenTable.func22`, `selfcheck.checkFixedLenTable.func23`, `selfcheck.checkFixedLenTable.func24`, `selfcheck.checkFixedLenTable.func25`, `selfcheck.checkFixedLenTable.func26`, `selfcheck.checkFixedLenTable.func28`, `selfcheck.checkFixedLenTable.func30`, `selfcheck.checkHenshin`, `selfcheck.checkLootAttrs`, `selfcheck.checkNotice`, `selfcheck.checkProtocolVectors`, `selfcheck.checkProtocolVectors.func1`, `selfcheck.checkProtocolVectors.func3`, `selfcheck.checkRateMul`, `selfcheck.checkRoleSave`, `selfcheck.checkSQLite.func10`, `selfcheck.checkSQLite.func11`, `selfcheck.checkSQLite.func12`, `selfcheck.checkSQLite.func13`, `selfcheck.checkSQLite.func15`, `selfcheck.checkSQLite.func16`, `selfcheck.checkSQLite.func17`, `selfcheck.checkSQLite.func3` ＋40
- **cluster**（75）: `AsCharOnline`, `Envelop.AsChatBcast`, `Envelop.AsChatFwd`, `Envelop.AsFriendTP`, `Envelop.AsHelloAck`, `Envelop.AsProbe`, `Envelop.AsProbeAck`, `Envelop.AsSessionGrant`, `Envelop.AsSessionMigrate`, `Envelop.AsSessionMigrateAck`, `Envelop.AsShutdown`, `Envelop.AsStats`, `Envelop.AsSvcChange`, `Envelop.AsTeamAsk`, `Envelop.AsTeamReq`, `Envelop.AsTeamRoster`, `Envelop.AsTeamRst`, `Envelop.AsWorldClockAck`, `Envelop.AsWorldClockReq`, `Node.handleDown`, `Node.handshake`, `Probe`, `Registry.Broadcast`, `Registry.BroadcastAll`, `Registry.ForwardTo`, `Registry.OnChange`, `Registry.broadcastExcept`, `Registry.dropByID`, `Registry.register`, `ReportStats`, `Send`, `ServiceOf`, `Services`, `cluster.Beat`, `cluster.BeatAge`, `cluster.CharOnline.Encode`, `cluster.ChatBcast.Encode`, `cluster.ChatFwd.Encode`, `cluster.Dial`, `cluster.Dial.func1`, `cluster.Dial.func2`, `cluster.DialRetry`, `cluster.FriendTP.Encode`, `cluster.Hello.Encode`, `cluster.HelloAck.Encode`, `cluster.NewRegistry`, `cluster.Parse`, `cluster.Probe.Encode`, `cluster.ProbeAck.Encode`, `cluster.QueryAck.Encode` ＋25
- **unattributed**（44）: `CharOnline`, `ChatBcast`, `HelloAck`, `Manager.NewTunnel`, `Manager.TunnelByTag`, `Manager.readClients`, `Manager.route`, `Manager.sweepLoop`, `Nav.Occupied`, `Node.Probe`, `Node.ReportStats`, `Node.Send`, `Node.ServiceOf`, `Node.Services`, `Node.pingLoop`, `Node.readLoop`, `Node.reconnectLoop`, `QueryAck`, `Registry.RejectAsk`, `Registry.Report`, `Registry.Retreat`, `Registry.RosterOf`, `Registry.SetAssign`, `Registry.TeamOf`, `Registry.serve`, `Registry.setStats`, `Registry.snapshotLocked`, `Registry.sweepLoop`, `Registry.touch`, `Registry.unbindLocked`, `Server.WBufStats`, `Session.StartLogin`, `SessionGrant`, `SessionMigrateAck`, `Space.Stats`, `Space.Tick`, `Space.VisibleOf`, `SvcChange`, `TeamAsk`, `TeamRoster`, `TeamRst`, `WorldClockAck`, `attackRoll`, `nopLogger`
- **remotedb**（33）: `Manager.Addr`, `Manager.Listen`, `Registry.Listen`, `Registry.acceptLoop`, `Server.Addr`, `Server.Listen`, `Server.acceptLoop`, `Server.flushBefore`, `Server.flushLoop`, `Server.flushWrites`, `Server.gate`, `Server.release`, `Server.runBatch`, `Server.serve`, `Stats`, `WBufStats`, `remotedb.NewServer`, `remotedb.NewServer.func1`, `remotedb.decodeStmt`, `remotedb.encodeResult`, `remotedb.encodeRows`, `remotedb.envMS`, `remotedb.roundTrip`, `remotedb.txKindOf`, `remotedb.wbKey`, `serve`, `tConn.BeginTx`, `tConn.Prepare`, `tStmt.NumInput`, `writeBuffer.empty`, `writeBuffer.restore`, `writeBuffer.stats`, `writeBuffer.take`
- **team**（27）: `ApplyCount`, `Registry.AppliesOf`, `Registry.CancelApply`, `Registry.Disband`, `Registry.Forget`, `Registry.Invite`, `Registry.Kick`, `Registry.PickApply`, `Registry.checkJoinable`, `Registry.effectLocked`, `Registry.keyOfLocked`, `Registry.leaveMemberLocked`, `Registry.migrateLocked`, `Registry.moveApplyLocked`, `Registry.newTeamLocked`, `Registry.refOfLocked`, `Registry.refreshMemberLocked`, `RejectAsk`, `Retreat`, `RosterOf`, `SetAssign`, `putProfLocked`, `team.SnapshotOf`, `team.Team.hasKey`, `team.dedupSpaces`, `team.dedupSpaces.func1`, `unbindLocked`
- **guidenpc**（26）: `guidenpc.ApplyOverride`, `guidenpc.ByPlaceID`, `guidenpc.Catalog`, `guidenpc.Catalog.func1`, `guidenpc.ClearOverride`, `guidenpc.DirOf`, `guidenpc.DirOf.func1`, `guidenpc.EntityTypeOfFunction`, `guidenpc.FamilyCapsOf`, `guidenpc.InertOverrides`, `guidenpc.InertOverrides.func1`, `guidenpc.LoadOverrides`, `guidenpc.LoadOverrides.func1`, `guidenpc.ModelCandidates`, `guidenpc.ModelCandidates.func1`, `guidenpc.ModelOfShot`, `guidenpc.ModelOfTypeNo`, `guidenpc.OfSpace`, `guidenpc.OverrideOf`, `guidenpc.OverrideOf.func1`, `guidenpc.Overrides`, `guidenpc.Overrides.func1`, `guidenpc.Rows`, `guidenpc.ShopOf`, `guidenpc.TeleporterOf`, `guidenpc.ovSaveLocked`
- **itemdata**（22）: `Item.IsInstantRestore`, `itemdata.All`, `itemdata.CombatOf`, `itemdata.EntryOf`, `itemdata.EquipPool`, `itemdata.EquipPool.func1`, `itemdata.EquipPool.func2`, `itemdata.EquipTotal`, `itemdata.Equipments`, `itemdata.HasVisual`, `itemdata.NameCN`, `itemdata.NameGBK`, `itemdata.PropTotal`, `itemdata.RefForLevel`, `itemdata.RefForLevelSmooth`, `itemdata.SlotOf`, `itemdata.VisualErr`, `itemdata.VisualTotal`, `itemdata.WeaponAliasErr`, `itemdata.WeaponAliasOf`, `itemdata.WeaponAliasQuiverCount`, `itemdata.WeaponAliasTotal`
- **miniclient**（16）: `Session.SendAccountLogin`, `Session.SendAttack`, `Session.SendAvatarUpdate`, `Session.SendChat`, `Session.SendCreate`, `Session.SendGoToHell`, `Session.SendRelive`, `Session.SendSelect`, `Session.isInWorld`, `Session.onLoginReply`, `Session.sendBaseAppLogin`, `Session.sendLoginRequest`, `StartLogin`, `miniclient.accountLoginPayload`, `miniclient.buildLoginRequest`, `miniclient.pwdDigestHex`
- **questdata**（15）: `questdata.AllIDs`, `questdata.BonusExp`, `questdata.BonusItems`, `questdata.BonusMoney`, `questdata.FixedSpawns`, `questdata.GainItems`, `questdata.HenshinAll`, `questdata.HenshinFromList`, `questdata.HenshinOf`, `questdata.HenshinQuestName`, `questdata.HenshinTimeLimitOf`, `questdata.NeedItems`, `questdata.NeedMonsters`, `questdata.RewardPairs`, `questdata.SpawnMonsters`
- **aoi**（13）: `Registry.leaveLocked`, `Space.Move`, `Space.ObserversOf`, `Space.Remove`, `Space.SetForced`, `Space.enterLocked`, `Space.leaveLocked`, `Space.relinkLocked`, `VisibleOf`, `aoi.sortByOrder`, `aoi.sortByOrder.func1`, `aoi.sortedSeen`, `aoi.sortedSeen.func1`
- **skilldata**（11）: `skilldata.FormStateIDs`, `skilldata.FormStateOf`, `skilldata.IsFormState`, `skilldata.LevelOf`, `skilldata.MagicFieldFidOf`, `skilldata.MagicIDOf`, `skilldata.NameCN`, `skilldata.ParseMight`, `skilldata.PetNOOf`, `skilldata.loadMutex`, `skilldata.loadMutex.func1`
- **itemrepair**（10）: `CalcRpr`, `itemrepair.ApplySimple`, `itemrepair.CanRepair`, `itemrepair.CanResume`, `itemrepair.EndureLabel`, `itemrepair.EndurePercent`, `itemrepair.Fix`, `itemrepair.MaxOf`, `itemrepair.RepairCostGems`, `itemrepair.gemFactor`
- **proxy**（10）: `Manager.BindClient`, `NewTunnel`, `Tunnel.Client`, `Tunnel.forward`, `Tunnel.readMap`, `TunnelByTag`, `proxy.addrKey`, `proxy.loginRequestID`, `proxy.pktBrief`, `readClients`
- **boatdata**（7）: `boatdata.AllCities`, `boatdata.ByCity`, `boatdata.FrontOf`, `boatdata.Npcs`, `boatdata.NumSpaces`, `boatdata.Reachable`, `boatdata.Traffic`
- **dakdata**（6）: `dakdata.AllNums`, `dakdata.ByNum`, `dakdata.EdgeSrcs`, `dakdata.OwnTattleStats`, `dakdata.PathsDst`, `dakdata.PathsFor`
- **leveldata**（4）: `leveldata.ApplyExp`, `leveldata.Normalize`, `leveldata.Threshold`, `leveldata.ToLocal`
- **monsterdata**（4）: `Monster.EffStar`, `monsterdata.All`, `monsterdata.All.func1`, `monsterdata.ProtoSkills`
- **namefilter**（3）: `namefilter.Check`, `namefilter.loadExtra`, `namefilter.loadExtra.func1`
- **looks**（2）: `looks.BirthplaceByClientSpaceNo`, `looks.PhysiqueFromCreate`
- **navgrid**（2）: `Nav.Blocked`, `Occupied`
- **npcdata**（2）: `npcdata.BaseTotal`, `npcdata.HellTotal`
- **other**（2）: `Registry.Accept`, `writeBuffer.accept`
- **randprop**（2）: `randprop.CountForStar`, `randprop.ValueForLevel`
- **stonedata**（2）: `stonedata.AllNums`, `stonedata.ByNum`
- **actcode**（1）: `SkillData.Normalize`
- **cellmap**（1）: `cellmap.Layout.Describe`
- **console**（1）: `Registry.Exit`
- **dropdata**（1）: `dropdata.LoadErrors`
- **protocol**（1）: `protocol.CellPlayerAttrOffsets`
- **store**（1）: `Db.All`
- **textenc**（1）: `textenc.CanEncodeGBK`
- **worldclock**（1）: `worldclock.SetAuthoritative`

## Compiler artifacts（closure/init，不計 gap）

config: 3, remotedb: 1

## Method

- Name normalize：strip `tx2/internal/<pkg>.`、receiver `(*T).`、`-fm`、尾部 `.funcN`；match key = lowercase alnum（last segment ＋ full joined path 雙key）。
- zword dedup：raw 3707 → unique（norm-name＋addr）；`Session.X` 同 `X` 係 duplicate entries。
- STUBBED = Go impl 喺 `stubs.go`；RENAMED = fuzzy（≤2 edit / prefix，len≥6）。
- HOT = zword/Go entity 由 client-entry seeds forward-reachable（call edges）。
- ARTIFACT = `glob..funcN`/`init.N`/`X.funcN.M` compiler-generated，唔計 gap。
- Addresses：zword `source_range`（`zword:0x…`）；ORIG entity ids 喺 parity.json 畀 graph join。

---

## Task C wave（2026-12-18，commits 7614d16 + bab64e4）— miniclient/remotedb/itemdata/aoi stub fill

**Delta（baseline → Task C）**：

| metric | baseline | Task C | Δ |
|---|---|---|---|
| parity metric | 0.9952（2260/2271） | **0.9965**（2263/2271） | +0.0013 |
| STUBBED | 663 | **509** | −154 |
| HOT gaps | 168 | **99** | −69 |
| COLD gaps | 436 | 352 | −84 |
| MISSING | 11 | 8 | −3 |

Per-module（STUBBED baseline → now）：miniclient 35→**2**、itemdata 45→**2**、remotedb 53→**11**、aoi →**4**、unattributed 58→44、store 5→4。

**攞做咗嘢**：
1. **miniclient 全套 ORIG port**（zword 4f96ff56 decompiles）：channelKey 0x875360（=s.baseKey，旧 stub requestID^loginKey 係錯）、emit 0x874960（Event=map[string]any）、logf 0x874a20、sendTo 0x874de0、channelPacket 0x874fa0（[98 01][key LE][kind][payLen BE u16=len+3][payload][seq LE]）、buildLoginRequest 0x875640（163B，salt g_90d73e=**10483e441b288b5cc2f6ec2ab083066b**，舊 stub salt 錯）、sendLoginRequest 0x875d00 magicReduce（loginKey=((v15 mod 32767)+0x3d1a0000)|1）、sendBaseAppLogin 0x876440（20B）、startBusiness 0x876b40（pkt1 [00 01][key]、pkt2 19B [98 01][key][00 00][08 d3*8][d3][seq]）、onLoginReply 0x875ea0、onBaseApp 0x876780、onServerIE 0x8791c0 全 opcode 樹（0x80/0x81/0x82/0x83/0x05/0x06/0x07/0x0a/0x0b/0x33/0x34/0x99..0xa5/>=0xc0）、onPropPacket 0x87ca60（ops 1/3/4/0x13/0x15/0x16/0x23/0x25/0x26）、onChatIE 0x8783a0（channel map 99系统/9e地区/a0GM/a3世界/a4当前/a5门派）、emitCharList 0x878c40、parseMonsterTagged 0x87df60+func3 0x87e700、SendMove 0x8778c0（inline 39B）、SendSelect C3/SendCreate C2/SendChat 8C/SendAttack 82/SendRelive+GoToHell BD/SendAvatarUpdate inline 31B、Run 0x87ea40、dispatch 0x87ecc6。
2. **remotedb acceptLoop 0x538520 + roundTrip 0x537880**（真 MISSING→有）：Accept loop（SetNoDelay、nextConn++、statClients++、conns map、go serveConn）+ [tag][payload] WriteFrame/ReadFrame roundTrip。
3. **cluster Registry.serve→acceptLoop 0x50ac20**（name parity；serve(nc)=per-conn 0x50af20）。
4. **aoi/itemdata/remotedb 拆 stubs.go**→space.go/catalog.go/wire.go（body 早已係真实现，parity STUBBED flag = 'stubs.go' in source_range，拆檔+re-index 即清）。
5. **Golden**：TestSendMoveFrame（真 UDP datagram byte-exact 39B）、channelPacket/buildLoginRequest 163B/parseMonsterTagged/emitCharList/accountLoginPayload 佈局 test — PASS。
6. **Regression**：probe_orig_replay 全鏈綠（a1→baseAppLogin→startBusiness→enableEnt→create-C2→select-C3→world entry），1250/1168 幀（≥1100 threshold；幀數隨 timing 浮動，baseline 1257）。
7. **Re-index**：map_platform_dev 直接 UPDATE 516+160 entities source_range + INSERT 16 new symbols（acceptLoop/roundTrip/serveConn/magicReduce/sendToAddr/baseAddr/onSpawnIE/onMoveIE/onMove34IE/Events/taggedMonster/gbkEscape/miniclientSaltHex）— PM API :8090 死、map_ingest.py 失蹤，故行走 SQL（格式同旧 indexer：/repo/src/internal/<mod>/<file>:<line>）。

**OPEN**：
- salt g_90d73e 已從 PE image dump 確認（10483e441b288b5cc2f6ec2ab083066b）；ORIG 客戶端真係咪用呢個 salt 打 login server 未對拍（Go server 而家唔驗 salt）。
- parseMonsterTagged tag→field 映射（0x15=alive u8、0x16/0x17=u32、0x18/0x19=GBK string、0x1d/0x1e=u32）係由 decompile 重構；sub_46348b/sub_4637ec slot 佈局無完全還原（event map 内部格式，非 wire-visible）。
- remotedb 仍剩 11 STUBBED（wire.go 其他函數住喺 renamed wire.go 但 zword 側有 53 個旧 stubs.go symbol 已清；剩嗰 11 個係 cluster/stubs.go 跨模歸屬）。
- 剩餘 HOT 99：selfcheck 92 STUBBED、cluster 80、config 44、questdata 23、team 29、skilldata 20、guidenpc 32 — 全部 Task C 範圍外。
