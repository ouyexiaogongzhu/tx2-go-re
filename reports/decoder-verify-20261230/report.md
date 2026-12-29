# Decoder semantic verification (19 ksc-0.10 Go decoders) — 2026-12-30

Base: 9021ee3 (proto/decoder-verify). W5 proved compile + 60s fuzz only; this pass
verifies field order/values against the frozen golden frames
(`capture/golden/*.json`, `capture/golden-session-1222/analysis/frames.json`,
72054 frames) and ORIG pseudo-code field order
(`extract/pseudo-text/protocol/`, 0-based line numbers).

## Verdicts (19/19)

| # | decoder | verdict | evidence |
|---|---------|---------|----------|
| 1 | msg_0004_set_game_time | NOT_RUN | 0 frozen frames (census + all session-v + d16/d18). ORIG BuildServerTime.c writes 2x u32 — ksy claims 1x u4; unresolvable without a frame, not touched. |
| 2 | msg_0005_reset_entities | CONFIRMED (boundary) | 213/213 frozen frames are 3B `[00 05][u8]`; census `0005` sample `000500` decodes KeepPlayerOnBase=0. Byte semantics (keepPlayer) not anchored in ORIG (no Build* for id 5) — boundary claim only. |
| 3 | msg_0006_create_base_player | CONTRADICTED -> FIXED (d63ea60) | 45/45 frozen frames satisfy `frame[2:4] BE == len(body)`. Counterexample below. |
| 4 | msg_0007_create_cell_player | CONTRADICTED -> FIXED (d63ea60) | 4/4 len_ok. Counterexample below. |
| 5 | msg_0008_space_data | CONTRADICTED -> FIXED (d63ea60) | 10/10 len_ok (26B + 97B variants). Counterexample below. |
| 6 | msg_0009_space_viewport_info | NOT_RUN | 0 frozen frames. (ksy fixed total = 15B vs canonical 13B — open question, no counterexample, not touched.) |
| 7 | msg_000a_create_entity | CONFIRMED | census `9c01|0a|48` sample (dispatch:createEntity, 21 op-0a families): prefix 9c01, key u4le=0x8a3d85ba, op=0x0a. body=rest by design. ORIG: BuildCreateEntity.c:216 (ciID default 0x0a). |
| 8 | msg_000c_enter_aoi | CONFIRMED | census `9c01|0c|21` sample: key=0x8a3d85ba, op=0x0c. body=rest. ORIG: BuildEnterAoI.c:57 uses BuildClientInterfaceFixed (no len — matches 9c01 frames). |
| 9 | msg_000d_enter_aoi_thru_viewport | NOT_RUN | 0 frozen frames (W5 roundtrip evidence was cheatsheet text, not a frozen frame). |
| 10 | msg_0035_control_entity | NOT_RUN | 0 frozen frames. |
| 11 | msg_0036_voice_data | NOT_RUN | 0 frozen frames. |
| 12 | msg_0037_restore_client | NOT_RUN | 0 frozen frames. |
| 13 | msg_0038_restore_baseapp | NOT_RUN | 0 frozen frames. |
| 14 | msg_0039_version_point_identity | NOT_RUN | 0 frozen frames. |
| 15 | msg_003a_version_point_summary | NOT_RUN | 0 frozen frames. |
| 16 | msg_003b_resource_fragment | NOT_RUN | 0 frozen frames. |
| 17 | msg_0040_property_channel | NOT_RUN | 0 frozen frames. |
| 18 | msg_00ff_reply_envelope | CONFIRMED | census `00ff` sample `00ff00000009b81f0100ba853d8aa5` (15B); 35/35 frames show NO len field (`frame[2:4]==0000`), consistent with rest-only schema. |
| 19 | msg_b801_uplink | CONFIRMED | census `b801|48` sample `[b8 01][key u4le][ies rest]`, Key=0x8a3d85ba, 37 uplink families; frozen d16-c3/d18-c0 decoded blocks agree. |

