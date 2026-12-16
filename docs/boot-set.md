# tx2-go-re boot set — what tw2cluster launches

Reverse-engineered from the shipped v1.1 server package
(`/home/vincent/code/tx2djserver/tw2106serverc-v1.1/`), its zword symbol sweeps
(`extract/symbols-tw2*.txt`), the Go source paths baked into the binaries
(`D:/tx2-go/cmd/tw2cluster/{main,conf,supervisor,loop,probe,health}.go`,
`D:/tx2-go/cmd/tw2ctl/main.go`), and **round 6B zword decompiles of every
`main.*` entry point of all 14 binaries** (`extract/decompiled/<bin>--*.c`,
log `extract/decompile6b.log`, 483/483 ok).

## 1. Supervisor model

`tw2cluster.exe run` is the supervisor (一键托管.bat → `bin\tw2cluster.exe run`).

**decompile-verified 6B (tw2cluster--main.c / loadCfg.c / cmdRun.c / Sup.*.c):**

- `main` parses argv **manually** (no flag package): `-h`/`--help`/`help` →
  usage; `--conf <p>` or `--conf=<p>`; `--json`; first bare arg = command.
  Commands: **run / list / stop / status / check / probe**. Unknown →
  `未知命令: %s` exit 2. **There is no `version` command** (the old
  reconstruction added one — corrected).
