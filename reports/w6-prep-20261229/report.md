# W6-prep report — T6 offline steps (Steps 1 / 1.5 / 2), 2026-12-29

Worktree: /home/vincent/rea-work/tx2-go-re-wt-w6 (branch proto/w6-semantic, base 719a203 = W5 tip).
Scope: Steps 1 / 1.5 / 2 only. Step 3 batch verify loop = HOLD (Manager window).
No live probing/dialing, no cluster ops, no MCP writes, no push. Main checkout and other
worktrees untouched.

## Exit codes / logs (all in /home/vincent/rea-work/tx2-go-re-wt-w6/reports/w6-prep-20261229/)

| step | command (cwd wt-w6) | exit | log |
|---|---|---|---|
| Step 1 verify | `python3 tools/verify/semantic_verifier.py verify` | 0 | step1_semantic_verify.log |
| Step 1 classify | `python3 tools/verify/semantic_verifier.py classify` | 0 (GUARD_CHECK=PASS) | step1_classify.log |
| Step 1.5 pytest | `python3 -m pytest tests/test_semantic_verifier.py -q` | 0 (14 passed) | step15_pytest.log |
| Step 1.5 negative control | scratch copy, GC5 gate → `if False` | 1 (6 failed — required FAIL) | step15_negative_control.log |
| Step 2 | disposition only | n/a | step2_ghost.log |
| HOLD verify-all | `python3 tools/verify/semantic_verifier.py verify-all` | 0, verdict=NOT_RUN candidates=0 | verify_all.log |

## Step 1 — tools/verify/semantic_verifier.py (stdlib only)

Three-source gate per staging candidate (73 families in
/home/vincent/rea-work/tx2-go-re-wt-w6/staging/matrix_serverimpl_candidates.json):

- (a) probe: W5 record schema (family/status=sent/response_hex per
  /home/vincent/rea-work/tx2-go-re-wt-w6/tools/probe/orig_prober.py cmd_probe);
  response must decode under the family layout (orig_prober.decode).
