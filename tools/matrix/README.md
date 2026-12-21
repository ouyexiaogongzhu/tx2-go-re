# B5 matrix runner (`tools/matrix`)

Headless UDP packet-sequence runner for the 12-scenario login → charlist → world regression matrix. Pure server-side framing simulation (no GUI / no LLM); targets gate UDP **32200** by default.

Uses the repo module `tx2` (`src/go.mod`) via `go.work` for `tx2/internal/protocol` framing helpers.

## Build & test

```bash
cd /home/vincent/rea-work/wt-matrix
go build ./tools/matrix/...
go test ./tools/matrix/... -count=1
```

## CLI

```bash
go run ./tools/matrix/cmd/matrix -list
go run ./tools/matrix/cmd/matrix -scenario auth-ok -target 127.0.0.1:32200
```

## Scenarios (`scenarios.yaml`)

Each scenario is an ordered list of **send / recv / wait** steps with **predicates** on received bytes. Implemented flows are expanded from builtins in code when YAML only lists metadata.

## Scenario status

| # | ID | 狀態 | 說明 |
|---|-----|--------|------|
| 1 | auth-ok | **implemented** | 帳密正確 → charlist（gate a1 + base 0xC0 → 0x82） |
| 2 | auth-bad-pwd | todo | 密碼錯 → login-failed |
| 3 | auth-new-account | todo | 新帳號自動建列 → charlist |
| 4 | charlist-idle | todo | charlist 後 5 分鐘無操作 |
| 5 | select-happy | todo | 選角 → world entry bundle |
| 6 | select-repeat | **implemented** | 0.3s 內 5× 0xC3，僅 1× loginStatus flag=6 |
| 7 | select-nonexist | todo | 選不存在角色 |
| 8 | disconnect-charlist | todo | charlist 階段斷線 |
| 9 | disconnect-world | todo | world 階段斷線 / avatar 清理 |
| 10 | reconnect-same-acct | todo | 同帳號重登舊 session |
| 11 | gm-create-account | todo | GM create 建戶 |
| 12 | idle-session-sweep | **implemented** | 縮短 idle → mock sweep（a4ff status 253） |

## Mock listener (tests)

`MockListener` binds ephemeral gate/base UDP ports and scripts minimal replies so unit tests never start the real server or client.