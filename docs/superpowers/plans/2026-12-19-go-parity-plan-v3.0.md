# Go Parity Plan — v3.0: Goal = Playable Parity (milestone-driven)

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:subagent-driven-development or superpowers:executing-plans.
> **v3.0 (2026-12-19): GOAL PIVOT.** Vincent: "go程序要达到server(go)，已这个为目标，优化计划." The deliverable is NO LONGER "build a wire-protocol spec system" — it is **"the Go reconstruction plays normally on the real client (functional parity with ORIG)."** The spec system is demoted from deliverable to OPTIONAL tool. Supersedes v2.4 (`dfc3ac2`) as master.

## North Star
tw2.exe → Go server → login → create → select → enter world → see entities → move → (long tail) → **plays normally**.
**Final gate: Vincent's real-client screenshot.** Probe green ≠ real green (physique proved it: probe 1389 frames green yet client crashed 0x849BB3).

## Strategy: milestone-driven, fix divergences that block playability
Do NOT build infrastructure first. For each milestone: identify blocking divergences → fix → real-client verify → next.

### Milestones (playability ladder)
| M | Goal | Known blocking divergences | ETA |
|---|---|---|---|
| **M0** | Enter world, no crash | physique (FIXED fa00a4a, **unverified real-client**) | ~0.5d (verify) |
| **M1** | See entities (players/monsters/NPCs) | **AoI dispatch sent=0** (1355 events swallowed) | ~0.5-1d |
| **M2** | Move + basic interaction | movement/interaction frames unprobed | ~0.5-1d |
| **M3** | Full functionality (combat/portal/GM/stall/NPC) | ~100 untested builders; b801 portal; capture coverage | ~2-4d+ (long tail, as-needed) |

**"Plays normally" ≈ M0-M2 (~1.5-3d). M3 = full parity (nice-to-have).**

## Per-milestone loop
1. **Identify** blocking divergences (probe / frmcmp byte-diff / ORIG capture / code review).
2. **Fix** each (ORIG byte-diff verified; provenance-quarantined).
3. **Real-client verify** (Vincent).
4. Next milestone.

## Tools (NOT deliverables)
- `probe_orig_replay.py` — basic-flow regression (login→create→select→world-entry, 1390 frames).
- `frmcmp.py` — byte-diff (census + name-aware).
- ORIG capture — ground truth (origF 691 frames, OGT1/2/3, RT series).
- BW-CKS — provenance-quarantined navigation (NOT byte source).
- **wireproto spec system — OPTIONAL. Build ONLY IF divergence-catching needs it. Direct byte-diff + real-client verify may suffice (simpler).**

## Carried principles (still apply)
- **Ground-truth hierarchy:** ORIG capture > ORIG decompile > real-client > BW-CKS 定讞 > BW-CKS ai_inferred > other docs > Go port.
- **Provenance quarantine:** spec/fix bytes ONLY from tx2 ORIG; bw191-engine = navigation only; lead/unknown block pinning.
- **No fabrication:** divergence count unknown until real-client test; don't invent numbers.
- **Encryption:** tx2 plaintext by design (resolved — zero cipher ops in ORIG decompile).

## Execution order (NOW)
1. **Parallel:**
   - **Vincent (15min):** real-client test — physique re-test + login→select→world-entry→walk→check entities visible. Reports crashes/anomalies = the divergence list.
   - **Hermes (native):** fix AoI dispatch `sent=0` (M1 critical — entities not appearing = not playable). ~0.5-1d.
2. **Then:** based on real-client divergence list, fix per milestone (M0 verify → M1 → M2).
3. **Long tail:** M3 as-needed.

## ETA (honest, conditional)
- **M0-M2 "plays normally": ~1.5-3 days** — gated by real-client divergence list (unknown until Vincent tests) + AoI fix.
- **M3 full parity: +2-4 days** — gated by ORIG capture coverage for in-world scenarios.
- **Biggest variable:** real-client divergence count (only Vincent's test reveals it). I will NOT fabricate a tighter number without it.

## What changed from v2.4
| v2.4 (superseded) | v3.0 |
|---|---|
| Deliverable = wireproto spec system (Phases 0-6) | Deliverable = playable parity; spec system optional |
| Organized by frame family (world-entry/login/AoI/GM/stall/npc) | Organized by playability milestone (M0-M3) |
| Build verification infra first | Fix blocking divergences directly |
| ~1.5-2.5d for full spec coverage | ~1.5-3d to "plays normally" (M0-M2) |