- (b) traffic: protocol.json sample_hex (orig_prober.load_samples), golden
  capture/golden/*.json, frames.json
  (/home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json, 72054).
- (c) ORIG: kind=orig-* refs only, ref must resolve on disk (corpus under
  extract/decompiled or tx2-go-re source; file:line preserved).

Gate (decide(), one line for mechanical negative control): staged verified
carried only with joiner `reproduced` (ids 66, 69); inferred upgrades to
verified ONLY if probe AND traffic AND orig all present AND consistent;
otherwise stays inferred (Global Constraint 5, never upgrades).

Offline result: families=73 verified=2 (staged_carried=2, upgrades=0)
inferred=71 probe_records=0 — honest: no probe records exist, so nothing is
upgradable yet. Per-family missing ends recorded in
step1_semantic_verify.log (e.g. id 71 channelInstall missing probe only;
ids 72/73 b8-wrapped missing probe+traffic).

## Step 1.5 — tests/test_semantic_verifier.py

14 tests, all PASS (`python3 -m pytest tests/test_semantic_verifier.py -q`,
exit 0). Required class present: TestSemanticVerifierRejectsSingleSource
(probe-only / traffic-only / orig-only / two-of-three / decide() unit — all
assert verdict=inferred). Positive path proven with spaceData (id 9):
protocol sample + exact corpus ref + synthetic decodable probe record →
verified; truncated probe response → inferred (consistent=False).

Negative control (NOT committed — scratch copy under /tmp, deleted after run):
patch `decide()` GC5 gate to `if False` via SEMANTIC_VERIFIER_PATH env →
exactly the 6 gate-dependent tests FAIL, pytest exit=1 (log:
step15_negative_control.log). Manager replay recipe:

```
NEG=$(mktemp -d)/repo && mkdir -p $NEG/tools/verify
cp tools/verify/semantic_verifier.py $NEG/tools/verify/
ln -s ~/rea-work/tx2-go-re-wt-w6/tools/probe $NEG/tools/probe
ln -s ~/rea-work/tx2-go-re-wt-w6/staging $NEG/staging
ln -s ~/rea-work/tx2-go-re-wt-w6/protocol.json $NEG/protocol.json
ln -s ~/rea-work/tx2-go-re-wt-w6/capture $NEG/capture
ln -s ~/rea-work/tx2-go-re-wt-w6/extract $NEG/extract
sed -i 's/if not (src\["probe"\] and src\["traffic"\] and src\["orig"\] and consistent):/if False:/' $NEG/tools/verify/semantic_verifier.py
cd ~/rea-work/tx2-go-re-wt-w6 && SEMANTIC_VERIFIER_PATH=$NEG/tools/verify/semantic_verifier.py \
  python3 -m pytest tests/test_semantic_verifier.py -q   # expect FAILURES, exit 1
```

## Step 2 — b801-ghost-14B

Conclusion + anchors: see step2_ghost.log. One line: implementation defect
(emitter server_sync.go:786 + naive IE split), not a protocol feature
(golden down b801 = 0/72054); fixed at the parsing boundary — verifier
classify_frame enforces down-b801 reject, KEY0 GATE (key=00000000) reject,
and movement-head (02/03/05, bd 00 10) no-IE-split; GUARD_CHECK=PASS in
step1_classify.log. Not INCONCLUSIVE.

## HOLD — verify-all

`verify-all` exists but with empty probe_records prints only:
`M3 verify-all: probe_records=0 candidates=0 verdict=NOT_RUN`.
No probe records were fabricated; M3 is not claimed. Probe window owned by
Manager post-W2-capture.

## CF staging candidate (Manager to submit via MCP; this agent writes nothing)

```
record_type: FINDING
slug: w6-semantic-verifier-three-source-gate-20261229
title: W6 semantic verifier — three-source (probe/traffic/ORIG) GC5 gate + b801-ghost-14B parse guards, offline verified
status: unverified (subagent; needs Manager mechanical replay of pytest + negative control)
summary: >
  tools/verify/semantic_verifier.py (stdlib-only) gates all 73 staging
  families: upgrade to verified requires probe record (W5 schema, response
  decodes under family layout) AND real-traffic frame AND resolvable ORIG
  (kind=orig-*, extract/decompiled or tx2-go-re source) — else stays
  inferred. Offline run: verified=2 carried (66, 69), upgrades=0,
  inferred=71, probe_records=0. tests/test_semantic_verifier.py 14 PASS;
  negative control (GC5 gate -> if False) 6 FAIL exit=1. b801-ghost-14B
  classified implementation defect (not protocol): down b801 absent from
  golden (0/72054); verifier guards: down-b801 reject, KEY0 reject,
  movement-head no-IE-split; GUARD_CHECK=PASS.
evidence:
  - /home/vincent/rea-work/tx2-go-re-wt-w6/reports/w6-prep-20261229/step1_semantic_verify.log
  - /home/vincent/rea-work/tx2-go-re-wt-w6/reports/w6-prep-20261229/step1_classify.log
  - /home/vincent/rea-work/tx2-go-re-wt-w6/reports/w6-prep-20261229/step15_pytest.log
  - /home/vincent/rea-work/tx2-go-re-wt-w6/reports/w6-prep-20261229/step15_negative_control.log
  - /home/vincent/rea-work/tx2-go-re-wt-w6/reports/w6-prep-20261229/step2_ghost.log
  - /home/vincent/rea-work/tx2-go-re-wt-w6/staging/matrix_serverimpl_candidates.json (73 families)
  - /home/vincent/rea-work/tx2-go-re/tools/recon/p0_state/ghost_status.json
source: cursor (wt-w6 proto/w6-semantic @ 719a203)
idempotency_key: w6-semantic-verifier-three-source-gate-20261229
```
