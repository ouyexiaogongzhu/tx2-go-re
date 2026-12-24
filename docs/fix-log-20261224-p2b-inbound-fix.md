# P2b-inbound 三偏離修復 — 2026-12-24

- 分支：`fix/p2b-inbound`（worktree `/tmp/wt-p2bi`，全程未動共享主 worktree；不 push master）
- 續接：`docs/audit/p2b-inbound-alignment-20261224.md`（盤點，c498161）定位的三項行為偏離，本檔記 TDD 修復
- 方法：逐項 RED → 最小修 → GREEN；golden fixture（`testdata/p2bi_golden_frames.json`，9 實例）不動，
  受修復影響的釘狀斷言按新語義有意識翻轉

```
CF gate: p2b-inbound-fix count=0 opposing=false（無前例，屬新問題）
TW2-RE-SWEEP: findings=6/6 via=contextforge kinds=behavior,format,frame,struct,deadend,patch（續用盤點任務收據）
OLD-DIAL-REF: 老 dial 未註冊於 platform MCP code-search-text（P2a 已記 REPOSITORY_NOT_FOUND）；本修復不搬老 dial 控制流
```

## 偏離一：a100 keeper 無閘重發 a4ff

- **根因**：`onLoginPacket`（server_login.go:27-48）→ `onLoginPacketLocked` 末尾 :146 無條件
  `sendLoginStatus(sess, 0)`（:1474-1502）——每次 keeper a100 都重發 40B a4ff。ORIG golden
  46 次 keeper 僅 1 次 a4ff（上游閘在未反編譯的 caller，corpus 缺口）。
- **修法**：`onLoginPacketLocked` 入口加已回閘——`sess.SentLoginStatus2` 為真（首個 a1 的
  status=0 a4ff 已發，`sendLoginStatus` :1495 落旗）即靜默吸收 keeper，不再走
  Store.Login／GM/ban／actcode 重判，不發幀。帳務更新（Account/RequestID/acks 在
  onLoginPacket、LastSeen 在 server_core.go:346 dispatch 路徑）不受閘影響。
- **測試**：`src/internal/server/p2bi_inbound_fix_test.go`
  `TestP2BIFix1KeeperA1RepliesA4ffOnlyOnce`（UDP loopback 實收幀）
  - RED：keeper 二次 a1 → 又收到 40B a4ff（`a4ff00000019 22222222 …`，reqID echo 證明是新幀）
  - GREEN：首 a1 → 恰 1 幀 a4ff（len≥0x17、[6:10] reqID echo、SentLoginStatus2 落旗）；
    keeper → 靜默（250ms deadline 無幀）且 `sess.RequestID` 仍更新為新值（0x22222222）

## 偏離二：0401 假 ack 污染 LastAckedClientSeq

- **根因**：6B 維護 ping `[04 01 00 00 00 01]`（op 0x0104）落進 fallback
  `ParseBaseAppPacket`（parse.go:360-435）→ `mercury.StripTail`（mercury/stubs.go:76-125）
  以 data[0]=0x04 為 flags → flagAcks 分支把 data[1:5] 咬成假 ack `Acks=[1]`；
  `onBaseAppPacketLocked` :276-278 遂把 `LastAckedClientSeq` 推到 1（:275 BundleSeen++）——
  維護流量污染可靠通道簿記。ORIG corpus 無 0x104 常數（單向幀、無回應）。
- **修法**：`onBaseAppPacketLocked` 在已知形（98/0001/0100/b8）之後、fallback parse 之前
  加 6B 維護形 early-return：`len(body)==6 && body[0]==0x04 && body[1]==0x01` →
  return（零狀態副作用：不推 ack、不計 BundleSeen、不發幀、不留 log）。
  **不動 `mercury.StripTail`／`ParseBaseAppPacket`**——解析 faithfully 鏡射 ORIG 反編譯，
  假 ack 只在「handler 拿它更新狀態」這一步才成害；真實 [00 01]/[01 00]/[98 01]/[b8] 形
  在更早的分支已 return，不受影響。
- **測試**：同檔 `TestP2BIFix2Ping0104NoStateSideEffects`
  - RED：`LastAckedClientSeq 1, want 5`（預置 5 被假 ack 覆寫）、BundleSeen 3→4
  - GREEN：`LastAckedClientSeq` 仍 5、`BundleSeen` 仍 3、wire 靜默
  - golden 釘狀斷言 `TestP2BIPing0104Golden` **解析級 pins 全部保留**（Acks=[1] 等
    仍為真），僅註解改記「handler 入口已修」並指向 server 測試

## 偏離三：a100 幽靈 digest

