# Wire Protocol Spec Separation — v2.3: Ground-Truth Hierarchy + Conflict Resolution

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:subagent-driven-development or superpowers:executing-plans. Steps use checkbox (`- [ ]`).
> **v2.3 revision (2026-12-19):** Adds explicit ground-truth hierarchy + conflict-resolution rules (Vincent: "server(go) 没有问题(正常游戏)，碰到冲突怎么处理？"); clarifies GitHub-tool roles. Supersedes v2.2 (`826ea1f`).

**Goal:** Stop the Go port diverging from ORIG by seeding wire specs from BW-CKS's verified knowledge, byte-verifying each against ORIG live capture AND client-parse expectations, with a clear ground-truth hierarchy for resolving conflicts. Root cause of "Go 一直有問題" = **fabrication + no verification gate**, NOT a broken server.

## Reframe: Go server = working baseline, NOT ground truth

Vincent: "server(go) 没有问题 (正常游戏)." Correct — but **"正常游戏" ≠ "byte-faithful to ORIG."** The CCP physique bug proved it: the Go server ran fine (probe 1389 frames green) yet the real client crashed (0x849BB3) because the Go port stored scale verbatim while ORIG clamps. So:
- The Go server is a **working baseline** (plays the game).
- It is **NOT ground truth** — every frame must still be verified against ORIG.
- The verification layer's job: catch **specific byte divergences** (like physique), not rebuild from scratch.

## Ground-truth hierarchy & conflict resolution (NEW — the answer to "碰到冲突怎么处理")

When sources disagree, higher rank wins:

| # | Source | Authority | Example |
|---|---|---|---|
| 1 | **ORIG live wire capture** (ORIG server bytes / real-client traffic) | HIGHEST — actual behavior | origF capture, OGT3 CCP 617B |
| 2 | **ORIG binary decompile** (zword/Ghidra of tw2106serverc) | what the server does | PhysiqueFromCreate@0x7eb3a0 |
| 3 | **Real client (tw2.exe) behavior** (parsing/crash) | consumer defines correctness | 0x849BB3 crash on non-conforming physique |
| 4 | **BW-CKS 定讞/re_static** | verified KB; seeds specs; **check version applicability** (1.9.1 vs 14.4.1 vs tx2) | property-id-map (physique=23), 0x07 re_static |
| 5 | **BW-CKS ai_inferred/unverified** | LEAD — must verify vs 1-3 before pinning | 0x40 propertyChannel layout=ai_inferred |
| 6 | **Other-project reference docs** (cimmeria, BigWorld 1.9 docs) | context only — **NEVER override ORIG** | cimmeria AES-256 (contradicted ORIG → rejected) |
| 7 | **Go port current state** | the artifact under test — NOT ground truth | pre-fix "worked" but wrong physique |

**Conflict rules:**
- **Higher rank wins.** ORIG capture (1) beats BW-CKS (4/5) beats Go port (7).
- **Version conflicts** (BW-CKS cites BW 1.9.1 internals like `EntityDescription::clientServerProperties_`, msg 0x41/0x56/0x57): tx2 ORIG (tw2106serverc) + tw2.exe client are the target; BigWorld 1.9.1/14.4.1 source is engine reference only (⑩: 14.4.1 only). BW-CKS 1.9.1 findings are LEADS — verify applicability to tx2 before use.
- **BW-CKS vs ORIG capture contradiction:** ORIG capture wins (actual behavior); flag the BW-CKS finding (possibly wrong / context-specific). Example: 0x07 createCellPlayer 32B (BW-CKS) vs 617B (ORIG OGT3 CCP) — likely different frame/phase; reconcile, ORIG capture is truth for the frame being spec'd.
- **Go server "works" but conflicts with ORIG:** ORIG wins. "Works" = baseline; the physique bug proved a working server can carry divergent bytes.
- **Encryption (resolved case):** cimmeria AES-256 doc (rank 6) vs ORIG decompile zero-cipher-ops (rank 2) + plaintext wire (rank 1) → ORIG wins: tx2 is plaintext by design.

## GitHub-tool roles (clarified)

