# Parity Report — zword ↔ Go ↔ ORIG（Task B，map_platform_dev 3-way graph）

> 生成：`tools/parity_diff.py`（primary source = postgres `map_platform_dev` @183 map-pm-pg；addresses 由 zword `source_range` 攞）
> ORIG `tw2106serverc-v1.1` `3ea7ae67` / Go `tx2-go-re` `1077a112` / zword `tx2106serverc-zword` `9034c7f4`

## Baseline metrics

| metric | value |
|---|---|
| ORIG entities（tx2/internal＋tx2106 filter） | 16585 |
| Go entities（raw / dedup） | 11482 / 6850 |
| zword entities（raw / dedup by name+addr） | 3707 / **2271** |
| **parity metric（matched/unique zword）** | **0.9965**（2263/2271） |
| RENAMED（fuzzy） | 0 |
| STUBBED（Go impl 喺 stubs.go） | 416 |
| MISSING | 8 |
| compiler artifacts（closure/init，unmatched） | 4 |
| **HOT gaps**（missing＋call-graph reachable） | **98** |
| COLD gaps | 262 |
| call edges | 78494（zword-reachable 180、Go-reachable 883） |

Parity metric = matched/unique zword symbols —— baseline，往後每 wave 重跑呢個 tool 計 progress。

aoci-code cross-check（183:3001 `aoci_search scope=code`）：top hot symbols（onServerIE / startBusiness / dispatchIE / onBaseAppPacketLocked / claimSessionForBaseApp / Space.neighborsLocked / dropdata.load）全部 **0 curated Entries** —— 無现成知識可 link；已記入 PROBLEMS G11 resolved 段落，往後有 Entry 先補 link。

## Per-module matrix

