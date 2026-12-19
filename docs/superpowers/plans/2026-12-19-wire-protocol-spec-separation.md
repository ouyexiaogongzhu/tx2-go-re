# Wire Protocol Spec Separation — Full-Coverage Master Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan phase-by-phase. Steps use checkbox (`- [ ]`) syntax. Phases 2-6 are SCOPED outlines — each must be expanded into a full TDD sub-plan (exact verified frame bytes + test code) at execution time, per the no-fabrication rule below.

**Goal:** Extract the entire tx2 wire protocol into a declarative JSON spec system (`data/wire/*.json`) with a shared validator, so that ANY frame-family divergence from ORIG (physique-class bugs like C0000005@0x849BB3) fails at test time instead of via real-client crash.

**Architecture:** One shared `wireproto` foundation (spec loader + transform registry + validator + frmcmp `validate`), then per-subsystem phases that add frame specs + regression gates. Builders stay imperative (validation-only, no rewrite) this iteration; spec-as-source is a later per-frame follow-on.

**Tech Stack:** Go 1.26 (GOTOOLCHAIN=local), `encoding/json`, Python 3 (frmcmp). Repo: `~/rea-work/tx2-go-re` on 235.

**Spec:** `docs/superpowers/specs/2026-12-19-wire-protocol-spec-separation.md`

## Global Constraints

- Go: `export PATH=$PATH:/home/vincent/go/bin && GOTOOLCHAIN=local go test ./...` (GOPATH==GOROOT warning benign).
- **NO FABRICATION:** each phase's exact frame bytes MUST be verified against an ORIG source (live capture `capture/`, golden `*_golden_test.go`, or `extract/decompiled/*.c`) BEFORE writing its tests. A test pinning unverified bytes is worse than no test.
- Transforms fail loud on unknown names — never silent pass.
- No builder logic changes (validation only).
- Commit per task; do NOT push (wait for Vincent).
- ORIG physique ground truth (verified): standard create (sex=1,face=0,scale=1.0,hair=0,hairColor=0) → `090100000000000080`.

## Frame-family inventory (grounded — real build functions)

| Phase | Subsystem | Key files | Key builders/frames |
|---|---|---|---|
| 0 | foundation | (new `wireproto`) | spec loader, transforms, validator, frmcmp |
| 1 | world-entry/CCP/physique | `ccp.go`, `server_login.go` | BuildCellPlayerFrame(0007), BuildCreateBasePlayer(0006), buildCharCreateBlob, physique9 |
| 2 | login/charlist | `login.go`, `parse.go`, `builders_b.go` | BuildLoginReply, BuildBaseAppLoginReply, BuildLoginStatus(0080), BuildCharacterCount(0081), BuildCharacterDetail(0082), ParseLoginRequest, a1/a4ff |
| 3 | AoI storm/channel | `aoi_storm.go`, `builders_a.go`, `builders_b.go` | BuildChanAttrRow(0x0c), BuildChanAvatarUpdate(0x0a), BuildChanDetailedPosition(0x33), BuildChanShapeshift(0xed), ChanAvRunA/B/C, BuildEnterAoI/LeaveAoI(Batch), BuildCreateEntity, 9c01/9801/b801 channel |
| 4 | GM | `build_gmchat.go`, `server_gmchat.go`, `server_gm3.go` | BuildChatToGM, BuildAttrBlockPayload, gmchat, gmkickban, itemattr 0xE0, adminOnCell 0x88 |
| 5 | stall/dak/shop/boat | `build_stall.go`, `tagged.go` | BuildStallFull/Open/Keep/Retrieve/Semi/ItemInfo, BuildCashProp24, BuildResInsertAE/RemoveAF, ParseStallC2S, BuildDak/Boat/StoneTaggedPropsN |
| 6 | npc/quest/avatar/monster + pickle | `build_npc_dialog2.go`, `iteminfo.go`, `builders_a.go`, `tagged.go`, `attrstream.go`, `pickle.go` | BuildNpcDialog2Text, BuildQuestsPropUpdate, avatar/monster/skillmaster tagged props, BuildCellPlayerAttrStream/Values, ParsePickleIntList |

## Execution order

Phase 0 → 1 sequential (foundation first). Phases 2-6 are independent subsystems — can parallelize across ≤2 subagents AFTER phase 0 lands, but each phase expands into a full TDD sub-plan with ORIG-verified bytes first.

---

# PHASE 0: wireproto foundation (DETAILED — executable now)

### Task 0.1: spec data model + JSON loader

**Files:** Create `src/internal/wireproto/spec.go`, Test `src/internal/wireproto/spec_test.go`

**Produces:** `FieldSpec{Name,Type,Enc string; Const *int64; Transform string}`, `FrameSpec{Frame,Desc string; Fields []FieldSpec; OrigSamples []string}`, `LoadSpec(path) (*FrameSpec,error)`, `(FrameSpec).Field(name) (FieldSpec,bool)`.

