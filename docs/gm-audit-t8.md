# T8 GM Stubs Audit (2026-12-17, branch gm-ext)

zword tw2106serverc v1.0.106 GM surface = 73 decompiled symbols
(`extract/decompiled/`: `tw2gm--*` 53 + `server--gm*/GMUI*` 20).

## Verdict: everything with a real zword body is already ported. Nothing left to port.

### Ported (zword symbol → Go location)

| zword symbol | Go |
|---|---|
| tw2gm--gmServer.mux + mux.func1-23 (23 HTTP routes) | cmd/tw2gm/main.go `mux()` — UI + healthz + 11 gather + 14 post routes |
| gmServer.gather(+func1) / mergedChars / mergedSpawned(+func1) | `handleGatherList` + `rowSig` dedupe |
| gmServer.postOne / firstLive / anyLive | `handlePost` + `pickTarget` (first-live fallback) |
| gmServer.findByName / findByEID | `pickTarget` name=/id= query routing |
| gmServer.getOne / writeJSON / accessLog(+func1) | `getOne` / `writeJSON` / `accessLog` + `statusRecorder` |
| tw2gm--main(+func1/2) / gmHost / targetsFromPorts / urlQueryEscape / npcRowSig | cmd/tw2gm/main.go `main` / addr flag+TrimSpace / `parseTargets` / `gmQueryEscape` / `rowSig` |
| server--gmBotSchools | server_gm.go `gmBotSchools` |
| server--gmKickRowsBrief | server_gmchat.go `gmKickRowsBrief` |
| server--gmMapImgHandler(+func1) | server_gm*.go `gmMapImgHandler` (route /gm/mapimg/) |
| server--gmParseDBID | `gmParseDBID` |
| server--gmSkillCatalog | `gmSkillCatalog` + `gmSkillCatalogRows` |
| server--gmSpawnedRows | `gmSpawnedRows` + `gmSpawnedRowsJSON` |
| server--GMUIHTML | `GMUIHTML()` (cmd/tw2gm handleUI) |
| server--gmUIPageSiblingOK | `gmUIPageSiblingOK` |

### Skipped (no real zword body / not applicable)

| zword symbol | reason |
|---|---|
| server--GMMonCatalogFullForTest | ForTest harness symbol — test-only, no runtime body |
| server--GMUI{Batch,CharAdmin,MapEditor,Notice,Patrol,PlayerPos,Rest,Route,SkillPage,SpawnYaw}WiringForTest (10) | ForTest wiring symbols — test-only |

### Go-side sig-inferred GM stubs with NO zword counterpart (invented endpoints, kept)

gmBatchSpawned, gmDeleteSpawned, gmFindOnline, gmGive(+Handler), gmKickLocked(+_fm),
gmNpcApply/Refresh/List/Models(+_fm), gmOnlineChars/Names/Skills, gmSetCharacter,
gmSetSkillState, gmSetSpawned{Patrol,Persist,Rest}, gmSetSpawnRoute, gmSnapSpawnedY,
gmSpawnHandler, gmSpawnMonsterAtYaw/ExYaw — zword's tw2gm proxy has no per-route
server-side bodies for these (the 23 mux.func closures ARE the route set above);
these Go stubs back the /gm/api/* endpoints Wave 1/2 added and are functionally
covered by the Wave 1+2 Tier-1 implementations (32/32 probe_gm_tier1 PASS on master).

### Task 8 additions this commit

- ch16 `forget all` / `forget <slot>,<col>` → onSkillMasterForgetAll/One (server_forget.go)
- ch16 `botdie <name>` → GM kills a bot's world entry (revive-path probe aid)