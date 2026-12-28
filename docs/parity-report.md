# Parity Report — zword ↔ Go ↔ ORIG（Task B，map_platform_dev 3-way graph）

> 生成：`tools/parity_diff.py`（primary source = postgres `map_platform_dev` @183 map-pm-pg；addresses 由 zword `source_range` 攞）
> ORIG `tw2106serverc-v1.1` `3ea7ae67` / Go `tx2-go-re` `1077a112` / zword `tx2106serverc-zword` `9034c7f4`

## Baseline metrics

| metric | value |
|---|---|
| ORIG entities（tx2/internal＋tx2106 filter） | 16585 |
| Go entities（raw / dedup） | 11482 / 6850 |
| zword entities（raw / dedup by name+addr） | 4363 / **2875** |
| **parity metric（matched/unique zword）** | **0.872**（2507/2875） |
| RENAMED（fuzzy） | 21 |
| STUBBED（Go impl 喺 stubs.go） | 470 |
| MISSING | 347 |
| compiler artifacts（closure/init，unmatched） | 11 |
| **HOT gaps**（missing＋call-graph reachable） | **109** |
| COLD gaps | 634 |
| call edges | 78494（zword-reachable 180、Go-reachable 883） |

Parity metric = matched/unique zword symbols —— baseline，往後每 wave 重跑呢個 tool 計 progress。

aoci-code cross-check（183:3001 `aoci_search scope=code`）：top hot symbols（onServerIE / startBusiness / dispatchIE / onBaseAppPacketLocked / claimSessionForBaseApp / Space.neighborsLocked / dropdata.load）全部 **0 curated Entries** —— 無现成知識可 link；已記入 PROBLEMS G11 resolved 段落，往後有 Entry 先補 link。

## Per-module matrix

