# tx2-go-re Gap Closure Implementation Plan（PROBLEMS.md 16 gaps → 可玩＋截圖驗收）

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:**  closes PROBLEMS.md G1-G16 ＋ old-plan Task 5/7/9 residuals so the real tw2.exe client logs in, sees a populated charlist, enters the world with rendered mesh/textures, talks to NPCs with real text, buys from stalls, and passes Vincent's screenshot ＋ dual-run wire-diff acceptance.

**Architecture:** Two parallel agent tracks on isolated worktrees (A=GM, B=wire/charlist) + Hermes main line (E2E/Vincent acceptance, live verification, integration). zword decompiled bodies are ground truth for function ports; BW-CKS verified claims win on wire-format conflicts (dial2-era live-proven); golden tests against captured Windows-original bytes (capture/vm-orig/frames.hex).

**Tech Stack:** Go 1.18 semantics (modern toolchain), modernc.org/sqlite, zword 0.2.2 decompiles (extract/decompiled/ 2849 files), BW-CKS MCP (235:8791, 33 tools), CF platform MCP (235:18766), golden frames (capture/vm-orig/frames.hex #005 charlist / #013 CCP 621B).

**Spec:** `docs/PROBLEMS.md`（16 gaps ＋ G9 GM 扩展菜单 ＋ 功能缺口四問）＋ `docs/tx2-go-recovery-plan.md`（Task 5/7/9 residuals）.

## Global Constraints

- **Parallelism: max 2 agents**（Vincent rule）. Track A worktree `tx2-go-re-wd` branch `gm-ext` ports 32600+; Track B worktree `tx2-go-re-we` branch `ccp-wire` ports 32800+. Main line = Hermes (ports 32200/32201, VM/235 :0 for Vincent acceptance).
- **binary wins**: zword decompile / sig-inferred stub conflicts → change Go to match binary. Wire-format conflicts (Go tagged vs BW-CKS verified entity-msg) → **BW-CKS verified wins**（Vincent 12-17: wire 层 verified 赢）.
- **slog convention**: this module uses `var slog = log.New(...)` pkg-level var — NEVER import stdlib `log/slog`（235 GOPATH=GOROOT broken）.
- **Source version: BigWorld 14.4.1 only**（`~/rea-work/bw-1441/`）; client truth = tw2.exe (Ghidra/strings) + exported defs. No 1.9.1.
- **Commits**: each task = its own commit(s) on the track branch; main line merges after verify. No silent no-op — main line re-runs builds/tests before merge（Cursor/agent self-reports untrusted）.
- **VB credentials**: VM admin/vincent; CF admin in /opt/map/.env; GitHub ouyexiaogongzhu (gh auth on 235).
- **No sleep-polling**: wait on agents/client event-driven (background+notify), never `sleep N`.
- **ETA reported** per task（Vincent rule）.

## Review Focus

- **Multi-char account charlist**: client must render ALL character names, not just the first / empty（G13 root cause — the single-char fallback 543e341 is a bandaids; pin with a probe that creates 2+ chars and decodes the 0082 frame against golden #005）.
- **CCP format client acceptance**: 739B zword layout is server-side-only proven; the real client must render the world ＋ attribute panel. Pin: TW2_CCP_MODE=plain32 (dial2 client-verified by Vincent eyeball) as default, golden test all 3 modes.
- **Shop buy round-trip**: cash must actually deduct/credit（5000→4880→4940 like tx2_shop_wire.py reference）, not just send a frame. Pin: probe buy → verify cash 0x58 push + inventory res_insert 0xAE.
- **GM permission gating**: channel-16 GM must check the 10-level permission group（MANAGER_GROUP_GM=1..COMMON=255）— a COMMON=255 player must NOT get level/item. Pin: probe with a low-group account → reject.
- **Dialog text grounding**: quest NPC dialog must show real text from dialog.sqlite (2392 rows), not generic 「再見」 defaults. Pin: probe touch quest NPC → 0xA6 text non-empty ＋ matches sqlite row.

---

## File Structure

- `src/internal/server/server_login.go` — charlist 0082 builder（onRequestCharList :464）, CCP 0007 frame（:777）, login flow
- `src/internal/protocol/builders_b.go` — BuildCellPlayerAttrStream/AttrValues/AttrStreamBaseLen（zword @0x7fba20/0x7eff60/0x7db7a2）
- `src/internal/protocol/ccp_golden_test.go` — CCP golden（extend to 3 modes）
- `src/internal/protocol/tagged.go` — BuildStallSemiArgs（:236）, shop tagged props
- `src/internal/server/server_stall.go`（new） — stall_open/send_semi/send_full/retrieve 0x80-0x84 entity-msg wire ＋ buy/sell handlers ＋ cash 0x58 ＋ res_insert 0xAE/0xAF
- `src/internal/server/server_dialog.go` — onNpcDialogC2S, dialogShop; + 0xA6 text channel
- `src/internal/protocol/build_npc_dialog2.go`（new） — BuildNpcDialog2（0xA6 text, zword @0x7ea340）
- `data/dialog.sqlite` — npc 1677 / dialog 2392 / quest_npc 10788（grounding source）
- `src/internal/server/server_gmchat.go`（new） — channel-16 GM parser ＋ permission groups ＋ 0x93 echo
- `src/internal/server/server_gm.go` / `server_gm2.go` — /gm/api/* ＋ gm2 extras（item-attr, account, character, teleport-named, modify, skill extensions）
- `src/internal/server/server_sync.go` — BuildAvatarPropUpdate 0xE0（:432-620, payload nil→real）
- `src/internal/server/server_gameplay.go` — onSkillMasterForgetAll/One（:1277-1289 stubs）, botStep（:442 shallow）, DeliverChatBcast（:2424）
- `src/internal/server/server_grid.go` / `server_space.go` — aoiEnter direct-scan → hook-driven dispatch
- `tools/probe_charlist.py`（new）, `tools/probe_shop.py`（new）, `tools/probe_gmchat.py`（new）, `tools/probe_g5.py`（exists）
- `docs/dual-run-wire-diff.md`（new, Task 10 output）

---

### Task 1: G13 — 0082 charlist empty-name root cause

**Files:**
- Modify: `src/internal/server/server_login.go`（onRequestCharList :464, 0082 detail row builder）
- Test: `tools/probe_charlist.py`（new）, golden decode vs `capture/vm-orig/frames.hex` #005

**Interfaces:**
- Consumes: golden #005 charlist frame（621B CCP sibling）; `protocol--BuildCharacterDetail.c` decompile（row layout: [charID u32][nameLen u8][name GBK][face 0x46][look 15B][extra 9B][final 01]）; C's evidence: real client sent `name="\x00\x00"`（NULL padding）on a 1-char account.
- Produces: `buildCharDetailRow(char rec) []byte` emitting client-acceptable name; probe `tools/probe_charlist.py` that logs in with a multi-char account ＋ decodes the 0082 frame.

- [ ] **Step 1: Reproduce** — run probe_charlist against a 2-char test account on the live cluster（32200）; capture the 0082 frame Go sends; hexdump it.
- [ ] **Step 2: Diff vs golden #005** — decode golden #005 charlist row byte-by-byte; compare field offsets/widths against Go's builder. Identify the mismatch（candidates: nameLen u8 vs GBK byte count, name encoding GBK vs client expectation, extra 9B pattern `00 01 01 00 80 3f 00 00 00`, final 01）.
- [ ] **Step 3: Fix the builder** in server_login.go to match golden #005 exactly.
- [ ] **Step 4: Probe verify** — re-run probe_charlist with 2+ chars; assert all names render（non-NULL, correct GBK）; remove/keep the single-char fallback 543e341 as defense.
- [ ] **Step 5: Commit** `git commit -m "G13: 0082 charlist name root cause — match golden #005 (nameLen/GBK/extra)"`.

**ETA: 0.5-1d**（Track B）

---

### Task 2: G1 — CCP 3-format reconciliation ＋ TW2_CCP_MODE

**Files:**
- Modify: `src/internal/protocol/builders_b.go`（BuildCellPlayerAttrStream）, `src/internal/server/server_login.go:777`（0007 frame）, `src/internal/protocol/ccp_golden_test.go`
- Test: `ccp_golden_test.go`（3 modes）, `tools/probe_g5.py`（extend: capture 0007 frame）

**Interfaces:**
- Consumes: golden #013（621B＝155B compact attr blob ＋ namelen ＋ SeedChar ＋ 421B pickle tail）; dial2 plain32 layout（gui-enters-world-20261122 verified: [spaceID u32][vehicleID=0 u32][6×f32 pos]... 32B, DIAL2_CCP_PLAIN=1, Vincent eyeballed）; Go 739B zword 78-row（runs embed fixed）.
- Produces: `TW2_CCP_MODE` env ∈ {`zword739`（default current）, `plain32`, `orig155`}; `BuildCellPlayerFrame(mode, char, space) []byte`.

- [ ] **Step 1: Implement plain32** — [spaceID u32][vehicleID=0 u32][6×f32 pos(x,y,z,pitch,yaw,roll)] = 32B header, no attr block（dial2 layout）. Default mode = plain32（client-verified）.
- [ ] **Step 2: Implement orig155** — compact attr blob per golden #013 decode（155B）＋ namelen ＋ SeedChar ＋ pickle tail; byte-parity vs golden.
- [ ] **Step 3: Golden test all 3 modes** — `ccp_golden_test.go`: zword739 vs current 739B, plain32 vs dial2 32B, orig155 vs golden #013.
- [ ] **Step 4: Probe capture** — extend probe_g5 to log the 0007 frame hex in each mode; assert field2=0（vehicleID）in all.
- [ ] **Step 5: Commit** `git commit -m "G1: CCP 3-format (zword739/plain32/orig155) + TW2_CCP_MODE, default plain32"`.

**ETA: 1-1.5d**（Track B）

---

### Task 3: G14 — shop/stall wire 0x80-0x85（BW-CKS verified format）

**Files:**
- Create: `src/internal/server/server_stall.go`（stall wire ＋ buy/sell handlers）
- Modify: `src/internal/protocol/tagged.go`（BuildStallSemiArgs → entity-msg）, `src/internal/server/server_dialog.go`（dialogShop）, `server_boat.go:204`
- Test: `tools/probe_shop.py`（new）, golden vs `tx2/server-emu/bin/tx2_shop_wire.py`（pytest 295 reference）

**Interfaces:**
- Consumes: BW-CKS shop-wire-npc-store verified（claim #358）: SystemTrader def `0304c62b` type **119**; c2s use=**0x80**/turnPage=**0x81**/detail=**0x82**/buy(page,pos,count)=**0x83**/sell(page,pos,count,destPage,destPos)=**0x84**/retrieve=**0x85**; s2c stall_open=**0x80**（NPC_NO u16 ＋ page u8 ＋ RATIO f32 ＋ ITEM_INFO）/stall_send_keep=**0x81**/stall_send_semi=**0x82**（**PYTHON marshal** [(pos,item_id,cwrap)]）/stall_send_full=**0x83**/stall_retrieve=**0x84**; cash=Avatar.cash **0x58 u32**; inventory res_insert **0xAE**/res_remove **0xAF**.
- Produces: `BuildStallOpen(npcNo u16, page u8, ratio f32, items) []byte`, `BuildStallSendSemi(rows) []byte`（PYTHON marshal）, `BuildStallSendFull`, `BuildStallRetrieve`, `onStallBuy/onStallSell/onStallRetrieve`, `pushCash(u32)`, `pushResInsert/resRemove`.

- [ ] **Step 1: Port the s2c builders**（stall_open 0x80 / send_semi 0x82 PYTHON marshal / send_full 0x83 / retrieve 0x84）— golden test vs tx2_shop_wire.py bytes（item=4001 price=120）.
- [ ] **Step 2: Port c2s handlers**（use/turnPage/detail/buy 0x83/sell 0x84/retrieve 0x85）＋ cash 0x58 push ＋ res_insert 0xAE/res_remove 0xAF.
- [ ] **Step 3: Wire dialogShop** to the new stall wire（replace BuildStallSemiArgs tagged path）; stalls/traders=51 live.
- [ ] **Step 4: Probe buy round-trip** — probe_shop: open stall → buy → assert cash 5000→4880→4940（like reference）＋ res_insert 0xAE frame.
- [ ] **Step 5: Commit** `git commit -m "G14: shop/stall wire 0x80-0x85 BW-CKS verified format + cash 0x58 + res_insert 0xAE/0xAF"`.

**ETA: 1.5-2d**（Track B）

---

### Task 4: G5 tail — 0xA6 dialog text ＋ dialog.sqlite grounding

**Files:**
- Create: `src/internal/protocol/build_npc_dialog2.go`（BuildNpcDialog2, 0xA6 text, zword @0x7ea340）
- Modify: `src/internal/server/server_dialog.go`（onNpcDialogC2S）, load `data/dialog.sqlite`
- Test: extend `tools/probe_g5.py`（assert 0xA6 text non-empty ＋ matches sqlite）

**Interfaces:**
- Consumes: zword BuildNpcDialog@0x7ea340 ＋ BuildNpcDialog2 decompiles; dialog.sqlite（npc 1677: 任務909/師門306/閒人462; dialog 2392 rows 100,853 chars; quest_npc 10788覆盖5187 quests）; BW-CKS dialog-data-pipeline verified（0xA6=text channel, 0x51=options）.
- Produces: `BuildNpcDialog2(npcID, textRows) []byte`（0xA6）; dialog text loaded from sqlite by npcID（replacing generic 「再見」 defaults）.

- [ ] **Step 1: Port BuildNpcDialog2**（0xA6 text channel）from zword @0x7ea340.
- [ ] **Step 2: Load dialog.sqlite** — npc/text rows keyed by npcID; wire into onNpcDialogC2S so quest NPC dialog returns real text（任務909/師門306/閒人462）＋ 0x51 options.
- [ ] **Step 3: Probe verify** — touch a quest NPC（e.g. 老夫子 spawn 47）; assert 0xA6 text non-empty ＋ matches the sqlite row ＋ 0x51 options present.
- [ ] **Step 4: Commit** `git commit -m "G5 tail: 0xA6 dialog text channel + dialog.sqlite grounding (2392 rows)"`.

**ETA: 1-1.5d**（Track B）

---

### Task 5: G15 — channel-16 in-game GM parser

**Files:**
- Create: `src/internal/server/server_gmchat.go`（channel-16 parser ＋ permission groups ＋ dispatch）
- Modify: chat path（`server_gameplay.go` DeliverChatBcast :2424 / chat handler）, protocol 0x93 chat_to_gm builder
- Test: `tools/probe_gmchat.py`（new）

**Interfaces:**
- Consumes: gm-info.md verified（CHAT_CHANNEL_GM=**16** 客服 GBK b'\xbf\xcd\xxb7\xfe'; permission groups MANAGER_GROUP_GM=1/OM=10/QC=100/ARTIST=110/DESIGNER=120/MARKET=130/DEV_CLIENT=140/DEV_SERVER=141/HAZARD=201/COMMON=255; dial2 tx2_gmcmd.py: level/item/where/heal; client GM panel INV \<page\>,\<pos\>:\<name\>/EQU \<pos\>:\<name\>/BARREL; uplink cell.adminOnCell 0x88; echo chat_to_gm **0x93**）.
- Produces: `onGMChat(sess, text)` → permission check（account group）→ dispatch level/item/where/heal/INV/EQU/BARREL → `BuildChatToGM(0x93)` echo.

- [ ] **Step 1: Channel-16 intercept** in the chat handler（channel==16 OR /gm prefix）→ route to onGMChat.
- [ ] **Step 2: Permission groups** — load account group; gate each command（a COMMON=255 player gets reject on level/item）.
- [ ] **Step 3: Commands** — level（tx2_level.set_level）/item（whitelist/99-once/500-daily/audit like tx2_gmcmd.py）/where/heal ＋ INV/EQU/BARREL panel commands.
- [ ] **Step 4: 0x93 echo** — BuildChatToGM returns text only to the same player.
- [ ] **Step 5: Probe verify** — probe_gmchat: send channel-16 `/gm level 70` as a GM account → assert level applied ＋ 0x93 echo; send as COMMON=255 → assert reject.
- [ ] **Step 6: Commit** `git commit -m "G15: channel-16 GM parser + 10 permission groups + INV/EQU/BARREL + 0x93 echo"`.

**ETA: 1.5-2d**（Track A）

---

### Task 6: G16 — item-attr GM ＋ B4 0xE0 real payload

**Files:**
- Modify: `src/internal/server/server_gm.go`（new /gm/api/item-attr）, `src/internal/server/server_sync.go:432-620`（BuildAvatarPropUpdate 0xE0 payload nil→real）
- Test: golden 0xE0 frame; curl probe

**Interfaces:**
- Consumes: property-channel verified（lv/aspect/physique only via `messageID & 0x40` → onEntityProperty → handleProperty → set_<name>, bot 3/3）; Go BuildAvatarPropUpdate propType 0xE0→wire 0xA0（attr channel）, 0xE4 load, 0xE6/0xE7 HP/SP/PP; store equipment model（inventory 4995, parts 2196/2197/2198/1089 dur 326 T1 template）; CCP vals2={str,con,dex,iq,vit,pow,loadCur,loadMax}.
- Produces: `/gm/api/item-attr`（charID, slot, {attr overrides: polish/durability/str/con/dex/iq/vit/pow}）→ updates store equipment ＋ pushes 0xE0 with real payload.

- [ ] **Step 1: 0xE0 real payload** — replace nil payload at server_sync.go:442 with the attr block（dataID per property-channel claim; lv/aspect/physique/str/con/dex/iq/vit/pow）.
- [ ] **Step 2: /gm/api/item-attr endpoint** — charID＋slot ＋ attr overrides; write store equipment; push 0xE0 to the player ＋ viewers.
- [ ] **Step 3: Golden test** — 0xE0 frame vs expected layout.
- [ ] **Step 4: curl probe** — set an item's polish/durability/str; assert 0xE0 frame captured ＋ store updated.
- [ ] **Step 5: Commit** `git commit -m "G16: item-attr GM endpoint + B4 0xE0 real payload (polish/durability/attrs)"`.

**ETA: 1-1.5d**（Track A）

---

### Task 7: GM Tier-1 extensions（account/character/teleport-named/modify/skill）

**Files:**
- Modify: `src/internal/server/server_gm.go`, `server_gm2.go`（teleport/mail/notice-broadcast exist）
- Test: curl probes per endpoint

**Interfaces:**
- Consumes: TrinityCore/AzerothCore command set（PROBLEMS G9 扩展）; existing Go endpoints（/gm/api/online/chars/character/give/skill*/scenes/monsters/spawned; gm2 teleport/ban/mail/zones/worldclock/npc-refresh/notice-broadcast/selfcheck）; dial2 tx2_gmcmd.py level/item; todo-live-teleport（dial watches /tmp/tx2_teleport → forcedPosition, parked→revival）.
- Produces: account create/delete/lock/password/online; character rename/erase/changeaccount; teleport named list（tele add/del/name/group offline ＋ $home, go creature GUID/name/entry, go area, summon/appear offline, cometome）; modify hp/sp/pp/money(cash 0x58)/speed(run/swim 0.1-50x)/faction/attr; setskill max/cooldown clear/learn all; combatstop; announce/gmnotify/showarea/lookup.

- [ ] **Step 1: account CRUD** — create/delete/lock/password/online list.
- [ ] **Step 2: character ops** — rename/erase/changeaccount（move between accounts, kick if online）.
- [ ] **Step 3: teleport named list** — tele add/del/name/group（offline-capable, $home homebind）; go creature（GUID/name/entry）; go area; summon/appear; revive todo-live-teleport（/tmp/tx2_teleport → forcedPosition）.
- [ ] **Step 4: modify** — hp/sp/pp/money/speed/faction/attr（str/con/dex/iq/vit/pow）.
- [ ] **Step 5: skill** — setskill max/cooldown clear/learn all; combatstop; list auras（state/buff）.
- [ ] **Step 6: server** — announce（wire notice-broadcast）/gmnotify/showarea/lookup area/tele.
- [ ] **Step 7: Commit** per subsystem.

**ETA: 3-4d**（Track A）

---

### Task 8: Task-7 stub bodies — GM 143/192 ＋ forget ＋ bot deep

**Files:**
- Modify: `src/internal/server/server_gm.go`（143 sig-inferred stubs）, `server_gameplay.go:1277-1289`（onSkillMasterForgetAll/One stubs）, botStep（:442 shallow）
- Reference: zword decompiles（onSkillMasterForgetAll/One, pushSkillForget; botFight/botFindMonster/botHearChat/botArmRevive/botCreate/botDrop/botFace/botFallbackHome — 63 symbols; gmServer.mux.func1-23）

**Interfaces:**
- Consumes: zword decompiled bodies（ground truth）; skillDamageMonster（Go exists, for bot combat）; BW-CKS c5b-skill-damage-mob verified（0x83 hit→0x84 dmg→MobState.hp→0x0F death＋C7 exp）.
- Produces: real onSkillMasterForgetAll/One（skill-forget flow）＋ pushSkillForget; deep bot（botFight real combat, botFindMonster, botArmRevive, botCreate/botDrop）; GM 23 mux route bodies.

- [ ] **Step 1: Forget** — port onSkillMasterForgetAll/One ＋ pushSkillForget from zword（replace the log-only stubs）.
- [ ] **Step 2: Bot deep** — botFight（real combat via skillDamageMonster）, botFindMonster, botArmRevive, botCreate/botDrop, botFace, botFallbackHome from zword 63 symbols.
- [ ] **Step 3: GM mux bodies** — port the 143 sig-inferred GM stubs from zword gmServer.mux.func1-23 ＋ related（gather/mergedChars/mergedSpawned/findByName/findByEID/postOne）.
- [ ] **Step 4: Verify** — build ＋ smoke（forget flow probe, bot combat probe, GM route probes）.
- [ ] **Step 5: Commit** per subsystem.

**ETA: 3-4d**（Track A or main line）

---

### Task 9: G2 AoI hook-driven dispatch ＋ G4/G10 live verification

**Files:**
- Modify: `src/internal/server/server_grid.go`/`server_space.go`（aoiEnter direct-scan → reconcileLocked/observers）, `server_monsterai.go`
- Test: probe（enter/leave order ＋ burst parity）; G4 Pos check; G10 combat run

**Interfaces:**
- Consumes: zword aoi symbols（inRange@0x7d88a0/Add@0x7d6520/Move@0x7d74c0/ObserversOf@0x7d9fe0/reconcileLocked@0x7d8920/neighborsLocked@0x7d96c0）; radius=150m r²=22500（proven）; BirthplaceByClientSpaceNo（9 rows .data@0x1014c88）; rate_mul（exp=2 atk/hp/dodge tiers, live boot log）.
- Produces: hook-driven aoi dispatch（event-driven enter/leave, not direct scan）; G4 birth-pos verified; G10 kill→exp→loot verified.

- [ ] **Step 1: G2 dispatch switch** — aoiEnter from worldValues direct-scan → reconcileLocked/observers event-driven; verify enter/leave order ＋ burst parity vs zword.
- [ ] **Step 2: G4 verify** — probe world-entry Pos vs BirthplaceByClientSpaceNo(space); assert match.
- [ ] **Step 3: G10 verify** — live combat run: kill a monster → assert exp gain（rate_mul exp=2）＋ drop（dropChanceBpsWithDropf）.
- [ ] **Step 4: Commit**.

**ETA: 1.5-2d**（main line）

---

### Task 10: E2E — real client screenshot ＋ dual-run wire diff（Vincent acceptance）

**Files:**
- Create: `docs/dual-run-wire-diff.md`
- Test: Vincent screenshot acceptance（VM/235 :0 tw2.exe）

**Interfaces:**
- Consumes: Tasks 1-4 fixes（charlist names, CCP plain32, shop wire, dialog text）on the live cluster（32200）; Windows original tw2106serverc（VM）for dual-run; capture/vm-orig golden frames.
- Produces: real tw2.exe screenshot（mesh ＋ original textures ＋ pose, charlist populated, world entered）; dual-run wire diff report（Windows original vs Ubuntu Go, same account, downstream byte comparison）.

- [ ] **Step 1: Vincent runs tw2.exe** against Go cluster（32200）with a **multi-char account** → charlist names render（G13）→ select → world entry → **screenshot**（mesh/textures/pose）.
- [ ] **Step 2: Dual-run capture** — run Windows original tw2106serverc ＋ Ubuntu Go cluster simultaneously; same account; capture both downstream streams.
- [ ] **Step 3: Wire diff report** — byte-compare the two downstream streams; write docs/dual-run-wire-diff.md（divergences ＋ root causes）.
- [ ] **Step 4: Vincent screenshot acceptance**（his standard: mesh visible, original textures, reasonable pose）.

**ETA: 1d ＋ Vincent time**（main line）

---

### Task 11: G12 per-zone spawn ＋ G11 store unification

**Files:**
- Modify: cluster supervisor（zonePortsEnv TW2_LOGIN_ADDR/TW2_BASE_ADDR）, `src/internal/store/`（crg vs map-pm）
- Test: probe（per-zone spawn）

**Interfaces:**
- Consumes: data/server.ini（16 zones GBK, live loaded）; cluster.ini [zone] merge; zonePortsEnv.
- Produces: per-zone process spawn（not single-process space 1）; unified store decision.

- [ ] **Step 1: G12** — wire zone roster → per-zone process spawn（cluster supervisor uses zonePortsEnv）.
- [ ] **Step 2: G11** — decide crg vs map-pm store unification; implement.
- [ ] **Step 3: Commit**.

**ETA: 2-3d**（main line, lower priority）

---

### Task 12: Task-5 golden coverage — 169 protocol Build*

**Files:**
- Modify: `src/internal/protocol/golden_test.go`（extend）
- Reference: zword protocol.Build* decompiles ＋ captured bytes

**Interfaces:**
- Consumes: the 169 protocol Build* functions; golden frames（capture/vm-orig）＋ zword decompiles.
- Produces: golden test coverage for all 169 Build*（currently partial）.

- [ ] **Step 1: Enumerate** the 169 Build*; mark which have golden tests.
- [ ] **Step 2: Add golden tests** for the missing ones（zword decompile ＋ captured bytes where available）.
- [ ] **Step 3: Commit**.

**ETA: 1-2d**（main line, background）

---

## Execution waves（max 2 agents）

- **Wave 1**: Task 1＋2（Track B/we） ∥ Task 5＋6（Track A/wd）
- **Wave 2**: Task 3＋4（Track B） ∥ Task 7（Track A）
- **Wave 3**: Task 8（Track A） ∥ Task 9（main line）
- **Wave 4**: Task 10（E2E, needs Vincent） ∥ Task 11/12（main line）

## Merge discipline

Main line merges each track branch after: `go build ./...` clean ＋ track tests re-run ＋ no silent no-op（agent self-reports untrusted）. Conflicts → binary wins（zword）, wire conflicts → BW-CKS verified wins.

## Total ETA

~14-20 agent-days single-track; with 2 parallel tracks ＋ main line ≈ **7-10 calendar days** to full gap closure ＋ Vincent screenshot acceptance.


---

## Decision log（12-17，自主 per Vincent standing rules「以後不要我裁決」）

1. **Execution = subagent-driven**：每 task fresh subagent  implement＋fresh reviewer check，最後 whole-branch review。理由：12 tasks 跨 2 track、interfaces 依賴多、ship 錯代价高。
2. **CCP default = plain32**：dial2 32B 純欄位（Vincent 11-22 目視 verified 真 client 收貨）。orig155（golden #013 byte-exact）同 zword739（78-row 全属性）保留為 mode 选项，但 default plain32。
3. **Q1 大件（倉庫/錢莊/裝備製造/宝石鑲嵌/城池攻城/天牢/婚禮/門閥/押鏢，~20-30 人天）= Wave 5+**：gap closure（T1-T12）＋E2E 驗收後接。另開 sub-spec 喺 Wave 5 起。
4. **Dak 拍賣六階段 = 起**（zword 有 139 符號源、config--Dak* 全在、port ~2-3d）——separate from G7 boat/dak json PARKED（json 無源先挂，dak config 逻辑有源就起）。加做 T13。
5. **GitHub push = 重試**：ouyexiaogongzhu/tx2-go-re 已開（public）；1.3G .git 之前 HTTP 408 斷→retry with `git config http.postBuffer 524288000` ＋ shallow/shallow-since 或分分支 push。成功先 re-run map platform IndexJob（Go repo 1077a112）同步 code index。

### Task 13（new, Wave 4）: Dak 拍賣六階段 port
**Files:** Create `src/internal/server/server_dak.go`; Modify `src/internal/config/`（DakBidPhase/DakBidSettled/DakDayStart/DakInWindow/DakIncomeRemainDays/DakPhaseWindowOf/DakRoundAnchorDaysAgo）, `server_core.go`（dakTick ticker exists）
**Interfaces:** Consumes: zword config--Dak* 139 symbols（auction six stages OFFER/PRICE/RUN/CORPUS/INCOME/OUTDATE）, dakdata; Go dakTick stub. Produces: full dak auction lifecycle（bid phases settlement）.
- [ ] Step 1: port config--Dak*（phase windows, settlement anchors, income remain days）from zword.
- [ ] Step 2: port dak auction handlers（OFFER/PRICE/RUN/CORPUS/INCOME/OUTDATE six stages）＋ settlement.
- [ ] Step 3: wire dakTick to real lifecycle（replace stub）.
- [ ] Step 4: probe（bid→settle→income）＋ commit.
**ETA: 2-3d**（Track A or main, Wave 4）