- **根因**：`ParseLoginRequest`（protocol/login.go:141-164）task9 啟發式從尾段咬
  32B「digest」：golden a100 尾段＝帳號後 NUL 填充＋@75 ASCII token（逐幀變）＋@140 18B
  塊＋@157 計數 → 咬出「28 NUL＋4 字元」（"7aee"/"e506"）假憑證，已知帳號會餵進
  `Store.Login`（server_login.go:80）與 `EnsureAccountCredential`（:129）。ORIG
  `protocol--ParseLoginRequest.c` 停在帳號 hex，根本不讀尾段。
- **修法**：採納前加連續 NUL 守衛——32B 候選段內出現**連續 ≥4 個 NUL**即非 digest
  （真 md5-hex 憑證不含 NUL；含 4 連 NUL 的「hex」不存在），守衛涵蓋舊 all-32-NUL
  sfB11 特例（該特例刪除，語義被守衛子集吸收）。帳號解析／尾段原樣保留。
- **測試**：`src/internal/protocol/login_digest_guard_test.go`
  - `TestP2BIFix3PhantomDigestSuppressed`：合成 163B golden 形（@75 token）→ RED 時
    `PwdDigest=28NUL+"7aee"`，GREEN 後 `PwdDigest==""`
  - `TestP2BIFix3AllNulDigestSuppressed`：32 全 NUL 仍壓制（守衛子集）
  - `TestP2BIFix3RealDigestStillAccepted`：data[47:79] 放真 md5-hex → 照常解析
    （打字密碼 a1 不受守衛誤傷）
  - golden 釘狀斷言 `TestP2BILoginRequestA1Golden` **翻轉**：幻影形 pin
    （len32＋28NUL 前綴）→ `PwdDigest==""`；三個 golden a100 實例（7aee×1/e506×2）全綠

## 驗證

- RED 先行：③ 兩測試＋golden 翻轉先落盤跑紅；①② server 測試落盤跑紅（實收幀證據），
  再分別最小修復轉綠。
- `go test -count=1 -run TestP2BI ./internal/server/ ./internal/protocol/`：全綠。
- `go vet ./internal/protocol/ ./internal/server/`：clean；`gofmt -l`（五個觸碰檔）：乾淨。
- 全量 `go test -count=1 ./...`（src module）vs 基線 `/tmp/p2bi_baseline_go.log`：
  無新紅——唯一 FAIL 仍為基線 `TestCheckBoatsLoopBodyGolden`（GoldencheckBoats_test.go:346
  empty_npcs insertion-sort branch，與本任務無關）。
- 新增/翻轉測試清單：
  - 新 `internal/protocol/login_digest_guard_test.go`（3 測試）
  - 新 `internal/server/p2bi_inbound_fix_test.go`（2 測試，UDP loopback 實收幀）
  - 翻 `internal/protocol/login_p2bi_golden_test.go`（TestP2BILoginRequestA1Golden
    PwdDigest 斷言；TestP2BIPing0104Golden 僅註解/錯誤訊息更新，pins 不變）

## 觸碰檔（fix/p2b-inbound）

| 檔 | 動作 |
|---|---|
| `src/internal/protocol/login.go` | 修 ③：連續 NUL≥4 守衛取代 all-32-NUL 特例（:148 區段） |
| `src/internal/server/server_login.go` | 修 ①：onLoginPacketLocked 入口 SentLoginStatus2 閘（:50）；修 ②：onBaseAppPacketLocked 6B [04 01] early-return（:265） |
| `src/internal/protocol/login_digest_guard_test.go` | 新（3 測試） |
| `src/internal/server/p2bi_inbound_fix_test.go` | 新（2 測試） |
| `src/internal/protocol/login_p2bi_golden_test.go` | 翻斷言＋註解（③ 影響 pins；② 僅註解） |
| `docs/fix-log-20261224-p2b-inbound-fix.md` | 本檔 |

## 收尾：時間解剖＋壓縮方案＋知識條目

- 時間解剖（實際 ~35min vs 壓縮 ETA 1h）：環境探查＋源碼定位（含 readLoop/rawSend/測試基建
  摸底）~8min；③ RED→GREEN ~5min；①② RED→GREEN ~7min；全量基線＋修後兩輪 go test（每次
  數分鐘，佔牆鐘最多）~12min；文檔＋commit＋MCP ~3min。無超時重試、無方向返工。
- 壓縮方案：golden 幀「再手抄」壓成「測試內 12 行合成 builder（163B 鏡射形逐欄位構建）」，
  server 包無需複製 testdata；①② 驗證壓成 UDP loopback 實收幀斷言（不引 socket mock 框架）；
  基線/修後全量套件並行背景跑（先發 baseline 再寫測試，零等待串接）。
- 知識條目：MCP `project-knowledge-create`（FINDING，candidate/unverified，source=cursor 子代理，
  idempotency `p2bi-inbound-fix-knowledge-20261224`）；證據 `evidence-register`
  （idempotency `p2bi-inbound-fix-evidence-20261224`）。主線重跑（實機 keeper 場景＋真帳號登入）
  後可升級 verified。