| module | ORIG | zword | zword(real) | Go | matched | RENAMED | STUBBED | MISSING | miss-COLD |
|---|---|---|---|---|---|---|---|---|---|
| server | 8099 | 944 | 942 | 6463 | 940 | 0 | 0 | 4 | 4 |
| unattributed | 0 | 717 | 706 | 0 | 362 | 21 | 51 | 334 | 334 |
| config | 1552 | 199 | 151 | 778 | 196 | 0 | 44 | 3 | 3 |
| protocol | 792 | 180 | 174 | 654 | 179 | 0 | 6 | 1 | 1 |
| store | 873 | 177 | 176 | 785 | 177 | 0 | 4 | 0 | 0 |
| selfcheck | 190 | 93 | 91 | 144 | 93 | 0 | 0 | 0 | 0 |
| cluster | 509 | 84 | 83 | 545 | 84 | 0 | 80 | 0 | 0 |
| remotedb | 337 | 67 | 65 | 255 | 66 | 0 | 11 | 1 | 1 |
| itemdata | 177 | 47 | 42 | 256 | 47 | 0 | 2 | 0 | 0 |
| miniclient | 140 | 37 | 36 | 153 | 37 | 0 | 2 | 0 | 0 |
| guidenpc | 128 | 33 | 32 | 76 | 33 | 0 | 32 | 0 | 0 |
| team | 149 | 33 | 33 | 154 | 33 | 0 | 29 | 0 | 0 |
| skilldata | 113 | 27 | 26 | 82 | 25 | 0 | 20 | 2 | 2 |
| questdata | 88 | 25 | 25 | 70 | 25 | 0 | 23 | 0 | 0 |
| actcode | 76 | 23 | 22 | 62 | 22 | 0 | 17 | 1 | 1 |
| aoi | 120 | 20 | 20 | 96 | 20 | 0 | 3 | 0 | 0 |
| other | 2395 | 17 | 17 | 0 | 17 | 0 | 17 | 0 | 0 |
| worldclock | 70 | 17 | 17 | 26 | 17 | 0 | 17 | 0 | 0 |
| console | 210 | 16 | 13 | 14 | 15 | 0 | 15 | 1 | 1 |
| boatdata | 44 | 12 | 12 | 36 | 12 | 0 | 10 | 0 | 0 |
| dropdata | 46 | 12 | 12 | 48 | 12 | 0 | 9 | 0 | 0 |
| monsterdata | 45 | 12 | 11 | 54 | 12 | 0 | 8 | 0 | 0 |
| proxy | 48 | 12 | 12 | 76 | 12 | 0 | 11 | 0 | 0 |
| itemrepair | 40 | 10 | 10 | 32 | 10 | 0 | 10 | 0 | 0 |
| dakdata | 32 | 9 | 9 | 18 | 9 | 0 | 7 | 0 | 0 |
| logg | 136 | 8 | 8 | 38 | 8 | 0 | 5 | 0 | 0 |
| npcdata | 26 | 8 | 8 | 24 | 8 | 0 | 6 | 0 | 0 |
| textenc | 32 | 5 | 5 | 12 | 5 | 0 | 5 | 0 | 0 |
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
| 1 | `aoi.Kind.String` | aoi | STUBBED | 0x7d64a0 | `internal/reflectlite.(*Kind).String` |
| 2 | `Session.Expired` | session | STUBBED | 0x81d220 | `tx2/internal/session.(*Session).Expired` |
| 3 | `session.New` | session | STUBBED | 0x81d0c0 | `tx2/internal/actcode.New` |
| 4 | `Err` | cluster | STUBBED | 0x4dea00 | `tx2/internal/cluster.(*Envelop).Err` |
| 5 | `String` | cluster | STUBBED | 0x7da440 | `internal/reflectlite.(*Kind).String` |
| 6 | `cluster.ChatChannel.String` | cluster | STUBBED | 0x578a60 | `internal/reflectlite.(*Kind).String` |
| 7 | `cluster.Kind.String` | cluster | STUBBED | 0x4dd2a0 | `internal/reflectlite.(*Kind).String` |
| 8 | `miniclient.New` | miniclient | STUBBED | 0x874680 | `tx2/internal/actcode.New` |
| 9 | `store.New` | store | STUBBED | 0x783a60 | `tx2/internal/actcode.New` |
| 10 | `store.TypeExpr.String` | store | STUBBED | 0x789940 | `internal/reflectlite.(*Kind).String` |
| 11 | `store.nopLogger.Error` | store | STUBBED | 0x771800 | `internal/poll.(*DeadlineExceededError).Error` |
| 12 | `dakdata.load` | dakdata | STUBBED | 0x7dd0e0 | `tx2/internal/itemdata.load` |
| 13 | `guidenpc.loadShops` | guidenpc | STUBBED | 0x7e37a0 | `tx2/internal/guidenpc.loadShops` |
| 14 | `mercury.BuildPacket` | mercury | STUBBED | 0x7ee7c0 | `tx2/internal/mercury.BuildPacket` |
| 15 | `npcdata.BySpawnID` | npcdata | STUBBED | 0x7ee040 | `tx2/internal/npcdata.BySpawnID` |
| 16 | `Session.Close` | other | STUBBED | 0x874b80 | `internal/poll.(*FD).Close` |
| 17 | `questdata.loadSpawn` | questdata | STUBBED | 0x81bc80 | `tx2/internal/questdata.loadSpawn` |
| 18 | `worldclock.ClockFile` | worldclock | STUBBED | 0x820b40 | `tx2/internal/worldclock.ClockFile` |
| 19 | `worldclock.Reset` | worldclock | STUBBED | 0x821540 | `tx2/internal/worldclock.Reset` |
| 20 | `worldclock.Reset.func1` | worldclock | STUBBED | 0x821600 | `tx2/internal/worldclock.Reset` |
| 21 | `worldclock.nowMs` | worldclock | STUBBED | 0x8217a0 | `tx2/internal/worldclock.nowMs` |
| 22 | `worldclock.savePersisted` | worldclock | STUBBED | 0x820f80 | `tx2/internal/worldclock.savePersisted` |
| 23 | `actcode.(*Gen).Next` | actcode | STUBBED | 0x7d3600 | `tx2/internal/actcode.(*Gen).Next` |
| 24 | `actcode.(*Gen).one` | actcode | STUBBED | 0x7d3980 | `tx2/internal/actcode.(*Gen).one` |
| 25 | `actcode.New` | actcode | STUBBED | 0x7d41a0 | `tx2/internal/actcode.New` |
| 26 | `actcode.NewGen` | actcode | STUBBED | 0x7d34a0 | `tx2/internal/actcode.NewGen` |
| 27 | `tRows.Next` | actcode | STUBBED | 0x535040 | `tx2/internal/actcode.(*Gen).Next` |
| 28 | `boatdata.load` | boatdata | STUBBED | 0x7dbae0 | `tx2/internal/itemdata.load` |
| 29 | `boatdata.load.func1` | boatdata | STUBBED | 0x7dc420 | `tx2/internal/itemdata.load` |
| 30 | `boatdata.load.func2` | boatdata | STUBBED | 0x7dc3c0 | `tx2/internal/itemdata.load` |
| 31 | `cellmap.New` | cellmap | STUBBED | 0x822760 | `tx2/internal/actcode.New` |
| 32 | `QuestPool` | dropdata | STUBBED | 0x8199a0 | `tx2/internal/dropdata.QuestPool` |
| 33 | `dropdata.DropTier.String` | dropdata | STUBBED | 0x818620 | `internal/reflectlite.(*Kind).String` |
| 34 | `dropdata.EquipRateBps` | dropdata | STUBBED | 0x8188a0 | `tx2/internal/dropdata.EquipRateBps` |
| 35 | `dropdata.MiscRateBps` | dropdata | STUBBED | 0x8187e0 | `tx2/internal/dropdata.MiscRateBps` |
| 36 | `dropdata.SoulRateBps` | dropdata | STUBBED | 0x818700 | `tx2/internal/dropdata.SoulRateBps` |
| 37 | `dropdata.load` | dropdata | STUBBED | 0x818960 | `tx2/internal/itemdata.load` |
| 38 | `dropdata.loadQuestNeed` | dropdata | STUBBED | 0x818e20 | `tx2/internal/dropdata.loadQuestNeed` |
| 39 | `dropdata.mergeQuestNeed` | dropdata | STUBBED | 0x8192a0 | `tx2/internal/dropdata.mergeQuestNeed` |
| 40 | `guidenpc.applyOverrideTo` | guidenpc | STUBBED | 0x7e54c0 | `tx2/internal/guidenpc.applyOverrideTo` |
| 41 | `guidenpc.load` | guidenpc | STUBBED | 0x7e0fe0 | `tx2/internal/itemdata.load` |
| 42 | `guidenpc.load.func1` | guidenpc | STUBBED | 0x7e31a0 | `tx2/internal/itemdata.load` |
| 43 | `guidenpc.load.func2` | guidenpc | STUBBED | 0x7e3140 | `tx2/internal/itemdata.load` |
| 44 | `itemdata.load` | itemdata | STUBBED | 0x7e7c80 | `tx2/internal/itemdata.load` |
| 45 | `itemtips.ByAttrib` | itemtips | STUBBED | 0x7e63e0 | `tx2/internal/itemtips.ByAttrib` |
| 46 | `itemtips.load` | itemtips | STUBBED | 0x7e6180 | `tx2/internal/itemdata.load` |
| 47 | `monsterdata.load` | monsterdata | STUBBED | 0x7ebd80 | `tx2/internal/itemdata.load` |
| 48 | `monsterdata.loadDocSkills` | monsterdata | STUBBED | 0x7ec620 | `tx2/internal/monsterdata.loadDocSkills` |
| 49 | `monsterdata.loadDocSkills.func1` | monsterdata | STUBBED | 0x7ec3e0 | `tx2/internal/monsterdata.loadDocSkills` |
| 50 | `monsterdata.loadProtoSkills` | monsterdata | STUBBED | 0x7ec380 | `tx2/internal/monsterdata.loadProtoSkills` |
| 51 | `monsterdata.loadProtoSkills.func1` | monsterdata | STUBBED | 0x7ec160 | `tx2/internal/monsterdata.loadProtoSkills` |
| 52 | `navgrid.Load` | navgrid | STUBBED | 0x93c320 | `tx2/internal/itemdata.load` |
| 53 | `npcdata.load` | npcdata | STUBBED | 0x7ed2a0 | `tx2/internal/itemdata.load` |
| 54 | `npcdata.loadInto` | npcdata | STUBBED | 0x7ed3e0 | `tx2/internal/npcdata.loadInto` |
| 55 | `npcdata.validateEntity` | npcdata | STUBBED | 0x7edc60 | `tx2/internal/npcdata.validateEntity` |
| 56 | `Db.Close` | other | STUBBED | 0x771da0 | `internal/poll.(*FD).Close` |
| 57 | `Logger.Close` | other | STUBBED | 0x531a60 | `internal/poll.(*FD).Close` |
| 58 | `Logger.Error` | other | STUBBED | 0x530f60 | `internal/poll.(*DeadlineExceededError).Error` |
| 59 | `Manager.Close` | other | STUBBED | 0x7f9b60 | `internal/poll.(*FD).Close` |
| 60 | `Node.Close` | other | STUBBED | 0x4e18c0 | `internal/poll.(*FD).Close` |
| 61 | `Registry.Close` | other | STUBBED | 0x50aa40 | `internal/poll.(*FD).Close` |
| 62 | `Server.Close` | other | STUBBED | 0x538280 | `internal/poll.(*FD).Close` |
| 63 | `Store.Close` | other | STUBBED | 0x783f40 | `internal/poll.(*FD).Close` |
| 64 | `Tunnel.close` | other | STUBBED | 0x7fade0 | `internal/poll.(*FD).Close` |
| 65 | `errStateTableT.Error` | other | STUBBED | 0x8202a0 | `internal/poll.(*DeadlineExceededError).Error` |
| 66 | `main.(*wsConn).Close` | other | STUBBED | 0x881e80 | `internal/poll.(*FD).Close` |
| 67 | `tConn.Close` | other | STUBBED | 0x534060 | `internal/poll.(*FD).Close` |
| 68 | `tRows.Close` | other | STUBBED | 0x535020 | `internal/poll.(*FD).Close` |
| 69 | `tStmt.Close` | other | STUBBED | 0x5349c0 | `internal/poll.(*FD).Close` |
| 70 | `questdata.load` | questdata | STUBBED | 0x81ae40 | `tx2/internal/itemdata.load` |
| 71 | `questdata.loadBonus` | questdata | STUBBED | 0x81b160 | `tx2/internal/questdata.loadBonus` |
| 72 | `questdata.loadBonusExp` | questdata | STUBBED | 0x81b3e0 | `tx2/internal/questdata.loadBonusExp` |
| 73 | `questdata.loadFixed` | questdata | STUBBED | 0x81c520 | `tx2/internal/questdata.loadFixed` |
| 74 | `questdata.loadHenshin` | questdata | STUBBED | 0x81c840 | `tx2/internal/questdata.loadHenshin` |
| 75 | `questdata.loadItems` | questdata | STUBBED | 0x81b660 | `tx2/internal/questdata.loadItems` |
| 76 | `questdata.questItems` | questdata | STUBBED | 0x81baa0 | `tx2/internal/questdata.questItems` |
| 77 | `u32` | remotedb | STUBBED | 0x535540 | `tx2/internal/remotedb.(*br).u32` |
| 78 | `u64` | remotedb | STUBBED | 0x535600 | `tx2/internal/remotedb.(*br).u64` |
| 79 | `skilldata.errStateTableT.Error` | skilldata | STUBBED | 0x81f7a0 | `internal/poll.(*DeadlineExceededError).Error` |
| 80 | `skilldata.load` | skilldata | STUBBED | 0x81d960 | `tx2/internal/itemdata.load` |
| 81 | `skilldata.load.func1` | skilldata | STUBBED | 0x81d800 | `tx2/internal/itemdata.load` |
| 82 | `skilldata.loadFormSet` | skilldata | STUBBED | 0x81e680 | `tx2/internal/skilldata.loadFormSet` |
| 83 | `skilldata.loadFormSet.func1` | skilldata | STUBBED | 0x81e520 | `tx2/internal/skilldata.loadFormSet` |
| 84 | `skilldata.loadPetBeast` | skilldata | STUBBED | 0x81d7a0 | `tx2/internal/skilldata.loadPetBeast` |
| 85 | `skilldata.loadPetBeast.func1` | skilldata | STUBBED | 0x81d560 | `tx2/internal/skilldata.loadPetBeast` |
| 86 | `skilldata.loadSoul` | skilldata | STUBBED | 0x81dd00 | `tx2/internal/skilldata.loadSoul` |
| 87 | `skilldata.loadSoul.func1` | skilldata | STUBBED | 0x81db80 | `tx2/internal/skilldata.loadSoul` |
| 88 | `skilldata.loadStates` | skilldata | STUBBED | 0x81f520 | `tx2/internal/skilldata.loadStates` |
| 89 | `skilldata.loadStates.func1` | skilldata | STUBBED | 0x81eee0 | `tx2/internal/skilldata.loadStates` |
| 90 | `stonedata.load` | stonedata | STUBBED | 0x829e00 | `tx2/internal/itemdata.load` |
| 91 | `Registry.Do` | team | STUBBED | 0x4fe020 | `tx2/internal/team.(*Registry).Do` |
| 92 | `Rename` | team | STUBBED | 0x505cc0 | `internal/syscall/windows.Rename` |
| 93 | `textenc.DecodeGBK` | textenc | STUBBED | 0x7663c0 | `tx2/internal/textenc.DecodeGBK` |
| 94 | `textenc.EncodeGBK` | textenc | STUBBED | 0x766620 | `tx2/internal/textenc.EncodeGBK` |
| 95 | `textenc.decodeWith` | textenc | STUBBED | 0x766520 | `tx2/internal/textenc.decodeWith` |
| 96 | `textenc.encodeBestEffort` | textenc | STUBBED | 0x7668a0 | `tx2/internal/textenc.encodeBestEffort` |
| 97 | `ChatChannel.String` | unattributed | STUBBED | 0x57a700 | `internal/reflectlite.(*Kind).String` |
| 98 | `Envelop.Err` | unattributed | STUBBED | 0x4dea00 | `tx2/internal/cluster.(*Envelop).Err` |
| 99 | `Kind.String` | unattributed | STUBBED | 0x7da440 | `internal/reflectlite.(*Kind).String` |
| 100 | `Logger.rollLocked` | unattributed | STUBBED | 0x530a80 | `tx2/internal/logg.(*Logger).rollLocked` |
| 101 | `Logger.rotate` | unattributed | STUBBED | 0x5300e0 | `tx2/internal/logg.(*Logger).rotate` |
| 102 | `Logger.write` | unattributed | STUBBED | 0x530b80 | `internal/poll.(*FD).Write` |
| 103 | `Registry.Rename` | unattributed | STUBBED | 0x505cc0 | `internal/syscall/windows.Rename` |
| 104 | `main.(*phase).String` | unattributed | STUBBED | 0x52b880 | `internal/reflectlite.(*Kind).String` |
| 105 | `logg.parseInt` | logg | STUBBED | 0x5308e0 | `tx2/internal/logg.parseInt` |
| 106 | `logg.New` | logg | STUBBED | 0x52fc00 | `tx2/internal/actcode.New` |
| 107 | `logg.envIntDefault` | logg | STUBBED | 0x530a00 | `tx2/internal/logg.envIntDefault` |
| 108 | `rollLocked` | logg | STUBBED | 0x530a80 | `tx2/internal/logg.(*Logger).rollLocked` |
| 109 | `rotate` | logg | STUBBED | 0x5300e0 | `tx2/internal/logg.(*Logger).rotate` |