- [ ] Step 1: failing test — load a sample JSON spec, assert frame name + a field's transform resolves.
- [ ] Step 2: run → FAIL (undefined).
- [ ] Step 3: implement (json.Unmarshal; `Const *int64` so absent≠0).
- [ ] Step 4: run → PASS.
- [ ] Step 5: commit `feat(wireproto): JSON wire-spec data model + loader`.

### Task 0.2: transform registry

**Files:** Create `src/internal/wireproto/transforms.go`, Test `transforms_test.go`

**Produces:** `PhysiqueScaleClamp(float32) float32` (1.0→0.0, NaN→0.0, else passthrough — ORIG bounds g_100fba0/g_100f8d8 not yet readable from packed binary, documented), `PhysiqueHairColorOrig(int) int` (→128), registries `ScaleTransforms`/`HairColorTransforms` keyed by name.

- [ ] Step 1: failing test — `PhysiqueScaleClamp(1.0)==0.0`, `(0.5)==0.5`; `PhysiqueHairColorOrig(0)==128`.
- [ ] Step 2: run → FAIL.
- [ ] Step 3: implement + comment each with ORIG source (PhysiqueFromCreate@0x7eb3a0; verified OGT3/甲乙).
- [ ] Step 4: run → PASS.
- [ ] Step 5: commit `feat(wireproto): ORIG PhysiqueFromCreate transforms`.

### Task 0.3: generic frame validator

**Files:** Create `src/internal/wireproto/validate.go`, Test `validate_test.go`

**Produces:** `Divergence{Field,Expected,Got string}`, `ValidateFrame(frame []byte, spec *FrameSpec) []Divergence` — decode per field type/enc, apply named transforms to EXPECTED side, check `const`; unknown transform → Divergence (fail loud). Plus `ValidatePhysique(phys [9]byte, spec) []Divergence` convenience wrapper.

- [ ] Step 1: failing tests — good physique `090100000000000080` accepted; buggy `0901000000803f0000` rejected with field divergences; unknown transform name rejected.
- [ ] Step 2: run → FAIL.
- [ ] Step 3: implement.
- [ ] Step 4: run → PASS.
- [ ] Step 5: commit `feat(wireproto): field-level frame validator (fail-loud)`.

### Task 0.4: frmcmp `validate` mode

**Files:** Modify `tools/frmcmp.py`

**Produces:** `frmcmp.py validate <hex> <spec.json>` — parse per spec, print `field=... OK/DIVERGE(expected,got)`.

- [ ] Step 1: add `validate` branch (minimal JSON reader, no deps).
- [ ] Step 2: test — `validate 090100000000000080 data/wire/physique9.json` → all OK; `validate 0901000000803f0000 ...` → DIVERGE scale+hairColor.
- [ ] Step 3: commit `tools(frmcmp): validate mode`.

**Phase 0 gate:** foundation loads specs, validates physique good/bad correctly, frmcmp validate works. `go test ./internal/wireproto/` green.

---

# PHASE 1: world-entry / CCP / physique regression gate (DETAILED — executable now)

### Task 1.1: physique9 + CCP frame spec data

**Files:** Create `data/wire/physique9.json`, `data/wire/ccp_world_entry.json`

physique9.json: fields school(const 9)/sex/face/scale(transform physique_scale_clamp)/hair/hairColor(transform physique_haircolor_orig); `orig_samples:["090100000000000080"]`.
ccp_world_entry.json: 0007 body — spaceID u32, vehicleID u32 **const=0** (foot chars), 6×f32 pos, physique ref; `orig_samples` = ORIG OGT3 617B body hex (name node `4f475433`).

- [ ] Step 1: write both spec files.
- [ ] Step 2: test — load both; assert vehicleID Const==0; physique transforms resolve.
- [ ] Step 3: commit `feat(wire): physique9 + CCP world-entry specs`.

### Task 1.2: buildCharCreateBlob regression gate (THE missing gate)

**Files:** Create `src/internal/server/charcreate_physique_golden_test.go`

**Produces:** `TestBuildCharCreateBlobPhysiqueMatchesOrig` — `buildCharCreateBlob(1,0,1.0,0,0)` physique == `090100000000000080`. `TestBuildCharCreateBlobValidates` — output passes `ValidatePhysique`.

- [ ] Step 1: write tests (exact code in Phase-1 spec §4).
- [ ] Step 2: run → PASS on post-fa00a4a. **Verify gate:** temporarily revert buildCharCreateBlob to verbatim → must FAIL `0901000000803f0000`; restore → PASS.
- [ ] Step 3: commit `test(server): buildCharCreateBlob physique regression gate (catches C0000005@0x849BB3 class)`.

**Phase 1 gate:** `TestBuildCharCreateBlobPhysiqueMatchesOrig` green; CCP spec validates ORIG OGT3 capture; vehicleID const=0 enforced.

---

# PHASE 2: login / charlist (SCOPED — expand to TDD sub-plan at execution)

