# Wire Protocol Spec Separation — v2.1: Three-Layer, BW-CKS-Seeded

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:subagent-driven-development or superpowers:executing-plans. Steps use checkbox (`- [ ]`).
> **v2.1 revision (2026-12-19):** BW-CKS MCP deep-search (8791, MySQL 3309 LIVE) confirmed protocol knowledge is already 定讞 there → Layer R collapsed, Layer V now BW-CKS-seeded. Supersedes v2 (`53b994c`) and v1 (`b026b5d`).

**Goal:** Stop the Go port diverging from ORIG by seeding wire specs from BW-CKS's already-verified (定讞) protocol knowledge, then byte-verifying each against ORIG live capture. Root cause of "Go 一直有問題" = **fabrication + no verification gate**, NOT missing knowledge.

## BW-CKS deep-search result (the compression enabler)

Queried via BW-CKS MCP (`bw_find_symbol`/`bw_find_protocol`/`bw_find_finding`/`bw_find_claim`/`bw_search_doc`, MySQL 3309 live):

**FOUND — 定讞 wire-protocol knowledge (seed Layer V specs from these, do NOT re-derive):**
- **physique = propertyDataID 23** (PHYSIQUE_INFO, Avatar `9c05fc29`, msg 0x56/0x57); aspect=22; lv=1 (msg 0x41). Full 948-row table: `exports/property_map.json` + `property_data` table. *(finding `property-id-map`, 定讞)*
- **PHYSIQUE_INFO / APPEARANCE_INFO struct** = `ea6b2959.bwpack.xml` DataTypes. *(finding `appearance-info-struct`, 定讞)*
- **characterDetail** ClientMethod = KEY_NAME, LEVEL, APPEARANCE_INFO, PHYSIQUE_INFO (`3f2feccf.bwpack.xml`).
- **0x07 createCellPlayer**: `spaceID u32 | spaceEntryID{ip u32,port u16,salt u16} | 16B` (body 32B, runtime `07 00 20`). *(proto 定讞; verification re_static:rtti+stub_len+capstone)*
- **physique create format**: after name 9B = sex u8, face u8, scale f32 (**建角恆 1.0**), hair u8, hairColor u8, birthplace u8. Legal ranges: face/hair/hairColor 0..3, birthplace 1..3, sex 1/2. *(source 779e03c4.py:1585-1605)*
- **In-world physique/lv/aspect** via 0x40 propertyChannel (delta). *(proto 定讞)*
- **0x82 characterDetail** roles.json-driven. *(claim `b3-role-driven-sheet`, verified)*

**NOT FOUND — the ORIG clamp constants:** `g_100f128`/`g_100f8d8`/`g_100fba0` absent everywhere (BW-CKS sym/addr/claim/doc = 0; zword = `extern` symbols; ContextForge = 0). **But moot:** BW-CKS 定讞 confirms 建角恆送 scale=1.0 → clamps to default 0.0 (verified OGT3 `090100000000000080`). Exact bounds never affect the real client.

**CAVEAT (honest):** some BW-CKS findings cite BigWorld **1.9.1** internals (`EntityDescription::clientServerProperties_`, msg 0x41/0x56/0x57). Per ⑩ (14.4.1 only) these are **leads to cross-check vs ORIG capture, not gospel**. Note: BW-CKS says 0x07 body=32B but ORIG OGT3 CCP capture = 617B → likely different frame/phase; MUST reconcile against ORIG before pinning. This is exactly why verification still gates.

## Three-layer architecture (v2.1)

```
Layer R  Reference   COLLAPSED — BW-CKS already has 定讞 protocol knowledge; no Ghidra constant hunt
Layer V  Verification BW-CKS-seeded specs + ORIG byte-diff  ← DECISIVE (seed from BW-CKS, verify vs ORIG)
Layer K  Knowledge   ContextForge + map + BW-CKS cross-ref; store ONLY verified ground truth
Process  evidence-first: observed / inferred / verified / unknown; BW-CKS 定讞 = lead, ORIG capture = proof
```

---

# LAYER R — Reference: COLLAPSED (was "Ghidra gap-filling")

BW-CKS deep-search removed the need for a Ghidra reference-recovery layer:

### R.1 physique clamp constants — **DROPPED (not needed)**
- Constants absent from all 3 stores AND moot (建角恆 1.0 → 0.0, BW-CKS 定讞 + OGT3 verified).
- Physique layout source = BW-CKS findings (`property-id-map`, `appearance-info-struct`) + `ea6b2959.bwpack.xml` PHYSIQUE_INFO + `exports/property_map.json`.
- **No Ghidra task.** (If a future path needs non-1.0 scale bounds, revisit — but no such client path exists.)

### R.2 attrstream — **CHECK BW-CKS FIRST, Ghidra only if gap**
- `attrstream.go` is "Inferred (no decompile)". But BW-CKS has `property_data` (948 rows) + `property-id-map` → attr row widths/offsets may be derivable from there.
- [ ] Query BW-CKS (`bw_find_protocol`/property_data) for cell-player attr stream layout. Only if absent → Ghidra headless (@0x7cf780 area).

