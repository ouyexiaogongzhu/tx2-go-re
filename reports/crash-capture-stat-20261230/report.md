# Lane 75 crash-capture-stat report — crash auto-capture + supervisor stat JSON, 2026-12-30

Worktree: /home/vincent/rea-work/tx2-go-re-wt-ccs (branch `proto/crash-capture-stat`,
base `c0722e4f2612c1c845723c7dfc643eafd32e6bc5` = integrate-next-r3 tip).
Offline only: no live services touched, no protocol.json, no push, no deploy/restart,
no CF/MCP writes. Main checkout untouched.

Gate: `CF gate: crash-capture-stat count=0 opposing=false` (cfggate.py 實跑，無前例，屬新問題).
台帳: pk-274852b7（62 supervisor tick/退避熔斷結構＋RED-GREEN 手法）＋pk-7600494e（67 五閘）.
源碼檔:行: `cmd/tw2cluster/supervisor.go` Sup.decide（running-dead 判定）、`cmd/tw2cluster/loop.go`
Sup.Run stat ticker、`cmd/svclib/svclib.go` Spawn pump（stdout 去向）.
ORIG=N/A（tw2cluster 為 Go 自有組件，唔涉協議行為，契約⑮不適用）.

## 增量 A — crash 自動收證

- `cmd/svclib/svclib.go`: Spawn 的 stdout pump 現在逐行喂入 per-service ring
  （`NoteStdout`/`StdoutTail`，cap=512 行，mutex 保護）。唔改 Spawn 簽名／語義。
- `cmd/tw2cluster/crashstat.go` `Sup.captureCrash`（在 `Sup.decide` 開頭、
  `st.Dead` 早退之後呼叫一次 → 覆蓋重啟路徑＋重啟達上限放棄路徑）:
  取該 svc 最後 N 行（`TW2_CLUSTER_CRASH_TAIL_LINES`，預設 200，clamp ≥1）寫落
  `<crashDir>/YYYYMMDD-HHMMSS-<svc>.log`＋打一行顯眼 INFO
  `[CRASH-CAPTURE] svc=... path=... lines=...`。
- 尾段來源：先 stdout ring；ring 空（supervisor 重啟後 adopt 舊子進程嘅情況）就退返
  tail `log/<svc>.log`。兩者都空 → 唔寫檔唔報警。
- `TW2_CLUSTER_CRASH_DIR` 可覆寫；預設 `$HOME/rea-work/tx2/crash`（同任務規格路徑一致）。
- 唔加新依賴（全部標準庫）；退避／熔斷語義零改動（capture 純 logging 副作用）。

## 增量 B — stat JSON 快照

- `cmd/tw2cluster/crashstat.go` `Sup.statJSON`: `{"svc":{state,pid,up_s,restarts}}`，
  encoding/json 標準庫；state=alive/dead/stopped（同 statusString 語義）。
- `cmd/tw2cluster/loop.go` Sup.Run: 現有 ☑R386 stat 文字行之外，新增 30s ticker
  追加一行 `stat-json {...}`（固定 30s 常數 statJSONMS，暫唔開 env knob — 要調先加）。

## RED→GREEN 測試原件

| 測試 | 檔案 | RED（實跑） | GREEN（實跑） |
|---|---|---|---|
| TestStdoutTailRingBounded | cmd/svclib/stdout_ring_test.go | build fail: undefined NoteStdout/StdoutTail/outCap | PASS 0.00s |
| TestCaptureCrashWritesFile | cmd/tw2cluster/crash_stat_test.go | build fail: undefined captureCrash/crashDir | PASS 0.00s |
| TestStatJSONParses | cmd/tw2cluster/crash_stat_test.go | build fail: undefined statJSON | PASS 0.00s |

RED 證據（實跑輸出摘錄）：`cmd/svclib/stdout_ring_test.go:10:3: undefined: NoteStdout`、
`cmd/tw2cluster/crash_stat_test.go:26:12: s.captureCrash undefined`、`...:51:11: s.statJSON undefined`。
中途修正一次 test fixture：TestStatJSONParses 最初用假 pid=42，`running()` 驗真進程不過
→ 改用 `os.Getpid()`（同 statusString 的 alive 語義一致）。

## 四閘（全綠，實跑）

| 閘 | 結果 |
|---|---|
| `go test ./...`（src） | ok=26 fail=0 |
| `go vet ./...` | exit 0 |
| `gofmt -l`（新改動檔） | 0 命中（tree 內既有 ~150 檔 pre-existing，非本線） |
| CF gate | crash-capture-stat count=0 opposing=false |

## 部署候選說明

- 現 r4 候選：`cb749d85f3c686f20990d95c754ed6fb24911a4f`（lane 67 supervisor-bootstrap-retry 五閘全綠）。
- 本線 base 係 r3 tip `c0722e4`（cb749d8 的父系方向；supervisor 檔在兩者間由 67 線改過，
  本線改動若重放到 cb749d8 上需一次 rebase 核對 Sup.decide 上下文）。
- **新候選 ＝ cb749d8 ＋ 本線（proto/crash-capture-stat tip）**，等批；未 merge、未 build、未部署。
- 部署後行為變化：tw2cluster log 每 30s 多一行 `stat-json`；svc 掉線重啟／放棄時
  crash dir（預設 ~/rea-work/tx2/crash）多一個收證檔＋一行 [CRASH-CAPTURE]。

## NOT_RUN / 已知限制

- NOT_RUN: merge 回 r4／rebase 到 cb749d8、部署驗證、真實 crash 場景 live 收證、staticcheck
  （tree 有 staticcheck.conf 但 lane 67 五閘未含，跟隨現狀）。
- shortcut（已在碼內註明）：stdout ring cap 固定 512 行；crash 檔名同秒同 svc 會覆寫
  （要再細就加 -<pid> 後綴）；stat-json 週期固定 30s 無 env knob。