## COLD gaps（selfcheck/tooling/remotedb 冷路 — deprioritize）

- **unattributed**（371）: `CharOnline`, `ChatBcast`, `HelloAck`, `Manager.NewTunnel`, `Manager.TunnelByTag`, `Manager.readClients`, `Manager.route`, `Manager.sweepLoop`, `Nav.Occupied`, `Node.Probe`, `Node.ReportStats`, `Node.Send`, `Node.ServiceOf`, `Node.Services`, `Node.pingLoop`, `Node.readLoop`, `Node.reconnectLoop`, `QueryAck`, `Registry.RejectAsk`, `Registry.Report`, `Registry.Retreat`, `Registry.RosterOf`, `Registry.SetAssign`, `Registry.TeamOf`, `Registry.setStats`, `Registry.snapshotLocked`, `Registry.sweepLoop`, `Registry.touch`, `Registry.unbindLocked`, `SessionGrant`, `SessionMigrateAck`, `SvcChange`, `TeamAsk`, `TeamRoster`, `TeamRst`, `WorldClockAck`, `attackRoll`, `main.(*Sup).breakerOpen`, `main.(*Sup).decideDown`, `main.(*Sup).emitStat`, `main.(*Sup).kill`, `main.(*Sup).noteRegFlip`, `main.(*Sup).probeCollect`, `main.(*Sup).reap`, `main.(*adminAPI).audit`, `main.(*adminAPI).handleChar`, `main.(*adminAPI).handleChar-fm`, `main.(*adminAPI).handleChars`, `main.(*adminAPI).handleChars-fm`, `main.(*adminAPI).handleGive` ＋321
- **cluster**（75）: `AsCharOnline`, `Envelop.AsChatBcast`, `Envelop.AsChatFwd`, `Envelop.AsFriendTP`, `Envelop.AsHelloAck`, `Envelop.AsProbe`, `Envelop.AsProbeAck`, `Envelop.AsSessionGrant`, `Envelop.AsSessionMigrate`, `Envelop.AsSessionMigrateAck`, `Envelop.AsShutdown`, `Envelop.AsStats`, `Envelop.AsSvcChange`, `Envelop.AsTeamAsk`, `Envelop.AsTeamReq`, `Envelop.AsTeamRoster`, `Envelop.AsTeamRst`, `Envelop.AsWorldClockAck`, `Envelop.AsWorldClockReq`, `Node.handleDown`, `Node.handshake`, `Probe`, `Registry.Broadcast`, `Registry.BroadcastAll`, `Registry.ForwardTo`, `Registry.OnChange`, `Registry.broadcastExcept`, `Registry.dropByID`, `Registry.register`, `ReportStats`, `Send`, `ServiceOf`, `Services`, `cluster.Beat`, `cluster.BeatAge`, `cluster.CharOnline.Encode`, `cluster.ChatBcast.Encode`, `cluster.ChatFwd.Encode`, `cluster.Dial`, `cluster.Dial.func1`, `cluster.Dial.func2`, `cluster.DialRetry`, `cluster.FriendTP.Encode`, `cluster.Hello.Encode`, `cluster.HelloAck.Encode`, `cluster.NewRegistry`, `cluster.Parse`, `cluster.Probe.Encode`, `cluster.ProbeAck.Encode`, `cluster.QueryAck.Encode` ＋25
- **team**（27）: `ApplyCount`, `Registry.AppliesOf`, `Registry.CancelApply`, `Registry.Disband`, `Registry.Forget`, `Registry.Invite`, `Registry.Kick`, `Registry.PickApply`, `Registry.checkJoinable`, `Registry.effectLocked`, `Registry.keyOfLocked`, `Registry.leaveMemberLocked`, `Registry.migrateLocked`, `Registry.moveApplyLocked`, `Registry.newTeamLocked`, `Registry.refOfLocked`, `Registry.refreshMemberLocked`, `RejectAsk`, `Retreat`, `RosterOf`, `SetAssign`, `putProfLocked`, `team.SnapshotOf`, `team.Team.hasKey`, `team.dedupSpaces`, `team.dedupSpaces.func1`, `unbindLocked`
- **guidenpc**（26）: `guidenpc.ApplyOverride`, `guidenpc.ByPlaceID`, `guidenpc.Catalog`, `guidenpc.Catalog.func1`, `guidenpc.ClearOverride`, `guidenpc.DirOf`, `guidenpc.DirOf.func1`, `guidenpc.EntityTypeOfFunction`, `guidenpc.FamilyCapsOf`, `guidenpc.InertOverrides`, `guidenpc.InertOverrides.func1`, `guidenpc.LoadOverrides`, `guidenpc.LoadOverrides.func1`, `guidenpc.ModelCandidates`, `guidenpc.ModelCandidates.func1`, `guidenpc.ModelOfShot`, `guidenpc.ModelOfTypeNo`, `guidenpc.OfSpace`, `guidenpc.OverrideOf`, `guidenpc.OverrideOf.func1`, `guidenpc.Overrides`, `guidenpc.Overrides.func1`, `guidenpc.Rows`, `guidenpc.ShopOf`, `guidenpc.TeleporterOf`, `guidenpc.ovSaveLocked`
- **questdata**（15）: `questdata.AllIDs`, `questdata.BonusExp`, `questdata.BonusItems`, `questdata.BonusMoney`, `questdata.FixedSpawns`, `questdata.GainItems`, `questdata.HenshinAll`, `questdata.HenshinFromList`, `questdata.HenshinOf`, `questdata.HenshinQuestName`, `questdata.HenshinTimeLimitOf`, `questdata.NeedItems`, `questdata.NeedMonsters`, `questdata.RewardPairs`, `questdata.SpawnMonsters`
- **console**（13）: `Registry.Exit`, `console.Enable`, `console.Enable.func1`, `console.Enable.func2`, `console.Exit`, `console.PrintDisclaimer`, `console.PrintDisclaimer.func1`, `console.StartDisclaimer`, `console.StartDisclaimer.func1`, `console.StartDisclaimer.func1.1.1`, `console.disclaimerEnabled`, `console.disclaimerInterval`, `console.stdoutIsTerminal`
- **actcode**（12）: `SkillData.Normalize`, `actcode.(*Manager).Bind`, `actcode.(*Manager).Consume`, `actcode.(*Manager).CountFree`, `actcode.(*Manager).RefreshNow`, `actcode.(*Manager).Release`, `actcode.(*Manager).scheduleNext`, `actcode.(*Manager).writeLogFile`, `actcode.LooksLikeCode`, `actcode.Mask`, `actcode.Normalize`, `actcode.group4`
- **worldclock**（12）: `worldclock.Authoritative`, `worldclock.Authoritative.func1`, `worldclock.Describe`, `worldclock.ElapsedGameSeconds`, `worldclock.LogLine`, `worldclock.SetAuthoritative`, `worldclock.SetStartMs`, `worldclock.SetStartMs.func1`, `worldclock.StartMs`, `worldclock.StartMs.func1`, `worldclock.effectiveRate`, `worldclock.loadPersisted`
- **proxy**（11）: `Manager.BindClient`, `NewTunnel`, `Tunnel.Client`, `Tunnel.forward`, `Tunnel.readMap`, `TunnelByTag`, `main.(*adminAPI).forward`, `proxy.addrKey`, `proxy.loginRequestID`, `proxy.pktBrief`, `readClients`
- **itemrepair**（10）: `CalcRpr`, `itemrepair.ApplySimple`, `itemrepair.CanRepair`, `itemrepair.CanResume`, `itemrepair.EndureLabel`, `itemrepair.EndurePercent`, `itemrepair.Fix`, `itemrepair.MaxOf`, `itemrepair.RepairCostGems`, `itemrepair.gemFactor`
- **skilldata**（10）: `skilldata.FormStateIDs`, `skilldata.FormStateOf`, `skilldata.IsFormState`, `skilldata.LevelOf`, `skilldata.MagicFieldFidOf`, `skilldata.MagicIDOf`, `skilldata.ParseMight`, `skilldata.PetNOOf`, `skilldata.loadMutex`, `skilldata.loadMutex.func1`
- **remotedb**（8）: `Manager.Addr`, `Manager.Listen`, `Registry.Listen`, `Server.Addr`, `Server.Listen`, `Server.release`, `Stats`, `writeBuffer.stats`
- **boatdata**（7）: `boatdata.AllCities`, `boatdata.ByCity`, `boatdata.FrontOf`, `boatdata.Npcs`, `boatdata.NumSpaces`, `boatdata.Reachable`, `boatdata.Traffic`
- **dakdata**（6）: `dakdata.AllNums`, `dakdata.ByNum`, `dakdata.EdgeSrcs`, `dakdata.OwnTattleStats`, `dakdata.PathsDst`, `dakdata.PathsFor`
- **leveldata**（4）: `leveldata.ApplyExp`, `leveldata.Normalize`, `leveldata.Threshold`, `leveldata.ToLocal`
- **server**（4）: `server.terrainNearest`, `server.terrainNearest.func1`, `server.terrainResDir`, `server.terrainResDir.func1`
- **namefilter**（3）: `namefilter.Check`, `namefilter.loadExtra`, `namefilter.loadExtra.func1`
- **aoi**（2）: `Registry.leaveLocked`, `Space.leaveLocked`
- **looks**（2）: `looks.BirthplaceByClientSpaceNo`, `looks.PhysiqueFromCreate`
- **monsterdata**（2）: `Monster.EffStar`, `monsterdata.ProtoSkills`
- **navgrid**（2）: `Nav.Blocked`, `Occupied`
- **npcdata**（2）: `npcdata.BaseTotal`, `npcdata.HellTotal`
- **other**（2）: `Registry.Accept`, `writeBuffer.accept`
- **randprop**（2）: `randprop.CountForStar`, `randprop.ValueForLevel`
- **stonedata**（2）: `stonedata.AllNums`, `stonedata.ByNum`
- **cellmap**（1）: `cellmap.Layout.Describe`
- **dropdata**（1）: `dropdata.LoadErrors`
- **protocol**（1）: `protocol.CellPlayerAttrOffsets`
- **textenc**（1）: `textenc.CanEncodeGBK`

