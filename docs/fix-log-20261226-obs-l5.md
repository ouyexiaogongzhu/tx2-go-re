# fix-log 2026-12-26 obs-l5（OBS-L5 P1 跸服務追蹤：obstrace 最小 bootstrap＋3 個 span）

票面：MAP task task-0e7db9d5（OBS-L5）。基線 integration/w3-20261224 HEAD=931351d，worktree `tx2-go-re-wt-obs-l5`，branch `obs/l5-tracing`。新增 `src/internal/obstrace`（OTel Go SDK v1.48.0 → OTLP/gRPC → 235 tianxia2-jaeger 1.57）；`TW2_OTEL_ENDPOINT` 未設＝零成本 no-op；parent-based＋比率採樣（default 0.1，`TW2_OTEL_SAMPLING`）；有界批次＋可觀測丟棄計數；有界 shutdown；敏感鍵屬性過濾。不改 Jaeger 容器、不改 protocol.json/golden、不碰 logg/server_core/session（L1/L4 平行票範圍）、不 push。

CF gate: obs-l5-otel count=0 opposing=false（MCP `project-knowledge-search`「otel tracing jaeger obstrace」/「tracing span」皆 total=0，無前例新問題）

## 邏輯

- **啟停形狀**（`internal/obstrace`）：`StartSpan` 首次呼叫時 lazy init（`sync.Once`）。`TW2_OTEL_ENDPOINT` 空 → 不建 provider、不起 goroutine、不撥號，回 `noop.Tracer`（真零成本，TestNoopWhenEndpointUnset 斷言 exporter factory 未被呼叫）。初始化任何失敗 → 記 stderr log 後維持 no-op，永不 panic（TestInitFailureFallsBackToNoop）。
- **採樣**：`ParentBased(TraceIDRatioBased(ratio))`；ratio 讀 `TW2_OTEL_SAMPLING`，非法值（非 float、<0、>1）回退 0.1 並 log。測試斷言兩端決定性（0 全丟／1 全留）＋ parent-based 雙向：未採樣 parent 壓制 child（即使 ratio=1）、已採樣 parent 保住 child（即使 ratio=0）。
- **有界批次與丟棄計數**：自寫 `queueProcessor`（~90 行）取代 stock `BatchSpanProcessor`——stock 的 queue-drop 計數是未導出欄位（sdk@v1.48.0 batch_span_processor.go:72 `dropped atomic.Uint32` 僅進內部 debug log），票面要求隊列上限丟棄計數可測。佇列 2048、批次 512、批次 TTL 2s、導出超時 5s（定值，無新設定檔）；queue 滿／導出失敗／shutdown 放棄三路徑都計入 `Dropped()`；對卡死 exporter 的 in-flight 批次以 `inFlight` 原子計數在 shutdown 超時路徑補記。Shutdown 全程 bounded（caller ctx 或 5s 兜底），TestShutdownBounded 證明 300ms deadline 內返回且在途批次計入丟棄。
- **不泄密**：`StartSpan`/`SetAttrs` 先過敏感鍵 denylist（account/password/pwd/digest/secret/token/session/name/sql/packet/body/key 子串）才入 span——235 Jaeger 無認證且 LAN 開放（freeze §3 R1），屬性層是唯一防線，不能只靠呼叫端自律（TestSensitiveAttrsFiltered）。三個 span 屬性僅 opcode/eid/space_id/req_id/acks/op/dedupe 等枚舉與 id，無帳號、角色名、密碼、原始封包。
- **span 落點**（3 個高價值 span，皆 root、隨採樣決定是否導出）：
  1. `session.auth` — `server_login.go onLoginPacket`（handshake/auth 入口；屬性 req_id/acks；parse fail 標 status error）。
  2. `session.enter_world` — `selectCharacterImpl`（載入→seed→AoI→入口 bundle；屬性 dedupe/eid/space_id；blank/no_char/banned 標 status error）。
  3. `game.stall_op` — `onStallC2S`（0x80–0x85 全操作；屬性 mid/op/eid；parse_fail/no_shop 標 status error；新增 `stallOpName` 枚舉映射）。
  驗收事件（logg/framelog）一律未動：trace_id 不進任何驗收路徑，採樣丟失不影響事件事實。
- **W3C traceparent**：提供 `InjectW3C`/`ExtractW3C`（`propagation.TraceContext{}`），格式與跨進程 trace 延續由 TestW3CTraceparentRoundTrip 驗證。**現階段未掛上線路**：客戶端 UDP 幀與內部 cluster 幀是 golden 對齊的二進位格式，無 header 槽位，掛 header 即改 wire（違反「不改客戶端協議」）。傳播目前僅進程內（同 process 的 parent→child context），跨服務關聯標記為缺口（見風險⑦）。
- **lifecycle hook**：`svclib.WaitSignal` 在 fn 之後呼叫 `obstrace.Shutdown()`——9 個服務 main（gate/map/game/server/gm/chat/team/dbmgr/actcode）共用此路徑，1 處修改覆蓋全部；tracing 未啟用時為即返 no-op，不延遲關閉。
- **go 版本**：otel v1.48.0 硬性要求 go 1.26.0（otel/otel-sdk/otlptracegrpc/grpc v1.85 的 go.mod 均聲明 go 1.26.0），`go mod tidy` 將 `go.work`/`src/go.mod` 的 go directive 1.25.0→1.26.0；工具鏈由 GOTOOLCHAIN=auto 自 proxy 下載。回退本票即回退該兩行。

