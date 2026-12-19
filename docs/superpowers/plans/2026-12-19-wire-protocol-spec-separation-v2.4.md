# Wire Protocol Spec Separation — v2.4: Provenance Quarantine + UNKNOWN Handling

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:subagent-driven-development or superpowers:executing-plans.
> **v2.4 revision (2026-12-19):** Adds provenance-quarantine (avoid BigWorld-1.9.1 contamination from BW-CKS) + explicit UNKNOWN state. Answers Vincent: "bwcks有大量bigworld的信息，怎么避免污染？未知信息怎么修正计划？" Supersedes v2.3 (`7e68e98`).

**Goal:** Stop the Go port diverging from ORIG. Specs are derived from tx2 ORIG evidence; BW-CKS is navigation + corroborated conclusions, NEVER a byte source. Unknowns stay unknown until tx2 ORIG resolves them.

## Reframe (carried): Go server = working baseline, NOT ground truth
"正常游戏" ≠ "byte-faithful". The physique bug proved a working server (probe 1389 frames green) can carry divergent bytes (real client crashed 0x849BB3). Go server is a baseline; every frame still verified against ORIG.

## NEW: Provenance quarantine (the contamination defense)

BW-CKS is MIXED-provenance (verified 2026-12-19). Audit of the findings this plan would use:

| Finding | Real source | Provenance tag |
|---|---|---|
| 0x07 createCellPlayer (32B) | `refs/answers/enable-entities-0x0b.md` + tx2 runtime 實測 | `tx2-runtime` |
| 0x08 spaceData | `refs/answers/spaceData.md` + handler 0x48daf0 (tx2 binary) | `tx2-decompile` |
| 0x82 characterDetail | `charlist-appearance-physique.md` (一手源) | `tx2-runtime` |
| property-id-map (physique=23) | derivation via `EntityDescription::clientServerProperties_` + msg 0x41/0x56/0x57 | **`bw191-engine`** (but value=23 corroborated by tx2 wire-id table) |
| appearance-info-struct | `ea6b2959/3f2feccf/9c05fc29.bwpack.xml` | **AMBIGUOUS** — bwpack.xml is BigWorld *format*; may be tx2 *content* (client asset). Must confirm. |
| claims distribution | tx2 ≥100 / tw2 ≥100 / dial ≥100 / bigworld 52 | mixed |

### The contamination risk is subtle
- **Wrong derivation, right conclusion:** property-id-map derives physique=23 via BigWorld `EntityDescription::clientServerProperties_` (bw191-engine). The DERIVATION may not apply to tx2's custom Go server, but the CONCLUSION (23) is corroborated by tx2's wire-id table. → Trust the corroborated conclusion, NEVER the derivation path.
- **False-alarm contradiction:** 0x07 (32B, tx2-runtime) vs CCP (617B) may be DIFFERENT frames (0x07 = spaceEntry handoff; CCP = world-entry). Earlier plan treated this as a contradiction to reconcile — it may not be one. Confirm frame identity before treating as conflict.

### Provenance tags (every knowledge item used gets one)
| Tag | Meaning | Use |
|---|---|---|
| `tx2-runtime` | measured from tx2 client/ORIG server | trust; still ORIG-capture-verify |
| `tx2-decompile` | from tw2106serverc/tw2.exe | trust (ORIG ground truth) |
| `tx2-asset` | bwpack.xml IF confirmed tx2 client asset | trust for struct defs |
| `bw191-engine` | EntityDescription / engine msg 0x41/0x56/0x57 derivation | **LEAD ONLY — derivation untrusted; conclusion needs tx2 corroboration** |
| `unknown` | source unclear | FORBIDDEN for pinning |

### Quarantine rules
1. **Spec bytes come ONLY from `tx2-*` tags.** `bw191-engine` NEVER supplies bytes — at most navigation ("go look here").
2. **`bw191-engine` conclusion upgrades only with `tx2-*` corroboration.** physique=23: bw191-derivation + tx2-wire-table → usable; but the derivation path is NOT written into the spec.
3. **Contradiction → ORIG wins + flag.** Confirm frame identity first (0x07 vs CCP); if same frame, ORIG capture wins, BW-CKS finding flagged.
4. **bwpack.xml provenance must be resolved:** confirm whether `ea6b2959/3f2feccf/9c05fc29.bwpack.xml` are extracted from tx2 client (→ `tx2-asset`, trust) or BigWorld-1.9.1 engine files (→ `bw191-engine`, lead). Until confirmed, treat as LEAD.

