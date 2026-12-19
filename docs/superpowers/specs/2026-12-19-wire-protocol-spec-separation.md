# Wire Protocol Spec Separation — Design Spec

**Date:** 2026-12-19
**Status:** Proposed
**Driver:** real-client crash C0000005@0x849BB3 (CCP physique divergence); ~50 min manual byte-diff to root-cause.

## Problem

The tx2 Go server reverse-engineers ORIG (tw2106serverc v1.1, binary-only, no source). Wire-format knowledge — field layout, byte order, ORIG's transformations and expected values — is scattered across three places that do not reference each other:

1. **Go builder code** (`buildCharCreateBlob`, `ccp.go`, `attrstream.go`, `builders_a/b.go`) — imperative, hardcoded per frame.
2. **ORIG decompilation** (`extract/decompiled/*.c`, e.g. `looks--PhysiqueFromCreate.c` @0x7eb3a0) — reference only, not executable.
3. **Golden captures** (`capture/t10/t10_origF.txt`, `ccp_golden_test.go`) — fixtures for a FIXED seed shape ("SeedChar").

**Failure mode (real, 2026-12-19):** `buildCharCreateBlob` stored the client's raw `scale`/`hairColor` verbatim. ORIG's `PhysiqueFromCreate@0x7eb3a0` clamps scale into a valid range (real-client 1.0 → default 0.0) and sets hairColor=128. The golden test passed (it validates the fixed SeedChar physique) but the CREATE path diverged — and `buildCharCreateBlob` had **zero test coverage**. Real tw2.exe crashed C0000005@0x849BB3 (client CCP-attribute serialization) parsing the non-conforming CCP physique. Root-caused in ~50 min by manual byte-diff: Go CCP vs ORIG CCP differ in EXACTLY 3 bytes — tail[22],[23] (scale) and tail[25] (hairColor).

## Goal

Separate wire-protocol **DATA** from code **LOGIC** across the ENTIRE tx2 wire protocol, phased by frame family:

- **DATA** — a declarative wire spec (JSON) per frame: field layout + ORIG ground-truth values/constraints + named transforms.
- **LOGIC** — builders (unchanged, imperative) + a validator that checks builder output against the spec.

Outcome: physique-class divergences fail at TEST time (not client-crash time); debugging becomes "which field deviates from spec" (`frmcmp`) instead of "byte-diff two captures and guess". Coverage is phased (Phase 0-6 in the plan): foundation + world-entry/CCP/physique first (the area of the C0000005 crash), then login/charlist, AoI storm, GM, stall/dak/shop/boat, npc/avatar/monster+pickle.

## Non-goals (this iteration)

- **Spec-as-source** (builders generate frames FROM the spec). This plan is spec-as-VALIDATION: builders stay imperative but are validated against the spec. Spec-as-source migration is a per-frame-type follow-on.
- **No-fabrication rule:** each phase's exact frame bytes MUST be verified against an ORIG source (live capture, golden test, or decompile) before its tests are written. Phases 2-6 are therefore scoped outlines in the plan, expanded to full TDD sub-plans at execution — their bytes are not yet verified, so pre-writing their test code would be fabrication.

## Phased scope (frame families)

| Phase | Subsystem | Anchor builders |
|---|---|---|
| 0 | wireproto foundation (loader/transforms/validator/frmcmp) | — |
| 1 | world-entry/CCP/physique | BuildCellPlayerFrame, buildCharCreateBlob |
| 2 | login/charlist | BuildLoginReply, BuildCharacterCount/Detail |
| 3 | AoI storm/channel | BuildChanAttrRow/AvatarUpdate/DetailedPosition, 9c01/9801/b801 |
| 4 | GM | BuildChatToGM, itemattr 0xE0 |
| 5 | stall/dak/shop/boat | BuildStall*, BuildDak/Boat/StoneTaggedPropsN |
| 6 | npc/quest/avatar/monster + pickle | BuildNpcDialog2Text, BuildCellPlayerAttrStream, ParsePickleIntList |

