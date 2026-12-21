# fix9c01 diffgate summary

- exit: 1 (0=all OK, 1=diffs remain)
- orig: `orig-gate-adapted.log` (probe bookkeeping 00ff..0080)
- go: `go-bookkeeping-synthetic.log` (TestFix9c01BookkeepingGolden wire)

## Expected remaining diffs (if exit 1)

1. **Prefix alignment**: synthetic Go log starts at b801 burst (9c01/0006/…); ORIG adapter includes **00ff + auth 9801** — diffgate pairs from frame 0, so early slots show key/timing skew.
2. **9c01/9801 channel key**: session keys differ (ORIG `84b106b1` vs synthetic harness key) — payload shape matches, bytes 2–5 differ.
3. **Live gate.log (2026-12-21T15:34)**: 0082/0081 char rows still DIFF vs ORIG probe because DB rows are **G2P/ProbeChar/B86A** vs ORIG **T10/T11/X1** — fixed by `charlistDetailRow` + golden tests, not by re-slicing old gate.log.
4. **V4 fixed**: varlen **0xC0 pwd-token** no longer emits extra **9c01 ctr=4** (`onB8Channel` ack only on bare 0xC0).

## diffgate detail

| MISSING | 2 |
### #0 — DIFF **send** `00ff`
- **orig** `2026-12-21T12:00:00.000` id=ff id=ff (15B)
- **go** `2026-12-21T18:33:00.000` clientInterface(b801) (15B)
### #1 — DIFF **send** `9801`
- **orig** `2026-12-21T12:00:00.000` clientInterface(b801) (10B)
- **go** `2026-12-21T18:33:00.000` id=6 createBasePlayer eid=1 type=0 (10B)
### #2 — DIFF **send** `9c01`
- **orig** `2026-12-21T12:00:03.004` clientInterface(b801) (15B)
- **go** `2026-12-21T18:33:00.000` clientInterface(b801) (15B)
### #3 — DIFF **send** `0006`
- **orig** `2026-12-21T12:00:03.004` id=6 createBasePlayer eid=1 type=0 (10B)
- **go** `2026-12-21T18:33:00.000` clientInterface(b801) (10B)
### #4 — DIFF **send** `9c01`
- **orig** `2026-12-21T12:00:05.110` clientInterface(b801) (15B)
- **go** `2026-12-21T18:33:00.000` id=82 characterDetail name=T10 (38B)
### #5 — MISSING **send** `9801`
- **orig** `2026-12-21T12:00:05.110` clientInterface(b801) (10B)
- **go** _missing_
### #6 — DIFF **send** `0082`
- **orig** `2026-12-21T12:00:05.110` id=82 mercury (38B)
- **go** `2026-12-21T18:33:00.000` id=82 characterDetail name=T11 (38B)
### #7 — DIFF **send** `0082`
- **orig** `2026-12-21T12:00:05.110` id=82 mercury (38B)
- **go** `2026-12-21T18:33:00.000` id=82 characterDetail name=X1 (37B)
### #8 — MISSING **send** `0082`
- **orig** `2026-12-21T12:00:05.110` id=82 mercury (37B)
- **go** _missing_
### #9 — OK **send** `0081`
- **orig** `2026-12-21T12:00:05.112` id=81 mercury (13B)
- **go** `2026-12-21T18:33:00.000` id=81 characterCount number=3 create=3 last="X1" (13B)
### #10 — OK **send** `0080`
- **orig** `2026-12-21T12:00:05.118` id=80 mercury (10B)
- **go** `2026-12-21T18:33:00.000` id=80 loginReply status=2 (回列表) (10B)