## NEW: UNKNOWN handling (未知信息怎么修正计划)

Spec field states: `verified` (tx2-ORIG-backed) / `lead` (BW-CKS but no tx2 corroboration) / `unknown` (no source).
- **`lead`/`unknown` BLOCK pinning** — spec is DRAFT, not ground truth.
- **Resolution is tx2-ORIG-only:** (a) capture the frame from ORIG server, (b) decompile tw2106serverc, (c) confirm bwpack.xml is tx2 asset. **NEVER** fill unknown with BW derivation or guesses.
- A phase meeting an unknown field **defers that frame** until tx2 ORIG evidence exists.

## Ground-truth hierarchy (carried from v2.3, higher wins)
1 ORIG live capture > 2 ORIG decompile > 3 real-client behavior > 4 BW-CKS 定讞/re_static (check version+provenance) > 5 BW-CKS ai_inferred (lead) > 6 other-project docs (NEVER override ORIG) > 7 Go port (artifact under test).

**Conflict rules:** higher rank wins; BW-CKS 1.9.1 cites = leads (verify vs tx2); BW-CKS vs ORIG → ORIG wins; Go "works" but conflicts → ORIG wins; encryption resolved (cimmeria AES rank6 vs ORIG zero-cipher rank2 → plaintext by design).

## GitHub-tool roles (carried)
protodissect ADOPT (Phase 2-6 frame extraction; output = `lead`, ORIG-verify); universal-RE methodology (evidence-first tags); kaitai DEFER (Phase 6); GhidraMCP DEFER (prereq friction); REx/REA_Skill/fuzzers REJECT.

## BW-CKS knowledge (carried, now provenance-tagged)
Protocol: 0x07/0x08/0x82 (re_static, tx2-sourced) seed Phase 1-2; 0x40 propertyChannel (ai_inferred) = Phase 3 lead, ORIG-verify first. 定讞 client-RE: physique=23 (corroborated), create-format 9B, CPython-2.5, WDF chunk-naming, cdata 94 tables, WDF no-OSS-reader. Encryption: tx2 plaintext by design.

## Three-layer architecture (v2.4)
```
Layer R  Reference   COLLAPSED — BW-CKS has 定讞 protocol + client-RE; no Ghidra constant hunt
Layer V  Verification ORIG-derived specs (provenance-quarantined) + ORIG byte-diff + client-parse check
                      + ground-truth hierarchy + UNKNOWN state  ← DECISIVE
Layer K  Knowledge   BW-CKS (provenance-tagged) + ContextForge/map; backfill this-session RE evidence
Process  evidence-first; BW-CKS = navigation/corroboration, ORIG = bytes; unknowns deferred
```

---

# LAYER R — Reference: COLLAPSED
- R.1 clamp constants — DROPPED (absent + moot, 建角恆 scale=1.0→0.0).
- R.2 attrstream — CHECK BW-CKS `property_data` (948) FIRST (provenance-tag), Ghidra headless (@0x7cf780) only if absent.
- R.3 evidence-tag convention — KEEP (observed/inferred/verified/unknown + provenance tags).

# LAYER V — Verification (ORIG-derived, provenance-quarantined)

### Seeding rule (v2.4 — provenance-aware)
Seed each phase's spec from BW-CKS **as navigation only**. Actual spec bytes come from tx2 ORIG (capture/decompile/confirmed-asset). `bw191-engine` conclusions need tx2 corroboration. `lead`/`unknown` fields block pinning.