Totals: **confirmed 5 / contradicted 3 (all fixed) / NOT_RUN 11**.

## Contradicted: root cause, counterexamples, fix

Root cause: the `[00 xx]` mercury family carries `[u16be len][body]` between the
msg-id prefix and the body; the ksc skeletons omitted it, shifting every field
by 2. Wire proof: `frame[2:4] BE == total-4` for 0006 45/45, 0007 4/4, 0008
10/10 (both length variants); ORIG BuildClientInterface.c:112-113 (orig 110-111)
writes the u16 len big-endian; body lengths match the builders exactly
(0006: BuildCreateBasePlayer.c:30 body=6B = [u32 id][u16 typeID]; 0007:
BuildCellPlayerHeaderV.c:95, floats at body offsets 8..32 per :71-91; 0008:
BuildSpaceData.c:147, header 0x4e per :73-137).

### Counterexamples (frozen frames; base decoders @9021ee3)

| frame (hex) | field | expected (wire+ORIG) | base decoder actual |
|---|---|---|---|
| `00060006010000000200` (census 0006) | id / typeId / props | 1 / 2 / empty | 67072 / 0 / [2 0] |
| census 0007 sample (625B) | id / spaceId / pos | 1 / 0 / (1582, 1, -302) | 93442 / 0 / (-2, 2.467e-41, 2.278e-41) |
| census 0008 sample (97B) | spaceId / entryId / key | 1 / 0 / 1 | 89344 / 0 / 0 |

### Reproduce (once-run falsification, verified on this machine)

```bash
cd /tmp && rm -rf dv-repro && mkdir dv-repro && cd dv-repro
git -C /home/vincent/rea-work/tx2-go-re-wt-dec archive 9021ee3 tools/probe | tar -x
cd tools/probe
# base_repro_test.go source: reports/decoder-verify-20261230/base_repro_test.go
cp /home/vincent/rea-work/tx2-go-re-wt-dec/reports/decoder-verify-20261230/base_repro_test.go fuzzgen/
GOWORK=off go test ./fuzzgen/ -run TestBaseReproValues -v
```

Observed at base (this machine):
```
BASE 0006: id=67072 typeId=0 props=[2 0] (want id=1 typeId=2)
BASE 0007: id=93442 spaceId=0 pos=(-2,2.467e-41,2.278e-41) (want id=1 space=0 pos=(1582,1,-302))
BASE 0008: spaceId=89344 entryId=0 key=0 (want space=1 entry=0 key=1)
```
Against d63ea60 the same assertions pass (`semantic_verify_test.go`).

### Fix (minimal, evidence-scoped)

- `tools/probe/orig_prober.py`: FMT `u2be`, yaml emitter (`be_u2` subtype with
  `meta: endian: be` — ksc 0.10 has no per-field `byte_sex`), 0006/0007/0008
  FAMILIES gain `("length","u2be")`.
- Regenerated: 3 `.ksy` + 3 `fuzzgen/msg_*.go` (schema-gen + fuzzgen-gen).
- No decoder without a frozen counterexample was touched.
- Tests added: `tools/probe/fuzzgen/semantic_verify_test.go` (fixed 3 + confirmed
  envelopes 0005/000a/000c/00ff/b801 — all frozen-frame samples, no synthetic hex).

## Test results (this worktree, after fix)

- `orig_prober.py schema-check`: `schemas=19 roundtrip_ok=9 failed=0 not_run=10`, `GATE: failed=0` (schema_check_recheck.log)
- `GOWORK=off go test ./...`: `ok w5probe/fuzz`, `ok w5probe/fuzzgen` — exit 0
- `go test ./fuzz/ -fuzz FuzzDecode -fuzztime 30s`: PASS, 13060 execs, crashes=0

## NOT_RUN honesty note

11 decoders have zero frozen frames across every golden capture
(census 119 families + all `session-v-*.json` + d16/d18 selects). They stay
NOT_RUN; the len-prefix pattern suggests 0004/0035-0040 likely share the same
defect, but per task rules no fix without a counterexample.
