# HOT stub batch triage — 2026-12-20 (wave B: navgrid integration + stub batch)

Baseline: docs/parity-goresym.json (pk-f30f3e5e) hot_missing = 85 entries.
Corpus: ~/rea-work/tx2-go-re-wc/extract/decompiled/ (2,849 per-function JSON,
pseudocode at top-level `pseudocode` or `decompilation.pseudocode`).
Gate: `CF gate: navgrid-integration count=0 opposing=false` (no precedent).

## Re-triage results

- **3 of the 4 non-dakBidBook MISSING entries are already implemented** —
  parity-goresym.json is stale vs HEAD:
  - skilldata.ParseMight → src/internal/skilldata/proofing.go:27
  - skilldata.PetNOOf → src/internal/skilldata/proofing.go:69
  - server.attackRoll.missPermille → src/internal/server/server_gameplay.go:2590
- **dakBidBook ×13**: owned by the concurrent proofing agent → not touched.
- Remaining 68 MATCHED entries all have Go implementations; triaged by
  corpus pseudocode size vs Go body size. Small Go bodies were spot-checked
  against corpus; see "Fixed" and "PARKED" below.

## Fixed this wave

1. **questdata item-slot semantics** (corpus questdata--questItems.c /
   BonusItems.c / NeedItems.c): ORIG per-quest item table has slots
   0=Gain / 1=Bonus / 2=Need. Repo had `GainItems → BonusItems → gainItm`
   (slot aliasing). Now: GainItems→gainItm (slot 0), BonusItems→bonusItm
   (slot 1), NeedItems→needItm (slot 2, unchanged). Test:
   internal/questdata/questdata_slots_test.go. server_quest.go grants gains
   via GainItems → now matches ORIG slot 0.

## PARKED (semantics not recoverable / risky without a schema decision)

| Entry | ORIG (corpus) | Why parked |
|---|---|---|
| session.(*Session).Expired | two-tier: activity window (g_1974540) + wall expiry (g_19d7518, default 0x1d4c0×1e6 ns) | both scale constants unrecoverable from decompile; repo single-TTL TTL is the ORIG default branch |
| itemrepair.MaxOf / CalcRpr / EndurePercent | proto-based: MaxOf(ty,cur) clamps cur to itemdata proto field_0x70; CalcRpr/EndurePercent derive from proto max + field_0x30 | repo model is param-based (cur,max); repo itemdata.Get(id) has no proto max-endure field → needs itemdata schema decision before port |
| Remaining 60 MATCHED entries (aoi.leaveLocked, mercury.BuildPacket, npcdata.loadInto, boatdata.load, guidenpc.*, skilldata.load*, monsterdata.load*, namefilter.Check, randprop.Roll, textenc.*, looks.*, leveldata.*, itemrepair rest, questdata rest, dakdata.*, session rest) | corpus pseudocode present for all | Go bodies already substantive (5–45 lines) and data-model-equivalent (mapaccess ≈ RLock map lookups); corpus kept as reference — revisit only when a behavioral divergence is demonstrated |

## Navgrid integration (same wave)

- Rewrote src/internal/navgrid per decompiled Load (0x93c320) + real-file
  validation (all 9 .navg parse to exact EOF):
  header magic "TW2NAVGRID\0\0" + u32 ver=1 + u32 blocks(≤0x186a0) +
  u32 dim=100; per block i32 bx, i32 by, u32 n, n×(u16 idx < dim²,
  i16 minCm, i16 maxCm). CellM = dim/100 = 1.0 m/cell; heights cm/100.
- Fixed old bug: dim field was misread as f32-bits cellM (→ 1.4e-43).
- Added ORIG symbols: NewGrid, Grid.At, ErrNotTerrainChunk, LoadFile.
- Blocked/Occupied behavior-inferred from go.exe R597 log (monster-in-model
  re-seat, 6 m radius); Blocked/Occupied decompiles are null in corpus.
- Tests: internal/navgrid/navgrid_test.go (8 tests: jn/hq/tl/bs goldens,
  Load.c error branches, NewGrid/At, Occupied/Blocked synthetic,
  LoadFile golden, TW2_NAV_DIR Load). `go build ./...` + `go vet` clean.

Commit: local only (no push), per task constraint.
