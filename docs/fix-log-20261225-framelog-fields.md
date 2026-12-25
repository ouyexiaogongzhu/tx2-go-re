# fix-log：幀日誌欄位增強（frame-fields）— 2026-12-25

分支 `log/frame-fields`（base `integration/w3-20261224` @ `ac6633c`）。
**LOG ONLY**：本分支不更動任何 wire byte；所有改動都在日誌路徑與純日誌
計數欄位上。基線行為（未設 `TW2_FRAMELOG`）與前一版逐 byte 相同。

## 邏輯

### 1) 逐幀單行前綴欄位（TX/RX 共用）

前綴由 `framePrefix(sess, dirTx, pkt, src, dup)` 渲染，接在 D15 title 行
行頭（hex block 之前、原格式保留不動）：

```
sid= n= op= seq= ctr= echo= key= eid= dup= src=
```

欄位來源與省略規則（拿不到就省略，不瞎填）：

| 欄  | 來源 | 省略條件 |
|-----|------|----------|
| sid | `sess.Tag` 尾碼（peer port）；無 `:` 用前 4 字元 | sess 為 nil 或 Tag 空時印 `-` |
| n   | `sess.RxN`/`sess.TxN`（每連線遞增） | sess 為 nil 時 0 |
| op  | `frameOp(pkt)`：mercury 走 `frameNames`、b801 envelope 解 inner、`9c01` → `0x9c01(ack)`；client op 只給代碼內有名稱者（`0xc0(token)`、`0xc2(createChar)`、`0xc3(selectChar)`），其餘純 hex | - |
| seq | b801/bc01 envelope 的 inner 尾 4B LE（reliable 通道序號） | 非 envelope 幀省略 |
| ctr/echo | `9c01` ack 的 pkt[6:10]/pkt[10:14] | 非 ack 幀省略 |
| key | envelope pkt[2:6] LE（%08x） | 非 envelope 幀省略 |
| eid | mercury `0x0A/0x0C/0x33` body[0:4] LE | 其他幀省略 |
| dup | `frameDupBook` 回傳值；0（首幀）整欄省略 | - |
| src | RX=`replay`（客戶端側驅動）、TX=`synth`（server 合成） | - |

### 2) 每連線計數器（併入既有 session 結構）

`session.Session` 新增 log-only 欄位：`RxN/TxN/DupTotal uint64`、
`FrameDup map[uint64]int`、`LastClientSeq int64`。

- 計數點：`rawSend`（TX choke）與 `handleDatagram`（RX choke）內、
  socket 寫入/解析之後，與既有 `LastSeen` 同等鎖紀律。
- 重送偵測：`frameDupKey` = fnv1a-64(方向 tag + 整幀)。幀內已含
  op/seq/len，等鍵即等 (op,seq,len,hash)；方向 tag 防止 rx/tx 鏡像幀
  互相計數。map 上限 8192 鍵（log-only 防爆閥）。

### 3) 斷線行＋每 5 秒每會話摘要行

```
sess= rx= tx= dup= unacked= state=
```

- 摘要：`FrameSummaryLoop(5s)`（tw2gate main 啟動 goroutine），主 log、
  按 `sessionsSnapshot()` 排序；`state=` 印 `sess.State`（%v）。
- `unacked = LastClientSeq - LastAckedClientSeq`（clamp ≥0）——正是
  2026-12-25 C0-token 事故的卡死簽名（token seq=2 收到、ack 漏發、
  LastAckedClientSeq 停在 1 → unacked=1，詳見
  `docs/fix-log-20261225-c0-token-ack.md`；該欄在 fix 分支上應恆為 0）。
- 斷線：`dropSessionLocked` 於 delete 前取 sess，印
  `斷線 frameSummary …` 同格式行。

### 4) 啟動 build 行

`tw2gate` 啟動第二行：`build=<git sha 短碼>`，來源
`server.BuildSha()` = `runtime/debug.ReadBuildInfo()` 的 `vcs.revision`
（非 VCS build 印 `unknown`）。既有 `tw2gate starting (…)` 行保留。

### 5) 降噪開關（預設行為完全不變）

`TW2_FRAMELOG=1` 時：

- 逐幀 trace（TX/RX 的 D15 title+echo+hex block，帶前綴）分流到幀日誌
  檔（`TW2_FRAMELOG_FILE`，預設 `framelog.log`，與其他 run 產物同目錄），
  **主 log 不再出逐幀行**；
- `monsterAITick` 樣本窗 10s → 60s（`frameTickLogEvery()`）；
- `spawnedTick` 加同窗抽樣（預設每秒照舊）。

未設 `TW2_FRAMELOG`：`frameLog=nil`、tick 窗維持原值——全部行為
byte-identical。

## 數據

### 改動檔案

| 檔 | 改動 |
|----|------|
| `internal/server/framelog.go` | 核心段：前綴/解析/計數/摘要/BuildSha/開關（+312 行）；`logTxFrame/logRxFrame` 拆 `Pfx` 變體 |
| `internal/server/server_core.go` | New 初始化 frameLog、rawSend/handleDatagram choke 接 account+emit、dropSessionLocked 斷線行、Stop 關 frameLog |
| `internal/server/types.go` | `Server.frameLog *logg.Logger` |
| `internal/session/types.go` | Session 加 5 個 log-only 欄位 |
| `cmd/tw2gate/main.go` | `build=` 行＋`go srv.FrameSummaryLoop(5s)` |
| `internal/server/server_monsterai.go` | 樣本窗改 `frameTickLogEvery()` |
| `internal/server/server_c2r2.go` | spawnedTick 加 TW2_FRAMELOG 抽樣 |
| `internal/server/framelog_fields_test.go` | 新測試 4 個（見下） |