| module | ORIG | zword | zword(real) | Go | matched | RENAMED | STUBBED | MISSING | miss-COLD |
|---|---|---|---|---|---|---|---|---|---|
| server | 8099 | 820 | 820 | 6463 | 820 | 0 | 0 | 0 | 0 |
| unattributed | 0 | 291 | 291 | 0 | 290 | 0 | 44 | 1 | 1 |
| config | 1552 | 198 | 150 | 778 | 195 | 0 | 44 | 3 | 3 |
| protocol | 792 | 180 | 174 | 654 | 179 | 0 | 6 | 1 | 1 |
| store | 873 | 177 | 176 | 785 | 177 | 0 | 4 | 0 | 0 |
| selfcheck | 190 | 93 | 91 | 144 | 93 | 0 | 0 | 0 | 0 |
| cluster | 509 | 84 | 83 | 545 | 84 | 0 | 80 | 0 | 0 |
| remotedb | 337 | 67 | 65 | 255 | 66 | 0 | 11 | 1 | 1 |
| itemdata | 177 | 47 | 42 | 256 | 47 | 0 | 2 | 0 | 0 |
| miniclient | 140 | 36 | 35 | 153 | 36 | 0 | 2 | 0 | 0 |
| guidenpc | 128 | 33 | 32 | 76 | 33 | 0 | 32 | 0 | 0 |
| team | 149 | 33 | 33 | 154 | 33 | 0 | 29 | 0 | 0 |
| skilldata | 113 | 27 | 26 | 82 | 25 | 0 | 20 | 2 | 2 |
| questdata | 88 | 25 | 25 | 70 | 25 | 0 | 23 | 0 | 0 |
| aoi | 120 | 20 | 20 | 96 | 20 | 0 | 3 | 0 | 0 |
| other | 2395 | 16 | 16 | 0 | 16 | 0 | 16 | 0 | 0 |
| boatdata | 44 | 12 | 12 | 36 | 12 | 0 | 10 | 0 | 0 |
| dropdata | 46 | 12 | 12 | 48 | 12 | 0 | 9 | 0 | 0 |
| monsterdata | 45 | 12 | 11 | 54 | 12 | 0 | 8 | 0 | 0 |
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
| 18 | `tRows.Next` | actcode | STUBBED | 0x535040 | `tx2/internal/actcode.(*Gen).Next` |
| 19 | `boatdata.load` | boatdata | STUBBED | 0x7dbae0 | `tx2/internal/itemdata.load` |
| 20 | `boatdata.load.func1` | boatdata | STUBBED | 0x7dc420 | `tx2/internal/itemdata.load` |
| 21 | `boatdata.load.func2` | boatdata | STUBBED | 0x7dc3c0 | `tx2/internal/itemdata.load` |
| 22 | `cellmap.New` | cellmap | STUBBED | 0x822760 | `tx2/internal/actcode.New` |
| 23 | `QuestPool` | dropdata | STUBBED | 0x8199a0 | `tx2/internal/dropdata.QuestPool` |
| 24 | `dropdata.DropTier.String` | dropdata | STUBBED | 0x818620 | `internal/reflectlite.(*Kind).String` |
| 25 | `dropdata.EquipRateBps` | dropdata | STUBBED | 0x8188a0 | `tx2/internal/dropdata.EquipRateBps` |
| 26 | `dropdata.MiscRateBps` | dropdata | STUBBED | 0x8187e0 | `tx2/internal/dropdata.MiscRateBps` |
| 27 | `dropdata.SoulRateBps` | dropdata | STUBBED | 0x818700 | `tx2/internal/dropdata.SoulRateBps` |
| 28 | `dropdata.load` | dropdata | STUBBED | 0x818960 | `tx2/internal/itemdata.load` |
| 29 | `dropdata.loadQuestNeed` | dropdata | STUBBED | 0x818e20 | `tx2/internal/dropdata.loadQuestNeed` |
| 30 | `dropdata.mergeQuestNeed` | dropdata | STUBBED | 0x8192a0 | `tx2/internal/dropdata.mergeQuestNeed` |
| 31 | `guidenpc.applyOverrideTo` | guidenpc | STUBBED | 0x7e54c0 | `tx2/internal/guidenpc.applyOverrideTo` |
| 32 | `guidenpc.load` | guidenpc | STUBBED | 0x7e0fe0 | `tx2/internal/itemdata.load` |
| 33 | `guidenpc.load.func1` | guidenpc | STUBBED | 0x7e31a0 | `tx2/internal/itemdata.load` |
| 34 | `guidenpc.load.func2` | guidenpc | STUBBED | 0x7e3140 | `tx2/internal/itemdata.load` |
| 35 | `itemdata.load` | itemdata | STUBBED | 0x7e7c80 | `tx2/internal/itemdata.load` |
| 36 | `itemtips.ByAttrib` | itemtips | STUBBED | 0x7e63e0 | `tx2/internal/itemtips.ByAttrib` |
| 37 | `itemtips.load` | itemtips | STUBBED | 0x7e6180 | `tx2/internal/itemdata.load` |
| 38 | `monsterdata.load` | monsterdata | STUBBED | 0x7ebd80 | `tx2/internal/itemdata.load` |
| 39 | `monsterdata.loadDocSkills` | monsterdata | STUBBED | 0x7ec620 | `tx2/internal/monsterdata.loadDocSkills` |
| 40 | `monsterdata.loadDocSkills.func1` | monsterdata | STUBBED | 0x7ec3e0 | `tx2/internal/monsterdata.loadDocSkills` |
| 41 | `monsterdata.loadProtoSkills` | monsterdata | STUBBED | 0x7ec380 | `tx2/internal/monsterdata.loadProtoSkills` |
| 42 | `monsterdata.loadProtoSkills.func1` | monsterdata | STUBBED | 0x7ec160 | `tx2/internal/monsterdata.loadProtoSkills` |
| 43 | `navgrid.Load` | navgrid | STUBBED | 0x93c320 | `tx2/internal/itemdata.load` |
| 44 | `npcdata.load` | npcdata | STUBBED | 0x7ed2a0 | `tx2/internal/itemdata.load` |
| 45 | `npcdata.loadInto` | npcdata | STUBBED | 0x7ed3e0 | `tx2/internal/npcdata.loadInto` |
| 46 | `npcdata.validateEntity` | npcdata | STUBBED | 0x7edc60 | `tx2/internal/npcdata.validateEntity` |
| 47 | `Db.Close` | other | STUBBED | 0x771da0 | `internal/poll.(*FD).Close` |
| 48 | `Logger.Close` | other | STUBBED | 0x531a60 | `internal/poll.(*FD).Close` |
| 49 | `Logger.Error` | other | STUBBED | 0x530f60 | `internal/poll.(*DeadlineExceededError).Error` |
| 50 | `Manager.Close` | other | STUBBED | 0x7f9b60 | `internal/poll.(*FD).Close` |
| 51 | `Node.Close` | other | STUBBED | 0x4e18c0 | `internal/poll.(*FD).Close` |
| 52 | `Registry.Close` | other | STUBBED | 0x50aa40 | `internal/poll.(*FD).Close` |
| 53 | `Server.Close` | other | STUBBED | 0x538280 | `internal/poll.(*FD).Close` |
| 54 | `Store.Close` | other | STUBBED | 0x783f40 | `internal/poll.(*FD).Close` |
| 55 | `Tunnel.close` | other | STUBBED | 0x7fade0 | `internal/poll.(*FD).Close` |
| 56 | `errStateTableT.Error` | other | STUBBED | 0x8202a0 | `internal/poll.(*DeadlineExceededError).Error` |
| 57 | `tConn.Close` | other | STUBBED | 0x534060 | `internal/poll.(*FD).Close` |
| 58 | `tRows.Close` | other | STUBBED | 0x535020 | `internal/poll.(*FD).Close` |
| 59 | `tStmt.Close` | other | STUBBED | 0x5349c0 | `internal/poll.(*FD).Close` |
| 60 | `questdata.load` | questdata | STUBBED | 0x81ae40 | `tx2/internal/itemdata.load` |
| 61 | `questdata.loadBonus` | questdata | STUBBED | 0x81b160 | `tx2/internal/questdata.loadBonus` |
| 62 | `questdata.loadBonusExp` | questdata | STUBBED | 0x81b3e0 | `tx2/internal/questdata.loadBonusExp` |
| 63 | `questdata.loadFixed` | questdata | STUBBED | 0x81c520 | `tx2/internal/questdata.loadFixed` |
| 64 | `questdata.loadHenshin` | questdata | STUBBED | 0x81c840 | `tx2/internal/questdata.loadHenshin` |
| 65 | `questdata.loadItems` | questdata | STUBBED | 0x81b660 | `tx2/internal/questdata.loadItems` |
| 66 | `questdata.questItems` | questdata | STUBBED | 0x81baa0 | `tx2/internal/questdata.questItems` |
| 67 | `u32` | remotedb | STUBBED | 0x535540 | `tx2/internal/remotedb.(*br).u32` |
| 68 | `u64` | remotedb | STUBBED | 0x535600 | `tx2/internal/remotedb.(*br).u64` |
| 69 | `skilldata.errStateTableT.Error` | skilldata | STUBBED | 0x81f7a0 | `internal/poll.(*DeadlineExceededError).Error` |
| 70 | `skilldata.load` | skilldata | STUBBED | 0x81d960 | `tx2/internal/itemdata.load` |
| 71 | `skilldata.load.func1` | skilldata | STUBBED | 0x81d800 | `tx2/internal/itemdata.load` |
| 72 | `skilldata.loadFormSet` | skilldata | STUBBED | 0x81e680 | `tx2/internal/skilldata.loadFormSet` |
| 73 | `skilldata.loadFormSet.func1` | skilldata | STUBBED | 0x81e520 | `tx2/internal/skilldata.loadFormSet` |
| 74 | `skilldata.loadPetBeast` | skilldata | STUBBED | 0x81d7a0 | `tx2/internal/skilldata.loadPetBeast` |
| 75 | `skilldata.loadPetBeast.func1` | skilldata | STUBBED | 0x81d560 | `tx2/internal/skilldata.loadPetBeast` |
| 76 | `skilldata.loadSoul` | skilldata | STUBBED | 0x81dd00 | `tx2/internal/skilldata.loadSoul` |
| 77 | `skilldata.loadSoul.func1` | skilldata | STUBBED | 0x81db80 | `tx2/internal/skilldata.loadSoul` |
| 78 | `skilldata.loadStates` | skilldata | STUBBED | 0x81f520 | `tx2/internal/skilldata.loadStates` |
| 79 | `skilldata.loadStates.func1` | skilldata | STUBBED | 0x81eee0 | `tx2/internal/skilldata.loadStates` |
| 80 | `stonedata.load` | stonedata | STUBBED | 0x829e00 | `tx2/internal/itemdata.load` |
| 81 | `Registry.Do` | team | STUBBED | 0x4fe020 | `tx2/internal/team.(*Registry).Do` |
| 82 | `Rename` | team | STUBBED | 0x505cc0 | `internal/syscall/windows.Rename` |
| 83 | `textenc.DecodeGBK` | textenc | STUBBED | 0x7663c0 | `tx2/internal/textenc.DecodeGBK` |
| 84 | `textenc.EncodeGBK` | textenc | STUBBED | 0x766620 | `tx2/internal/textenc.EncodeGBK` |
| 85 | `textenc.decodeWith` | textenc | STUBBED | 0x766520 | `tx2/internal/textenc.decodeWith` |
| 86 | `textenc.encodeBestEffort` | textenc | STUBBED | 0x7668a0 | `tx2/internal/textenc.encodeBestEffort` |
| 87 | `ChatChannel.String` | unattributed | STUBBED | 0x57a700 | `internal/reflectlite.(*Kind).String` |
| 88 | `Envelop.Err` | unattributed | STUBBED | 0x4dea00 | `tx2/internal/cluster.(*Envelop).Err` |
| 89 | `Kind.String` | unattributed | STUBBED | 0x7da440 | `internal/reflectlite.(*Kind).String` |
| 90 | `Logger.rollLocked` | unattributed | STUBBED | 0x530a80 | `tx2/internal/logg.(*Logger).rollLocked` |
| 91 | `Logger.rotate` | unattributed | STUBBED | 0x5300e0 | `tx2/internal/logg.(*Logger).rotate` |
| 92 | `Logger.write` | unattributed | STUBBED | 0x530b80 | `internal/poll.(*FD).Write` |
| 93 | `Registry.Rename` | unattributed | STUBBED | 0x505cc0 | `internal/syscall/windows.Rename` |
| 94 | `logg.parseInt` | logg | STUBBED | 0x5308e0 | `tx2/internal/logg.parseInt` |
| 95 | `logg.New` | logg | STUBBED | 0x52fc00 | `tx2/internal/actcode.New` |
| 96 | `logg.envIntDefault` | logg | STUBBED | 0x530a00 | `tx2/internal/logg.envIntDefault` |
| 97 | `rollLocked` | logg | STUBBED | 0x530a80 | `tx2/internal/logg.(*Logger).rollLocked` |
| 98 | `rotate` | logg | STUBBED | 0x5300e0 | `tx2/internal/logg.(*Logger).rotate` |

