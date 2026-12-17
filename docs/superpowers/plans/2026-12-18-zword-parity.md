# zword↔Go Parity Implementation Plan (Gaps ①-⑦)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development. Steps use checkbox (`- [ ]`) syntax.

**Goal:** Close every identified gap between the ORIG tw2106serverc v1.0/v1.1 binaries (ground truth, Vincent-verified with real client) and the Go port (tx2-go-re), so a real tw2.exe client can login→charlist→create→select→world→play with byte-faithful wire behavior.

**Architecture:** ORIG = compiled Windows binaries (no source); zword decompile (2849 symbols, extract/decompiled/) = RE reference; ORIG live server in Win10 VM (183 KVM qemu 198466, guest SSH admin@127.0.0.1:10022/vincent, tw2srv task, UDP 32200/32201) = behavioral ground truth via probe capture. Go port = master /home/vincent/rea-work/tx2-go-re (235), cluster 32200 live, TW2_CCP_MODE=orig155.

**Map platform code graph (183, canonical — closes G11):** docker `map-pm-pg`, DB `map_platform_dev`, project tx2-go-server-re (50a616be). Three repos indexed: **tw2106serverc-v1.1** (3ea7ae67, 16,585 entities = ORIG binary Go symbols), **tx2-go-re** (1077a112, 11,466 entities), **tx2106serverc-zword** (9034c7f4, 3,707 symbols). Edges: **31,999 call** + 72 tests + 2 inheritance. Query: `docker exec map-pm-pg psql -U postgres -d map_platform_dev`. Schema: entities(id,repository_id,kind,name,source_range jsonb), edges(source_entity_id,target_entity_id,kind). Plus **aoci-code MCP** (183:127.0.0.1:3001/mcp, SSE, v0.1.1): aoci_search(keyword|tag_filter, scope=all|project|meta|code|database) / aoci_overview / aoci_get_entries / aoci_report — curated Entry layer over the code. Local crg (.graph-tx2, 235) demoted to scratch; map_platform_dev is canonical.

**Spec:** docs/PROBLEMS.md (debt ledger) + this plan's gap inventory ①-⑦.

## Global Constraints