| Tool | Status | Role in plan |
|---|---|---|
| **protodissect** | ✅ ADOPT | Phase 2-6 frame extraction: PCAP → `facts.json` deterministic field inference + PROTOCOL.md. Accelerates "understand frame layout"; its output is a LEAD (rank 5) — ORIG-verify before pinning. Needs a `tcpdump` PCAP step on 235. |
| **universal-reverse-engineering** | ✅ methodology | evidence-first (observed/inferred/verified/unknown) = the Layer R.3 tag convention. Not a drop-in skill. |
| **kaitai_struct** | ⏸️ DEFER | Phase 6 spec-as-source candidate (declarative format lang → Go parsers). Current JSON validator is zero-dep; revisit at spec-as-source stage. |
| GhidraMCP ×3 | ⏸️ DEFER | JDK/Py prereq friction (need JDK 21/25, Py 3.10-3.13; 235 has JDK 17/Py 3.14) + batch RE needs no interactive MCP. Ghidra headless (on 235) covers batch. |
| REx-skill / REA_Skill | ❌ REJECT | generic; we have a specialized pipeline (zword+Ghidra+ORIG-diff+BW-CKS+cfgate). |
| state-fuzzer / AFLNet / DPIFuzz | ❌ REJECT | wrong fit — they fuzz for protocol bugs; we need fidelity vs a specific ORIG binary (capture-diff). |

## BW-CKS knowledge (carried from v2.2 — the compression enabler)

BW-CKS (MCP 8791 + MySQL 3309 live) — 132 tables: protocol_messages, client_methods 2504, cdata_rows 52K, property_data 948, symbols 375K, wdf_entries 238K, builds.

**Protocol verification status (the anti-fabrication signal):**
| msg | name | verification | use |
|---|---|---|---|
| 0x07 | createCellPlayer | re_static:rtti+stub_len+capstone | Phase 1 seed |
| 0x08 | spaceData | re_static | Phase 1 seed |
| 0x82 | characterDetail | re_static | Phase 2 seed |
| 0x40\|propertyDataID | propertyChannel | **ai_inferred ⚠️** | Phase 3 — ORIG-verify FIRST |

**定讞 client-RE:** physique=propertyDataID 23 (PHYSIQUE_INFO, ea6b2959.bwpack.xml); create-format 9B (建角恆 scale=1.0); CPython 2.5 embedded (GIL 0x61d570/0x61d600); WDF chunk-naming; cdata 94 tables; **WDF has NO OSS reader** (6 custom decoders).

**Encryption (resolved):** tx2 plaintext by design — zero cipher ops in 2850 decompiled files; channelKey = u32 session token; cimmeria AES doc = different-project reference (rank 6, rejected).

## Three-layer architecture (v2.3)

```
Layer R  Reference   COLLAPSED — BW-CKS has 定讞 protocol + client-RE; no Ghidra constant hunt
Layer V  Verification BW-CKS-seeded specs (verification-status-aware) + ORIG byte-diff + client-parse check
                      + ground-truth hierarchy for conflicts  ← DECISIVE
Layer K  Knowledge   BW-CKS (central) + ContextForge/map cross-ref; backfill this-session RE evidence
Process  evidence-first; hierarchy resolves conflicts; ORIG capture = proof
```

---

# LAYER R — Reference: COLLAPSED

- **R.1 clamp constants — DROPPED.** Absent everywhere + moot (建角恆 scale=1.0 → 0.0).
- **R.2 attrstream — CHECK BW-CKS `property_data` (948) FIRST**, Ghidra headless (@0x7cf780) only if absent.
- **R.3 evidence-tag convention — KEEP** (observed/inferred/verified/unknown; sub-agent claims default `inferred`).

# LAYER V — Verification (BW-CKS-seeded, hierarchy-aware)

### Seeding rule (verification-status-aware)
Seed each phase's spec from BW-CKS, but **only re_static/定讞/ORIG-verified layouts become specs**. ai_inferred (0x40 propertyChannel) = LEAD (rank 5) — ORIG-verify before pinning. protodissect facts.json = also a LEAD (rank 5).

