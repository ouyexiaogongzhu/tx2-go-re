# tx2-go-re boot set — what tw2cluster launches

Reverse-engineered from the shipped v1.1 server package
(`/home/vincent/code/tx2djserver/tw2106serverc-v1.1/`), its zword symbol sweeps
(`extract/symbols-tw2*.txt`), and the Go source paths baked into the binaries
(`D:/tx2-go/cmd/tw2cluster/{main,conf,supervisor,loop,probe,health}.go`,
`D:/tx2-go/cmd/tw2ctl/main.go`).

## 1. Supervisor model

`tw2cluster.exe run` is the supervisor (一键托管.bat → `bin\tw2cluster.exe run`).
It reads `conf\cluster.ini` (`--conf` flag; default `\conf\cluster.ini`), which has:

- `[cluster] shutdown_ms = 8000`
- `[env]` — ~70 `TW2_*` vars injected into every spawned child
- one section per service: `[dbmgr] [gate] [chat] [game] [team] [actcode]`,
  each with `enable`, `exe` (relative to the package root), `args`.

Supervisor internals (symbols-tw2cluster.txt): `main.cmdRun`, `main.loadCfg`,
`main.loadTopo`/`parseTopo`, `main.newSup`, `main.(*Sup).bootstrap`,
`main.(*Sup).spawn`, `main.procAlive`, `main.pidPath`, `main.haltPath`,
`main.evalHealth`, `main.probeAll`/`probeTCP`, env knobs
`TW2_CLUSTER_START_GAP_MS`, `TW2_CLUSTER_MAX_RESTARTS`,
`TW2_CLUSTER_PROBE_FAIL_N`, `TW2_CLUSTER_PROBE_TIMEOUT_MS`,
`TW2_CLUSTER_BACKOFF_MAX_MS`, `TW2_CLUSTER_FATAL_RETRY_MS`,
`TW2_CLUSTER_GRACE_MS`, `TW2_CLUSTER_WINDOW_ST`, `TW2_CLUSTER_UNHEALTHY_N`.

It spawns children with PID files under `run\` (observed: `dbmgr.pid gate.pid
chat.pid game.pid team.pid actcode.pid gm.pid map-1..6,14,16,17.pid`), probes
them over TCP (registry/ports from `data\ports.xml`), and restarts up to
`TW2_CLUSTER_MAX_RESTARTS`. `tw2ctl.exe` is the operator CLI
(`start/stop/status/list`, `--only map-1`, `json:"order"`, reads the same
`run\*.pid` + `conf\cluster.ini` + `data\ports.xml`; strings show
`map-%d`, `tw2gm.exe`, `--registry`).

## 2. Process list (full shipped set)

| # | process | role | evidence |
|---|---------|------|----------|
| 1 | `tw2cluster.exe run` | supervisor | 一键托管.bat; symbols-tw2cluster `main.cmdRun` |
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
worker), `tw2ctl.exe` (CLI, not a daemon), `tw2native`.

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
`tw2ctl` additionally honors `TW2_ROOT`, `TW2_PORTS`, `TW2_DB`.

## 4. Launch order

Evidence: `json:"order"` in tw2ctl, `main.(*Sup).bootstrap` in tw2cluster, and
the dependency graph (everything dials the registry at 32210 and the remotedb
at 32220, both hosted by dbmgr; gate hands out map ports from ports.xml).

1. **tw2dbmgr** — first: owns SQLite (data\tw2.db, schema.sql), hosts registry
   :32210 and remotedb :32220. `TW2_DB_FLUSH_MS` write-buffer flusher.
2. **tw2gate** — login :32200 + baseapp :32201; enrolls in registry; with
   `TW2_GATE_PROXY=1` it UDP-proxies client sessions to map spaces.
3. **tw2map --space N** for each ports.xml map (supervisor staggers with
   `TW2_CLUSTER_START_GAP_MS`); each enrolls its space in the registry.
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
| tw2cluster supervisor | `internal/cluster` (Registry/Node/Dial) + cmd/tw2cluster (not yet ported) |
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
