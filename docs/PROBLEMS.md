# tx2-go-re Hidden Gaps / Problem Tracker

Source: zword decompile of tw2106serverc-v1.1 (2849 symbols, `extract/decompiled/*.c`)
vs Go reconstruction (`src/`). Each gap = something the Go tree stubs or guesses
that the original binary actually implements. Status updated as fixed.

Legend: OPEN = not started · IN-PROGRESS = agent porting · FIXED = ported+verified · BLOCKED

---

## G1 — CCP 617B blob field order (attribute panel)
**Gap**: `sendAvatarAttributes` builds `BuildCellPlayerAttrStream(attrCfg, vals1, vals2)`
with vals1={HP,SP,PP} GUESSED. Original 617B attr blob field order unknown.
Client attribute panel may render garbage (HP/MP/SP serialised wrong).
**zword**: `protocol--CellPlayerAttrOffsets.c`, `protocol--BuildCellPlayerAttrStream.c`,
`protocol--BuildCellPlayerAttrValues.c`, `protocol--BuildCellPlayerHeaderV.c`,
`protocol--AttrStreamBaseLen.c`
**Fix status**: IN-PROGRESS (golden decoded) — golden CCP FOUND: capture/vm-orig/frames.hex #013 len=621, decoded field-by-field ([u32 spaceID][6xf32 pos][155B attr blob w/ runs][u8 namelen+SeedChar][421B pickle tail]). REAL BUG FIXED: Go BuildCellPlayerAttrStream computed runs but never embedded them (567B all-zero -> 739B w/ r1,r2,es,pyEs,skill,soul per zword @0x7fba20). Go zword 78-row layout vs golden orig-cellapp 155B compact — byte-exact parity needs adopting orig format wholesale; structure verified by ccp_golden_test.go (TestGoldenCCPDecode + runs-embedded).
**Verify**: probe world entry, decode CCP frame bytes vs CellPlayerAttrOffsets; client attribute panel.

## G2 — AoI radius 150 interpretation + grid dispatch semantics
**Gap**: `aoiR2 = player^2 = 22500` GUESSED (aoi.xml player=150; radius vs diameter vs squared unknown).
My `dispatch()`/`aoiBroadcastPos`/`gridNotePair` design GUESSED (internal/aoi is types+stubs, 17 placeholders).
Neighbour visibility range may be 2-4x wrong.
**zword**: `server--__*Server.aoiEnter.c` (+func1..func16+), `aoi--__*Space.Add.c`,
`aoi--__*Space.Move.c`, `aoi--__*Space.Remove.c`, `aoi--__*Space.ObserversOf.c`,
`server--__*Server.aoiScanTick.c`, `server--__*Server.aoiSyncTick.c`
**Fix status**: IN-PROGRESS — real aoi.Space interest grid (Add/Move/Remove/reconcile seen+observers+forced) instantiated + mirrored on create/move/leave; radius RESOLVED: aoi.xml player=150 is METERS, XZ-sq-dist vs radius² so r²=22500 correct; inRange ported @0x7d88a0. Remaining: hook-driven dispatch switchover (aoiEnter still direct-scans worldValues).
**Verify**: two clients at known distance — when does createEntity/LeaveAoI fire; compare to aoi--Space.Add.

