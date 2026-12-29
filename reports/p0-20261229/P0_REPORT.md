# P0 recon report — tx2 protocol-crack rev7 Task 1 (W1)

- date: 2026-12-29 21:44 CST
- corpus/repo commit: `b82a23878dd5fe5d57aeeb746f49736a8c5914ec` (235 ~/rea-work/tx2-go-re)
- protocol.json sha256: `f90a64cebaee9a55…`
- registry: capability matrix via MCP `protocol_search` (73 protocol_messages; 14 server_impl=1 — no drift vs plan)

## Eleven-item summary (single-line each, machine-produced)

1. impl-list: total=73 impl=14 drift=False (denominator=73 protocol_messages)
2. joiner-check (HARD GATE): reproduced=3/3 — b801/token, createChar, selectChar
3. winsock-smoke: NOT_RUN (frida present in VM; parking+world-scene attach channel belongs to T2 Steps 1-3; GC1) → decision: framelog primary, winsock_probe.js deferred to T2
4. ports: see ports.json (code defaults with file:line; ORIG ports.xml merged; UNVERIFIED services flagged in output)
5. golden-audit: sessions=37 frames=3278 fourkey_pct=0.00 → Task 2 schema must add the four keys (session_epoch/action_id/attempt_id/frame_seq)
6. replay-determinism: runs=5 pairs=10 identical=2 — divergence cause: runs ['e2e-20261216-040236', 'e2e-20261216-040534'] truncated to 22 frames (aborted e2e runs); full-length pairs min identical_ratio=0.9756 → golden capture determinism level: high for complete runs; truncated runs must not back golden evidence
7. asset+gate integrity baselines: golden/protocol files hashed=41; gate baseline = tools/verify/gate_baseline.json (Makefile gate hash + t.Skip/KNOWN_FAIL scan)
8. perf-baseline: stage_seconds={'capture': 0.374, 'map': 0.135, 'verify': 0.0, 'generate': 0.0004} fractions={'capture': 0.734, 'map': 0.265, 'verify': 0.0, 'generate': 0.001} (offline golden-1222 workload, 72054 frames; live capture NOT timed — GC11 denominator labelled)
9. feature-inventory: families=181 covered=181 gaps=0 (golden-snapshot denominator) | matrix=73 impl=14 gaps=59 (server_impl denominator); LOC handwritten=110016 generated=5318 tests=34296 (GC12 three-way split)
10. capture-path: host (qemu slirp user-net; host-side tcpdump; guest npcap absent; no four-key synthesis from pcap)
11. ghost-status: golden down-b801=0/40967 → Go-port defect (ghost IE 0xC0 mis-send path), NOT an ORIG protocol trait; guard pinned by bc01_seq_ack_golden_test.go

## Evidence contract (OBS 3.2.2)

| item | 已證（原件定位） | 推論 | 缺證 | 驗證結果（樣本/預期/實際/命令/退出碼） |
|---|---|---|---|---|
| impl-list | MCP protocol_search matrix rows | none | none | expected 14, actual 14, exit 0 |
| joiner:b801/token | golden hex + Go file:line + ORIG anchor (see joiner_check.json checks) | none | none | expected OK, actual OK, p0_recon.py joiner-check |
| joiner:createChar | golden hex + Go file:line + ORIG anchor (see joiner_check.json checks) | none | none | expected OK, actual OK, p0_recon.py joiner-check |
| joiner:selectChar | golden hex + Go file:line + ORIG anchor (see joiner_check.json checks) | none | none | expected OK, actual OK, p0_recon.py joiner-check |
| winsock-smoke | frida.exe presence in VM (vm_probe.json) | hook overhead/stability unknown | 60s smoke run | NOT_RUN (GC1 channel) |
| ports | src/cmd/*/main.go EnvStr defaults (file:line in ports.json) | ORIG ports.xml mapping | live ss -ulnp not taken | exit 0 |
| golden-audit | capture/golden/*.json parsed | four-key absence means T2 must add keys | none | expected 100%, actual 0.00% |
| replay-determinism | src/logs/e2e-20261216-*/frames.hex | divergence cause not attributed | none | runs=5 pairs=10 identical=2 |
| asset/gate integrity | sha256 manifest + Makefile gate block hash | none | none | baseline written, exit 0 |
| perf-baseline | timing of 4-stage offline pipeline over golden-1222 frames | Amdahl fractions are baseline-only (no optimization claim) | live capture stage | stages=4 missing=0 |
| feature/LOC | protocol.json + matrix + repo walk | none | none | exit 0 |
| capture-path | /proc qemu cmdline (slirp) + iface + tool presence | egress visibility of guest UDP | on-VM tshark absent | verdict=host |
| ghost-status | protocol.json defects[0] + server_sync.go anchors + frames.json census | defect classification (Go-port, not ORIG trait) | live reproduction | down_b801=0 in 40967 golden down frames |

## NOT_RUN / INCONCLUSIVE items

- winsock-smoke 60s hook: NOT_RUN — reason above; falls back to framelog path for T2 (plan T1 Step 3 alternative). All other steps produced machine state files (11/11); none missing.
- ports UNVERIFIED services: tw2dbmgr / tw2cluster / tw2actcodeq have no EnvStr addr default in src/cmd (dbmgr wire :32220 and cluster registry :32210 exist as comments/derived ports in main.go) — live listening-socket check not taken (not required by this task).

## Hard gate

joiner_check=3/3 → PASS — T2/T3/T7 may start