| Phase | Family | BW-CKS navigation (tag) | Byte source (tx2 ORIG) |
|---|---|---|---|
| 1 | world-entry/CCP/physique | 0x07/0x08 (tx2-runtime/decompile); physique=23 (corroborated); PHYSIQUE_INFO (**confirm bwpack.xml**) | ORIG OGT3 CCP capture; **confirm 0x07≠CCP frame identity**; client-parse (tw2.exe 4e1c8ea5) |
| 2 | login/charlist | 0x82 characterDetail (tx2-runtime) | ORIG charlist capture + golden test |
| 3 | AoI storm/channel | 0x40 propertyChannel (**ai_inferred, bw191-engine**) | **ORIG-verify 0x40 FIRST**; origF capture; TestNoB801ServerToClient |
| 4 | GM | BW-CKS gmchat/itemattr 0xE0 (tag) | ORIG decompile + GM probe |
| 5 | stall/dak/shop/boat | BW-CKS stall/dak (tag) | ORIG; boat/dak PARKED |
| 6 | npc/avatar/monster + pickle | property_data (948, tag); attrstream | ORIG @0x7cf780 decompile |

### Phase 0: wireproto foundation (DETAILED — executable now)
0.1 spec data model + JSON loader (**with provenance tag + verified/lead/unknown field state**); 0.2 transform registry; 0.3 generic frame validator (fail-loud; **lead/unknown blocks pin**); 0.4 frmcmp `validate` mode.
**Gate:** validates physique good/bad; `go test ./internal/wireproto/` green.

### Phase 1: world-entry/CCP/physique regression gate (DETAILED — executable now)
- [ ] 1.0 **Confirm frame identity: is CCP (617B) the same frame as 0x07 (32B)?** If different, no contradiction. Confirm bwpack.xml provenance (tx2-asset vs bw191-engine).
- [ ] 1.1 physique9 + CCP frame spec data (bytes from ORIG OGT3; provenance-tagged).
- [ ] 1.2 `buildCharCreateBlob` regression gate == `090100000000000080`; verify FAILS on pre-fa00a4a verbatim.
**Gate:** gate green; CCP spec validates ORIG OGT3; frame identity + bwpack.xml provenance resolved; build md5 recorded.

### Phases 2-6: SCOPED — BW-CKS navigation (provenance-tagged) + protodissect-assisted extraction + ORIG-derived bytes. lead/unknown blocks pin.

# LAYER K — Knowledge (BW-CKS provenance-tagged + ContextForge/map)
- BW-CKS = central RE KB; specs cross-ref BW-CKS slugs **with provenance tags**.
- **Backfill this-session RE evidence** (fills `bwcks-re-layer` gap): crash 0x849BB3 (RVA 0x449BB3) → BW-CKS address index; CCP physique byte-diff + ORIG OGT3 + verified specs → BW-CKS/CF (verified tag).
- Store **only** `verified` ground truth (ORIG byte-diff/capture handle). cfgate before each phase.
- **KB ownership ambiguity (must resolve):** AGENTS.md says BW-CKS retired / ContextForge canonical, but BW-CKS is alive and Vincent directs its use. Clarify which is canonical for writes before backfill.

## Scope boundary
- WDF/asset decryption = separate workstream (game-client-porting). This plan = protocol frames only.
- Encryption = tx2 has NONE by design (plaintext); out of scope.

## Execution order & compression (v2.4)
1. **Resolve 2 blocking unknowns FIRST (cheap, ~30min):** (a) frame identity 0x07 vs CCP; (b) bwpack.xml provenance. These gate Phase 1 seeding.
2. **Layer V Phase 0-1** (foundation + regression gate), ORIG-derived bytes, provenance-quarantined. Native, ~1h.
3. **Phase 2-6** BW-CKS navigation + protodissect + ORIG-derived bytes, ≤2 subagents. Phase 3 ORIG-verifies 0x40 first.
4. **Layer K backfill** (after KB-ownership clarified) — this-session RE evidence → KB, provenance-tagged.

壓縮：v2.3 ~0.5 日 → **v2.4 ~0.5 日 + 30min unknown-resolution**｜依據：provenance 隔離防止 bw191-engine 污染；UNKNOWN 阻礙 pin 防止猜測填補；先解 2 個 blocking unknown（frame identity + bwpack.xml）先至 seed Phase 1

压缩偵察：L2=BW-CKS MCP（132 表；provenance 實測：0x07/0x08/0x82=tx2-sourced、property-id-map=bw191-engine、bwpack.xml=ambiguous）｜網上=protodissect（採用，lead）、universal-RE（採用）、kaitai（緩议）、GhidraMCP（緩议）、REx/REA_Skill/fuzzers（否決）