## Compiler artifacts（closure/init，不計 gap）

unattributed: 6, config: 3, actcode: 1, remotedb: 1

## RENAMED（fuzzy match — 要 verify）

- `main.(*Sup).decideUp`（unattributed）→ Go `Sup.decide`
- `main.(*Sup).probeTick`（unattributed）→ Go `probeTCP`
- `main.(*app).createDIB`（unattributed）→ Go `CreateID`
- `main.(*app).render`（unattributed）→ Go `reader`
- `main.(*game).onSpawn`（unattributed）→ Go `onSpawnIE`
- `main.(*gmServer).getOne`（unattributed）→ Go `Gen.one`
- `main.(*gmServer).postOne`（unattributed）→ Go `posStr`
- `main.(*poemPen).column`（unattributed）→ Go `Columns`
- `main.(*scrollBG).loadAsset`（unattributed）→ Go `LoadMaps`
- `main.actCodeOn`（unattributed）→ Go `ActCode`
- `main.clearPID`（unattributed）→ Go `Cleared`
- `main.cmdStart`（unattributed）→ Go `cmdStatus`
- `main.openDB`（unattributed）→ Go `pending`
- `main.parseINI`（unattributed）→ Go `parseInt`
- `main.resetDB`（unattributed）→ Go `result`
- `main.serveWS`（unattributed）→ Go `ServeTCP`
- `main.serveWS.func1`（unattributed）→ Go `ServeTCP`
- `main.serveWS.func2`（unattributed）→ Go `ServeTCP`
- `main.serveWS.func3`（unattributed）→ Go `ServeTCP`
- `main.spTime`（unattributed）→ Go `svcState.uptime`
- `main.statusRecorder.Header`（unattributed）→ Go `reader`

