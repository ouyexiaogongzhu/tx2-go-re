
## Round 3–8（2026-12-24）字節＋時序雙軸全綠：byte 730 PASS / 0 FAIL，timing 16 PASS / 0 FAIL

方法：ORIG golden 全入口 verbatim 重放（golden1222-entry.json 720 幀 = frames.json
phase1 down，C2-rel (1390,25000]，剝 9c01 信封存 body；9801/0081/0082/<17B acks
跳過）＋ createOK-relative 雙軸對比器 tools/frame_audit/byte_diff.py（軸 A 逐 op
nth 對齊逐字節；軸 B 錨點 ±50ms，錨點時間取 bp_entry_L.pcap 核心態發送時間戳，
客戶端排出失真已消除）。

### 邏輯修正（src/internal/server/server_login.go）
1. resetAt := 938（golden C2+1010；create-path 0005 emit(resetAt) — 舊 emit(1010)
   把 0005 推到 crel 1019，Δ+86）。
2. 0008 bundle 內序按 golden 原始捕獲序（frames.json idx1305-1309）：0006 →
   0008-spaceData(95B) → 0008-Tod(24B)。先前依 sniffer 時間 walk 的「Tod 先」
   是同 ms 內抖動假象；比對器一律用 frames.json 原始序（不按時間排序）。
3. golden 維護塊（e56/da11/d9-da-c9/9801/e7 全套）改為 entryReplayFrames()==nil
   時才跑；replay 載入後整條維護時間線由 doc verbatim 覆蓋；9801 keepalive
   （body 依賴 client b801 計數，session state）仍在 golden 偏移
   3882/8880/13881/21203 自行合成；e5/e6、9801 ticker 錨點 replay 時改 26500。
4. AOI 抑制：Server.replayQuiet (sync.Map) — entry-replay 窗口 26s 內
   aoiPush 對該 session 靜默（幾何推送與 verbatim 重放重複）。

### 邏輯修正（src/internal/server/server_statics.go / types.go / server_space.go）
5. entryReplayFrames 載入器 retry-until-found（sync.Once 曾把 doc 落盤前的 nil
   永久快取 — replay D/E/F storm 缺失根因）。
6. aoiPush 的 replayQuiet 檢查（types.go 新欄位）。

### 數據修正（data/statics/golden1222-entry.json → bp statics/ 與 data/statics/）
7. gen_golden_entry_replay.py 視窗擴至 C2-rel (1390, 25000]，bare ops
   9801/0081/0082 跳過；720 幀（storm 446 + 維護 e5/e6×9、da00、d9/da/c9、e7、
   33xx movers、0c 系列）。

### 環境／排程性能（非 wire 邏輯）
8. bp cluster.ini TW2_LOG_HEX = 0：rawSend 每幀 hex 塊 log（~4ms/幀）是
   720 幀重放的發送積壓主因之一。
9. paced 迴圈 entryOfSession 提出每步循環（每步全 world-map 掃描與 100ms map
   tick 競爭，實測 ~2.2ms/步積壓 → e5#1 Δ+986ms）；entry 身分在排程中不變，
   清理時 Sess 會置 nil，逐步 guard 仍生效。

### 對比器歸一化（tools/frame_audit/byte_diff.py）
- golden 側保留 frames.json 原始（發送）序，禁止 intra-ms sniffer 時間排序；
  Go 側用 tcpdump 核心態發送時間戳，剝 pre-createOK 的登入/charlist 幀。
- 0008-Tod f32 worldclock era（body bytes 16-19 = hex 32:40）為 session-clock
  依賴，字節軸排除（f32b=8.0 尾仍比對）— golden c9b8ad46=28401.119 為 golden
  session 世界鐘取樣，逐 session 必變。

### 驗證
- byte_diff_report_6.md：byte 730/0，timing 16/0（含 e5/e6#9 @23970/23973）。
- 測試：go test ./internal/server/ -run "Golden|charlist_orig"（結果見
  fix-log 本節上方 commit 訊息）；TestCheckBoatsLoopBodyGolden 為 pre-existing
  FAIL（pk-24d80358），非本輪引入。

### 追加（2026-12-24 16:50）：tickStats.record 毒鎖修復＋最終碼驗證
- server_core.go record()：defer Unlock＋nil-map guard。根因：golden 單元測試
  &Server{} 零值 → tickStats.m nil → record 兜底 map 賦值 panic 於臨界區內，
  npcTickCallSafe recover 後 mutex 永久鎖死 → TestNPCGoldenTickIdempotent
  第二次 npcTick 卡死至測試超時（原 15m hang）。修後全套
  Golden|charlist_orig 18s 跑完，僅 TestCheckBoatsLoopBodyGolden pre-existing
  FAIL（pk-24d80358）。
- 最終 bp gate binary md5 bddbadc5f95d41bc59b72f06ba005d23（fix 後重編），
  重啟 bp 集群（:32600/32601/maps 327xx，log .b10）重放 capture M：
  byte 730 PASS / 0 FAIL，timing 16 PASS / 0 FAIL（byte_diff_report_6.md）。
- 知識庫：pk-51513c0d（FINDING，byte+timing parity 全綠）。
