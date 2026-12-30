# Lane 90 — observability-blackbox：死亡黑匣（P1）＋ wire-gate 家族計數器（P2）

日期：2026-12-30｜分支：`feat/observability-blackbox`（base 53008242ae4b）｜工作樹：`~/rea-work/tx2-go-re-wt-obs2`

CF gate: log-monitor-optimize count=0 opposing=false（無前例）
支持：pk-90e244f5（今日 3 輪排查都靠幀級 log 定位）＋pk-a1503578（審計文檔方法論）；矛盾：無

## 根因（監控缺口實錄）

- **P1**：今日三輪排查（crash 491533×2、persist、charlist 假影）每次 crash 後都要手動
  grep 死亡時窗（10:56:40.736–40.813、11:04:18.762 等），在 667,466 行主 log 內
  逐幀 grep peer＋時間。session-drop 統一 emit 點已存在
  （`src/internal/server/server_core.go` dropSessionLocked），但斷線後幀上下文只在
  主 log 流裡，無法按 peer 直接取回。
- **P2**：今日 1,041 條 `wire-gate` flag 行（server_core.go:530 Infof emit 點）要
  手動 grep＋count；44B b801 12,128 條全靠 awk。無家族級計數器。

## 改動（file:line）

| 檔案 | 內容 |
|---|---|
| `src/internal/server/blackbox_frames.go`（新，108 行） | P1：per-peer 200 幀環形 buffer（`peerFrames`，每 conn 一把鎖）；`bbRecord`（時間＋framePrefix flag＋len＋16B/行 hex）；`bbDump`（`logs/blackbox/<peer>-<unix>.txt`，失敗只 log）；dump 後清環防 leak |
| `src/internal/server/wiregate_stats.go`（新，70 行） | P2：`wgCountFamily`（outer op|inner op 冷路徑計數＋新家族首現 WARN 一次）；`wgStatsLine`（排序聚合行，只列>0）；`WireGateStatsLoop`（60s ticker，同 FrameSummaryLoop 生命週期形） |
| `src/internal/server/framelog.go:561,573` | P1 hook：emitTxFrame／emitRxFrame 兩個既有 choke point 接入 bbRecord |
| `src/internal/server/server_core.go:530` | P2 hook：wire-gate flag emit 點接入 wgCountFamily |
| `src/internal/server/server_core.go:748` | P1 hook：dropSessionLocked 統一斷線點接入 bbDump（dump 失敗不影響斷線處理） |
| `src/internal/server/types.go:186-192` | Server 欄位 bbMu/bbRings/wgMu/wgFam |
| `src/internal/logg/impl.go:92` | `Warnf`（3 行，新家族 WARN 用） |
| `src/cmd/tw2gate/main.go:76` | 啟動 `WireGateStatsLoop(60s)` |
| `src/internal/server/blackbox_frames_test.go`、`wiregate_stats_test.go`（新） | 4 條單測 |

## dump 格式樣例（單測 TestZZSampleDumpOutput 實輸出）

檔名 `192.168.100.183.44764-1798601120.txt`：

```
blackbox conn=192.168.100.183:44764 char=T01 reason=timeout idle_s=305 frames=2
11:25:20.787 sid=44764 n=0 op=0x0a(createEntity) eid=3735929054 dir=tx origin=synth mode=- len=8
    00 0a 00 04 de c0 ad de
11:25:20.787 sid=44764 n=0 op=0xc0(token) key=00000001 seq=42 dir=rx origin=unknown mode=- len=19
    b8 01 01 00 00 00 c0 02 01 01 00 00 00 c0 00 2a
    00 00 00
```

聚合行格式（單測斷言）：`wire-gate stats: 0x01b8|0x0006=2 0x0f00=1`；
新家族 WARN：`wire-gate new-family 0x019c|0x00f1 first-seen`（一次）。

## 單測（4/4 PASS）

- TestBlackboxRingDumpKeepsLast200：251 幀入環→dump 200 幀、header 欄位、
  flag（dir/origin/mode/len）、hex、最舊幀被擠出、環已清。
- TestBlackboxDumpFailureDoesNotBreakDrop：dump 目錄不可寫→斷線處理照常完成、環照清。
- TestWireGateFamilyCountersAndAggLine：家族計數＋聚合行格式＋只列>0。
- TestWireGateNewFamilyWarnOnce：新家族 WARN 觸發一次。

## 回歸

- `go build ./...` OK；`go vet ./...` 0；`go test ./internal/... -count=1` 全綠（無 FAIL 行）。
- gofmt：本次新增/改動 9 檔全部 clean（repo 存量檔與 gofmt 1.25 有既存 drift，未掂）。
- 效能：無全域熱路徑鎖——`bbMu` 只護 O(1) map 查表，幀寫環用每 conn mutex；
  `wgMu` 只在違規冷路徑（今日 1,041 幀/日）加鎖，發幀熱路徑零成本。
  現有 bench/壓測不存在（`grep "func Benchmark" internal/` 零命中）→ 見 NOT_RUN。

## 已知限制（非本票範圍）

- 幀 trace 關閉（TW2_LOG_HEX 未開且無 frame log）時 emitTxFrame/emitRxFrame 不被
  呼叫→黑匣為空；與現行取證依賴同一幀 log（pk-90e244f5），live 環境已開。
- 環形 buffer 若遇 p99 退化（gate 高吞吐加鎖）→ 依今日契約記 CORRECTION（換無鎖/
  per-goroutine buffer）；本實作已是 per-conn 鎖，無全域鎖。

## NOT_RUN

- bench/壓測：repo 無任何 Benchmark，未新寫（超出 ponytail 最小範圍）；以鎖結構論證代替。
- live 服務驗證：契約禁部署/重啟，dump 實跑只在單測證明。
- cfgate.py：235 `~/bin/cfgate.py` 不存在（只有 bwgate/bwgate2.py/dispatch_gate.sh），
  gate 憑證沿用派工單所附 `CF gate: log-monitor-optimize count=0 opposing=false`。

## 證偽條款

環形 buffer 在 gate 高吞吐下致 p99 明顯退化 → 記 CORRECTION（無鎖/per-goroutine buffer）。
