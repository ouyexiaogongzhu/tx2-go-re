# fix-log 2026-12-27 — obstools 三項小債（worktree chore/obstools @ e1fa094）

三項工具債（Qwen4 審計 + extras070 分析點出），ponytail 最小 diff，不動 protocol.json/golden。

## 1. obs-daily.md L5 span 清單 outdated

- 舊文寫 `game.stall_op`；改為實際 Jaeger span：`session.auth`、`session.enter_world`、
  `game.ie_op`、`db.query`、`db.exec`（後三者 l5spans 合入後上線），並加「跨服務無 trace 槽，皆 root span」。
- 位點核實（e1fa094）：`server_login.go:36`（auth）、`server_login.go:2254`（enter_world）、
  `server_login.go:1076`（ie_op）、`remotedb/wire.go:543-545`（db.query/db.exec）。
- **差異註記**：`server_stall.go:242` 仍有 `game.stall_op` span site（程式碼在、實測 run 未見），
  已在 obs-daily 註明，待 Manager 確認是否保留/移除。

## 2. protocol_family.py 拒絕 >4 位 hex

- 根因：`key4 = h.zfill(4)[-4:]` 對 >4 位輸入靜默截尾（實測 `123456` → 用 `56` 查 inner0）。
- 修法：hex 字元驗證後加 `if len(h) > 4: sys.exit(f"invalid opcode: … (max 4 hex digits)")`；
  docstring 與 usage 註明上限。
- 自測 `tools/protocol_family_test.py`（子程序實跑工具）：
  - 紅：`AssertionError: 123456 should exit non-zero, got 0 (stdout='uplink[4] … inner0: 56=2 …')`
  - 綠：`protocol_family_test OK: 123456 rejected exit=1, 0xa6 exit=0`
  - 直跑：`python3 tools/protocol_family.py 123456` → `invalid opcode: 123456 (max 4 hex digits)`，exit=1

## 3. framelog 同毫秒 record 交錯（假 extra `9c01|05|63`）

- 真因在**寫側 record 級**：`logg.Logger.write()` 行級已原子（mutex＋整行單次 WriteString，
  `impl.go`），但一個 frame record = title 行＋`(NB)` trigger 行＋hex block **逐行多次 Infof**，
  各自搶 mutex → 並發 goroutine 的 record 在行界交錯。證據：`run/framelog-30b456d.log:41604-41607`
  （ack n=108 與 createEntity n=114 的 title/trigger 行交錯）。
- 讀側 `family_parity.parse_down` 在 trigger 相遇時 abort 前一 block，但已完成 buffer 混入
  兩幀 hex 行時照樣湊滿 NB → `down_group` 吐出混合假 key（fix-log-20261227-family-parity.md 的
  `9c01|05|63 count=1`）。
- **選寫側、為何**：交錯在檔案裡物理發生（寫側），修一處讓所有 block parser
  （family_parity／frame_audit/session_diff 慣例）同時受益；讀側修只能各家 parser 各補一次。
- 修法（最小）：
  - `internal/logg/impl.go`：`write()` 抽出 `emitBlock()`（echo＋rotate＋append，mutex 不變）；
    新增 `WriteBlock(msgs []string)`——每行仍帶 `ts INFO <prefix>` header，整 block **一次 WriteString**。
  - `internal/server/framelog.go`：`logTxFramePfx`/`logRxFramePfx` 改組 `[]string` 後一次
    `WriteBlock`；`logHexBlock` → `appendHexLines`。每行輸出格式不變。
- 併發測試 `framelog_atomic_test.go`（兩 goroutine 各 400 幀 99B/64B，鏡像 family_parity block
  解析：block 連續性＋逐位元組 tag 純度＋每行 header）：
  - 紅：`--- FAIL … 20/800 frame records interleaved or forged`（含 `mixed frame bytes in one buffer`）
  - 綠：`--- PASS: TestFrameLogRecordAtomicConcurrent (0.14s)`

## 測試命令與結果（235 worktree 實跑）

```
cd src && ~/go/bin/go build ./...                                   # BUILD-OK
~/go/bin/go test ./internal/logg/ -count=1                          # ok
~/go/bin/go test ./internal/server/ -run 'Frame|9c01|ObsL1|BootAgg' -count=1   # ok 7.024s
~/go/bin/gofmt -l（三個 Go 檔）                                      # 無輸出
python3 tools/protocol_family_test.py                               # OK
python3 tools/family_parity_test.py                                 # OK（解析慣例不變）
```

未測範圍：完整 `go test ./...`（聚焦回歸覆蓋 framelog/logg 相關；全量屬 L3 daily 流程）。

## 回滾

`git revert <本 commit>`（或 worktree 內 `git reset --hard e1fa094`），單 commit 無資料遷移。
