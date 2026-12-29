# probe-expand 20261230 — W5 case library expansion (offline)

Lane: glm-offline-parallel-lanes｜台帳 pk-01284db4｜worktree proto/probe-expand @ 9021ee3

## Scope & method

- Offline only: no dial, no cluster ops. `W5_LIVE_WINDOW` unset; `probe --live` stays HOLD.
- Source of families: `protocol.json` v2 registry (181 = up 36 + down 145) at 9021ee3.
- Source of expected bytes: census sample_hex verbatim
  (`~/rea-work/tx2/reports/golden-census-families.json`, R2 v1.1), cross-checked against the
  frozen frames file `capture/golden-session-1222/analysis/frames.json`
  sha256 `d8c16d73686a41b97b656434cdbac51528784f4ca982284ea2ca7d145aaa47ad` (verified this run).
- Each new case cites `frames.json:frame<N>` (first frame whose hex == sample_hex; frame t
  asserted == census first_t) — no invented semantics. All new cases: `status=inferred`,
  `probe_status=NOT_RUN`, `hold=true`, `port=null` (plan-only; fid not yet in orig_prober
  FAMILIES — registration is Task 6 scope, so orig_prober.py stays untouched).
- Per-case falsifier: one dynamic observation that would refute the class/layout guess
  (replay-in-window for c2s, recapture-compare for s2c). None executed (window closed).

## Deliverables

- 59 new cases: uplink 35 (`w5p11..w5p45_probe_expand`, all 36 up families minus b801|48
  already covered by w5e01), downlink 24 (`w5e05..w5e28_probe_expand`: 20 plain msg-id,
  a4ff, 9801|10, 9801|39, 9c01|ack).
- Cases total 73 (14 baseline + 59). Registry families with a covering case: 64/181.
- Uncovered (117): the remaining `9c01|<op>|<len>` dispatch variants — same dispatch
  envelope already cased via 0a|48 (w5e03) / 0c|21 (w5e04); per-op cases left for the
  live window. Cheatsheet-only ids without golden samples (0x04/0x35/0x36/0x37/0x38/
  0x39/0x3a/0x3b + 0x41) stay as baseline NOT_RUN cases — no evidence, no new claims.
- Coverage map: `reports/probe-expand-20261230/coverage_map.md` (case -> family).
- Schema gate: `reports/probe-expand-20261230/schema-check.log` — exit 0
  (`schemas=19 roundtrip_ok=9 failed=0 not_run=10`).
- Zero-dial proof: `probe_dry.log` (`probe: cases=73 live=False (HOLD: …)`),
  `probe_live_refused.log` (`--live` with W5_LIVE_WINDOW unset → 11×HOLD, 62 plan_only,
  0 "LIVE sent"), env line `W5_LIVE_WINDOW=[UNSET]`.

## M2 mapping

Registry coverage 64/181; structurally distinct families (up 36, plain msg-id 22, 9801 2,
a4ff 1, 9c01-ack 1, 9c01-dispatch mechanism via 2 op variants) are all cased — the 117
remaining are op/len variants of the single 9c01 dispatch envelope. verified promotion
stays Manager+Qwen4 scope (R4); this lane adds coverage + frozen-evidence expectations only.
