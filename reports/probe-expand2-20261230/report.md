# probe-expand2 20261230 — schema case library second round (⑫ 13 envelopes + ⑭ bd 14 forms)

Lane: probe-expand2｜branch proto/probe-expand2｜台帳 pk-a03df28d（⑫）＋pk-9eca2ba0（⑭）
Gate: CF gate: probe-expand2 count=0 opposing=false（無前例）

## Coverage correction (checked first, per lane brief)

Lane ④'s claim "remaining uncovered are op/len variants of the single 9c01 dispatch
envelope" holds **at the envelope level** — no more fundamental gap (bb/bd/c1/c7 each
get their first roundtrip case in this lane; nothing outside the 9c01/b801/bc01 envelope
families turned out uncased). But at the **content-layout level** the gap was real: the
⑫ inner-op layouts (b801 0x02/0x03/0x83/0xbd payloads, 9c01 0x33 content, props
bb/bd/c7/c1 contents) and the ⑭ bd 14 forms had **zero** schema cases before this lane.
Also bc01 (one of the 5 base envelopes in the ⑫ ledger) had no case at all — closed here
with real live vectors from `bc01_seq_ack_golden_test.go`.

## Base deviation (recorded)

Brief said `git worktree add ... 435a070`, but 435a070 predates the lane ④ framework —
`tools/probe/` (orig_prober.py, schemas/, probe_cases/) does not exist at that commit.
Worktree branch was reset to **f519616** (proto/props-rca tip, which already merged
proto/probe-expand f707e8b 73-case lib + decoder-verify u16be fixes). protocol.json at
f519616 already carries the 9c01|bd/bb/c1/c7 registry frames used as real samples.

## Deliverables

- **11 new probe families** in `tools/probe/orig_prober.py` FAMILIES (schemas 19→30):
  bc01, b801-move02, b801-move03, b801-83-summoncast, b801-bd-petcmd, b801-bd-emote,
  ch9c01-33-position, ch9c01-props-bd, ch9c01-props-bb, ch9c01-props-c7, ch9c01-props-c1.
- **24 new golden roundtrip cases** (`tools/probe/probe_cases/`, library 73→97), one per
  ⑫ new envelope / ⑭ form. Breakdown:

| group | cases | real / SYNTHETIC |
|---|---|---|
| bc01 uplink (base-5 gap) | 1 | 1 real (Go test live vectors, sid=45535) |
| b801-move02 / move03 | 2 | 2 real (protocol.json b801\|31, b801\|39) |
| b801-83 / bd-petcmd / bd-emote | 3 | 0 real full-frame → 3 SYNTHETIC (real payload bytes from movecap.pcap evidence + golden key + placeholder seq, marked) |
| ch9c01-33-position | 1 | 1 real (protocol.json 9c01\|33\|44) |
| ch9c01-props bb / c7 / c1 | 3 | 3 real (9c01\|bb\|85, c7\|26, c1\|23) |
| ch9c01-props bd — ⑭ forms | 14 | 8 real (06,20,2a,2b,2d,5d,1d_39,1d_42 via registry 9c01\|bd\|32/27/33/24/23/55/57/60) + 6 SYNTHETIC (07,21,5a,5b,5e,6c: real content columns from props-deep bd_samples.csv + envelope tail borrowed from 9c01\|bd\|23) |

- bd cases are **structural roundtrip only** — family fields are
  `[key][mid][len u16be][eid u32][lead u8][form rest]`; no semantic field names for the
  12 UNKNOWN forms (pk-9eca2ba0 boundary respected).

## Roundtrip results

`python3 tools/probe/orig_prober.py schema-check` → **exit 0**
(`schemas=30 roundtrip_ok=20 failed=0 not_run=10`; lane ④ baseline was 9 ok / 10 not_run).
All 20 new sample groups pass decode→re-encode byte-exact. Log:
`reports/probe-expand2-20261230/schema-check.log` (tracked
`reports/w5-20261229/step1_schema_check.log` was overwritten by the run, then restored
via `git checkout --`; `git status` clean on that dir).

Zero-dial proof: `probe_dry.log` — `probe: cases=97 live=False (HOLD …)`, 0 "LIVE sent";
`--live` with `W5_LIVE_WINDOW` unset → 11×HOLD/BLOCKED.

## DEFECT list

**None.** 0 roundtrip failures. Expected bytes were frozen first (protocol.json registry
samples / props-deep CSV columns / Go test vectors) and the family specs written to match
the bytes — no expected value was adjusted to fit an encoder. All parse-verification ran
before any file was written (script aborts on mismatch).

## Findings / corrections (knowledge-side, no MCP write per lane constraint)

1. **0x33 detailedPosition has NO len field** — the real 44B frame
   (`9c01ba853d8a3302000000…01`) parses as `[9c01][key][33][eid u32][pos f32×3]
   [dir u32×3][ctr u32][seq u32][01]`. The ⑫ entry `9c01-33-position` claims envelope =
   ch9c01-data (`[mid][len u16be][content]…`), which would make the frame 46B. Arithmetic
   in pk-a03df28d (44B total + content 28B + len field) is internally inconsistent; the
   byte truth (44B, no len) is pinned by the schema case. The ch9c01-data len-field claim
   itself stays valid for props ops (len==len(content) re-verified on all 14 bd + bb/c7/c1
   samples here).
2. **Registry carries a bd lead outside the ⑭ 14 forms**: `9c01|bd|30` = lead `0x2c`,
   content 12B (golden-1222 sample). Included as a 15th sample on msg_ch9c01_props_bd;
   not added as a form case (outside ⑭ scope).
3. **c1 golden Go frame val=0xa2** (lv-sync per pk-9eca2ba0: Go `mk(0xc1,[byte(lv)])`)
   sits outside the ORIG flag set {2,3,6,7,8,10,0x46} — two sub-families share op 0xc1;
   case pins the golden bytes, semantics note carried, no claim made.

## Tests

- `GOWORK=off go test ./...` in `src/` → exit 0 (25 ok, 0 FAIL)
- `GOWORK=off go test ./...` in `tools/probe/` → exit 0 (fuzz + fuzzgen ok)
- protocol.json untouched (frozen); `git status` confirms only tools/probe + reports/probe-expand2-20261230 paths in diff.

## NOT_RUN

- Live probe window (unchanged, Manager scope R4; `probe --live` stays HOLD).
- 10 no-sample families (cheatsheet-only ids 0x04/0x35/0x36/0x37/0x38/0x39/0x3a/0x3b +
  0x41/0x09) — unchanged from lane ④.
- bd 12 UNKNOWN forms' ORIG builder location / field semantics (pk-9eca2ba0 NOT_RUN carried).
- Full-frame pcap extraction for 83/petcmd/emote (pcaps present at
  `~/rea-work/tx2/captures/orig-play-20261230/` but no frames.tsv exported; SYNTHETIC
  assembly from registered payload evidence used instead).