- Startup calls `console.Enable` + `console.StartDisclaimer` (all 13 shipped
  daemons + tw2ctl do this; the Go mains previously didn't — fixed).
- `findCtl` locates `tw2ctl[.exe]` next to the exe, else `../bin/`
  (findCtl.c). `list --json` **delegates to tw2ctl**: exec
  `tw2ctl list --json [--conf p]` with stdout/stderr attached, exit 1 on
  failure (main.c os_exec_Command + ___Cmd__Run).
- `cmdRun`: `acquireLock(run/tw2cluster.lock)` (O_CREATE|O_EXCL, writes pid,
  stale-lock reap when the recorded pid is dead) → `newLogger` →
  `os.Remove(run/tw2cluster.halt)` → `loadCfg` → `newSup` →
  `signal.Notify(SIGINT/SIGTERM)` → watcher goroutine logs
  `收到退出信号…` → `Sup.Run` → on done: remove halt, unlock.
- **`loadCfg` reads NO ini file for its knobs** — everything is
  `TW2_CLUSTER_*` env with these defaults/clamps (loadCfg.c):

  | env key | default | clamp |
  |---|---|---|
  | TW2_CLUSTER_TICK_MS | 2000 | ≥500 |
  | TW2_CLUSTER_GRACE_MS | 25000 | ≥1 |
  | TW2_CLUSTER_UNHEALTHY_N | 3 | ≥1 |
  | TW2_CLUSTER_BACKOFF_MS | 2000 | ≥500 |
  | TW2_CLUSTER_BACKOFF_MAX_MS | 30000 | ≥BACKOFF_MS |
  | TW2_CLUSTER_WINDOW_S | 300 | ≥0 |
  | TW2_CLUSTER_MAX_RESTARTS | 8 | ≥1 |
  | TW2_CLUSTER_FATAL_RETRY_MS | 60000 | ≥0 |
  | TW2_CLUSTER_START_GAP_MS | 400 | ≥0 |
  | TW2_CLUSTER_STAT_MS | 60000 | ≥0 |
  | TW2_CLUSTER_AUTOSTART | 1 | bool |
  | TW2_CLUSTER_PROBE_TIMEOUT_MS | 1500 | ≥200 |
  | TW2_CLUSTER_PROBE_FAIL_N | 2 | ≥0 |
  | TW2_CLUSTER_BEAT_STALE_MS | 6000 | ≥0 |

  (`conf\cluster.ini` with `[cluster] shutdown_ms`, `[env]`, per-service
  sections remains the Go-side roster/env mechanism — `svclib.LoadConf` —
  but the shipped binary's knobs never touch it.)
- `Sup.Run`: adoptRunning (reuse children with live `run\*.pid`) →
  `autostart ? bootstrap : log 【AUTOSTART=0】只监视、不主动拉活` →
  ticker(`tickMS`) loop of `tick()`; on signal logs
  `管理器退出（进程**不会**跟着退 —— …` and returns **without killing
  children** (Sup.Run.c).
- `bootstrap`: registry snapshot → walk svcStates in dep order → skip
  running → `depsReady` ? `spawn` + sleep(`startGapMS`) :
  log `[SKIP] %s 的依赖还没就绪 → 留给监督循环` → summary
  `首轮拉起 %d 个服务（其余等监督循环）`.
- `tick`: `ensureNode` (quiet registry link, clusterDialQuiet) → snapshot →
  `noteRegFlip` → `probeTick` → per-svc `evalHealth` → `decide`/`decideUp`/
  `decideDown` with `breakerOpen`.
- **Restart policy** (Sup.decide/breakerOpen): exponential backoff from
  `backoffMS` doubling up to `backoffMaxMS`; give up after `maxRestarts`
  (default **8**, not the old reconstruction's 5) → svc marked dead,
  `等 %dms 人工介入` (fatalRetryMS); a child is only declared down after
  `probeFailN` (default **2**) consecutive misses.
- Health probes: `probeTCP(registry, probeTimeoutMS)` + per-child UDP/TCP
  endpoints; verdict HEALTHY / DEGRADED / UNHEALTHY at `unhealthyN` dead
  endpoints (evalHealth.c).
- `stop` (cmdStopAll) → halt marker, reverse-order SIGTERM, grace, SIGKILL
  stragglers; tw2ctl `stop` additionally sends the cluster **Shutdown
  envelope** via `cluster.Dial(registry)` first (tw2ctl--sendShutdown.c).

`tw2ctl.exe` is the operator CLI (**list/status/start/stop**, `--only map-1`,
`--json`, `json:"order"`). decompile-verified 6B additions:
`resolveRoot` — when `--conf` is given, root = `Dir(Dir(Abs(conf)))`
(tw2ctl--resolveRoot.c); `svcHealthTCP` — status probes the backing endpoint
per kind (registry → `config.RegistryAddr`, dbmgr → `config.DBAddr`, via
`remotedb.Dialable`) (tw2ctl--svcHealthTCP.c); `sendShutdown` — stop delivers
the Shutdown envelope before signalling (tw2ctl--sendShutdown.c);
`svcNeeds` — dependency map used by start ordering.

It spawns children with PID files under `run\` (observed: `dbmgr.pid gate.pid
chat.pid game.pid team.pid actcode.pid gm.pid map-1..6,14,16,17.pid`), probes
them over TCP (registry/ports from `data\ports.xml`), and restarts up to
`TW2_CLUSTER_MAX_RESTARTS`.

## 2. Process list (full shipped set)

| # | process | role | evidence |
|---|---------|------|----------|
| 1 | `tw2cluster.exe run` | supervisor | 一键托管.bat; symbols-tw2cluster `main.cmdRun`; 6B decompile tw2cluster--main.c |
| 2 | `tw2dbmgr.exe --name dbmgr` | DB owner **and** cluster registry host | cluster.ini `[dbmgr]`; binary strings `--registry`, `127.0.0.1:32210`, `127.0.0.1:32220`; symbols-tw2dbmgr: remotedb(87)/store(48)/cluster(39)/console/logg |
| 3 | `tw2gate.exe --space 1` | client login + baseapp proxy | cluster.ini `[gate]`; symbols-tw2gate: server(1830)/store/protocol/config/cluster/remotedb/itemdata/guidenpc |
| 4..12 | `tw2map.exe --space N` (N=1,2,3,4,5,6,14,16,17) | one per `<maps><map>` entry in ports.xml | run\`map-*.pid`; symbols-tw2map: server(1858)/protocol/store/config/cluster/remotedb |
| 13 | `tw2game.exe --name game` | world clock owner / game logic | cluster.ini `[game]`; symbols-tw2game: worldclock(12)/cluster/console/logg |
| 14 | `tw2chat.exe --name chat` | chat relay | cluster.ini `[chat]`; symbols-tw2chat: cluster(42)/textenc/console/logg |
| 15 | `tw2team.exe --name team` | party service | cluster.ini `[team]`; symbols-tw2team: team(52)/cluster(46) |
| 16 | `tw2actcode.exe serve` | activation-code generator/validator | cluster.ini `[actcode]`; symbols-tw2actcode: actcode(8)/store(60)/remotedb(36) |
| 17 | `tw2gm.exe` | GM web console (port `gm=8081`) | run\`gm.pid`; tw2ctl strings `tw2gm.exe`; ports.xml `gm="8081"` |

Present in `bin\` but **not** in cluster.ini (optional/manual):
`tw2server.exe` (all-in-one monolith: server 2190 + selfcheck 95 + team 41 —
the selfcheck runner lives here), `tw2mini.exe` / `tw2native.exe` (headless
bot clients, miniclient 48/44 + mercury), `tw2actcodeq.exe` (actcode queue
worker — GUI binary, wndProc/fetch/main are UI-loop symbols, no console
Enable), `tw2ctl.exe` (CLI, not a daemon), `tw2native`.

## 3. Ports / env (data\ports.xml + config.LoadPorts)

`config.PortsFile` (src/internal/config/types.go:232) mirrors ports.xml:

- `public ip=127.0.0.1`
- `ports login=32200 baseapp=32201 update=0 gm=8081`
- `registry host=127.0.0.1 port=32210` — hosted by **tw2dbmgr**
- `db host=127.0.0.1 port=32220` — remotedb wire endpoint (tw2dbmgr)
- `maps`: space→port table (1→32301, 2→32302, 3→32303, 4→32304,
  5→32305, 6→32306, 14→32314, 16→32316, 17→32317)

Env per process: the whole `[env]` block of cluster.ini is inherited by every
child (TW2_TOD, TW2_AOI_*, TW2_PORTAL_SEQ=v120, TW2_GATE_PROXY=1,
TW2_SOUL_WIRE=pickle1, TW2_LOG_* …). Process-specific: `--name <svc>` for
dbmgr/chat/game/team, `--space N` for gate/map, `serve` for actcode.
`tw2ctl` additionally honors `TW2_ROOT`, `TW2_PORTS`, `TW2_DB`; the
supervisor's own knobs are the `TW2_CLUSTER_*` env block of §1.

## 4. Launch order

Evidence: `json:"order"` in tw2ctl, `main.(*Sup).bootstrap` + dep-order sort
in tw2cluster (6B: newSup sort.Slice over svcStates), tw2ctl `svcNeeds` dep
map, and the dependency graph (everything dials the registry at 32210 and the
remotedb at 32220, both hosted by dbmgr; gate hands out map ports from
ports.xml).

1. **tw2dbmgr** — first: owns SQLite (data\tw2.db, schema.sql), hosts registry
   :32210 and remotedb :32220. `TW2_DB_FLUSH_MS` write-buffer flusher.
2. **tw2gate** — login :32200 + baseapp :32201; enrolls in registry; with
   `TW2_GATE_PROXY=1` it UDP-proxies client sessions to map spaces.
3. **tw2map --space N** for each ports.xml map (supervisor staggers with
   `TW2_CLUSTER_START_GAP_MS`, default 400ms); each enrolls its space in the
   registry. Services whose deps aren't up are skipped this round and retried
   by the supervise loop (`[SKIP] … 留给监督循环`).
4. **tw2game** — claims world clock authority (`worldclock.SetAuthoritative`,
   data\worldclock.json persistence).
5. **tw2chat**, **tw2team**, **tw2actcode** — stateless-ish roster services;
   order among them is free.
6. **tw2gm** — last; admin surface over the registry.

Registry handshake per node (src/internal/cluster): TCP connect → `Hello`
(kind/name/addr/spaces) → `HelloAck(id)` → `Probe`/`ProbeAck` pings →
`SvcChange` broadcasts; roster sweeps drop nodes missing `FailN` probes within
`TimeoutMS`.

## 5. Minimal single-node E2E boot set (login → charlist → enter world)

7 processes:

```
tw2cluster run            (supervisor; or start children by hand)
tw2dbmgr --name dbmgr     (registry :32210 + remotedb :32220 + sqlite)
tw2gate --space 1         (login :32200, baseapp :32201)
tw2map --space 1          (port 32301, the only map)
tw2game --name game       (world clock)
tw2chat --name chat       (chat IE forwarding)
tw2team --name team       (party roster; gate/team handshake needs it)
```

Optional: `tw2actcode serve` only when account creation requires a cdkey
(`TW2_ACTCODE` off ⇒ skippable); `tw2gm` never required for E2E.

E2E packet contract for the minimal set (per pk-e60ec2d5 + pk-d2b991c9):

1. client → gate :32200 UDP/TCP login request (`protocol.ParseLoginRequest`:
   msgid, flags, be16 account width, le32 requestID, le16 seq).
2. gate → `BuildLoginReply(status=0, baseAppIP, baseappPort, nameLen≠1)`.
3. baseapp session: **charlist = loginReply with eid=1 + A4 envelope +
   RESET_ENTITIES method 0x05** (pk-e60ec2d5); `BuildCharacterCount` /
   `BuildCharacterDetail` rows.
4. select → `BuildCreateBasePlayer` / select-char IE; enter world uses
   `BuildEnterAoI` (insert point per pk-354228ba) + `BuildSpaceData` +
   entity property stream (`BuildEntityProperty`, capture order per
   tx2_downlink.py:41 `_bw_capture_props()`), avatarUpdate 0x03 wire form per
   tx2_avatar_update_explicit_wire.py:53 `_ypr_bytes()`, portal v120 per
   pk-d2b991c9.

## 6. go-re mapping

| shipped | tx2-go-re package(s) |
|---------|----------------------|
| tw2cluster supervisor | `internal/cluster` (Registry/Node/Dial) + cmd/tw2cluster (6B decompile-verified) |
| tw2dbmgr | `internal/remotedb` (Server/Dialable/tDriver) + `internal/store` |
| tw2gate/tw2map/tw2server | `internal/server` + `internal/protocol` + `internal/mercury` + `internal/session` + `internal/proxy` + `internal/aoi` |
| tw2game | `internal/worldclock` |
| tw2chat | `internal/cluster` ChatFwd/ChatBcast + `internal/textenc` |
| tw2team | `internal/team` |
| tw2actcode | `internal/actcode` |
| tw2mini/tw2native | `internal/miniclient` |
| data loaders | `internal/itemdata skilldata monsterdata npcdata guidenpc questdata dropdata stonedata dakdata boatdata itemrepair randprop leveldata navgrid cellmap looks itemtips namefilter` |
| ops console | `internal/console` + `internal/logg` |
| startup validation | `internal/selfcheck` (tw2server monolith) |

## 7. Round 6B corrections log (decompiled mains vs old reconstruction)

| # | old claim | decompiled truth | evidence |
|---|-----------|------------------|----------|
| 1 | tw2cluster has a `version` command | no version command; commands are run/list/stop/status/check/probe | tw2cluster--main.c |
| 2 | cluster.ini `[cluster]`/`[env]` drives supervisor knobs | loadCfg is pure `TW2_CLUSTER_*` env (14 keys, §1 table); ini only feeds the Go-side roster | tw2cluster--loadCfg.c |
| 3 | restart cap default 5 | `TW2_CLUSTER_MAX_RESTARTS` default **8**, backoff doubles 2000→30000ms | tw2cluster--loadCfg.c, Sup.decide.c |
| 4 | probe-fail threshold 3 | `TW2_CLUSTER_PROBE_FAIL_N` default **2** | tw2cluster--loadCfg.c |
| 5 | tick 500ms / probe tick 2s hardcoded | single ticker at `TW2_CLUSTER_TICK_MS` (default 2000ms) + `STAT_MS` stat ticker | tw2cluster--Sup.Run.c |
| 6 | supervisor kills children on exit | Run returns on signal **without killing children** (`进程**不会**跟着退`); halt is explicit (`stop`) | tw2cluster--Sup.Run.c |
| 7 | no lock file | `run/tw2cluster.lock` O_CREATE\|O_EXCL + pid + stale reap; `run/tw2cluster.halt` removed at cmdRun start | tw2cluster--cmdRun.c, acquireLock.c |
| 8 | AUTOSTART always on | `TW2_CLUSTER_AUTOSTART=0` → monitor-only mode (【AUTOSTART=0】只监视、不主动拉活) | tw2cluster--Sup.Run.c |
| 9 | daemons don't touch the console package | all 13 daemons + tw2ctl call console.Enable + StartDisclaimer first | */--main.c heads |
| 10 | tw2ctl root = exe dir only | `resolveRoot`: `--conf` ⇒ `Dir(Dir(Abs(conf)))`; status adds svcHealthTCP probes; stop sends Shutdown envelope | tw2ctl--resolveRoot/svcHealthTCP/sendShutdown.c |
| 11 | `list --json` rendered in-process | cluster `list --json` execs `tw2ctl list --json` and inherits stdio | tw2cluster--main.c |