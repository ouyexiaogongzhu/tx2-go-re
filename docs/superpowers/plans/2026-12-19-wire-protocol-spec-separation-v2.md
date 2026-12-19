# Wire Protocol Spec Separation — v2: Three-Layer, GitHub-Accelerated

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:subagent-driven-development or superpowers:executing-plans. Phases 2-6 are SCOPED — expand to full TDD sub-plans at execution (no-fabrication rule).

**Goal:** Stop the Go port diverging from ORIG by (a) recovering what ORIG does with the RE tools already on 235, (b) verifying every frame byte-for-byte against ORIG, (c) storing only verified ground truth. Root cause of "Go 一直有問題" = **fabrication + no verification gate**, NOT missing tools.

**Supersedes:** v1 (commit `b026b5d`). v2 adds the three-layer framing, Ghidra gap-filling (Layer R), protodissect acceleration, and evidence-first tagging.

## Why v2 — root cause + GitHub deep-dive verdict

The CCP physique bug proved it: the decompile (`PhysiqueFromCreate@0x7eb3a0`) was **present and correct**, the Go port **ignored it**. A better decompiler would not have caught that — only a byte-level verification gate would. So GitHub scout verdicts:

| GitHub find | What it does | Verdict | Why |
|---|---|---|---|
| **Ghidra 12.2 headless** (already on 235) | recover constants/functions zword lost | ✅ **ADOPT (already have)** | Layer-R gap-filling; `analyzeHeadless` + `ghidra_scripts` present; batch work needs no GUI |
| LaurieWired/GhidraMCP, bethington/ghidra-mcp, djandrei/ghidra-headless-mcp | agent-driven Ghidra over MCP | ⏸️ **DEFER** | prereq friction (need JDK 21/25, Python 3.10-3.13; 235 has JDK 17 / Py 3.14) + batch RE doesn't need interactive MCP; headless scripting covers it |
| **protodissect** (dilates) | PCAP → deterministic field inference → facts.json + PROTOCOL.md + Wireshark Lua | ✅ **ADOPT** | accelerates Layer-V frame extraction for Phases 2-6; needs a `tcpdump` PCAP step on 235 |
| kaitai_struct | declarative binary-format language → Go parsers | ⏸️ **DEFER** | Phase 6 spec-as-source candidate; ksc is Java + our frames have GBK/varlen nodes; JSON validator is zero-dep |
| emiluzelac/universal-reverse-engineering | evidence-first RE skill (observed/inferred/verified/unknown) | ✅ **ADOPT (methodology only)** | the evidence-tag discipline directly counters fabrication; adopt as CF-record convention, not a drop-in skill |
| EncidXVII / tihanyin REx-skill / smartworldarafath REA_Skill (549) | generic RE agent skills | ❌ **REJECT** | generic; we already have a specialized pipeline (zword+Ghidra+ORIG-diff+CF+cfgate); REA_Skill is bloat |
| MaryamAsgari1993 spec-driven-differential-conformance | learn→diff Mealy→replay→LLM (ICECCS'26) | 📖 **REFERENCE** | validates the verification layer's shape; research pipeline, not a tool |
| protocol-state-fuzzer / AFLNet / DPIFuzz | stateful protocol fuzzers | ❌ **REJECT** | wrong fit — they fuzz for protocol bugs; our problem is **fidelity vs a specific ORIG binary** (capture-diff), which we already do via probe_orig_replay |

**Honest bottom line:** no off-the-shelf GitHub project "徹底解決" this. The real accelerators are (1) Ghidra headless — already on 235, (2) protodissect — adopt, (3) evidence-first tagging — adopt. The verification layer is still built by us; that is the decisive, previously-missing piece.

## Three-layer architecture

```
Layer R  Reference   zword + Ghidra headless  → recover what ORIG does (logic + constants)
Layer V  Verification wireproto spec + protodissect + ORIG byte-diff → 啱參考 → 啱代碼  ← DECISIVE
Layer K  Knowledge   ContextForge + map       → store ONLY verified ground truth, evidence-tagged
Process  evidence-first: every claim tagged observed / inferred / verified / unknown
```

---

# LAYER R — Reference recovery (Ghidra gap-filling) — NEW

Targeted at fabrication hot-spots where zword is lossy. Use `analyzeHeadless` (Ghidra 12.2 on 235). **Prereq check first:** confirm headless runs under the installed JDK (Ghidra 12.x may want JDK 21; 235 has 17 — if blocked, use the bundled JRE or `ghidra_scripts` path that already works).

### Task R.1: recover physique clamp constants
- [ ] Locate `g_100f128` / `g_100f8d8` / `g_100fba0` in ORIG data section via Ghidra; read actual float values + set types.
- [ ] Record in CF (verified tag) → feeds `PhysiqueScaleClamp` exact bounds (currently inferred 1.0→0.0).
- **Gate:** clamp bounds no longer UNVERIFIED.

### Task R.2: recover attrstream (no-decompile area)
- [ ] `attrstream.go` is marked "Inferred (no decompile)". Decompile the ORIG attr-stream builder (@0x7cf780 area) via Ghidra headless; extract the 78-row width/offset table.
- [ ] Record in CF (verified) → feeds Phase 6 attrstream spec.
- **Gate:** attrstream widths verified against decompile, not inferred.

### Task R.3: evidence-tag convention (process)
- [ ] All new CF records carry an evidence tag: `observed` (seen in capture/binary), `inferred` (deduced), `verified` (byte-diff confirmed vs ORIG), `unknown` (gap). Sub-agent claims default to `inferred` until mainline verifies → `verified`.
- **Gate:** no `verified` tag without a byte-diff/capture handle.

# LAYER V — Verification (the decisive gate)

### Phase 0: wireproto foundation (DETAILED — executable now)
Task 0.1 spec data model + JSON loader; 0.2 transform registry; 0.3 generic frame validator (fail-loud); 0.4 frmcmp `validate` mode. *(exact steps in v1 §Phase 0 — unchanged)*
**Gate:** foundation validates physique good/bad; `go test ./internal/wireproto/` green.

### Phase 1: world-entry/CCP/physique regression gate (DETAILED — executable now)
Task 1.1 physique9 + CCP frame spec data; 1.2 `buildCharCreateBlob` regression gate (`TestBuildCharCreateBlobPhysiqueMatchesOrig` == `090100000000000080`; verify it FAILS on pre-fa00a4a verbatim code). *(exact steps in v1 §Phase 1)*
**Gate:** regression gate green; CCP spec validates ORIG OGT3 capture.

### Phase 2-6: frame families (SCOPED — protodissect-accelerated)
For each family, the extraction loop is now:
1. **PCAP** — `tcpdump -i lo port 32200/32201` (235) during a probe run → ORIG + Go captures.
2. **protodissect** — `protodissect infer capture.pcap --port N` → `facts.json` (deterministic field layout) + `PROTOCOL.md`.
3. **Cross-check** facts.json vs ORIG live capture vs zword/Ghidra decompile → resolve to `verified` bytes.
4. **Expand to TDD sub-plan** with verified bytes → spec + regression gate.

| Phase | Family | Anchor builders |
|---|---|---|
| 2 | login/charlist | BuildLoginReply, BuildCharacterCount/Detail, 0080/0081/0082 |
| 3 | AoI storm/channel | BuildChanAttrRow/AvatarUpdate/DetailedPosition, 9c01/9801/b801, **TestNoB801ServerToClient** |
| 4 | GM | BuildChatToGM, itemattr 0xE0, adminOnCell 0x88 |
| 5 | stall/dak/shop/boat | BuildStall*, BuildDak/Boat/StoneTaggedPropsN (boat/dak PARKED per Vincent) |
| 6 | npc/avatar/monster + pickle | BuildNpcDialog2Text, BuildCellPlayerAttrStream (← R.2), ParsePickleIntList |

# LAYER K — Knowledge (ContextForge + map)

- Store **only** `verified` ground truth (byte-diff/capture handles attached). `inferred`/`observed` allowed but flagged; `unknown` = explicit gap, never fabricated.
- Backfill: R.1/R.2 results + each phase's verified specs → CF (`project-knowledge-create`) + map (`tx2-go-server-re`).
- cfgate before each phase (precedent check).

---

## Execution order & compression

1. **Layer V Phase 0-1 first** (stop the bleeding; fabrication→red). Native, ~1.5h.
2. **Layer R (R.1-R.3) in parallel** — Ghidra gap-filling runs while Phase 0-1 lands (≤2 subagents; R owns Ghidra scripts, V owns wireproto — no shared files).
3. **Phase 2-6** protodissect-accelerated, ≤2 subagents, each phase ORIG-verified before tests.

壓縮：全覆蓋原 ETA ~2-3 日 → **~1-1.5 日**（protodissect 取代手動幀提取＋Ghidra headless 已就绪＋evidence-tag 防重做）｜依據：235 ghidra_12.2_PUBLIC＋ghidra_scripts（已存在）、protodissect（deterministic facts.json）、CF gate count=0（無前例，屬新規劃）

压缩偵察：L2=CF gate go-re-fabrication-rootcause/tooling-strategy count=0（無前例）｜網上=Ghidra headless（採用，235 已有）、protodissect（採用）、GhidraMCP×3（緩议：JDK/Py 版本摩擦＋批量不需要互動）、universal-RE（採用 methodology）、REx/REA_Skill（否決：generic/bloat）、state-fuzzer/AFLNet（否決：wrong fit）