## Design

### 1. Spec format (DATA) — `data/wire/*.json`

Per frame type:

```json
{
  "frame": "physique9",
  "desc": "PHYSIQUE_INFO 9B, ORIG looks.PhysiqueFromCreate@0x7eb3a0",
  "fields": [
    {"name":"school","type":"u8","const":9},
    {"name":"sex","type":"u8"},
    {"name":"face","type":"u8"},
    {"name":"scale","type":"f32","enc":"le","transform":"physique_scale_clamp"},
    {"name":"hair","type":"u8"},
    {"name":"hairColor","type":"u8","transform":"physique_haircolor_orig"}
  ],
  "orig_samples": ["090100000000000080"]
}
```

- `type`: `u8|u16|u32|i32|f32|f64|bytes[N]|name_node`.
- `enc`: `le|be` (default `le`).
- `const`: required constant; validator rejects a mismatch (e.g. CCP vehicleID=0 for foot chars).
- `transform`: name into the registry (§2) — the logic/data boundary.
- `orig_samples`: verified ORIG hex for byte-level regression.

### 2. Transform registry (LOGIC) — `src/internal/wireproto/transforms.go`

Named transforms; the spec references them by name. This is where ORIG's logic lives in executable form (one place, shared by create/CCP/charlist paths):

- `physique_scale_clamp`: ORIG PhysiqueFromCreate clamp — scale outside ORIG's valid range → default 0.0 (real-client 1.0 → 0.0).
- `physique_haircolor_orig`: created-char hairColor → 128 (0x80).

Registry: `map[string]func() ` — unknown name = **validation error (fail loud, never silent pass)**.

### 3. Validator — `src/internal/wireproto/validate.go`

- `LoadSpec(path string) (*FrameSpec, error)` — JSON loader.
- `ValidatePhysique(phys [9]byte, spec *FrameSpec) []Divergence` — decode per spec, verify consts + transforms, return field-level divergences.
- `Divergence{Field string, Expected string, Got string}`.

### 4. Regression test (the key missing piece) — `src/internal/server/charcreate_physique_golden_test.go`

- `TestBuildCharCreateBlobPhysiqueMatchesOrig`: `buildCharCreateBlob(1, 0, 1.0, 0, 0)` must yield physique `090100000000000080` (ORIG ground truth — verified via ORIG live OGT3 + origF 甲乙). **This test FAILS on the pre-fa00a4a code** — it is the regression gate that was missing.
- `TestPhysiqueTransformsMatchOrig`: scale 1.0→0.0, hairColor 0→128 via the registry.

### 5. Tooling — extend `tools/frmcmp.py`

- `validate` mode: check a captured/generated frame against `data/wire/*.json` (field-level), complementing the existing `census`/`diff` modes.

## File structure

- Create: `data/wire/physique9.json`, `data/wire/ccp_world_entry.json`
- Create: `src/internal/wireproto/spec.go`, `transforms.go`, `validate.go` (+ `*_test.go`)
- Create: `src/internal/server/charcreate_physique_golden_test.go`
- Modify: `tools/frmcmp.py` (validate mode)
- **No builder changes** — validation only; builders stay imperative this iteration.

## Review focus (failure modes the spec implies)

1. Real client sends scale=1.0 / hairColor=0 → stored physique MUST be ORIG's `090100000000000080` (pinned by `TestBuildCharCreateBlobPhysiqueMatchesOrig`).
2. Non-standard scale (e.g. 0.5) → transform behaviour must match ORIG's documented mapping (pinned by `TestPhysiqueTransformsMatchOrig`).
3. Spec references an unknown transform → validator fails loud, not silent pass (pinned by `TestValidateUnknownTransformFails`).
4. CCP vehicleID must be 0 for foot chars (const check, pinned by CCP spec validation).
5. Variable-length name node must not mask field divergence (frmcmp `diff` name-aware alignment; pinned by existing diff behaviour).