## G3 — Monster AI + navg pathfinding (372 monsters are statues)
**Gap**: 372 monsters spawn + createEntity delivered, but COMPLETELY FROZEN: no
idle/patrol/aggro/chase/attack/death/respawn. navg heightfield loader (26x26 terrain
chunks) stub — monsters can't walk terrain, Y fixed at spawn. `monsterAITick` body = `_ = e`.
**zword**: `server--__*Server.monsterAITick.c` (0xa3a080), `server--__*Server.monsterAIStep.c`
(0xa3a300), `server--__*Server.monsterAIStepPet.c`, `server--__*Server.monsterAggroScan.c`,
`server--__*Server.monsterCombatIdleTick.c`, `server--__*Server.gmSpawnMonsterAtYaw.c`,
`navgrid--Load.c` (0x93c320, 307 lines), `navgrid--Nav.Blocked.c`, `navgrid--Nav.Occupied.c`,
`navgrid--init.c`
**Fix status**: FIXED — monster patrol movement VERIFIED LIVE (gate process, eid 52/53/54 XZ wander across 10s ticks: 1156.9→1151.3→1156.1 etc, Y terrain-locked, n=372 all processes). Full AI ported @0xa3a080-0xa3e860 (tick/step/aggro/chase/patrol/leash/flee/attack/callHelp) + navgrid .navg loader. Caveat: navg terrain blocking is no-op until data/nav/*.navg exists (dir empty).
**Verify**: probe — monster Pos changes over ticks (patrol around anchor); client sees movement.

## G4 — Spawn point / respawn (birthplace)
**Gap**: player spawn anchor GUESSED = first NPC row pos. Original `BirthplaceByClientSpaceNo`
(birthplace by client space number) not ported. Respawn/death point unknown.
**zword**: `looks--BirthplaceByClientSpaceNo.c` (0x7eb4a0), `questdata--FixedSpawns.c`,
`questdata--SpawnMonsters.c`, `questdata--loadSpawn.c`
**Fix status**: IN-PROGRESS — selectCharacter now drops new chars at looks.BirthplaceByClientSpaceNo(space); all 9 birthplace rows extracted from original binary .data@0x1014c88 (jn=江南·流云渡 1582,1,-302 / zy=中原·沧漩渡 / bs=巴蜀·盐泉村; last six carry Pos(0,100,0) in original statics). Live spawn-position verification in probe pending.
**Verify**: fresh char enterWorld Pos == BirthplaceByClientSpaceNo(space) output.

## G5 — NPC dialog + quest chain (415 NPCs unclickable, 5848 quests unreachable)
**Gap**: NpcDialog handler ZERO. 415 NPCs render (typeNo->model) but clicking/talking does
nothing: no quest give/turn-in, no skill learning, no trading. 5848 quests (cq 1357 /
ring 661 / school 3830) all unreachable. guidenpc package = stubs.
**zword**: `guidenpc--*.c` (33 files: Catalog/ByPlaceID/ApplyOverride/ClearOverride/
TeleporterOf/...), `questdata--*.c` (25 files: FixedSpawns/SpawnMonsters/loadSpawn/...),
`server--__*Server.onNpcDialog*.c` / `server--*NpcTalk*.c` / `server--*QuestGive*.c` /
`server--*QuestTurnIn*.c` (grep server-- for npc/quest/dialog)
**Fix status**: FIXED (runtime-verified) — REAL BUG: IE 0x23 dispatch called sig-inferred stub (only appended len(body) to QuestFlags); now routes to onNpcDialogC2S (zword onQuestNpcTouchIE). Live probe (tools/probe_g5.py vs cluster-c 32400): NPC touch wire=0x8000002f spawn 47 老夫子 RingQuestNpc -> BuildNpcDialog method 0x51 opts=1; quest accept IE 0x25 [u32 wire][u16 qid=11 爱护花林] -> BuildAcceptQuest 0x52 + quest update 0x59; level gate live (q=1 req=10 rejected lv1). Remaining: dialog.sqlite 2392-row text grounding (currently generic guidenpc defaults), npc_dialog 0xA6 (BW-CKS) vs entClientMethod 0x51 (zword/Go) reconciliation.
**Verify**: probe C2S npc-dialog packet -> guidenpc Catalog -> quest offer; client dialog UI.

## G6 — worldclock day/night (dead)
**Gap**: `worldclock--Authoritative` decompiled but server zero consumption. TW2_TOD=1 env
set, no day/night cycle. Client sees fixed time.
**zword**: `worldclock--Authoritative.c`, `tw2map--askWorldClock.c`,
`cluster--WorldClockAck.Encode.c`, `cluster--WorldClockReq.Encode.c`,
`selfcheck--checkWorldclock.c`, `worldclock--*.c` (17 files)
**Fix status**: FIXED — worldclock LIVE: authoritative clock advancing (rate=1.0, elapsed 0s→5s→10s), BuildServerTime pushed to all players + phase-change log; askWorldClock registry→game WorldClockReq/Ack sync. Wired into Start() via ZwordPortWiring (was lazy).
**Verify**: server tick advances world clock; client time-of-day changes.

## G7 — Boats / dak(housing) / stalls / traders (all empty)
**Gap**: boatdata--* (8 funcs: AllCities/ByCity/FrontOf/Landing/Npcs/NumSpaces/Reachable/Total)
decompiled; tagged builders (BuildBoatTaggedPropsN/BuildDakTaggedPropsN/BuildStallSemi/
BuildSpanWare/BuildSystemTraderTaggedProps/BuildQuestNpcTaggedProps/BuildSkillMasterTaggedProps)
exist in Go; but NO spawn logic -> waterways/housing/market stalls/traders empty.
**zword**: `boatdata--*.c` (8), `server--__*Server.boat*.c`, `server--__*Server.dak*.c`,
`server--__*Server.stall*.c`, `server--__*Server.spanWare*.c`, `server--__*Server.trader*.c`
**Fix status**: BLOCKED-no-source — orig tw2server.exe strings reference boat_spawns.json/merchant_shops.json/dak_spawns.json/dak_paths.json/npc_spawns.json/drops.json but NONE shipped: searched v1.1 dist, VM server dir (ssh vm10022), VM tw2.db (tbl_Boatyard/Shoppe/SystemTrader/Dak/ShoppeMan all 0 rows), tx2 sqlite indexes, cdata 48 cq_* tables, client WDF. Orig server generated or dev-owned these; lost. LIVE: ensureWorldPropsSpawned no crash x10 procs, 'world props: boats=0 dak=0 stalls/traders=51' (51 from npcdata SystemTrader 桑老头 etc). boatdata--load ported (@0x7dbae0 encoding_json_Unmarshal {npcs,routes}, Npc stride 0x80). Shop wire opcodes per BW-CKS shop-wire-npc-store verified claim (cross-check vs Go dialogShop pending).
**Verify**: probe — boat/dak/stall createEntity frames appear in world.

## G8 — actcode gate (off in Go, on in original)
**Gap**: original account.xml actcode=1 (gate ON); Go TW2_ACTCODE=0 + no gate on login path.
tw2actcode process isolated. Registration/login ungate(d) (original gates by activation code).
**zword**: `actcode--*.c` (19: Manager.tick/Consume/Release/RefreshNow/scheduleNext/writeLogFile/
Bind/CountFree/New/NewGen/Normalize/...), `tw2actcode--*.c` (40), `tw2actcodeq--*.c` (53)
**Fix status**: FIXED — actcode gate fully ported (actCodeGate.c: db-error→reject, unbound→consumeFor, bound+empty→pass, bound+input→Normalize compare) + RUNTIME-VERIFIED (refresh/grant/consume/bind/query/admin API/tw2actcodeq client, 16→15 free on grant). Login hook wired (actCodeGateCheck before sendLoginStatus). TW2_ACTCODE=0 in conf-test (off by config, gate live when on).
**Verify**: login with actcode gate on -> rejects bad code; account.xml actcode=1 honoured.

## G9 — GM console (minimal in Go)
**Gap**: original GM console http://127.0.0.1:8081/gm (tw2gm.exe 14.6M, 53 decompiled files);
Go GM=18092 only serves /gm/mapimg/. Full GM backend (ban/teleport/spawn/mail/...) not ported.
**zword**: `tw2gm--*.c` (53), `console--*.c` (15)
**Fix status**: IN-PROGRESS — tw2gm real proxy ported (gmServer gather/mergedChars/mergedSpawned dedupe, postOne/pickTarget parity, accessLog, UI on 8081) + server_gm2.go in-process extras (teleport/ban/mail/zones/worldclock/npc-refresh/notice-broadcast/selfcheck) + GMExtraRoutes wired into gmMux. Standalone smoke-tested; in-server extras freshly mounted (needs live check).
**Verify**: GM HTTP console live (8081/gm or Go equivalent); commands work.

## G10 — Monster HP/exp/drop ungrounded
**Gap**: monsters.json has NO hp column; my 50+10*lv formula from gmSpawnMonster (sig-inferred
guess). loot.json (1591 monsters/2248 rows) decompiled but drop logic not ported (dropdata stubs).
exp rate_mul exp=2 set but exp gain path not ported.
**zword**: `dropdata--*.c` (12), `monsterdata--*.c` (12), `config--Attr*.c` (AttrBaseFinal/
AttrBaseForLevel/AttrGrowPct/AttrAddCost/AttrPointCost/...), `server--__*Server.monsterDeath*.c`,
`server--__*Server.expGain*.c` / `server--*GiveExp*.c`, `server--*DropLoot*.c`
**Fix status**: FIXED — rate_mul.xml fully ported (server_ratemul.go): exp/drop/atk/hp/dodge/cha_atk + tier normal/elite/boss parsed into mutex-guarded gRateMul (zword pattern: g_19d7708/g_19d7ed0/g_19d7ef0 globals). Wired: monster atk tier mul (monsterAttackDamageOf), monster HP HpBase tier mul (loadSpawnedOnce+gmSpawn), ExpMultiplier=exp from file + ExpNOfLv growth reads rateMulExpGrowth (not hardcoded 2.0), player dodge roll (pushCombatDodged), chaAtkMulDamage truncates min 1. Live boot: 'LoadRateMul: loaded data/rate_mul.xml exp=2 drop=1 atk=0.7 hp=0.7 dodge=0.1 cha_atk=10 (tiers atk 0.7/1/1.2 hp 0.7/1/1.2 dodge 0.1/0.2/0.3)'. Remaining: live kill->exp->loot cycle not exercised.
**Verify**: monster kill -> HP from config--AttrBase*, exp gained (rate_mul exp=2), loot dropped per loot.json.

## G11 — crg graph vs map-pm zword split (no unified original impact analysis)
**Gap**: crg call graph (5017 nodes) is Go-source only; zword 2849 symbols only in map-pm
symbol index (callers/callees/definition/references). dead-code/impact/flows query the Go
crg graph only — original symbols have NO call graph. No unified original+reconstruction impact.
**Fix**: build crg graph from decompiled C (or extend map-pm with flows/impact/dead-code).
**Fix status**: OPEN — crg call-graph (Go, 5017 nodes) vs map-pm zword symbol index (3707 symbols/20343 CALLS) remain two separate stores; no unified original-binary impact/flows/dead-code analysis yet. zword ingest done (repo tx2106serverc-zword 9034c7f4, IndexJob READY).
**Verify**: `code-review-graph dead-code/impact/flows` resolves original (zword) symbols.

## G12 — Single zone vs 16 zones (server.ini)
**Gap**: server.ini 16 zones (北京/上海/廣東... ports 32200-32800 step 40); Go runs single
zone (space 1) on 32200/32201. Client server-select UI (北京-满江红 etc.) sees one server.
zone->space routing not wired.
**zword**: `cluster--*.c` (111: zone/space routing), `tw2cluster--*.c` (54),
`config--*.c` (198: server.ini parse)
**Fix status**: IN-PROGRESS — 16-zone roster LIVE: data/server.ini present, "zones: 16 loaded" at boot; server_zone.go parses [zoneN]/zone=/name/space/port/base/ip + cluster.ini [zone] merge. Zone routing = roster + ports export (TW2_LOGIN_ADDR/TW2_BASE_ADDR) only; per-zone process spawn (cluster supervisor) not wired. Original GBK city names ride server.ini.
**Verify**: multi-zone cluster up; client server-select shows 16 zones; connect routes to right space.

---

## Probe-vs-real-client caveat (cross-cutting)
Everything above is verified with UDP probe (`/tmp/p2p.py`), NOT real tw2.exe. Real client
may hit rendering/CCP-parse/navg-terrain/dialog-UI issues the probe doesn't. Vincent to
live-test on VM Win10 (C:\tx2\game\tw2.exe) against 235 Go cluster (0.0.0.0:32200/32201).

## 656 skipped zword files
2849 .c files, 2193 have function.name (ingested); 656 skipped (group/init/closure files
e.g. actcode--group4.c, .func1 closures) — need zword re-run to name before ingest.

---
*Tracker created 2026-12-16. Agents: A (G1,G2,G3,G4,G10) · B (G5,G6,G7,G8,G9,G12). G11 = mainline (crg-from-C).*