## Method

- Name normalize：strip `tx2/internal/<pkg>.`、receiver `(*T).`、`-fm`、尾部 `.funcN`；match key = lowercase alnum（last segment ＋ full joined path 雙key）。
- zword dedup：raw 3707 → unique（norm-name＋addr）；`Session.X` 同 `X` 係 duplicate entries。
- STUBBED = Go impl 喺 `stubs.go`；RENAMED = fuzzy（≤2 edit / prefix，len≥6）。
- HOT = zword/Go entity 由 client-entry seeds forward-reachable（call edges）。
- ARTIFACT = `glob..funcN`/`init.N`/`X.funcN.M` compiler-generated，唔計 gap。
- Addresses：zword `source_range`（`zword:0x…`）；ORIG entity ids 喺 parity.json 畀 graph join。

## Task H delta（2026-12-18：656 skipped zword 檔 re-decompile）

**做咩**：extract/decompiled/ 原本 2849 檔入面 656 係 raw-C text（zword 舊 round 輸出，無 function.name → ingest 時 skip）。
`tools/zword_reskip.py`：index 14 個 binary 嘅 named functions（14309 symbols）→ 用 C identifier mangling（non-alnum→`_`）
對返 656 檔嘅 symbol → **656/656 matched**（0 unmatched）→ `zword decompile` 重跑 → **656/656 JSON named，0 fail**
（log：extract/decompile7-reskip.log）。656 個符號已 insert 入 map_platform_dev zword repo（9034c7f4：3707→4363 entities，
name 去 `tx2/internal/` prefix、source_range=`zword:0xADDR`，同现有 ingest 格式一致）。

