# Go Parity Plan — v4.1: + Input-Layer Fallback & GPU-Window Techniques

> **For agentic workers:** superpowers:subagent-driven-development / executing-plans.
> **v4.1 (2026-12-19):** Refines v4.0 Track 1 — input/capture fallback strategy (大漠/PostMessage), borrowed GPU-window techniques (dsh-mc-client), wbox isolation alternative, OpenPlaytest maturity confirmed. Refined spike. Supersedes v4.0 (`4ed983e`). Lean by intent.

## North Star (unchanged)
Go server plays normally on real tw2.exe = ORIG parity. Final gate: Vincent's real-client screenshot. Probe green ≠ real green.

## Track 1 — Automation harness (REFINED)

**ADOPT OpenPlaytest** (Apache-2.0; PyPI `pip install openplaytest`; Python 3.11+; TOML config; CLI doctor/init/validate/demo/diff/export/replay/record/stress; GitHub Actions) as harness skeleton, **blackbox mode**.
- Maturity CONFIRMED (deep-dive 2026-12-19) — strengthens adopt: evidence-driven loop, Dual-Side Blackbox (client+server logs+watchdog), Auto-Wait+Assertions, Regression-Diff CI gate, dashboards.
- tw2.exe = custom BigWorld engine → blackbox mode (pixel-based), NOT semantic-UI-tree (that's Godot/Unity/UE5).

### Input/capture layer strategy (REFINED — two backup paths, de-risked)
| Layer | Primary | Fallback |
|---|---|---|
| **Capture** | OpenPlaytest PrintWindow | dsh GPU-window technique: PrintWindow(**PW_RENDERFULLCONTENT**) for GPU windows; desktop-crop fallback ONLY after focus-verify |
| **Input** | OpenPlaytest Win32 InputDriver | **大漠插件 (dm.dll) 后台 dx** (Chinese-MMOS ecosystem standard, DirectInput 7-capable) OR **skill PostMessage** (proven for tw2 keyboard); mouse via Enter/Tab/arrows only |
| **Isolation (opt)** | — | **wbox** (Windows Sandbox + PrintWindow + PostMessage + MCP) if a clean isolated env is wanted |

### Borrowed techniques (dsh-mc-client — GPU-window reliability, free upgrade)
- PrintWindow(**PW_RENDERFULLCONTENT**) for GPU windows (occluded OK); fall back to desktop-crop only when GPU refuses PrintWindow (after focus-verify).
- Input focus: `AttachThreadInput + SetForegroundWindow + BringWindowToTop` (Alt pulse, temp-topmost) + `GetForegroundWindow()` verify; on focus-fail return `focus-failed` (NEVER silently mis-send input).

### tw2.exe-specific logic (from OUR skills — no GitHub project has these)
- Login pageIndex machine (splash→FirstScreen→license→notice→server→LOGON→charlist→world), Enter=nextPage; never Enter on splash.
- State classification: 32x24 RGB grid (charlist vs rest) + 10x10 RGB band (FirstScreen vs LogonDialog).
- frida anchors: 0x475390 (current-entity getter, self-check 37k+ fires), Entity::enterWorld 0x45e440 (~44 hits = inWorld). GameState 9→10.
- CPython anchors (static, no pythonXX.dll): PyErr_Fetch=0x639F90, PyErr_PrintEx=0x621730 — catch silent script errors.
- Pitfalls: NO frida-attach during login (stalls client window); park tx2_watchdog during runs; session-1 via scheduled task `/it` + pythonw.exe (SSH lands session 0).

### SPIKE (refined, ~1-2h, adoption gate)
- [ ] OpenPlaytest blackbox: PrintWindow capture of tw2.exe (occluded OK?).
- [ ] OpenPlaytest Win32/PostMessage input reaches tw2 (DirectInput 7 / ANSI pump)?
- [ ] **NEW: if Win32 input can't reach tw2 DirectInput 7 → verify 大漠 后台 dx OR skill PostMessage as input fallback.**
- [ ] Dual-side blackbox captures Go-server log + tw2 client + correlates?
- [ ] Apply dsh GPU-window techniques (PW_RENDERFULLCONTENT flag + focus handling).
- **PASS** → adopt OpenPlaytest skeleton + fill skill logic. **FAIL (input)** → 大漠/PostMessage for input layer, OpenPlaytest (or SEIA) for harness.

## Track 2 — Real-client validation (parallel, unchanged)
Vincent 15-min manual test: physique re-test + login→select→world-entry→walk→check entities. Reports = first divergence list (immediate signal while harness builds).

## Milestones (playability ladder — unchanged)
| M | Goal | ETA |
|---|---|---|
| M0 | Enter world, no crash (physique fixed, unverified) | ~0.5d (verify) |
| M1 | See entities (AoI; b801 divergence suspected) | ~0.5-1d |
| M2 | Move + basic interaction | ~0.5-1d |
| M3 | Full functionality (combat/portal/GM/stall/NPC) | ~2-4d+ long tail |

"Plays normally" ≈ M0-M2. Harness turns each milestone's verify into unattended/overnight rounds (Vincent = final acceptance only).

## Principles (carried, lean)
- Ground-truth hierarchy: ORIG capture > ORIG decompile > real-client > BW-CKS 定讞 > BW-CKS ai_inferred > other docs > Go port.
- Provenance quarantine: bytes ONLY from tx2 ORIG; bw191-engine = navigation; lead/unknown block pinning.
- No fabrication: divergence count unknown until real-client/harness test; don't invent numbers.
- Evidence-first (OpenPlaytest's loop = the discipline): every claim backed by captured evidence (screenshot/log/GameState).
- Encryption: tx2 plaintext by design (resolved).

## Execution order
1. **NOW (parallel):** Vincent manual test (Track 2) ‖ OpenPlaytest spike + input-fallback verification (Track 1 gate).
2. Spike PASS → adopt OpenPlaytest skeleton + fill skill logic (+ 大漠/PostMessage input fallback if needed) → harness drives Go server (conf.xml → 235:32200/32201) → overnight matrix.
3. Fix divergences per milestone (b801 first if real-client flags it); each fix verified by harness + Vincent final acceptance.
4. Layer K backfill (verified evidence → KB) after KB-ownership clarified.

## ETA (honest, conditional)
- Spike ~1-2h. Harness assembly (OpenPlaytest + skill logic + input fallback): ~0.5-1d.
- M0-M2 "plays normally": ~1.5-3d (gated by real-client divergence list — unknown until Track 2 / harness run).
- M3: +2-4d (ORIG capture coverage = biggest variable).
- **No tighter number without Track 2 results — won't fabricate.**

## Deliberately dropped (complexity control)
- Full wireproto spec system (v2.4 Phases 0-6) — over-engineering; revisit only if harness reveals many divergences.
- Version churn — v4.1 supersedes v4.0; v2.x/v3.0 archived as reference.