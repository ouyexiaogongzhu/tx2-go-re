# zword↔Go Parity Implementation Plan (Gaps ①-⑦)

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development. Steps use checkbox (`- [ ]`) syntax.

**Goal:** Close every identified gap between the ORIG tw2106serverc v1.0/v1.1 binaries (ground truth, Vincent-verified with real client) and the Go port (tx2-go-re), so a real tw2.exe client can login→charlist→create→select→world→play with byte-faithful wire behavior.

**Architecture:** ORIG = compiled Windows binaries (no source); zword decompile (2849 symbols, extract/decompiled/) = RE reference; ORIG live server in Win10 VM (183 KVM qemu 198466, guest SSH admin@127.0.0.1:10022/vincent, tw2srv task, UDP 32200/32201) = behavioral ground truth via probe capture. Go port = master /home/vincent/rea-work/tx2-go-re (235), cluster 32200 live, TW2_CCP_MODE=orig155.

**Spec:** docs/PROBLEMS.md (debt ledger) + this plan's gap inventory ①-⑦.

## Global Constraints

- Source of truth order: ORIG live capture > zword decompile > dial2/golden frames. Conflicts: binary wins.
- Max 2 parallel subagents (Vincent 12-17). Each task: commit per batch on its branch, merge to master by main line after verify.
- BigWorld source only 14.4.1 (~/rea-work/bw-1441/programming/) when engine semantics needed.
- Real-client acceptance = Vincent screenshot on VM (final gate, not logs).
- Go build: GOTOOLCHAIN=local ~/go/bin/go; cluster restart: pgrep -x per name → kill -9 literal pids → rm -f run/*.lock → setsid tw2cluster run --conf conf-test/cluster.ini --ports data/ports.xml.
- Every task ends: docs/PROBLEMS.md update + CF knowledge record (project_knowledge_create via 18766 MCP, idempotency_key).

## Review Focus

- Real client (tw2.exe GBK names, empty charlist, multi-char) must never see truncated/garbled names or empty-name rows (G13).
- Any dispatcher path ORIG handles must not silently-drop in Go (the 0x08/0xd3 lesson: audit ALL kind/flags branches).
- eid collisions between monsters (2..408), account (1), player (2), NPCs (665+) must follow ORIG global counter semantics.
- attr/skill tables for lv1-70 × all schools must match ORIG, not just the two verified points.
- pbkdf2 iteration count must match ORIG or passwords break on some accounts.

---

### Task A: Full baseApp dispatch-tree diff (② — in flight, sa-0-f1371d66)

**Files:** Modify: src/internal/server/server_login.go:162 (onBaseAppPacketLocked), src/internal/protocol/parse.go:362
**Consumes:** ORIG live capture (VM probe), zword miniclient--Session.onBaseApp.c (0x876780), miniclient--Session.onServerIE.c (0x8791c0)

- [ ] Step 1: Probe ORIG live: a1→a4→baseAppLogin→08 d3×3→b801 burst→create→select→world entry; capture every ORIG response frame (probe_realclient.py, run in VM guest python).
- [ ] Step 2: Same probe vs Go 32200; frame-by-frame diff; enumerate EVERY dropped/divergent path (not just 0x08/0xd3).
- [ ] Step 3: Port missing dispatch branches: body[0]&0x80==0→onServerIE(ieId=body[1], len=u16@body[2] byteswap, body@body+4); any others found in Step 2. Route before generic ParseBaseAppPacketWith.
- [ ] Step 4: go test ./... PASS; restart 32200; re-run probe vs Go = zero divergences on login→world-entry chain.
- [ ] Step 5: Commit master; append capture+diff to docs/dual-run-wire-diff.md; CF record.

### Task B: Full zword↔Go symbol diff (① inventory)

**Files:** Create: tools/parity_diff.py, docs/parity-report.md
**Consumes:** extract/decompiled/*.c (2849), src/internal/**/*.go

- [ ] Step 1: tools/parity_diff.py — extract zword symbol names (module--Symbol.c → module.Symbol), normalize Go method/func names (server_login.go func (s *Server) onX → server.onX); emit per-module: zword count, Go count, missing list.
- [ ] Step 2: Run; write docs/parity-report.md: missing symbols grouped by module, each tagged STUBBED (stubs.go)/MISSING/RENAMED.
- [ ] Step 3: Triage: which missing symbols are on real-client hot paths (login/baseApp/AoI/charlist/combat) vs cold (selfcheck/tooling). Hot list feeds Tasks C/D/E.
- [ ] Step 4: Commit; CF record.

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

## Wave plan (max 2 parallel)

- Wave 1 (now): A (in flight sa-0-f1371d66) + B
- Wave 2: E + G (wire/data, independent)
- Wave 3: C + D (stubs, after B triage); H anytime a slot frees
- Wave 4: I + J (needs ORIG live captures from A infra)
- Wave 5: K + L
- Final: Vincent real-client full E2E screenshot acceptance (login→create→select→world→combat→shop→GM).

ETA: A 1.2h (running) · B 1h · C 3h · D 2h · E 4h · F 2h · G 3h · H 3h · I 2h · J 3h · K 2.5h · L 4h ≈ 31.5h agent serial; with 2-parallel ≈ 4 working days.