**Parity delta（metric 分母变大，唔係退步）**：

| metric | Task K baseline | Task H post |
|---|---|---|
| zword entities（raw / unique） | 3707 / 2271 | 4363 / **2875** |
| parity metric | 0.9965（2263/2271） | **0.872**（2507/2875） |
| matched | 2263 | 2507（+244） |
| RENAMED | 0 | 21 |
| STUBBED | 416 | 470（+54） |
| MISSING | 8 | 347（+339） |
| artifacts unmatched | 4 | 11 |
| HOT gaps | 98 | 109（+11） |
| COLD gaps | 262 | 634 |

解讀：舊 0.9965 係計緊「2271 個已知符號」；656 個之前根本冇入 graph，所以 never counted。
而家 604 個新符號入到 graph，244 個即刻 matched（Go 其實有 impl，只是舊 ingest 無 name 對唔到），
**412 個真 gap**（339 MISSING＋54 STUBBED＋21 RENAMED fuzzy＝ mostly unattributed/main.* 同 closure 類）。
unattributed module 由 291→717（656 新符號大部分無 pkg prefix → unattributed）。

**新 HOT 工單（11 個，real-client reachable — 往後 task 用）**：
- `worldclock.ClockFile` 0x820b40 / `worldclock.Reset` 0x821540 / `worldclock.Reset.func1` 0x821600 / `worldclock.nowMs` 0x8217a0 / `worldclock.savePersisted` 0x820f80 — worldclock persist/clock 成組 STUBBED
- `actcode.New` 0x7d41a0 / `actcode.NewGen` 0x7d34a0 / `actcode.(*Gen).Next` 0x7d3600 / `actcode.(*Gen).one` 0x7d3980 — actcode Gen 成組 STUBBED
- `main.(*wsConn).Close` 0x881e80（tw2gm websocket）
- `main.(*phase).String` 0x52b880