## 數據

- diff：6 個 tracked 檔 +161/−8，新增 `src/internal/obstrace/`（obstrace.go 374 行＋obstrace_test.go 444 行）。逐檔：go.work ±1、svclib.go +4、go.mod +25/−2、go.sum +91/−2、server_login.go +24、server_stall.go +23。未追蹤僅 `src/internal/obstrace/`；logg/、server_core.go、session/、golden/、protocol.json 零改動（git status 可核）。
- go.mod 新增直接依賴（全 v1.48.0，Manager 裁示版本）：`go.opentelemetry.io/otel`、`go.opentelemetry.io/otel/sdk`、`go.opentelemetry.io/otel/trace`、`go.opentelemetry.io/otel/exporters/otlp/otlptrace/otlptracegrpc`。傳遞（間接）：grpc v1.85.0、protobuf v1.36.12、proto/otlp v1.11.0、otel/log、otel/metric、auto/sdk、grpc-gateway/v2、backoff/v7、go-logr、x/net v0.63、x/sys v0.50、genproto×2 等（go.sum +91 行）；另 x/text 0.38→0.44 為 tidy 順帶升版。
- 測試（實跑，235 worktree）：
  - `go build ./...` → OK（BUILD_DONE）。
  - `go test ./internal/obstrace/... -count=1` → `ok tx2/internal/obstrace 0.340s`（10 tests：no-op 零副作用、init 失敗回退、in-memory 導出＋屬性、採樣兩端＋parent-based、隊列滿丟棄=2 精確、shutdown bounded、敏感鍵過濾、W3C round-trip、env 啟用端到端、採樣 env 解析）。
  - `go test ./internal/server/... -count=1` → 唯一 FAIL `TestCheckBoatsLoopBodyGolden`；**基線既有紅**：`git stash -u` 後乾淨 931351d 同樣 FAIL（stash pop 還原無誤），與票面「基線紅可擺」一致，與本票無關。
  - 端到端寫 Jaeger 未做（票面唯讀門檻）：未向 4317 實際導出；啟用路徑的導出行為由 env 端到端測試（mem exporter）覆蓋。

## 影響與風險

1. **Jaeger 風險（原樣，未擴大）**：tianxia2-jaeger 1.57 無認證、4317/4318/16686 綁 0.0.0.0、badger 無 TTL（freeze R1/R5）。本票只寫入本地 OTLP endpoint 由 env 指定，未改容器、未新增端口；建議授權人另票處理隔離/留存。
2. **go 1.26 toolchain**：otel v1.48 的最低要求；離線環境重建需先備 go≥1.26 工具鏈（GOTOOLCHAIN=auto 已下載至 module cache）。回滾＝revert commit（go.work/go.mod 兩行一併回退）。
3. **採樣預設 0.1**：正常流量的 90% root span 不導出（屬設計：驗收不依賴 trace）。調查期可 `TW2_OTEL_SAMPLING=1` 短暫全採，惟 Jaeger 容量未評估。
4. **丟棄計數僅進程內可見**：`Dropped()` 是行程內讀數，未接指標管線（YAGNI）；行程重啟歸零。Jaeger 不可達時每批 export 失敗計入 dropped 並打一行 stderr log（上限＝批次週期 2s 一行，自然節流）。
5. **敏感鍵 denylist 是鍵名子串匹配**：合法屬性一旦鍵名含「key/name」等子串會被靜默剝除（目前呼叫端無此類鍵）；值層面不檢查（呼叫端自律＋屬性只有 id/枚舉）。
6. **spans 皆 root**：session.auth 與 enter_world 不構成同 trace 父子（handler 無 ctx 參數，Session struct 屬 L4 票範圍不可加欄位）；跨服務 trace 關聯待 wire 有 header 槽位或內部協議明確擴欄後接 `InjectW3C/ExtractW3C`。
7. **沒有驗收事件依賴本票**：trace 純觀測，關閉（env 未設）時與 931351d 行為逐位一致。

## 回滾

`cd /home/vincent/rea-work/tx2-go-re-wt-obs-l5 && git revert <commit>`（或 `git reset --hard 931351d`，branch 未 push）；worktree 可整棵刪除：`git worktree remove ../tx2-go-re-wt-obs-l5`。Jaeger/容器零改動，無需回滾基礎設施。