### R.3 evidence-tag convention — **KEEP**
- [ ] All new CF/BW-CKS records carry evidence tag: `observed`/`inferred`/`verified`/`unknown`. Sub-agent claims default `inferred` until mainline verifies vs ORIG → `verified`. No `verified` without a byte-diff/capture handle.

# LAYER V — Verification (BW-CKS-seeded, the decisive gate)

### Seeding rule (NEW — this is the compression)
Each phase's wire spec is **seeded from BW-CKS 定讞 findings first**, then byte-verified against ORIG live capture. Do NOT derive wire format from scratch. BW-CKS gives the layout to verify; ORIG capture is the proof.

| Phase | Family | BW-CKS seed (query first) | Verify vs |
|---|---|---|---|
| 1 | world-entry/CCP/physique | proto `0x07`; finding `property-id-map`(physique=23), `appearance-info-struct`(PHYSIQUE_INFO); create-format 9B + ranges; `exports/property_map.json` | ORIG OGT3 CCP capture (617B) — **reconcile 32B-vs-617B** |
| 2 | login/charlist | 0x82 characterDetail (KEY_NAME,LEVEL,APPEARANCE_INFO,PHYSIQUE_INFO); `b3-role-driven-sheet` | ORIG charlist capture + `charlist_orig_golden_test.go` |
| 3 | AoI storm/channel | 0x40 propertyChannel (in-world lv/aspect/physique delta, 0x40\|id 6 bits); msg 0x56/0x57/0x41 | origF capture; **TestNoB801ServerToClient** |
| 4 | GM | (search BW-CKS gmchat/itemattr 0xE0) | ORIG decompile + GM probe |
| 5 | stall/dak/shop/boat | (search BW-CKS stall/dak) | ORIG; boat/dak PARKED per Vincent |
| 6 | npc/avatar/monster + pickle | property_data (948 rows); attrstream widths | ORIG @0x7cf780 decompile |

### Phase 0: wireproto foundation (DETAILED — executable now, unchanged from v2)
Task 0.1 spec data model + JSON loader; 0.2 transform registry; 0.3 generic frame validator (fail-loud); 0.4 frmcmp `validate` mode.
**Gate:** foundation validates physique good/bad; `go test ./internal/wireproto/` green.

### Phase 1: world-entry/CCP/physique regression gate (DETAILED — executable now)
- [ ] 1.0 **Seed from BW-CKS**: pull `property-id-map` + `appearance-info-struct` + create-format + `0x07` layout; reconcile vs ORIG OGT3 617B CCP.
- [ ] 1.1 physique9 + CCP frame spec data (seeded from 1.0).
- [ ] 1.2 `buildCharCreateBlob` regression gate: `TestBuildCharCreateBlobPhysiqueMatchesOrig` == `090100000000000080`; verify FAILS on pre-fa00a4a verbatim code.
**Gate:** regression gate green; CCP spec validates ORIG OGT3 capture; 32B-vs-617B reconciled.

### Phases 2-6: SCOPED — each seeds from BW-CKS (query via MCP), then ORIG-verify, then expand to TDD sub-plan. No-fabrication: bytes verified vs ORIG before tests written.

# LAYER K — Knowledge (ContextForge + map + BW-CKS)

- BW-CKS 定讞 findings are the **reference source**; ContextForge/map records cross-reference BW-CKS slugs (`property-id-map`, `appearance-info-struct`, `b3-role-driven-sheet`).
- Store **only** `verified` ground truth (ORIG byte-diff/capture handle attached). BW-CKS 定讞 = lead; ORIG capture = proof.
- cfgate before each phase.

---

## Execution order & compression (v2.1)

1. **Layer V Phase 0-1** (stop bleeding; fabrication→red), seeded from BW-CKS. Native, ~1h.
2. **Phase 2-6** BW-CKS-seeded + ORIG-verified, ≤2 subagents. Each phase: query BW-CKS → reconcile vs ORIG → TDD sub-plan → spec + gate.
3. **Layer R collapsed** — no Ghidra constant hunt; attrstream checks BW-CKS `property_data` first.

壓縮：全覆蓋 v2 ETA ~1-1.5 日 → **v2.1 ~0.5-1 日**｜依據：BW-CKS MCP 定讞協議數據（property-id-map/appearance-info-struct/0x07/create-format/property_data 948 rows）直接 seed specs，唔使由零逆推；Layer R Ghidra 常量任務取消（常量三處俱無＋建角恆 1.0 故无关）

压缩偵察：L2=BW-CKS MCP（8791 live, MySQL 3309 live）property-id-map/appearance-info-struct/proto 0x07 定讞｜網上=Ghidra headless（降級：常量不需要）、protodissect（仍採用做 PCAP 幀提取）、BW-CKS MCP（採用做 spec seed 源）