- Source of truth order: ORIG live capture > zword decompile > dial2/golden frames. Conflicts: binary wins.
- Max 2 parallel subagents (Vincent 12-17). Each task: commit per batch on its branch, merge to master by main line after verify.
- **Map platform MANDATORY every task (Vincent 12-18)**: (1) fix 前查 map_platform_dev incoming call edges = blast radius; (2) fix 後 merge master → push GitHub → re-index → 重跑 tools/parity_diff.py → parity metric 不得退步; (3) 收尾結論寫 aoci-code Entry (aoci_update_entry) 或 aoci_report，令後續 subagent aoci_search 攞到而唔使人讀 decompile。派工 payload 必帶呢三步（見 tx2-rulegate-dispatch skill）。
- BigWorld source only 14.4.1 (~/rea-work/bw-1441/programming/) when engine semantics needed.
- Real-client acceptance = Vincent screenshot on VM (final gate, not logs).
- Go build: GOTOOLCHAIN=local ~/go/bin/go; cluster restart: pgrep -x per name → kill -9 literal pids → rm -f run/*.lock → setsid tw2cluster run --conf conf-test/cluster.ini --ports data/ports.xml.
- Every task ends: docs/PROBLEMS.md update + CF knowledge record (project_knowledge_create via 18766 MCP, idempotency_key).

## Parity baseline (Task B, cf464c0 — wave-over-wave 計呢個數)

- metric = **0.9952** (2260/2271 unique zword matched); STUBBED 663, MISSING **11**, HOT gaps **168**, COLD 436.
- HOT top-20 = miniclient.Session.* ×18 (SendMove/channelKey/emit/emitCharList/onBaseApp/onServerIE/onPropPacket…), remotedb ×22, itemdata ×18, aoi.Space.* ×6 (Add/inRange/neighborsLocked/reconcileLocked/removeLocked) → Task C/E 直接工單.
- True MISSING hot: skilldata.ParseMight 0x81ea20, PetNOOf 0x81e8c0, remotedb.acceptLoop/roundTrip, protocol.CellPlayerAttrOffsets 0x7fd2c0.
- **Caveat**: ORIG v1.1 repo 喺 map_platform_dev **無 call edges**（edges 只覆蓋 zword+Go）→ Task M 補。

## Review Focus

- Real client (tw2.exe GBK names, empty charlist, multi-char) must never see truncated/garbled names or empty-name rows (G13).
- Any dispatcher path ORIG handles must not silently-drop in Go (the 0x08/0xd3 lesson: audit ALL kind/flags branches).
- eid collisions between monsters (2..408), account (1), player (2), NPCs (665+) must follow ORIG global counter semantics.
- attr/skill tables for lv1-70 × all schools must match ORIG, not just the two verified points.
- pbkdf2 iteration count must match ORIG or passwords break on some accounts.

---

### Task A: Full baseApp dispatch-tree diff (② — ✅ DONE e6170c4, 2026-12-18)

**Result**: root cause = Go 無 b801 reliable channel handler → client GBN send ring 排唔乾 → 53 retransmit → 斷線 loop。`08 d3×8+01` = enableEntities (C2S 0x08, 非 mercury)。Fix: onB8Channel full port + 9c01 per-frame ack + 0081 create=6−charCount + cold-select 000500 RESET。Fresh acct 全流程行通。CF pk-95805232。

**Files:** Modify: src/internal/server/server_login.go:162 (onBaseAppPacketLocked), src/internal/protocol/parse.go:362
**Consumes:** ORIG live capture (VM probe), zword miniclient--Session.onBaseApp.c (0x876780), miniclient--Session.onServerIE.c (0x8791c0)

- [ ] Step 1: Probe ORIG live: a1→a4→baseAppLogin→08 d3×3→b801 burst→create→select→world entry; capture every ORIG response frame (probe_realclient.py, run in VM guest python).
- [ ] Step 2: Same probe vs Go 32200; frame-by-frame diff; enumerate EVERY dropped/divergent path (not just 0x08/0xd3).
- [ ] Step 2b: Graph-driven branch audit (map_platform_dev): incoming call edges of ORIG onBaseApp/onServerIE/dispatchIE family entities → list EVERY ORIG call site/branch of the dispatch tree; verify Go onBaseAppPacketLocked covers each (structural fix for the 0x08/0xd3 class of silent-drop bugs).
- [ ] Step 3: Port missing dispatch branches: body[0]&0x80==0→onServerIE(ieId=body[1], len=u16@body[2] byteswap, body@body+4); any others found in Step 2. Route before generic ParseBaseAppPacketWith.
- [ ] Step 4: go test ./... PASS; restart 32200; re-run probe vs Go = zero divergences on login→world-entry chain.
- [ ] Step 5: Commit master; append capture+diff to docs/dual-run-wire-diff.md; CF record.

### Task B: Map-graph 3-way parity diff (① inventory — ✅ DONE cf464c0, 2026-12-18)

**Result**: parity baseline 0.9952（见上 Parity baseline 节）；tools/parity_diff.py + docs/parity-report.md + docs/parity.json；G11 resolved；CF pk-c7dbbbaa。Caveat：ORIG repo 無 call edges → Task M。

**Files:** Create: tools/parity_diff.py, docs/parity-report.md
**Consumes:** map_platform_dev (183 map-pm-pg): ORIG v1.1 (3ea7ae67, 16585) / Go (1077a112, 11466) / zword (9034c7f4, 3707) entities + 31999 call edges; extract/decompiled/*.c; aoci-code MCP (183:3001)

- [ ] Step 1: tools/parity_diff.py — SSH 183 `docker exec map-pm-pg psql` (or psql via TCP 127.0.0.1:5434): normalize entity names per repo (Go method receivers, zword module--Symbol, ORIG binary mangled/Go-stdlib noise filtered to tx2/internal/* + tx2106*); 3-way match: zword⊆ORIG? Go⊆zword? Emit per-module matrix: ORIG count / zword count / Go count / missing(Go∖ORIG-reachable).
- [ ] Step 2: Call-graph hot-path reachability: seed entities = client entry points (onBaseApp, onBaseAppPacketLocked, onLoginPacket, dispatchIE, onServerIE, startBusiness, claimSessionForBaseApp); recursive CTE over call edges in ORIG repo → reachable set. Missing-and-reachable = TRUE hot gaps; missing-and-unreachable = cold (selfcheck/tw2ctl/tooling) → deprioritize.
- [ ] Step 3: docs/parity-report.md: per-module missing tagged STUBBED/MISSING/RENAMED + reachability (HOT/COLD) + ORIG entity id; top-20 hot list with addresses; parity metric = matched/total zword symbols (baseline number for wave-over-wave progress).
- [ ] Step 4: Cross-check aoci-code: aoci_search(scope=code, keyword=<top hot symbols>) — if curated Entries exist for them, link into report; aoci_report for follow-ups where evidence insufficient.
- [ ] Step 5: Commit; PROBLEMS.md G11 → resolved (map_platform_dev canonical); CF record.

### Task C: tw2native stub fill (① — 183 symbols)

**Files:** Modify: src/internal/miniclient/stubs.go → real impl split into src/internal/native/*.go
**Consumes:** Task B hot list; zword tw2native--*.c decompiles

- [ ] Step 1: From Task B list, implement the hot-path native functions (protocol primitives the client path actually calls) — one file per subsystem, real bodies from zword decompile.
- [ ] Step 2: Golden-test each against ORIG capture frames where wire-visible.
- [ ] Step 3: go test PASS; restart; probe login→world unaffected (regression).
- [ ] Step 4: Commit; PROBLEMS.md; CF record.

### Task D: selfcheck stub fill (① — 93 symbols)

**Files:** Modify: src/internal/cellmap/stubs.go
**Consumes:** Task B list; zword selfcheck--*.c

- [ ] Step 1: Port selfcheck symbols that gate server boot/runtime behavior (what ORIG verifies at startup); leave cosmetic ones stubbed with a TODO table in parity-report.md.
- [ ] Step 2-4: same cycle as Task C.

### Task E: AoI NPC entry wire = 9c01 channel storm (③)

**Files:** Modify: src/internal/server/server_space.go (aoiEnter), server_sync.go, src/internal/protocol/ (0x33/0xed/0x0c/0x0a builders)
**Consumes:** ORIG origF capture (508-frame AoI storm: 0x33 detailedPosition 44B, 0xed shapeshift 30B, 0x0c attr 21B, 0x0a avatarUpdate 51B)

- [ ] Step 1: Golden-test the 4 frame builders against ORIG storm frames (byte-exact where state-independent).
- [ ] Step 2: Rework NPC entry: after CCP 0007, stream 9c01 channel frames per visible NPC (detailedPosition/shapeshift/attr/avatarUpdate); suppress duplicate b801/0x06 createEntity pre-CCP.
- [ ] Step 3: Probe: world entry → count 9c01 frames ≈ ORIG class mix; no b801 dupes.
- [ ] Step 4: Commit; PROBLEMS.md G2/AoI; CF record.

### Task F: Global entity counter eid semantics (③)

**Files:** Modify: src/internal/server/server_entity.go (eid alloc), server_login.go (playerEidSeq)

- [ ] Step 1: ORIG semantics: single global counter — account=1, player=2, monsters/NPCs continue (665+ after boot spawns). Implement alloc from one counter, boot-spawn order deterministic.
- [ ] Step 2: Golden: select e5/e6 entIDs base+3i pattern with ORIG counter base; regression: monster eid space no longer colliding with player.
- [ ] Step 3: Commit; CF record.

### Task G: attr/skill level×school tables (④)

**Files:** Modify: src/internal/config (attr tables), server_sync.go (RUN3/RUN6 embed)
**Consumes:** ORIG lv1 school9 (330,48)+(0,3), skills (3,3)(6,4)(4,6)(3,0)(6,6)(0,8); lv70 school0 golden; zword config--*.c AttrBase family; ORIG binary .data table scans

- [ ] Step 1: Extract full level(1-70)×school(0-9) attr + starter-skill tables from ORIG binary .data / zword config decompiles.
- [ ] Step 2: Wire into AttrBaseFinal; golden-test lv1 school9 + lv70 school0 + 3 sampled middle points (lv10/40, schools 6/7/8) vs ORIG probe captures at those levels (GM level cmd to reach them).
- [ ] Step 3: Commit; PROBLEMS.md G1; CF record.

### Task H: Decompile the 656 skipped zword files (⑤)

**Files:** Create: extract/decompiled/ additions; tools/zword_reskip.py
**Consumes:** zword toolchain (.zword/), ORIG binary

- [ ] Step 1: Identify the 656 skipped (group/init/closure) — re-run zword naming pass on them.
- [ ] Step 2: Ingest new decompiles; re-run Task B diff; update parity-report.md (missing count should drop).
- [ ] Step 3: Commit; CF record.

### Task I: G13 charlist empty-name root cause (⑥)

**Files:** Modify: src/internal/server/server_login.go (0082 rows)
**Consumes:** ORIG live charlist capture (multi-char account, GBK names)

- [ ] Step 1: ORIG probe: account with 2+ chars (甲乙/丙丁 exist in ORIG tw2.db); capture exact 0082/0081 bytes ORIG sends.
- [ ] Step 2: Diff vs Go 0082 rows; fix name encoding/nameLen/timing per ORIG.
- [ ] Step 3: Vincent real-client screenshot = accept gate.
- [ ] Step 4: Commit; CF record.

### Task J: G14 shop wire + G16 item-attr (⑥)

**Files:** Modify: server_stall.go, server_gm3.go (/gm/api/item-attr), server_sync.go:442 (0xE0 payload nil)

- [ ] Step 1: ORIG live: buy from stall (GM spawn stock); capture 0x80-0x85 shop wire ORIG sends; diff vs Go tagged format; fix.
- [ ] Step 2: /gm/api/item-attr endpoint (attr/polish/dur adjust) + 0xE0 push payload real (BuildAttrBlockPayload per T6).
- [ ] Step 3: probe_shop + probe item-attr PASS; GM web console #item tab live-test.
- [ ] Step 4: Commit; CF record.

### Task K: Minor parity batch (⑦)

**Files:** Modify: src/internal/store (pbkdf2), protocol IE 0x82 dispatch, server_dak.go (C2S ids)

- [ ] Step 1: pbkdf2 iterations: determine ORIG count from binary (100000 vs 4096), align + migration test for existing hashes.
- [ ] Step 2: IE 0x82 body-length disambiguation (6/7/8B) golden tests from ORIG captures.
- [ ] Step 3: dak C2S ids 0x26-0x2E: capture ORIG dak station interaction live (GM force-phase), confirm/fix inferred ids.
- [ ] Step 4: Commit; CF record.

### Task L: G12 per-zone spawn + G2 hook-driven AoI + G15 kick/ban (⑥)

**Files:** Modify: cmd/tw2cluster (zone spawn), server_grid.go (hook dispatch), server_gm3.go (kick/ban)

- [ ] Step 1: per-zone process spawn: cluster supervisor honors [zoneN] ports (fix --ports honor bug from we-cluster lesson).
- [ ] Step 2: AoI hook-driven switch (replace direct-scan aoiEnter with grid events, keep 1s dedup).
- [ ] Step 3: GM kick/ban ch16 + web console buttons.
- [ ] Step 4: Commit; CF record.

## Graph-driven review loop (every wave)

1. **Before fix:** query map_platform_dev incoming call edges of the target ORIG/zword entity → full call-site list (= blast radius; nothing silently dropped).
2. **After fix:** push master → trigger map-pm re-index of tx2-go-re repo (IndexJob) → re-run tools/parity_diff.py → parity metric (matched/total zword symbols) must not regress; record delta in docs/parity-report.md.
3. **Ledger sync:** docs/PROBLEMS.md G-items each link their parity-report section; gap closure = PROBLEMS.md status flip + parity metric delta + CF record. aoci_report when evidence insufficient for an Entry.

### Task M: ORIG repo call-edge indexing (map graph caveat)

**Files:** map_platform_dev (183 map-pm-pg) — ORIG v1.1 repo 3ea7ae67 而家 0 call edges
**Consumes:** map-pm indexer (GitHub tx2-go-server-re full-history 有 ORIG binary? 無——ORIG 係 Windows exe，indexer 食源碼；方案：由 zword .zword/objects CALLS dump 入 ORGIG entities，或 map-crg .graph-tx2 匯入)

- [ ] Step 1: 確定 ORIG entities 嘅 call edges 源：zword decompile JSON 入面有 CALLS（20343 edges 已入 zword repo）——ORIG v1.1 binary 符號同 zword 符號 name-match 後，將 zword call edges join/复制俾 ORIG entities（source_range 對照）。
- [ ] Step 2: 寫入 map_platform_dev edges（ORIG repo source_entity_id）；验证 aoiEnter/onBaseApp family incoming edges 查得到。
- [ ] Step 3: parity_diff.py reachability 改用 ORIG 圖（真 hot path，唔係 zword 代理）；commit; CF record。

### Task N: aoci-code Entry 沉澱（每 wave 收尾）

**Files:** aoci-code MCP 183:3001（aoci_update_entry / aoci_report）
- [ ] Step 1: 每 task 完成嘅 stable 結論（wire 格式、表、eid 語義）寫成 Entry（tag=wire/attr/aoi/...，scope=code，link repo path）。
- [ ] Step 2: 新 subagent 派工 payload 帶「先 aoci_search <topic>」步驟——唔使人重讀 decompile。
- [ ] Step 3: 每 wave 尾 verify：aoci_search top hot symbols 有 Entry（而家係 0）。

## Wave plan (max 2 parallel)

- Wave 1: ✅ A (e6170c4) + B (cf464c0, baseline 0.9952)
- Wave 2 (running): E (AoI 9c01 storm) + G (attr tables)
- Wave 3: C (tw2native/miniclient stub fill — 工單=HOT top-20) + D (selfcheck stub fill); M (ORIG call edges) 執手
- Wave 4: I (G13 charlist — ORIG multi-char capture) + J (G14 shop + G16 item-attr)
- Wave 5: F (eid global counter 2h) + K (pbkdf2/IE 0x82/dak C2S) + L (per-zone/hook AoI/kick-ban) + H (656 skipped re-decompile — 若 B 的 HOT missing 話佢係源頭就升級) + N (aoci Entries)
- Final: Vincent real-client full E2E screenshot acceptance (login→create→select→world→combat→shop→GM).

ETA: A 1.2h (running) · B 1h · C 3h · D 2h · E 4h · F 2h · G 3h · H 3h · I 2h · J 3h · K 2.5h · L 4h ≈ 31.5h agent serial; with 2-parallel ≈ 4 working days.