**新 COLD 大头**：334 unattributed MISSING（tw2native main.* UI functions — app.blit/canvas.disc/createEdits 等 71 個、
tw2actcodeq 19、tw2cluster 18、server actCode* 13、tw2ctl 8）— tw2native 係 client-side UI binary，server E2E 行唔佢，COLD 合理。

---

## Task H2 delta — 11 個 HOT 工單填實（commit 1d61b6f + 5f56a8d）

Task H 曝露嘅 11 個 HOT gap 全部由 zword decompile port 真 body、搬離 `stubs.go`：

| 符號 | ORIG addr | Go 新位置 | body 來源 |
|---|---|---|---|
| `worldclock.ClockFile` | 0x820b40 | `internal/worldclock/clock.go:74` | env `TW2_WORLD_CLOCK_FILE`(TrimSpace) else `Join(root,"worldclock.json")`；root 係 pkg global（二進位 g_197f5e0/e8），init 由 `TW2_ROOT` seed |
| `worldclock.nowMs` | 0x8217a0 | `internal/worldclock/clock.go:60` | `force>0`→force；else env `TW2_WORLD_NOW_MS`(TrimSpace,ParseInt 10/64,>0)；else wall ms |
| `worldclock.savePersisted` | 0x820f80 | `internal/worldclock/clock.go:108` | `MarshalIndent(""," ")` JSON `{worldStartMs int64, startedAtLocal 本地"2006-01-02 15:04:05", note ""}`；rate 唔持久化（同二進位） |
| `worldclock.Reset` | 0x821540 | `internal/worldclock/clock.go:150` | `mu.Lock; defer unlock(Reset.func1 @0x821600); startMs = 0` |
| `worldclock.Reset.func1` | 0x821600 | `internal/worldclock/clock.go:150` | unlock thunk（Go `defer func(){mu.Unlock()}()`） |
| `actcode.NewGen` | 0x7d34a0 | `internal/actcode/gen.go:38` | `crypto/rand` 32B key → AES-256（rand，同二進位不可重現）；`NewGenSeed`=sha256(seed) 決定性（tx2seed） |
| `actcode.(*Gen).Next` | 0x7d3600 | `internal/actcode/gen.go:65` | n>0 + length clamp [8,32]，map-dedup batch |
| `actcode.(*Gen).one` | 0x7d3980 | `internal/actcode/gen.go:94` | seq++；16B block `{nanotime_lo32,0,seq,rand4}`(rand)/`sha256(key‖seq)`(seeded)；AES-ECB；`alphabet[b>>3]` |
| `actcode.New` | 0x7d41a0 | `internal/actcode/manager.go:20` | nil db/log 拒；default daily<=0→30, hour>23→4, length∉[8,32]→16 |
| `main.(*wsConn).Close` | 0x881e80 | `cmd/tw2mini/wsconn.go:27` | mutex-guarded once-close；underlying `conn.Close()` 喺 lock 外 |
| `main.(*phase).String` | 0x52b880 | `cmd/tw2cluster/phase.go:23` | 0=down 1=starting 2=up 3=unhealthy 4=FATAL default `?` |

附帶：`cluster/proxy/dropdata/logg` 嘅 `stubs.go`→`impl.go`（commit 5f56a8d，係真 impl 唔係 stub），
令 `String`/`Close` parity key 唔再被 stub-flag（清走 `main.(*phase).String`／`main.(*wsConn).Close`
同 `cluster.Kind.String`／`proxy.Manager.Close` 嘅 key collision）。

Golden tests：`worldclock/clock_test.go`（ClockFile env/join、savePersisted 格式、loadPersisted roundtrip、Reset 清零、nowMs 優先序）、
`actcode/gen_test.go`（shape+uniqueness、seeded 決定性序列、length clamp、seq 遞增、helpers）、
`cmd/tw2cluster/phase_test.go`、`cmd/tw2mini/wsconn_test.go`（once-close + 并发）。
`go test ./...` 全綠；regression `probe_orig_replay` **1333 幀 RX（≥1100）綠**，完整 login→world-entry flow，無 panic。

**Parity delta（Go entities 由 crg graph.db 全量 re-sync 到当前 235 master + 呢啲改動）**：

| metric | Task H baseline | Task H2 post |
|---|---|---|
| parity metric | 0.872 | 0.8723（flat） |
| matched | 2507 | 2508 |
| HOT gaps | **109** | **56（−53）** |
| COLD gaps | 634 | 486 |
| STUBBED | 470 | 262 |

11 個工單符號全部 MATCHED＋非 stub（triage `-`，唔再係 gap）。HOT −53 入面：11 係本任務直接填實，
其餘係 `stubs.go`→`impl.go` 改名清走 cluster/proxy/dropdata/logg 嘅 HOT String/Close 符號
（`Kind.String`/`ChatChannel.String`/`Node.Close`/`Registry.Close`/`Manager.Close`/`Logger.Close`/`DropTier.String` 等），
＋ Go entities re-sync 到当前 master（舊 postgres 係 12-16 嘅 stale airport snapshot）。
剩低 56 個 HOT gap 係其他 `stubs.go`（console/guidenpc/npcdata/skilldata/monsterdata/namefilter/team）＋ tw2native main.* UI closure（COLD 為主）。

**Parity delta（in-world wire audit，commit bd65724，2026-12-19）**：

| metric | Task H2 | in-world wire audit post |
|---|---|---|
| parity metric | 0.8723 | 0.8723（flat，無退步） |
| matched | 2508 | 2508 |
| HOT gaps | 56 | 56 |

本任務係 wire-byte 級修正（chan98Frame sub=02、0xed dynamic seq、0x0a u20 hi16
fam 0x20/0x40 constant 0x0200、fam 0x40 runs shape B、0x0c/0x0a seq 移除 &0xff mask），
全部有 origF capture byte-diff 證據（fr020 CCP 613B diff=0、fr022-028 storm、fr679-697
create-burst）。parity metric 不受影響（符號級比對，非 byte 級）。
probe_orig_replay **1388 幀 RX（≥1100）綠**。

