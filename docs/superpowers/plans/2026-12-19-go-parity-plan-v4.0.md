# Go Parity Plan — v4.0: Playable Parity + Automation Harness (ADOPT)

> **For agentic workers:** superpowers:subagent-driven-development / executing-plans.
> **v4.0 (2026-12-19):** Adds automation-harness track (Vincent: "基于B来优化计划" = adopt a GitHub project). Consolidates v3.0 as master. Lean by intent — Vincent flagged complexity creep.

## North Star (unchanged)
Go server plays normally on real tw2.exe = ORIG parity. Final gate: Vincent's real-client screenshot. Probe green ≠ real green (physique proved it).

## Two tracks (parallel)

### Track 1 — Automation harness (ADOPT OpenPlaytest + skill logic)
**Decision: adopt `heimixieb/OpenPlaytest` (Apache-2.0) as harness skeleton, blackbox mode, + fill tw2.exe-specific logic from our skills.**

Why OpenPlaytest (assessed 2026-12-19 vs SEIA + llm-game-automation-mcp):
- Game QA harness, evidence-driven (Run→Capture→Correlate→Reproduce→Verify) — testing, not botting.
- **Dual-Side Blackbox (client + server logs + watchdog)** — correlate tw2.exe + Go server = exactly what divergence-debugging needs.
- PrintWindow capture + Win32 InputDriver + Auto-Wait/Assertions + Regression-Diff CI gate + dashboards.
- REJECT llm-game-automation-mcp: DLL injection + "offline only" + archived; our PostMessage (skill-proven) is cleaner for tw2.exe.
- SEIA = fallback (clean pixel harness, MIT, but no testing layer).

**Honest caveats:** OpenPlaytest is 12 days old (30 commits); its semantic-UI-tree targets Godot/Unity/UE5 — tw2.exe (custom BigWorld engine) must run in BLACKBOX mode (pixel-based, = what our skill already does); "3D MMO Manually Verified" → verify for tw2.exe.

**SPIKE FIRST (gate adoption, ~1-2h):** before committing, verify OpenPlaytest blackbox can drive tw2.exe:
- [ ] Launch/attach tw2.exe; capture frames via PrintWindow (occluded OK?).
- [ ] Input via Win32/PostMessage reaches tw2 (DirectInput 7 / ANSI pump)? (skill proved PostMessage works — does OpenPlaytest's InputDriver use it?)
- [ ] Dual-side blackbox captures Go-server log + tw2 client together?
- PASS → adopt OpenPlaytest. FAIL (input/capture) → fall back to SEIA + skill, or build from skill.

**tw2.exe-specific logic (from our skills — OpenPlaytest does NOT have these):**
- Login flow: pageIndex machine (splash→FirstScreen→license→notice→server→LOGON→charlist→world), Enter=nextPage; never Enter on splash.
- Input: PostMessage WM_KEYDOWN/CHAR/KEYUP (mouse WM_LBUTTONDOWN/UP does NOT work — DirectInput); Enter/Tab/arrows only.
- State classification: 32x24 RGB grid (charlist vs rest) + 10x10 RGB band (FirstScreen vs LogonDialog).
- frida anchors: 0x475390 (current-entity getter, self-check 37k+ fires), Entity::enterWorld 0x45e440 (~44 hits = inWorld). GameState 9→10.
- CPython anchors (static, no pythonXX.dll): PyErr_Fetch=0x639F90, PyErr_PrintEx=0x621730 — catch silent script errors.
- Pitfalls: NO frida attach during login (stalls client window); park tx2_watchdog during runs; session-1 via scheduled task /it + pythonw.exe.
- Session boundary: SSH=session 0, client=session 1 → scheduled task /it.

### Track 2 — Real-client validation (Vincent, parallel)
- Vincent 15-min manual test: physique re-test + login→select→world-entry→walk→check entities. Reports = first divergence list (immediate signal while harness is built).

## Milestones (playability ladder — accelerated by Track 1)
| M | Goal | ETA |
|---|---|---|
| M0 | Enter world, no crash (physique fixed, unverified) | ~0.5d (verify) |
| M1 | See entities (AoI; b801 divergence suspected) | ~0.5-1d |
| M2 | Move + basic interaction | ~0.5-1d |
| M3 | Full functionality (combat/portal/GM/stall/NPC) | ~2-4d+ long tail |

"Plays normally" ≈ M0-M2. Track 1 harness turns each milestone's verify into an unattended/overnight round (Vincent = final acceptance only).

## Principles (carried, lean)
- Ground-truth hierarchy: ORIG capture > ORIG decompile > real-client > BW-CKS 定讞 > BW-CKS ai_inferred > other docs > Go port.
- Provenance quarantine: bytes ONLY from tx2 ORIG; bw191-engine = navigation; lead/unknown block pinning.
- No fabrication: divergence count unknown until real-client/harness test; don't invent numbers.
- Encryption: tx2 plaintext by design (resolved).
- **Evidence-first (OpenPlaytest's loop = the discipline):** every claim backed by captured evidence (screenshot/log/GameState), not assertion.

## Execution order
1. **NOW (parallel):** Vincent manual test (Track 2) ‖ OpenPlaytest spike (Track 1 gate).
2. Spike PASS → adopt OpenPlaytest skeleton + fill skill logic → harness drives Go server (conf.xml → 235:32200/32201) → overnight matrix.
3. Fix divergences per milestone (b801 first if real-client flags it); each fix verified by harness + Vincent final acceptance.
4. Layer K backfill (verified evidence → KB) after KB-ownership clarified.

## ETA (honest, conditional)
- Spike: ~1-2h. Harness assembly (OpenPlaytest + skill logic): ~0.5-1d.
- M0-M2 "plays normally": ~1.5-3d (gated by real-client divergence list — unknown until Track 2 / harness run).
- M3: +2-4d (ORIG capture coverage for in-world scenarios = biggest variable).
- **No tighter number without Track 2 results — won't fabricate.**

## Deliberately dropped (complexity control — Vincent's call honoured)
- Full wireproto spec system (v2.4 Phases 0-6) — over-engineering; revisit only if harness reveals many divergences.
- Version churn — v4.0 consolidates v3.0; v2.x archived as reference.