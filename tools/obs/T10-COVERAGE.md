# T10 span coverage report（2026-12-29，branch obs/t10-jaeger-coverage）

基線（開工前 Jaeger 實測）：`coverage=2/14`（tx2-tw2dbmgr、tx2-tw2gate 有 trace）。
驗收閘 `make gate`：**GATE: PASS**（build OK, vet OK, test OK, parity OK vs docs/parity.json baseline）——
現有閘零改動零弱化（GC4）。

## 14 服務 × span site（全部機器可斷言；live grep 見 tools/obs/coverage_matrix.py baseline）

| 服務 | span site（file:line） | span 名 | 來源 |
|---|---|---|---|
| tw2gate | src/internal/server/server_login.go:36 | session.auth | 既有 |
| tw2dbmgr | src/internal/remotedb/wire.go:547 | db.query / db.exec | 既有 |
| tw2map | src/internal/server/server_login.go:1207＋server_gameplay.go:360 | game.ie_op＋persist.role_save | 既有＋T10 |
| tw2game | 同 tw2map | 同上 | 既有＋T10 |
| tw2server | 同 tw2map（KindServer enrolled → cluster.ping 亦可） | 同上 | 既有＋T10 |
| tw2chat | src/internal/cluster/impl.go:1315 | cluster.ping | T10 |
| tw2team | 同上 | cluster.ping | T10 |
| tw2cluster | 同上（supervisor Dial → pingLoop） | cluster.ping | T10 |
| tw2actcode | 同上 | cluster.ping | T10 |
| tw2gm | 同上 | cluster.ping | T10 |
| tw2mini | 同上 | cluster.ping | T10 |
| tw2native | 同上 | cluster.ping | T10 |
| tw2ctl | 同上（cmd/tw2ctl/main.go:218 Dial, pingMS=2000） | cluster.ping | T10 |
| tw2actcodeq | src/cmd/tw2actcodeq/main.go:46 | svc.boot | T10 |

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- pingLoop 是唯一全服務共用心跳：`cluster.Dial` 起 `go n.pingLoop()`（impl.go:1106）；svclib.Enroll/tw2cluster supervisor/tw2ctl 全部帶 pingMS>0。
- `cluster.Beat`/`BeatAge`（impl.go:925/931）grep 2026-12-29 零調用者——計劃 Step 3 指定點不可達，屬源碼否決（契約 ⑩），改掛 pingLoop。
- 既有 span 位置：session.auth（server_login.go:36）、game.ie_op（:1207）、session.enter_world（:2415）、game.stall_op（server_stall.go:264）、db.query/db.exec（remotedb/wire.go:547）。
- actcodeq 無 svclib：cmd/tw2actcodeq/main.go import 面無 svclib（Step 4 前提成立）。

**Inference**：
- 14 服務清單＝src/cmd 14 個服務二進制（排除 botv43/ccpdiff/smokerun/svclib/tw2e2e/tx2seed 工具類）；Jaeger service.name=`tx2-<argv0>`（obstrace.go:171）。计划 M-C2「14/14 服務」無明文清單，此為按部署面推導。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- action_id／attempt_id：server 側無生產者（obs.Tracker 只發 epoch；二者屬捕捉側 W2/W3）→ framelog 只掛 epoch。
- fact writer 域：chat/team/cluster/dbmgr 無 facts（計劃 Step 7① 已知缺口，維持）。
- 黑盒 env 欄：現值 off(unset)。

**Verification result**：
- RED→GREEN 全程實跑：cluster.ping（0 spans → ok）、persist.role_save（0 → ok）、svc.boot（undefined → ok）、framelog epoch（prefix 不符 → ok）、stall_op＝characterization pin（既有行為，實跑 ok）。
- `go test ./internal/cluster/` ok；`go test ./internal/server/` ok；`go test ./cmd/tw2actcodeq/` ok。
- `make gate` PASS（run/t10-gate.log、run/t10-gate-final.log）；`make lint` PASS（lint_issues=11 baseline=11 new=0）。
- `verify_coverage.py` 現值 `coverage=2/14`（exit 1，正確紅）——live 14/14 斷言需 Manager 授權起驗證集群＋sampling=1.0（Step 8 env 已由 scripts/obs-run.sh:29-30 export），屬 NOT_RUN，唔准喺無集群 run 下虛報。

## blocked／移交項

- Step 9 live 驗證集群＋Step 9.5 collector 兩態實測：需 Manager 授權（collector 啟停屬 235 集群操作）；collector.sh 只啟已停容器、不碰運行中實例。
- `dod=FAIL failed_checks=1`：gate_integrity 標 `reports/p0-20261229/gate_integrity.py:3,46` 新增 skip 字樣——該檔屬 W1 lane（掃描器掃到自身報告快照），非 T10 檔，留 W1 處理。
- 計劃 stated「5 服務 login/char/space/channel/presence」：repo 無此五個服務名（cmd 只有 14 個服務二進制），按计划檔＋實際部署面執行。