| Phase | Family | BW-CKS seed | Verification gate (hierarchy rank 1-3) |
|---|---|---|---|
| 1 | world-entry/CCP/physique | 0x07/0x08 (re_static); physique=23; PHYSIQUE_INFO; create-format 9B | ORIG OGT3 CCP 617B — **reconcile 0x07 32B-vs-617B**; client-parse (tw2.exe 4e1c8ea5) |
| 2 | login/charlist | 0x82 characterDetail (re_static); b3-role-driven-sheet | ORIG charlist capture + charlist_orig_golden_test.go |
| 3 | AoI storm/channel | 0x40 propertyChannel (**ai_inferred ⚠️**); msg 0x56/0x57/0x41 | **ORIG-verify 0x40 FIRST**; origF capture; TestNoB801ServerToClient |
| 4 | GM | BW-CKS gmchat/itemattr 0xE0; cdata item_attr | ORIG decompile + GM probe |
| 5 | stall/dak/shop/boat | BW-CKS stall/dak; cdata | ORIG; boat/dak PARKED |
| 6 | npc/avatar/monster + pickle | property_data (948); attrstream widths; cdata skillNameOrder | ORIG @0x7cf780 decompile |

### Phase 0: wireproto foundation (DETAILED — executable now)
0.1 spec data model + JSON loader; 0.2 transform registry; 0.3 generic frame validator (fail-loud); 0.4 frmcmp `validate` mode.
**Gate:** validates physique good/bad; `go test ./internal/wireproto/` green.

### Phase 1: world-entry/CCP/physique regression gate (DETAILED — executable now)
- [ ] 1.0 Seed from BW-CKS (property-id-map, appearance-info-struct, 0x07/0x08 re_static); reconcile 0x07 32B-vs-617B vs ORIG OGT3.
- [ ] 1.1 physique9 + CCP frame spec data.
- [ ] 1.2 `buildCharCreateBlob` regression gate == `090100000000000080`; verify FAILS on pre-fa00a4a verbatim.
**Gate:** gate green; CCP spec validates ORIG OGT3; 32B-vs-617B reconciled; build md5 recorded.

### Phases 2-6: SCOPED — BW-CKS-seeded (re_static only) + protodissect-assisted frame extraction + ORIG-verified. ai_inferred layouts verified before spec.

# LAYER K — Knowledge (BW-CKS central + ContextForge/map)

- BW-CKS = central RE knowledge base; specs cross-ref BW-CKS slugs.
- **Backfill this-session RE/runtime evidence into BW-CKS** (fills `bwcks-re-layer` gap): crash 0x849BB3 (RVA 0x449BB3) → BW-CKS address index (currently 0); CCP physique byte-diff + ORIG OGT3 + verified specs → BW-CKS/CF (verified tag).
- Store **only** `verified` ground truth (ORIG byte-diff/capture handle). cfgate before each phase.

## Scope boundary
- **WDF/asset decryption** (238K wdf_entries, custom decoders, CPython-2.5 sampling, chunk-naming) = separate workstream (game-client-porting). BW-CKS is its KB; this plan covers protocol frames only.
- **Encryption** = tx2 has NONE by design (plaintext); out of scope.

## Execution order & compression (v2.3)

1. **Layer V Phase 0-1** (stop bleeding; fabrication→red), BW-CKS-seeded, ORIG-verified, hierarchy-aware. Native, ~1h.
2. **Phase 2-6** BW-CKS-seeded (re_static) + protodissect-assisted + ORIG-verified, ≤2 subagents. Phase 3 ORIG-verifies 0x40 (ai_inferred) first.
3. **Layer K backfill** — this-session RE evidence → BW-CKS.

壓縮：v2.2 ~0.5 日 → **v2.3 ~0.5 日**（BW-CKS re_static 直接 seed；hierarchy 防止冲突时由低 rank 源主导；protodissect 加速幀提取但输出仍系 lead 要 ORIG 驗證）

压缩偵察：L2=BW-CKS MCP（132 表；protocol re_static/ai_inferred、client-RE 定讞、builds）｜網上=protodissect（採用，幀提取 lead）、universal-RE（採用 methodology）、kaitai（緩议 Phase 6）、GhidraMCP（緩议）、REx/REA_Skill/fuzzers（否決）