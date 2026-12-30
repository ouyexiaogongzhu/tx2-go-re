# Lane 62 supervisor-bootstrap-retry：supervisor tick() stale pidfile 跳過補拉最小修（51 插曲收口）

日期：2026-12-30（UTC）｜執行：Lane 62（零部署：只改樹＋單測驗證，唔掂在跑實例）
基點：`c0722e4f2612c1c845723c7dfc643eafd32e6bc5`（proto/integrate-next-r3）｜分支：`proto/supervisor-bootstrap-retry`
Gate：`CF gate: supervisor-bootstrap-retry count=1 opposing=false`（pk-c1a3c201）
台帳：pk-c1a3c201（51 live A/B 運維插曲）＋pk-d13a517f
日誌：`~/rea-work/tx2-go-re-wt-ab-live/reports/ab-live-intbin-20261230/report.md`（運維插曲節）
ORIG 對照：N/A（tw2cluster supervisor 係 Go 自有組件，唔涉協議行為，無 ORIG 行為可比）

## 1. 根因

51 插曲：首次 int-bin 啟動 round-1 只 spawn gate（「首轮拉起 1 个服务」），dbmgr／zone-2/3／maps／game
全部 never-started；成因係上一輪 cluster 殘留子進程＋stale pidfile 令 bootstrap 採用／跳過判斷失真。
清零＋刪 run/*.pid 重啟先正常。

代碼定位（`src/cmd/tw2cluster/supervisor.go`）：

- `tick()`（修前 supervisor.go:383）：`if !st.Running { continue // never started; bootstrap/skip handles it }`
  ——never-started（`st.Running==false`）服務喺監督循環入面被無條件跳過。
- bootstrap 對依賴未就緒／spawn 失敗嘅服務只會 `[SKIP] … 留给监督循环`（supervisor.go:266），
  但「監督循環」就係上面嗰個永不補拉嘅 continue——兩處夾埋形成永久空洞：round-1 冇拉起嘅服務
  冇任何路徑會再拉。
- `st.running()`（supervisor.go:59）＋`svclib.ProcAlive`（svclib.go:381）：pidfile 指住嘅 pid 已死 → false；
  stale pidfile 唔會自清，亦唔觸發任何補拉。

## 2. 修法（最小，ponytail）

只改 `tick()` never-started 分支（supervisor.go:383–397）：`!st.Running && !alive` 已由 `running()==false`
證明 pidfile 過期／缺失、無 live 行程認領 → 視為 not-running，照 running-dead 路徑同一格式
（`Fails++`，達 `probeFailN` 後交 `decide()`），由 decide 既有退避／`maxRestarts`／`Dead` 熔斷兜底。
live pidfile（殘留進程認領）走原 `alive` 分支照舊只採用——**服務發現語義零改動**。
無新設定、無新抽象、無掂 bootstrap／adoptRunning／spawn。

單測：`src/cmd/tw2cluster/supervisor_bootstrap_retry_test.go`（沿用 halt_orphan_test.go 嘅 fake-sleep 素材，
run/ 全落 `t.TempDir`，唔掂 repo run/）：

- `TestTickPullsNeverStartedWithStalePidFile`：never-started＋stale pidfile（指住已 reap 死 pid）→
  tick 必須補拉（spawn 成功＋pidfile 重寫 live）。
- `TestTickAdoptsLivePidFileWithoutRespawn`：never-started＋live pidfile → 照舊只採用，pidfile 唔可以
  被重寫（防修復過頭，釘死發現語義）。

**RED→GREEN**：修前 `TestTickPullsNeverStartedWithStalePidFile` FAIL（5s 逾時「never pulled by tick()」，
實錘重現 51 插曲）；adopt 測試修前已 PASS。落 patch 後兩測 PASS，`-count=3` 連跑 3 次全 ok（0.63s）。

## 3. 數據（四閘）

| 閘 | 指令 | exit | 結果 |
|----|------|------|------|
| go test src | `cd src && GOWORK=off go test ./... -count=1 -timeout 300s` | 0 | 25 packages ok（含新單測） |
| go test probe | `cd tools/probe && GOWORK=off go test ./... -count=1` | 0 | ok（fuzz／fuzzgen 等） |
| schema-check | `python3 tools/probe/orig_prober.py schema-check` | 0 | `schemas=30 roundtrip_ok=20 failed=0 not_run=10`，`GATE: failed=0 — pass`；tracked log 已 `git checkout --` 還原 |
| movecap 重放 | `go test -run TestMovecapReplayOpRecognition ./internal/server/` | 0 | `lines=8399 parsed=8399 badEnvelope=0`；`recognized=8397（99.9762%）`＝opaque 8334＋bdDispatch 36＋ieDispatch 27，`bdUnknownSub=1 short=0`——**逐項等於 c0722e4（r3）交付值，零退化**（8398→8397 係 r3 lane 明文 harness 重分類 bdUnknownSub 0→1，見 r3 報告「百分比口徑」節，非本線退化） |

## Blocker

無。51 插曲建議「bootstrap 對 spawn 失敗／skip 嘅服務應有重試路徑」——本線喺 tick() 端收口
（bootstrap skip 嘅服務而家會被監督循環補拉），bootstrap 內部無加即時重試（超出演任最小修範圍）。

NOT_RUN：四閘＋單測全實跑；無部署／無重啟（契約：唔掂在跑實例，int-bin／int-bin2／int-bin3 零掂）。
blocker：無。
