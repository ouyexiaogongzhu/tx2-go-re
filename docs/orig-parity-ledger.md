# ORIG 復刻台帳

total=181 up=36 down=145 unclassified=0 verified=0 inferred=181

## world

| key | dir | recorded | class | handler | status | feature | evidence |
|---|---|---|---|---|---|---|---|
| 0001|6 | up | 4 | other:onBaseAppPacket | src/internal/server/server_login.go:221 | inferred | startBusiness login packet | src:src/internal/server/server_login.go:221|golden:capture/golden-session-1222/analysis/frames.json:t=341.789 |
| 0401|6 | up | 1 | unknown | — | inferred | login keepalive (ORIG silent, no reply) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:225|golden:capture/golden-session-1222/analysis/frames.json:t=341.679 |
| a100|163 | up | 1 | dispatch:onLoginPacket | src/internal/server/server_login.go:28 | inferred | login packet dispatch (onLoginPacket) | src:src/internal/server/server_login.go:28 |
| b801|10 | up | 404 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | onB8Channel (dispatch) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|10 |
| b801|19 | up | 6 | dispatch:enableEnt | src/internal/server/server_login.go:886 | inferred | enableEnt (dispatch) | src:src/internal/server/server_login.go:886|golden:capture/golden-session-1222/analysis/frames.json:b801|19 |
| b801|31 | up | 2620 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|31 |
| b801|35 | up | 2 | dispatch:onCreateRoleWrapped | src/internal/server/server_login.go:3738 | inferred | onCreateRoleWrapped (dispatch) | src:src/internal/server/server_login.go:3738|golden:capture/golden-session-1222/analysis/frames.json:b801|35 |
| b801|39 | up | 24872 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|39 |
| b801|48 | up | 78 | dispatch:onAccountLogin | src/internal/server/server_login.go:1630 | inferred | onAccountLogin (dispatch) | src:src/internal/server/server_login.go:1630|golden:capture/golden-session-1222/analysis/frames.json:b801|48 |
| b801|50 | up | 20 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|50 |
| b801|58 | up | 88 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|58 |
| b801|68 | up | 14 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|68 |
| b801|688 | up | 2 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | onB8Channel (dispatch) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|688 |
| b801|69 | up | 20 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|69 |
| b801|72 | up | 8 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|72 |
| b801|745 | up | 2 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | onB8Channel (dispatch) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|745 |
| b801|75 | up | 2 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|75 |
| b801|77 | up | 598 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|77 |
| b801|84 | up | 2 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|84 |
| b801|86 | up | 40 | opaque-ack | src/internal/server/server_login.go:598 | inferred | b8 reliable-channel ack echo (opaque) | src:src/internal/server/server_login.go:598|golden:capture/golden-session-1222/analysis/frames.json:b801|86 |
| f754|8 | up | 2151 | unknown | — | inferred | f754 W2RDP-internal heartbeat | golden:capture/golden-session-1222/analysis/frames.json:f754|golden:docs/golden-census.md:42 |
| 0005 | down | 4 | dispatch:resetEntities | — | inferred | resetEntities (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:0005 |
| 0006 | down | 6 | dispatch:createBasePlayer | — | inferred | createBasePlayer (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:0006 |
| 0007 | down | 4 | dispatch:createCellPlayer | — | inferred | createCellPlayer (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:0007 |
| 0008 | down | 8 | dispatch:spaceData | — | inferred | spaceData (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:0008 |
| 000f | down | 4 | unknown | — | inferred | leaveAoI (0x0f) at map transition | decomp:re/decomp/tw2server/protocol.BuildLeaveAoI__7fe780.c:1|golden:behavior-cases.json:seg-06 |
| 0080 | down | 10 | dispatch:loginReply | — | inferred | loginReply (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:0080 |
| 0081 | down | 4 | dispatch:characterCount | — | inferred | characterCount (dispatch; P1 fixture 角見 docs/superpowers/p1-fixture-char.md) | golden:capture/golden-session-1222/analysis/frames.json:0081 |
| 0082 | down | 10 | dispatch:characterDetail | — | inferred | characterDetail (dispatch; P1 fixture 角見 docs/superpowers/p1-fixture-char.md) | golden:capture/golden-session-1222/analysis/frames.json:0082 |
| 00d3 | down | 2 | unknown | — | inferred | self roleName (dataID 19, GBK name) | src:src/internal/server/server_login.go:2435|golden:behavior-cases.json:seg-03 |
| 00d6 | down | 2 | unknown | — | inferred | self aspect/appearance (dataID 22) | src:src/internal/server/server_login.go:2435|golden:behavior-cases.json:seg-03 |
| 00d7 | down | 2 | unknown | — | inferred | self physique (dataID 23, sex/school) | src:src/internal/server/server_login.go:2435|golden:behavior-cases.json:seg-03 |
| 9801|10 | down | 386 | dispatch:chan98Frame | src/internal/server/server_login.go:358 | inferred | 9801 push frame (post-claim) | src:src/internal/server/server_login.go:358|golden:capture/golden-session-1222/analysis/frames.json:9801|10 |
| 9801|39 | down | 2 | unknown | — | inferred | 9801 push kind=0x33 (space/pos floats 706.55,135.5) at map transition | golden:behavior-cases.json:seg-06|golden:capture/golden-session-1222/analysis/frames.json:t=862.722 |
| 9c01|0a|48 | down | 6 | dispatch:createEntity | — | inferred | createEntity type=0x48 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|48 |
| 9c01|0a|50 | down | 42 | dispatch:createEntity | — | inferred | createEntity type=0x50 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|50 |
| 9c01|0a|51 | down | 272 | dispatch:createEntity | — | inferred | createEntity type=0x51 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|51 |
| 9c01|0a|52 | down | 10 | dispatch:createEntity | — | inferred | createEntity type=0x52 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|52 |
| 9c01|0a|53 | down | 234 | dispatch:createEntity | — | inferred | createEntity type=0x53 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|53 |
| 9c01|0a|55 | down | 140 | dispatch:createEntity | — | inferred | createEntity type=0x55 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|55 |
| 9c01|0a|57 | down | 42 | dispatch:createEntity | — | inferred | createEntity type=0x57 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|57 |
| 9c01|0a|59 | down | 104 | dispatch:createEntity | — | inferred | createEntity type=0x59 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|59 |
| 9c01|0a|60 | down | 6 | dispatch:createEntity | — | inferred | createEntity type=0x60 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|60 |
| 9c01|0a|61 | down | 100 | dispatch:createEntity | — | inferred | createEntity type=0x61 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|61 |
| 9c01|0a|62 | down | 8 | dispatch:createEntity | — | inferred | createEntity type=0x62 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|62 |
| 9c01|0a|63 | down | 58 | dispatch:createEntity | — | inferred | createEntity type=0x63 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|63 |
| 9c01|0a|64 | down | 6 | dispatch:createEntity | — | inferred | createEntity type=0x64 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|64 |
| 9c01|0a|65 | down | 62 | dispatch:createEntity | — | inferred | createEntity type=0x65 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|65 |
| 9c01|0a|67 | down | 26 | dispatch:createEntity | — | inferred | createEntity type=0x67 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|67 |
| 9c01|0a|69 | down | 8 | dispatch:createEntity | — | inferred | createEntity type=0x69 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|69 |
| 9c01|0a|78 | down | 22 | dispatch:createEntity | — | inferred | createEntity type=0x78 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|78 |
| 9c01|0a|80 | down | 14 | dispatch:createEntity | — | inferred | createEntity type=0x80 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|80 |
| 9c01|0a|94 | down | 4 | dispatch:createEntity | — | inferred | createEntity type=0x94 | golden:capture/golden-session-1222/analysis/frames.json:9c01|0a|94 |
| 9c01|0b|158 | down | 12 | unknown | — | inferred | createEntityDetailed (0x0b) entity+roleName | decomp:re/CLIENT-WIRE-CHEATSHEET.md:30|golden:capture/golden-session-1222/analysis/frames.json:GBK=顶顶顶顶地方 |
| 9c01|0b|169 | down | 4 | unknown | — | inferred | createEntityDetailed (0x0b) entity+roleName | decomp:re/CLIENT-WIRE-CHEATSHEET.md:30|golden:capture/golden-session-1222/analysis/frames.json:GBK=顶顶顶顶地方 |
| 9c01|0c|21 | down | 1164 | dispatch:enterAoI | — | inferred | enterAoI (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:9c01|0c|21 |
| 9c01|0f|22 | down | 78 | unknown | — | inferred | leaveAoI (0x0f) batch | decomp:re/decomp/tw2server/protocol.BuildLeaveAoI__7fe780.c:1 |
| 9c01|80|30 | down | 12 | dispatch:loginReply | — | inferred | loginReply (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:9c01|80|30 |
| 9c01|80|33 | down | 8 | dispatch:loginReply | — | inferred | loginReply (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:9c01|80|33 |
| 9c01|82|112 | down | 4 | dispatch:characterDetail | — | inferred | characterDetail (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:9c01|82|112 |
| 9c01|82|182 | down | 2 | dispatch:characterDetail | — | inferred | characterDetail (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:9c01|82|182 |
| 9c01|82|222 | down | 2 | dispatch:characterDetail | — | inferred | characterDetail (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:9c01|82|222 |
| 9c01|82|51 | down | 2 | dispatch:characterDetail | — | inferred | characterDetail (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:9c01|82|51 |
| 9c01|82|82 | down | 2 | dispatch:characterDetail | — | inferred | characterDetail (dispatch) | golden:capture/golden-session-1222/analysis/frames.json:9c01|82|82 |
| 9c01|9a|45 | down | 2 | unknown | — | inferred | teleport notice 传送仙将你送往太虚观 | golden:capture/golden-session-1222/analysis/frames.json:GBK=传送仙将你送往|golden:behavior-cases.json:seg-06 |
| 9c01|ack | down | 28928 | opaque-ack | src/internal/server/server_login.go:521 | inferred | 9c01 15B ack echo | src:src/internal/server/server_login.go:521|golden:capture/golden-session-1222/analysis/frames.json:9c01|ack |
| a4ff | down | 1 | dispatch:onLoginPacketLocked | src/internal/server/server_login.go:51 | inferred | onLoginPacketLocked (dispatch) | src:src/internal/server/server_login.go:51|golden:capture/golden-session-1222/analysis/frames.json:a4ff |

## move_mount

| key | dir | recorded | class | handler | status | feature | evidence |
|---|---|---|---|---|---|---|---|
| b801|410 | up | 2 | dispatch:manifestBurstWalk | src/internal/server/server_login.go:542 | inferred | movement burst manifest walk | src:src/internal/server/server_login.go:542|golden:capture/golden-session-1222/analysis/frames.json:b801|410 |
| b801|479 | up | 4 | dispatch:manifestBurstWalk | src/internal/server/server_login.go:542 | inferred | movement burst manifest walk | src:src/internal/server/server_login.go:542|golden:capture/golden-session-1222/analysis/frames.json:b801|479 |
| b801|487 | up | 6 | dispatch:manifestBurstWalk | src/internal/server/server_login.go:542 | inferred | movement burst manifest walk | src:src/internal/server/server_login.go:542|golden:capture/golden-session-1222/analysis/frames.json:b801|487 |
| b801|65 | up | 2 | dispatch:manifestBurstWalk | src/internal/server/server_login.go:542 | inferred | movement burst manifest walk | src:src/internal/server/server_login.go:542|golden:capture/golden-session-1222/analysis/frames.json:b801|65 |
| b801|94 | up | 2 | dispatch:manifestBurstWalk | src/internal/server/server_login.go:542 | inferred | movement burst manifest walk | src:src/internal/server/server_login.go:542|golden:capture/golden-session-1222/analysis/frames.json:b801|94 |
| 9c01|0e|25 | down | 2 | unknown | — | inferred | enterAoIOnVehicle (0x0e, vehicleID) | decomp:re/decomp/tw2server/protocol.BuildEnterAoIOnVehicle__7ffe00.c:1|golden:behavior-cases.json:seg-12 |
| 9c01|33|44 | down | 7696 | dispatch:detailedPosition | — | inferred | detailed position sync | golden:capture/golden-session-1222/analysis/frames.json:9c01|33|44 |
| 9c01|c9|32 | down | 12 | unknown | — | inferred | speed sync (dataID 9, value reads ~330) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:138|golden:behavior-cases.json:seg-04 |

## combat_monster

| key | dir | recorded | class | handler | status | feature | evidence |
|---|---|---|---|---|---|---|---|
| b801|49 | up | 4 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | dispatchClient to corpse eid (loot click) | golden:capture/golden-session-1222/analysis/frames.json:t=543.507|golden:capture/golden-session-1222/analysis/frames.json:9c01|9a|43 txt=你获得了蜂针 |
| 9c01|8d|24 | down | 2 | unknown | — | inferred | combat chat/notice (0x8d chat_to_combat) at bee fight | decomp:re/CLIENT-WIRE-CHEATSHEET.md:88|golden:behavior-cases.json:seg-05 |
| 9c01|9a|37 | down | 2 | unknown | — | inferred | kill notice 你击败了蜜蜂 | golden:capture/golden-session-1222/analysis/frames.json:GBK=你击败了蜜蜂|golden:behavior-cases.json:seg-05 |
| 9c01|9a|43 | down | 2 | unknown | — | inferred | loot notice 你获得了蜂针 | golden:capture/golden-session-1222/analysis/frames.json:GBK=你获得了蜂针|golden:behavior-cases.json:seg-05 |
| 9c01|9a|51 | down | 26 | unknown | — | inferred | hit notice 击中了蜜蜂造成伤害 | golden:capture/golden-session-1222/analysis/frames.json:GBK=击中了蜜蜂|golden:behavior-cases.json:seg-05 |
| 9c01|9a|58 | down | 12 | unknown | — | inferred | hit-taken notice 蜜蜂击中了你 | golden:capture/golden-session-1222/analysis/frames.json:GBK=蜜蜂击中了你|golden:behavior-cases.json:seg-05 |
| 9c01|c0|23 | down | 8 | unknown | — | inferred | inCombat/target sync (dataID 0) at bee fight | decomp:re/CLIENT-WIRE-CHEATSHEET.md:129|golden:behavior-cases.json:seg-05 |
| 9c01|d0|26 | down | 4 | unknown | — | inferred | target_id sync (dataID 16) at bee fight | decomp:re/CLIENT-WIRE-CHEATSHEET.md:145|golden:behavior-cases.json:seg-05 |

## npc_quest

| key | dir | recorded | class | handler | status | feature | evidence |
|---|---|---|---|---|---|---|---|
| 9c01|b3|217 | down | 4 | unknown | — | inferred | sect-join confirm dialog 拜入太虚观 | golden:capture/golden-session-1222/analysis/frames.json:GBK=你想拜入太虚观|golden:behavior-cases.json:seg-08 |
| 9c01|b3|71 | down | 2 | unknown | — | inferred | already-disciple dialog 已是太虚观弟子 | golden:capture/golden-session-1222/analysis/frames.json:GBK=你已经是太虚观的弟子|golden:behavior-cases.json:seg-08 |
| 9c01|b4|208 | down | 2 | unknown | — | inferred | sect-teleport confirm dialog 确定要前往 | golden:capture/golden-session-1222/analysis/frames.json:GBK=确定要前往太虚观|golden:behavior-cases.json:seg-05 |
| 9c01|f1|26 | down | 4 | unknown | — | inferred | quests array (dataID 49) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:183|golden:behavior-cases.json:seg-04 |
| 9c01|f1|30 | down | 4 | unknown | — | inferred | quests array (dataID 49) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:183|golden:behavior-cases.json:seg-04 |
| 9c01|f1|34 | down | 2 | unknown | — | inferred | quests array (dataID 49) at quest-accept moment | decomp:re/CLIENT-WIRE-CHEATSHEET.md:183|golden:behavior-cases.json:seg-08 |
| 9c01|f2|190 | down | 4 | unknown | — | inferred | questFlag (dataID 50) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:184|golden:behavior-cases.json:seg-04 |

## skill_attr

| key | dir | recorded | class | handler | status | feature | evidence |
|---|---|---|---|---|---|---|---|
| 00c1 | down | 2 | unknown | — | inferred | self lv prop (dataID 1) in entry stream | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00c3 | down | 2 | unknown | — | inferred | self mhp prop (dataID 3, entry=92) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00c4 | down | 2 | unknown | — | inferred | self msp prop (dataID 4, entry=240) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00cb | down | 2 | unknown | — | inferred | self phy_magic prop (dataID 11) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00cc | down | 2 | unknown | — | inferred | self hit_avoid_cri prop (dataID 12) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00cd | down | 2 | unknown | — | inferred | self attdef prop (dataID 13) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00e3 | down | 2 | unknown | — | inferred | self isAlive prop (dataID 35) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00e4 | down | 2 | unknown | — | inferred | self attrib prop (dataID 36, 6x u16) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00e5 | down | 2 | unknown | — | inferred | self hp prop (dataID 37, entry=92) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 00e6 | down | 2 | unknown | — | inferred | self sp prop (dataID 38, entry=240) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-03 |
| 9c01|99|61 | down | 24 | unknown | — | inferred | system notice: learned skill 玄龟真言 | golden:capture/golden-session-1222/analysis/frames.json:GBK=你学会了新技能|golden:behavior-cases.json:seg-09 |
| 9c01|99|63 | down | 12 | unknown | — | inferred | system notice: learned skill 太阳温火符 | golden:capture/golden-session-1222/analysis/frames.json:GBK=你学会了新技能|golden:behavior-cases.json:seg-09 |
| 9c01|99|79 | down | 2 | unknown | — | inferred | system notice: joined sect 太虚观 | golden:capture/golden-session-1222/analysis/frames.json:GBK=你已拜入太虚观|golden:behavior-cases.json:seg-08 |
| 9c01|9a|102 | down | 2 | unknown | — | inferred | notice: no sect so exp withheld | golden:capture/golden-session-1222/analysis/frames.json:GBK=打怪经验未获|golden:behavior-cases.json:seg-05 |
| 9c01|9a|47 | down | 4 | unknown | — | inferred | summon notice 你召唤出了小型邪影 | golden:capture/golden-session-1222/analysis/frames.json:GBK=你召唤出了|golden:behavior-cases.json:seg-09 |
| 9c01|9a|48 | down | 2 | unknown | — | inferred | notice: skill on cooldown | golden:capture/golden-session-1222/analysis/frames.json:GBK=技能冷却中|golden:behavior-cases.json:seg-13 |
| 9c01|9a|71 | down | 2 | unknown | — | inferred | cast-boost notice 灵光一闪更高境界丹鹤真言 | golden:capture/golden-session-1222/analysis/frames.json:GBK=灵光一闪|golden:behavior-cases.json:seg-12 |
| 9c01|c1|23 | down | 50 | unknown | — | inferred | self lv sync (dataID 1) whole session | decomp:re/CLIENT-WIRE-CHEATSHEET.md:130|golden:capture/golden-session-1222/analysis/frames.json:t=424.889 |
| 9c01|c3|26 | down | 38 | unknown | — | inferred | self mhp sync (dataID 3) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:132|golden:behavior-cases.json:seg-04 |
| 9c01|c4|26 | down | 40 | unknown | — | inferred | self msp sync (dataID 4) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:133|golden:behavior-cases.json:seg-04 |
| 9c01|cb|38 | down | 30 | unknown | — | inferred | skills/secondary-skills list update (0xCB pairs) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-04 |
| 9c01|cc|32 | down | 30 | unknown | — | inferred | skills list update (0xCC pairs) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:89|golden:behavior-cases.json:seg-04 |
| 9c01|e4|48 | down | 30 | unknown | — | inferred | attrib sync (dataID 36) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:170|golden:behavior-cases.json:seg-04 |
| 9c01|e5|26 | down | 72 | unknown | — | inferred | hp sync (dataID 37; value encoding unverified) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:171|golden:behavior-cases.json:seg-04 |
| 9c01|e6|26 | down | 114 | unknown | — | inferred | sp sync (dataID 38; value encoding unverified) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:172|golden:behavior-cases.json:seg-04 |
| 9c01|e7|24 | down | 66 | unknown | — | inferred | pp sync (dataID 39) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:173|golden:behavior-cases.json:seg-04 |
| 9c01|e8|26 | down | 6 | unknown | — | inferred | exp sync (dataID 40) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:174|golden:behavior-cases.json:seg-04 |
| 9c01|e9|24 | down | 30 | unknown | — | inferred | attrib_point sync (dataID 41) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:175|golden:behavior-cases.json:seg-04 |
| 9c01|ed|30 | down | 4 | unknown | — | inferred | shapeshift sync (dataID 45) | decomp:re/decomp/tw2server/protocol.BuildShapeshiftProperty__801760.c:1 |
| 9c01|ee|26 | down | 6 | unknown | — | inferred | summoned_beast id (dataID 46), exact-t with 召唤 notice | decomp:re/CLIENT-WIRE-CHEATSHEET.md:180|golden:capture/golden-session-1222/analysis/frames.json:GBK=你召唤出了 |
| 9c01|f0|38 | down | 2 | unknown | — | inferred | emote/cast anim (dataID 48) at cast window | decomp:re/CLIENT-WIRE-CHEATSHEET.md:182|golden:behavior-cases.json:seg-13 |

## item_shop

| key | dir | recorded | class | handler | status | feature | evidence |
|---|---|---|---|---|---|---|---|
| 9c01|83|45 | down | 28 | unknown | — | inferred | show-item (0x83) bee-corpse loot window | golden:behavior-cases.json:seg-05|golden:capture/golden-session-1222/analysis/frames.json:t=527.828 |
| 9c01|83|56 | down | 6 | unknown | — | inferred | show-item (0x83) trader goods 木弓 | golden:capture/golden-session-1222/analysis/frames.json:GBK=木弓|golden:behavior-cases.json:seg-09 |
| 9c01|83|58 | down | 12 | unknown | — | inferred | show-item (0x83) trader goods 八封履 | golden:capture/golden-session-1222/analysis/frames.json:GBK=八封履|golden:behavior-cases.json:seg-10 |
| 9c01|83|60 | down | 36 | unknown | — | inferred | show-item (0x83) trader goods 玄龟真言 | golden:capture/golden-session-1222/analysis/frames.json:GBK=玄龟真言|golden:behavior-cases.json:seg-09 |
| 9c01|83|62 | down | 12 | unknown | — | inferred | show-item (0x83) trader goods 太阴元真符 | golden:capture/golden-session-1222/analysis/frames.json:GBK=太阴元真符|golden:behavior-cases.json:seg-09 |
| 9c01|83|64 | down | 2 | unknown | — | inferred | show-item (0x83) trader goods 真武伏魔道袍 | golden:capture/golden-session-1222/analysis/frames.json:GBK=真武伏魔道袍|golden:behavior-cases.json:seg-10 |
| 9c01|9a|52 | down | 2 | unknown | — | inferred | buy notice 买下木弓 | golden:capture/golden-session-1222/analysis/frames.json:GBK=买下木弓|golden:behavior-cases.json:seg-05 |
| 9c01|9a|53 | down | 6 | unknown | — | inferred | buy notice 买下修身真诀 | golden:capture/golden-session-1222/analysis/frames.json:GBK=买下修身真诀|golden:behavior-cases.json:seg-09 |
| 9c01|9a|54 | down | 2 | unknown | — | inferred | buy notice 买下太阳温火符 | golden:capture/golden-session-1222/analysis/frames.json:GBK=买下太阳温火符|golden:behavior-cases.json:seg-09 |
| 9c01|9a|55 | down | 6 | unknown | — | inferred | buy notice 买下太阴元真符 | golden:capture/golden-session-1222/analysis/frames.json:GBK=买下太阴元真符|golden:behavior-cases.json:seg-09 |
| 9c01|9a|56 | down | 10 | unknown | — | inferred | buy notice 买下玄龟真言 | golden:capture/golden-session-1222/analysis/frames.json:GBK=买下玄龟真言|golden:behavior-cases.json:seg-09 |
| 9c01|9a|57 | down | 12 | unknown | — | inferred | buy notice 买下炎凤真言 | golden:capture/golden-session-1222/analysis/frames.json:GBK=买下炎凤真言|golden:behavior-cases.json:seg-09 |
| 9c01|9a|59 | down | 4 | unknown | — | inferred | buy notice 买下太冲噬灵符 | golden:capture/golden-session-1222/analysis/frames.json:GBK=买下太冲噬灵符|golden:behavior-cases.json:seg-09 |
| 9c01|9a|63 | down | 2 | unknown | — | inferred | buy notice 买下真武伏魔道袍 | golden:capture/golden-session-1222/analysis/frames.json:GBK=买下真武伏魔道袍|golden:behavior-cases.json:seg-10 |
| 9c01|d8|26 | down | 54 | unknown | — | inferred | cash sync (dataID 24) around purchases | decomp:re/CLIENT-WIRE-CHEATSHEET.md:158|golden:behavior-cases.json:seg-09 |
| 9c01|d9|24 | down | 96 | unknown | — | inferred | currLoad sync (dataID 25) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:159|golden:behavior-cases.json:seg-04 |
| 9c01|da|23 | down | 6 | unknown | — | inferred | maxLoad sync (dataID 26) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:160|golden:behavior-cases.json:seg-05 |
| 9c01|da|24 | down | 96 | unknown | — | inferred | maxLoad sync (dataID 26), pairs with d9 96/96 | decomp:re/CLIENT-WIRE-CHEATSHEET.md:160|golden:behavior-cases.json:seg-04 |
| 9c01|da|26 | down | 22 | unknown | — | inferred | maxLoad sync (dataID 26) | decomp:re/CLIENT-WIRE-CHEATSHEET.md:160|golden:behavior-cases.json:seg-04 |

## auction_social

| key | dir | recorded | class | handler | status | feature | evidence |
|---|---|---|---|---|---|---|---|
| 9c01|bb|85 | down | 14 | unknown | — | inferred | consign/stall item list (idx59 consign_update_others) 木弓 | decomp:re/CLIENT-WIRE-CHEATSHEET.md:88|golden:capture/golden-session-1222/analysis/frames.json:GBK=木弓 |
| 9c01|bb|87 | down | 8 | unknown | — | inferred | consign/stall item list 伏魔履 | decomp:re/CLIENT-WIRE-CHEATSHEET.md:88|golden:capture/golden-session-1222/analysis/frames.json:GBK=伏魔履 |
| 9c01|bb|89 | down | 34 | unknown | — | inferred | consign/stall item list 玄龟真言 | decomp:re/CLIENT-WIRE-CHEATSHEET.md:88|golden:capture/golden-session-1222/analysis/frames.json:GBK=玄龟真言 |
| 9c01|bb|91 | down | 12 | unknown | — | inferred | consign/stall item list 太阳温火符 | decomp:re/CLIENT-WIRE-CHEATSHEET.md:88|golden:capture/golden-session-1222/analysis/frames.json:GBK=太阳温火符 |
| 9c01|bb|93 | down | 6 | unknown | — | inferred | consign/stall item list 未淬火的金丹 | decomp:re/CLIENT-WIRE-CHEATSHEET.md:88|golden:capture/golden-session-1222/analysis/frames.json:GBK=未淬火的金丹 |

## unknown

| key | dir | recorded | class | handler | status | feature | evidence |
|---|---|---|---|---|---|---|---|
| 0100|20 | up | 2 | unknown | — | inferred | needs ORIG trace: uplink 0100 pre-login frame purpose (body b81f0100...) | golden:capture/golden-session-1222/analysis/frames.json:t=341.680 |
| b801|40 | up | 2 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | needs ORIG trace: uplink IE 0x80 on eid 0x00113d51 + pos floats (action bundle) | golden:capture/golden-session-1222/analysis/frames.json:t=397.880 |
| b801|41 | up | 2 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | needs ORIG trace: uplink IE 0x81 len7 action bundle | golden:capture/golden-session-1222/analysis/frames.json:t=341.849 |
| b801|44 | up | 2 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | needs ORIG trace: uplink IE 0xC1 base-proxy method 1 with float payload | golden:capture/golden-session-1222/analysis/frames.json:t=495.630 |
| b801|46 | up | 58 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | needs ORIG trace: uplink IE 0x80 [eid 0x00210087] refresh-like x58 | golden:capture/golden-session-1222/analysis/frames.json:t=460.775 |
| b801|51 | up | 50 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | needs ORIG trace: uplink IE 0x84 len9 bundle x50 | golden:capture/golden-session-1222/analysis/frames.json:t=460.775 |
| b801|55 | up | 12 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | needs ORIG trace: uplink IE 0x81 len d bundle x12 | golden:capture/golden-session-1222/analysis/frames.json:t=460.775 |
| b801|81 | up | 2 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | needs ORIG trace: uplink IE 0x81 len7 onB8Channel variant | golden:capture/golden-session-1222/analysis/frames.json:t=341.849 |
| b801|88 | up | 2 | other:onB8Channel | src/internal/server/server_login.go:598 | inferred | needs ORIG trace: uplink IE 0x86 len6 onB8Channel variant | golden:capture/golden-session-1222/analysis/frames.json:t=341.849 |
| 00ff | down | 2 | unknown | — | inferred | needs ORIG trace: pre-login 00ff frame, body not property-shaped (no eid+value) | golden:capture/golden-session-1222/analysis/frames.json:t=341.681 |
| 9c01|84|38 | down | 2 | unknown | — | inferred | needs ORIG trace: 0x84 in-world role (def idx4 password_check (~/rea-work/tx2/exports/client_methods.json) mismatch, no sample text) | golden:capture/golden-session-1222/analysis/frames.json:t=1005.052 |
| 9c01|84|52 | down | 6 | unknown | — | inferred | needs ORIG trace: 0x84 in-world role (no sample text) | golden:capture/golden-session-1222/analysis/frames.json:t=1018.086 |
| 9c01|84|56 | down | 2 | unknown | — | inferred | needs ORIG trace: 0x84 with monster-eid body at bee fight | golden:capture/golden-session-1222/analysis/frames.json:t=530.557 |
| 9c01|8b|53 | down | 2 | unknown | — | inferred | needs ORIG trace: 0x8b body not text-shaped (def chat_to_eventEx mismatch) | golden:capture/golden-session-1222/analysis/frames.json:t=543.194 |
| 9c01|8c|23 | down | 2 | unknown | — | inferred | needs ORIG trace: 0x8c body not text-shaped at loot moment | golden:capture/golden-session-1222/analysis/frames.json:t=543.508 |
| 9c01|8c|30 | down | 8 | unknown | — | inferred | needs ORIG trace: 0x8c body not text-shaped (seg-04 NPC window) | golden:capture/golden-session-1222/analysis/frames.json:t=364.709 |
| 9c01|bc|25 | down | 46 | unknown | — | inferred | needs ORIG trace: 0xBC in-world role (def idx60 motion_pin (~/rea-work/tx2/exports/client_methods.json) has no args vs 12B body) | golden:capture/golden-session-1222/analysis/frames.json:t=466.041 |
| 9c01|bd|23 | down | 8 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux (sub-id per frame) | golden:capture/golden-session-1222/analysis/frames.json:t=424.889 |
| 9c01|bd|24 | down | 4 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux | golden:capture/golden-session-1222/analysis/frames.json:t=1243.101 |
| 9c01|bd|27 | down | 2 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux at kill/no-exp moment | golden:capture/golden-session-1222/analysis/frames.json:t=538.658 |
| 9c01|bd|30 | down | 4 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux | golden:capture/golden-session-1222/analysis/frames.json:t=1005.052 |
| 9c01|bd|32 | down | 16 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux | golden:capture/golden-session-1222/analysis/frames.json:t=466.041 |
| 9c01|bd|33 | down | 4 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux | golden:capture/golden-session-1222/analysis/frames.json:t=1242.980 |
| 9c01|bd|55 | down | 8 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux | golden:capture/golden-session-1222/analysis/frames.json:t=397.886 |
| 9c01|bd|57 | down | 36 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux at skill-learn window | golden:capture/golden-session-1222/analysis/frames.json:t=990.793 |
| 9c01|bd|60 | down | 20 | unknown | — | inferred | needs ORIG trace: 0xBD sub-slot demux | golden:capture/golden-session-1222/analysis/frames.json:t=1169.450 |
| 9c01|c7|26 | down | 24 | unknown | — | inferred | needs ORIG trace: 0xC7 atk_range(dataID7) vs skill_warm_up(idx71), value reads 0 | golden:capture/golden-session-1222/analysis/frames.json:t=364.709 |
| 9c01|d3|24 | down | 8 | unknown | — | inferred | needs ORIG trace: 0xD3 roleName(dataID19) vs quest_data_clean(idx83); body has no name text | golden:capture/golden-session-1222/analysis/frames.json:t=1018.086 |
| 9c01|d4|24 | down | 8 | unknown | — | inferred | needs ORIG trace: 0xD4 petName(dataID20) vs quest_time_update(idx84) | golden:capture/golden-session-1222/analysis/frames.json:t=1018.086 |
| 9c01|d5|23 | down | 10 | unknown | — | inferred | needs ORIG trace: 0xD5 petOption(dataID21) vs school_quest_time_update(idx85), monster-eid body | golden:capture/golden-session-1222/analysis/frames.json:t=538.658 |
| 9c01|d6|26 | down | 28 | unknown | — | inferred | needs ORIG trace: 0xD6 aspect(dataID22) vs ring_quest_time_update(idx86), monster-eid body | golden:capture/golden-session-1222/analysis/frames.json:t=527.828 |
| 9c01|d6|37 | down | 10 | unknown | — | inferred | needs ORIG trace: 0xD6 all-zero payload variant | golden:capture/golden-session-1222/analysis/frames.json:t=466.043 |
| 9c01|d7|26 | down | 10 | unknown | — | inferred | needs ORIG trace: 0xD7 physique(dataID23) vs skill_time_update(idx87), monster-eid body | golden:capture/golden-session-1222/analysis/frames.json:t=530.557 |
| 9c01|d7|31 | down | 2 | unknown | — | inferred | needs ORIG trace: 0xD7 float-1.0 payload at quest window | golden:capture/golden-session-1222/analysis/frames.json:t=931.978 |
| 9c01|db|26 | down | 2 | unknown | — | inferred | needs ORIG trace: 0xDB spaceNo(dataID27) vs state_add(idx91) at kill moment | golden:capture/golden-session-1222/analysis/frames.json:t=538.657 |
| 9c01|dc|30 | down | 2 | unknown | — | inferred | needs ORIG trace: 0xDC cityOwnerName(dataID28) vs level_up(idx92) but no-exp notice same second | golden:capture/golden-session-1222/analysis/frames.json:t=538.657 |