## COLD gaps（selfcheck/tooling/remotedb 冷路 — deprioritize）

- **cluster**（75）: `AsCharOnline`, `Envelop.AsChatBcast`, `Envelop.AsChatFwd`, `Envelop.AsFriendTP`, `Envelop.AsHelloAck`, `Envelop.AsProbe`, `Envelop.AsProbeAck`, `Envelop.AsSessionGrant`, `Envelop.AsSessionMigrate`, `Envelop.AsSessionMigrateAck`, `Envelop.AsShutdown`, `Envelop.AsStats`, `Envelop.AsSvcChange`, `Envelop.AsTeamAsk`, `Envelop.AsTeamReq`, `Envelop.AsTeamRoster`, `Envelop.AsTeamRst`, `Envelop.AsWorldClockAck`, `Envelop.AsWorldClockReq`, `Node.handleDown`, `Node.handshake`, `Probe`, `Registry.Broadcast`, `Registry.BroadcastAll`, `Registry.ForwardTo`, `Registry.OnChange`, `Registry.broadcastExcept`, `Registry.dropByID`, `Registry.register`, `ReportStats`, `Send`, `ServiceOf`, `Services`, `cluster.Beat`, `cluster.BeatAge`, `cluster.CharOnline.Encode`, `cluster.ChatBcast.Encode`, `cluster.ChatFwd.Encode`, `cluster.Dial`, `cluster.Dial.func1`, `cluster.Dial.func2`, `cluster.DialRetry`, `cluster.FriendTP.Encode`, `cluster.Hello.Encode`, `cluster.HelloAck.Encode`, `cluster.NewRegistry`, `cluster.Parse`, `cluster.Probe.Encode`, `cluster.ProbeAck.Encode`, `cluster.QueryAck.Encode` ＋25
- **unattributed**（38）: `CharOnline`, `ChatBcast`, `HelloAck`, `Manager.NewTunnel`, `Manager.TunnelByTag`, `Manager.readClients`, `Manager.route`, `Manager.sweepLoop`, `Nav.Occupied`, `Node.Probe`, `Node.ReportStats`, `Node.Send`, `Node.ServiceOf`, `Node.Services`, `Node.pingLoop`, `Node.readLoop`, `Node.reconnectLoop`, `QueryAck`, `Registry.RejectAsk`, `Registry.Report`, `Registry.Retreat`, `Registry.RosterOf`, `Registry.SetAssign`, `Registry.TeamOf`, `Registry.setStats`, `Registry.snapshotLocked`, `Registry.sweepLoop`, `Registry.touch`, `Registry.unbindLocked`, `SessionGrant`, `SessionMigrateAck`, `SvcChange`, `TeamAsk`, `TeamRoster`, `TeamRst`, `WorldClockAck`, `attackRoll`, `nopLogger`
- **team**（27）: `ApplyCount`, `Registry.AppliesOf`, `Registry.CancelApply`, `Registry.Disband`, `Registry.Forget`, `Registry.Invite`, `Registry.Kick`, `Registry.PickApply`, `Registry.checkJoinable`, `Registry.effectLocked`, `Registry.keyOfLocked`, `Registry.leaveMemberLocked`, `Registry.migrateLocked`, `Registry.moveApplyLocked`, `Registry.newTeamLocked`, `Registry.refOfLocked`, `Registry.refreshMemberLocked`, `RejectAsk`, `Retreat`, `RosterOf`, `SetAssign`, `putProfLocked`, `team.SnapshotOf`, `team.Team.hasKey`, `team.dedupSpaces`, `team.dedupSpaces.func1`, `unbindLocked`
- **guidenpc**（26）: `guidenpc.ApplyOverride`, `guidenpc.ByPlaceID`, `guidenpc.Catalog`, `guidenpc.Catalog.func1`, `guidenpc.ClearOverride`, `guidenpc.DirOf`, `guidenpc.DirOf.func1`, `guidenpc.EntityTypeOfFunction`, `guidenpc.FamilyCapsOf`, `guidenpc.InertOverrides`, `guidenpc.InertOverrides.func1`, `guidenpc.LoadOverrides`, `guidenpc.LoadOverrides.func1`, `guidenpc.ModelCandidates`, `guidenpc.ModelCandidates.func1`, `guidenpc.ModelOfShot`, `guidenpc.ModelOfTypeNo`, `guidenpc.OfSpace`, `guidenpc.OverrideOf`, `guidenpc.OverrideOf.func1`, `guidenpc.Overrides`, `guidenpc.Overrides.func1`, `guidenpc.Rows`, `guidenpc.ShopOf`, `guidenpc.TeleporterOf`, `guidenpc.ovSaveLocked`
- **questdata**（15）: `questdata.AllIDs`, `questdata.BonusExp`, `questdata.BonusItems`, `questdata.BonusMoney`, `questdata.FixedSpawns`, `questdata.GainItems`, `questdata.HenshinAll`, `questdata.HenshinFromList`, `questdata.HenshinOf`, `questdata.HenshinQuestName`, `questdata.HenshinTimeLimitOf`, `questdata.NeedItems`, `questdata.NeedMonsters`, `questdata.RewardPairs`, `questdata.SpawnMonsters`
- **itemrepair**（10）: `CalcRpr`, `itemrepair.ApplySimple`, `itemrepair.CanRepair`, `itemrepair.CanResume`, `itemrepair.EndureLabel`, `itemrepair.EndurePercent`, `itemrepair.Fix`, `itemrepair.MaxOf`, `itemrepair.RepairCostGems`, `itemrepair.gemFactor`
- **proxy**（10）: `Manager.BindClient`, `NewTunnel`, `Tunnel.Client`, `Tunnel.forward`, `Tunnel.readMap`, `TunnelByTag`, `proxy.addrKey`, `proxy.loginRequestID`, `proxy.pktBrief`, `readClients`
- **skilldata**（10）: `skilldata.FormStateIDs`, `skilldata.FormStateOf`, `skilldata.IsFormState`, `skilldata.LevelOf`, `skilldata.MagicFieldFidOf`, `skilldata.MagicIDOf`, `skilldata.ParseMight`, `skilldata.PetNOOf`, `skilldata.loadMutex`, `skilldata.loadMutex.func1`
- **remotedb**（8）: `Manager.Addr`, `Manager.Listen`, `Registry.Listen`, `Server.Addr`, `Server.Listen`, `Server.release`, `Stats`, `writeBuffer.stats`
- **boatdata**（7）: `boatdata.AllCities`, `boatdata.ByCity`, `boatdata.FrontOf`, `boatdata.Npcs`, `boatdata.NumSpaces`, `boatdata.Reachable`, `boatdata.Traffic`
- **dakdata**（6）: `dakdata.AllNums`, `dakdata.ByNum`, `dakdata.EdgeSrcs`, `dakdata.OwnTattleStats`, `dakdata.PathsDst`, `dakdata.PathsFor`
- **leveldata**（4）: `leveldata.ApplyExp`, `leveldata.Normalize`, `leveldata.Threshold`, `leveldata.ToLocal`
- **namefilter**（3）: `namefilter.Check`, `namefilter.loadExtra`, `namefilter.loadExtra.func1`
- **aoi**（2）: `Registry.leaveLocked`, `Space.leaveLocked`
- **looks**（2）: `looks.BirthplaceByClientSpaceNo`, `looks.PhysiqueFromCreate`
- **monsterdata**（2）: `Monster.EffStar`, `monsterdata.ProtoSkills`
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