## b801 dual-counter merge (61986f0, 2026-12-19)

| metric | baseline | current |
|---|---|---|
| parity metric | 0.8723 | 0.8723（flat，無退步） |
| matched | 2508 | 2508 |
| HOT gaps | 56 | 56 |

Fix: merged B801ChanCtr + AoiChanSeq into single contiguous u32 counter
matching ORIG onBaseApp(0x876780). origF 697-frame capture: ctr 0->673 no gap.
orig_replay: ctr 0x00->0x14 no gap. Go previously had two counters that
diverged after the AoI storm (storm only bumped AoiChanSeq, not B801ChanCtr).

Probe: 1389 frames RX (>=1100 green). Counter 0->1376 contiguous.
All 9c01 ACK ieId / 0x33 storm seq / e5-e7 entID / 9801 kind = counter mod 256.


## charlist pwd-gate wire (2026-12-19, sa-1 C-divergence fix)

| metric | baseline | current |
|---|---|---|
| parity metric | 0.8723 | 0.8723（flat，無退步） |
| matched | 2508 | 2508 |
| HOT gaps | 56 | 56 |

Fix: ORIG sendCharacterList pwd-gate（zword-v1.0 0x962a00 / v1.1 baseapp.go:3507-3550）
接埋 Go live path。Go 原本：enableEnt→sendCharacterListNow 無 gate；
sendCharacterList/gatePwdAfter/PwdGateDeferred 零調用者死代碼。而家：
有密碼帳號（credential 非空 + PwdOK=0 + TW2_PWD_GATE_MS>0，default 400ms）→
PwdGateDeferred=1 + PwdGateAtMs=UnixMilli + gatePwdAfter 計時器延遲 charlist；
無密碼→即時 sendCharacterListNow。onAccountLogin（0xC0）尾 Follow ORIG
baseapp.go:3460-3479：PwdOK/ActCodeOK=1、清 pending gate + elapsed log、
!SentCharList→sendCharacterList。onRequestCharList Follow baseapp.go:2928-2952
（CharListDedup + gated sendCharacterList）。a1 唔再 set PwdOK（ORIG a1 無此寫；
PwdOK 係 0xC0 先 set，u16 0x0101 @ sess+0xda）。

Probe（probe_orig_replay，acct v，single-session LAN-IP）：
- 無密碼（credential=''）：enableEnt +6ms 即收 0082/0081/0080(2)，1394 幀綠。
- 有密碼（credential 還原）：enableEnt +0ms 無 charlist，server log
  ★R195 口令門檻…**整組扣住**…兜底 400ms → +400ms ★R195 門檻兜底整組照發 →
  +405ms 收 0082x2/0081/0080(2)。ORIG field_dc pending 行為對拍成立。

## Run 2026-12-22 — fix/crash-43e12f-trailer-x（crash-43e12f 通道幀 trailer X 修復後重跑）

| metric | 前次（docs 記錄） | 本次 |
|---|---|---|
| parity metric | 0.8723（2508/2875） | **0.8744**（2514/2875，無退步） |
| matched | 2508 | 2514 |
| HOT gaps | 56 | 56 |

- 判定：**PASS**（0.8744 ≥ 前次 0.8723；無退步）。2026-12-18 原始基線 0.9952（2260/2271）係
  map DB 重指數前嘅分母（unique zword 2271），而家分母 2875，同 tool 但 baseline 唔可直接比；
  以同分母前次 0.8723 為 regression 參照。
- 本次改動：aoi_storm.go 四個 9c01 通道 builder trailer X u32 改為參數（sess.B8EchoTail
  客戶端 uplink tail 回顯）、BuildChanAttrRow/BuildChanAvatarUpdate seq 升 u32、
  server_login.go 七個呼叫點補參；protocol 測試全綠＋新增 crash43e12f_trailer_x_test.go
  回歸閘。full go test ./src/... 僅剩兩項 branch 既有問題（TestCheckBoatsLoopBodyGolden、
  TestNPCGoldenTickIdempotent ORIG-live hang），與本 diff 無關（pk-abcdc6c1 stash 驗證在案）。

---

## 2026-12-28 四缺陷票（docs/fix-log-20261228-four-defects.md）

- `tools/parity_diff.py`：**NOT_RUN** — 235 無 `map-pm-pg` 容器（`docker ps -a` 無此
  container；`docker start` 報 No such container），postgres `map_platform_dev`
  entities 表不可達。前輪 12-28 已實證該 DB public schema 0 tables；本票 blast
  radius 改用源碼級 callers 列舉（見 fix-log D4 節）。
- baseline 0.9952 無退化比對；push 後由 Qwen4 補跑。

---

## 2026-12-28 lifecycle 三修票（branch fix/lifecycle-triple-20261228）

- `tools/parity_diff.py`：**RUN** — map-pm-pg 容器已重啟（Exited(1) 6h → Up），
  經 `MAP_PM_PSQL="ssh 192.168.100.183 docker exec -i map-pm-pg psql …"` tunnel 行通。
- parity_metric **0.8828**（matched 2538 / zword_total 2875）≥ 前次 0.8744（同分母），
  判定：**PASS 無退步**。本票改動（EnvNotOff 值域、gate 300s idle reap、tw2cluster
  stop 按 pid+行程名收割）唔涉及 9c01/協議 builder，matched 變化屬源碼面常規浮動。
- blast radius（map_platform_dev, tx2-go-re entities, kind=call incoming）：
  sessionsSnapshot=15、dropSessionLocked=4、sweepSessions=0、sessionEntity=0、
  sessionSeq=0（graph 索引 revision 29fb79e8，早過本分支；ReapIdleSessions 未入圖）。