**Scope:** a1, a4ff, baseAppLogin reply, 0080 loginStatus, 0081 charCount, 0082 charDetail, charlist physique (byte0=school rule).
**Files:** `login.go` (BuildLoginReply/BuildBaseAppLoginReply/BuildLoginStatus/ParseLoginRequest), `builders_b.go` (BuildCharacterCount/BuildCharacterDetail), `server_login.go` (charlistPhysiqueBytes), existing `charlist_orig_golden_test.go`.
**Approach:** extract specs for 0080/0081/0082; pin charDetail rows + charlist physique against ORIG captures (charlist_orig_golden_test.go is the existing anchor). Verify exact bytes vs `capture/` + golden before writing tests.
**Key tests:** `TestCharacterDetailMatchesOrig`, `TestCharlistPhysiqueByte0IsSchool`, `TestLoginReplyFrameShape`.
**Gate:** charlist/login frames spec-validated; charlistPhysiqueBytes byte0=school rule pinned by test.

# PHASE 3: AoI storm / channel (SCOPED)

**Scope:** 0x0c attrRow, 0x0a avatarUpdate (ChanAvRunA/B/C), 0x33 detailedPosition, 0xe5/e6/e7 entity, 0xed shapeshift, 9c01/9801/b801 channel structure, enterAoI/leaveAoI(Batch), createEntity.
**Files:** `aoi_storm.go`, `builders_a.go` (BuildEnterAoI/LeaveAoI/LeaveAoIBatch/DetailedPosition/ForcedPosition), `builders_b.go` (BuildCreateEntity).
**Approach:** channel-frame specs (9c01/9801/b801 layout), entity-frame specs (e5/e6/e7), attrRow/avatarUpdate run specs. **Encode the b801 S>C prohibition as a test rule** (origF proves ORIG sends ZERO b801 server→client). Verify bytes vs origF + `aoi_storm_golden_test.go`.
**Key tests:** `TestChanFrameStructure`, `TestNoB801ServerToClient`, `TestAoiStormEntityFrames`, `TestAvatarUpdateRuns`.
**Gate:** AoI frames validated; b801 S>C divergence caught by test (the portalTeleport latent bug class).

# PHASE 4: GM (SCOPED)

**Scope:** gmchat, gmkickban, itemattr 0xE0, chatToGM, adminOnCell 0x88 uplink.
**Files:** `build_gmchat.go` (BuildChatToGM/BuildAttrBlockPayload), `server_gmchat.go`, `server_gm3.go`.
**Approach:** GM uplink IE dispatch spec + itemattr 0xE0 spec; GM command wire parity vs ORIG. Verify vs `extract/decompiled/` + GM probe outputs.
**Key tests:** `TestItemAttr0xE0`, `TestGMChatUplink`, `TestGMKickBanWire`.
**Gate:** GM frames spec-validated.

# PHASE 5: stall / dak / shop / boat (SCOPED)

**Scope:** stall full/open/keep/retrieve/semi/itemInfo, cashProp24, resInsertAE/resRemoveAF, dak/boat/stone tagged props, ParseStallC2S.
**Files:** `build_stall.go`, `tagged.go` (BuildDak/Boat/StoneTaggedPropsN, BuildStallSemiArgs).
**Approach:** stall C2S parse + S>C build specs; tagged-props specs. **Respect PARKED:** boat/dak_paths/shops.json are PARKED per Vincent — spec them but don't block on missing WDF data.
**Key tests:** `TestStallRoundTrip`, `TestDakTaggedProps`, `TestCashProp24`.
**Gate:** stall/dak frames validated (PARKED items stubbed honestly).

# PHASE 6: npc/quest/avatar/monster props + pickle/tagged foundation (SCOPED)

**Scope:** npcDialog/npcDialog2, questsPropUpdate, avatar/monster/skillmaster tagged props, attrstream 78-row, pickle int list.
**Files:** `build_npc_dialog2.go`, `iteminfo.go`, `builders_a.go` (avatar/monster prop builders), `tagged.go`, `attrstream.go` (BuildCellPlayerAttrStream/Values, ORIG @0x7cf780), `pickle.go` (ParsePickleIntList).
**Approach:** attrstream 78-row spec vs ORIG @0x7cf780 decompile; pickle int-list spec; tagged-props parity specs.
**Key tests:** `TestAttrStreamWidths`, `TestPickleIntListRoundTrip`, `TestTaggedPropsParity`.
**Gate:** attrstream/pickle/tagged validated vs ORIG decompile.

---

## Self-review notes

- Spec coverage: foundation→Phase 0; the C0000005 bug→Phase 1; every frame family in the inventory→Phases 2-6.
- Phase 0-1 carry exact test code (executable now, grounded in the verified bug). Phases 2-6 are scoped outlines by design — exact frame bytes for those are NOT yet ORIG-verified, so writing their test code now would violate the no-fabrication rule; each expands to a full TDD sub-plan at execution.
- Type consistency: `FrameSpec`/`FieldSpec`/`LoadSpec`/`ValidateFrame`/`Divergence` consistent across Phase 0→1.
- Phase 3's `TestNoB801ServerToClient` encodes the origF-proven rule (ORIG zero b801 S>C) — catches the portalTeleport latent divergence class.