### 測試（golden 表驅動）

- `TestFramePrefixGoldenTokenAndAck`：golden-1222 t=341.849 兩幀——
  48B token `b801ba853d8a c0002320 <md5hex32> 0000 02000000`（RX：期望
  `sid=47940 n=1 op=0xc0(token) seq=2 key=8a3d85ba src=replay`，且不出現
  ctr=/echo=/eid=/dup=）與 15B ack `9c01ba853d8a020000000200000001`
  （TX：`op=0x9c01(ack) ctr=2 echo=2 key=8a3d85ba src=synth`，不出現
  seq=/eid=/dup=）。
- `TestFrameDupResendIncrements`：同一幀 RX×3 → dup 0/1/2、DupTotal=2、
  `LastClientSeq=2`、前綴 `dup=2 n=3`；異幀不繼承 dup。
- `TestFrameSummaryLineFields`：`sess= rx= tx= dup= unacked= state=` 全欄
  呈現；nil session 不 panic。
- `TestFramePrefixMercuryEID`：`000a00040d000000` →
  `op=0x0a(createEntity) eid=13`，無 key=/seq=/ctr=/echo=/dup=。

### 風險與邊界

- `FrameDup`/計數欄位沿用 choke 點既有併發紀律（與 `LastSeen` 同級），
  未加新鎖——日誌用途容忍微小競態；不影響任何協議判定。
- 幀日誌檔在 `TW2_FRAMELOG=1` 下逐幀寫入，體量可能大；靠開關控制，
  預設關閉。
- `frameSummaryLoop` 只掛在 tw2gate（幀日誌以 gate 為中心）；map/zone
  進程未掛摘要行。

## 補記 2026-12-25：9c01 幀 op 分類修正（A）

### 症狀

`run/framelog-c0ack.log` 內所有 `9c 01` 開頭的幀都被印成 `op=0x9c01(ack)`，
且非 ack 幀的 `ctr=`/`echo=` 是 body 位元組（亂碼）。例（sid=50132, n=64,
23:35:29.889，21B，原日誌 `op=0x9c01(ack) ctr=806331148 echo=2035200`）：

```
9c 01 cd 67 d3 64 0c a3 0f 30 00 0e 1f 00 00 00 48 00 00 00 01
```

另 50B / 51B（同 sid，內層 0x0a createEntity）同被誤標。

### 根因

`framelog.go` 的 `frameOp`/`framePrefix` 用 `len(pkt) >= 15 && pkt[0]==0x9c && pkt[1]==0x01`
判 ack。9c01 是 down 通道包絡，**只有** `len==15 && pkt[14]==0x01` 才是 rolling ack
（`[9c 01][key u32][ctr u32][echo u32][01]`）；其他 9c01 幀在 `pkt[6]` 帶內層 mercury op
（例 0x0a createEntity、0x0c enterAoI），把 `pkt[6:10]`/`pkt[10:14]` 當 ctr/echo 會
把 body 位元組印成計數器。

### 修正

- 新增 `isAck9c01(pkt)`：`len(*)==15 && pkt[0]==0x9c && pkt[1]==0x01 && pkt[14]==0x01`。
- `frameOp`：ack → `0x9c01(ack)`；其餘 9c01 → `0x9c01/0x<inner>(<name>)`（名稱查
  `frameNames`，查無則 `0x9c01/0x<inner>`）。
- `framePrefix`：只有 ack 印 `ctr=/echo=/key=`；非 ack 9c01 只印 `key=`（`pkt[2:6]` LE），
  不印 ctr/echo。
- `tools/frame_audit/session_diff.py` 的 `op_of` 同步：`len==15 && b[14]==0x01` 才 `9c.ack`。
- 新測試 `TestFrameOp9c01Table`（`framelog_9c01_test.go`）：三顆真 hex（21B/50B/51B）
  + 15B ack + 15B flag!=1 非 ack，表驅動。

### 驗證

```
$ go test ./internal/server -run "TestFrameOp9c01Table|TestFramePrefixGoldenTokenAndAck|TestFramePrefixMercuryEID|TestFrameDupResendIncrements|TestFrameSummaryLineFields" -v
--- PASS: TestFrameOp9c01Table (0.00s)
    --- PASS: TestFrameOp9c01Table/21B-enterAoI (0.00s)    prefix: sid=50132 n=1 op=0x9c01/0x0c(enterAoI) key=64d367cd src=synth
    --- PASS: TestFrameOp9c01Table/50B-createEntity (0.00s) prefix: sid=50132 n=1 op=0x9c01/0x0a(createEntity) key=64d367cd src=synth
    --- PASS: TestFrameOp9c01Table/51B-createEntity (0.00s) prefix: sid=50132 n=1 op=0x9c01/0x0a(createEntity) key=64d367cd src=synth
    --- PASS: TestFrameOp9c01Table/15B-ack (0.00s)          prefix: sid=50132 n=1 op=0x9c01(ack) ctr=4 echo=2 key=64d367cd src=synth
    --- PASS: TestFrameOp9c01Table/15B-flag0-not-ack (0.00s) prefix: sid=50132 n=1 op=0x9c01/0x0c(enterAoI) key=64d367cd src=synth
--- PASS: TestFramePrefixGoldenTokenAndAck (0.00s)
--- PASS: TestFrameDupResendIncrements (0.00s)
--- PASS: TestFrameSummaryLineFields (0.00s)
--- PASS: TestFramePrefixMercuryEID (0.00s)
ok  tx2/internal/server
```
