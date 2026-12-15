# tx2 Go Server RE — Handoff (2026-12-15, paused)

## Goal
tw2106serverc-v1.1 (14 Go exes, Go 1.18.10, module tx2) → Ubuntu-runnable Go source.
Binary source: /home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/

## State (frozen 2026-12-15)
- BUILD CLEAN: ~/rea-work/tx2-go-re/src, 36 pkgs / 72 files / 12,904 lines, go build+vet clean (Go 1.22.8 at ~/opt/go)
- Login bodies recovered: src/internal/protocol/login.go (ParseLoginRequest/BuildLoginReply/BuildLoginStatus/BuildClientInterface/StripTail)
- 177 protocol functions decompiled → extract/decompiled/protocol--*.c (JSON .pseudocode), NOT yet converted to Go
- MAP platform ingested: project tx2-go-server-re id=50a616be-4ddd-4d29-9aab-f8de06b53986, PM API :8090 (proc_115f0c531edb, env MAP_DATABASE_URL=postgresql+psycopg://postgres:***@127.0.0.1:5434/map_platform_dev); 293 artifacts / 12,827 symbols / 8 findings
- zword 0.2.2 ~/bin/zword, store .zword; tw2gate binary_id b83b202e..., tw2cluster binary_id 0186d91f...
- Boot set: tw2cluster supervisor; ports login=32200/baseapp=32201/gm=8081/registry=32210/db=32220; server.ini 16 regions

## Next steps (paused queue)
1. Dispatch 3 subagents (slices 1-59/60-118/119-177) to convert decompiled protocol fns → src/internal/protocol/body_{a,b,c}_*.go; stub removal via flock /tmp/stubs_{a,b,c}.lock. Gate contract: use a plain .log file for the log citation (json path failed the evidence check).
2. tw2cluster main.main (decompiled @0x5224e0, 409 lines) → service spawn logic
3. Golden test vs Windows original (wire byte-identical)

## Rules
- RE output → MAP platform (NOT BW-CKS) since 2026-12-15
- CF gate slug: tx2-go-server-recovery (~/bin/cfgate.py)
- Source: BigWorld 14.4.1 only (~/rea-work/bw-1441/); dial refs ~/rea-work/tx2/server-emu/bin/tx2_*.py
- Ingest scripts: 183 ~/.hermes/cache/scratch/map_ingest.py + map_ingest_resume.py
- Dispatch contract fields (rule_gate): CF gate line + support/contradiction/refutation 3 lines + compression (claim slug) + log (plain .log path) + source citation <file>:<line>