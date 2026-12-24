# P2b-inbound 入站對齊：四維護幀 a100/0401/0001/0100 — 2026-12-24

- 分支：`fix/p2b-inbound`（worktree `/tmp/wt-p2bi`，全程未動共享主 worktree）
- 續接：P2a 歸因（`docs/audit/maintenance-frame-attribution-20261224.md`，pk-ff4b1eaa）已證明四幀全 c2s、
  「Go 缺發」假說證偽（pk-73f0742b v2）；本任務查**入站處理對齊**。CF gate: p2b-inbound count=0 opposing=false（無前例，屬新問題）
- 硬約束遵循：golden hex 由腳本生成 testdata（**零手抄**）；只出報告＋測試 fixture，未改任何伺服碼。

```
TW2-RE-SWEEP: findings=6/6 via=contextforge kinds=behavior,format,frame,struct,deadend,patch
OLD-DIAL-REF: 老 dial 未註冊於 platform MCP code-search-text（P2a 已記 REPOSITORY_NOT_FOUND）；本任務位形以 ORIG corpus 反編譯＋golden 捕包為準（只取位形/欄位序，不搬控制流）
```

## 0. 結論先講（三句）

1. **0001/0100 完全對齊、0401/a100 解析對齊但各有一行為偏離**：四 op 在 Go 皆有入站 handler（file:line 見表 A），無缺 handler。
2. **偏離一（a100 keeper 回應頻率）**：ORIG golden 46 次 keeper a100 只回 1 次 a4ff（46→1）；Go 對每次 keeper 重送都回 a4ff
   （`server_login.go:146` → `sendLoginStatus` :1474-1502 無閘）——多發 43 幀/10 分鐘量級。ORIG 的上游閘位置 corpus 未反編譯
  （`onLoginPacket` 的 caller 缺），僅 golden 統計可證行為。
3. **偏離二（0401 假 ack＋a100 幽靈 digest，皆語義污染級）**：6B 0401 被 `mercury.StripTail` 以 data[0]=0x04 咬出假 ack 尾
   （Acks=[1]），`server_login.go:277` 把 LastAckedClientSeq 推到 1；golden a100 尾段被 task9 digest 啟發式讀出
   「28 NUL+4 字元」幽靈 digest（ORIG 反編譯根本不解析尾段），已知帳號會餵進 `Store.Login`（`server_login.go:80`）。

## 1. 前人遺留盤點（20 分鐘中止現場）

- worktree `/tmp/wt-p2bi`：**git status 乾淨、零 commit**（`fix/p2b-inbound` 與 `fix/p2b-server-frame` 都停在 b2f68ab）。
- 前人「壞內嵌 hex 測試檔」`src/internal/protocol/login_p2bi_golden_test.go` **實際不存在**（未落盤即被中止）→ 無檔可修，
  本任務直接以規範做法重寫同名檔：**腳本生成 testdata＋測試讀檔**，源碼零 hex 手抄。
- /tmp 遺產已回收：`p2b_analyze{,2,3}.py`、`p2b_diff{,2}.py`（9c01 seq 歸因，屬 wt-p2b/fix/p2b-server-frame 範疇，未混入本任務）、
  `p2b_gotest_full.log`（基線紅僅 TestCheckBoatsLoopBodyGolden，與本任務基線一致）。

## 2. 方法與 fixture 管線

- `tools/frame_audit/gen_p2bi_golden.py`：從兩個獨立捕包源抽取四 op 的 c2s 幀（同源內去重、跨源各留實例），
  生成 `src/internal/protocol/testdata/p2bi_golden_frames.json`（**9 實例：a100×3、0401×2、0001×2、0100×2**，hex 原文未動）。
- `src/internal/protocol/login_p2bi_golden_test.go`（5 個 TestP2BI*）讀 testdata 逐欄位釘 Go 解析語義；斷言以實跑結果 pin
  （兩處初判被實測推翻後修正：0401 假 ack=[1] 非 [0x104]；a100 尾段非全零 → 幽靈 digest pin 為 28NUL+4字元形）。

## 3. 表 A：逐 op 對照（ORIG 構形｜golden｜Go handler｜判定｜建議）

| op(label) | op 值 | 通道/形 | ORIG 構形/處理（corpus file:line/addr） | golden 實例摘要（雙源） | Go 入站 handler（file:line） | 對齊判定 | 建議 |
|---|---|---|---|---|---|---|---|
| a100 | 0x00a1 | login/163B keeper ~1Hz | 鏡射構形 `miniclient--buildLoginRequest.c`（0x875640）：u16 0xa1、u16 0x0093、u32 ts、+0x0a=0x22、GBK 帳號→+0x0b；ORIG 處理 `server--__*Server.onLoginPacketLocked.c`（:403 無條件 BuildLoginReply；early return 僅 :147/:177/:348＝解析失敗/無帳號/alwaysaway-ban）；**caller（上游 keeper 閘）未反編譯** | 163B `a100 0093 <ts> 0000 22 "v"+00*33 <ASCII token 14B @75> 00*51 <18B blob @140> <u8 計數 @157>`；46 幀→僅 1 a4ff | 分類 `server_core.go:282`（shape→login）；路由 `server_core.go:370-371`；`onLoginPacket server_login.go:27-48`；`onLoginPacketLocked :50-146`；回應 `:146`→`sendLoginStatus :1474-1502` | 解析對齊 ✓（`ParseLoginRequest login.go:99-172` 逐欄吻合：Flags/Declared=0x0093/RequestID u32le@4/帳號寬 0x22/GBK "v"/sfB11 全零守衛）＋回應頻率偏離 ✗（Go 每次重送都回 a4ff，ORIG 46→1） | 建議（不改碼）：`onLoginPacketLocked` 加已回閘（如 sess.SentLoginStatus2）後靜默吸收 keeper a1，僅更新 LastSeen/Account/RequestID |
| a100-尾段 | — | — | `protocol--ParseLoginRequest.c` **停在帳號 hex，不解析尾段**（Go 註解自認 task9 啟發式越界） | 尾段非全零：@75 ASCII token「7AEE64C718ED8B」（逐幀變）、@140 18B 二元塊、@157 u8 計數（重送遞增） | digest 啟發式 `login.go:141-164` 咬出幽靈 digest＝28 NUL+4 字元（"7aee"/"e506"）→ 已知帳號餵 `Store.Login server_login.go:80-90`＋`EnsureAccountCredential :129` | 語義偏 ✗（ORIG 不讀，Go 讀出假憑證） | 建議：digest 採納前加「連續 NUL≥4 即非 digest」守衛，或先取 ORIG 位級證據；fixture 已 pin 現狀（TestP2BILoginRequestA1Golden） |
| 0401 | 0x0104 | login+base/6B ping | corpus 無任何 0x104 常數（單向幀，無鏡射需求）；golden 無對應 s2c 回幀 | 6B `0401 00000001`（payload u32le=0x01000000），雙源同形 | login 側 `server_core.go:370` 只收 a1 → 靜默 ✓；base 側 `onBaseAppPacketLocked server_login.go:212-288` fallback→`ParseBaseAppPacket parse.go:360/373-435` | 無回幀對齊 ✓（HasSeq=false→:286 ack 幀不發）；語義偏 ✗：`mercury.StripTail mercury/stubs.go:76-125` 以 data[0]=0x04 為 flags → 咬假 ack（Acks=[u32le(data[1:5])]=[1]）→ `server_login.go:277` 把 LastAckedClientSeq 推到 1（維護 ping 污染可靠通道簿記；ORIG 0x7e19a0 同位形行為 corpus 未覆蓋） | 建議：`onBaseAppPacketLocked` 對 6B 維護形 `[04 01 00 00 00 01]` early-return（零狀態副作用）；fixture 已 pin 現狀（TestP2BIPing0104Golden） |
| 0001 | 0x0100 | base/6B startBusiness pkt1 | 鏡射構形 `miniclient--Session.startBusiness.c`（0x876b40）：u16 0x100＋channelKey u32le；ORIG `onBaseApp` 0x876780 對 [00 01] body[1]==1→return（無回應） | 6B `0001 84b106b1`（key=0xb106b184）／1222 源 `0001 ba853d8a`（key=0x8a3d85ba）；無直接回幀（後續 9801 為 ticker/seq 回應，屬 P2a 9801 案） | `server_login.go:225-237`（ChannelKey 採納 :226-229 後 return） | 對齊 ✓ | 無 |
| 0100 | 0x0001 | base/20B baseAppLogin | miniclient sendBaseAppLogin canon：[01 00][00 08][rid u32le][u32 0x51010000][u32 0x51e5][u32 0x10000]；ORIG 回 00ff claim＋9801 | 20B `0100 0008 865d0000 …0151e551… 00010000`（rid=0x5d86）／1222 源 rid=0x01f8b8；golden 回應 `00ff 00000009 865d0000 84b106b1 a5`（echo rid＋新 key）＋9801×2 | `server_login.go:240-242`→`onBaseAppLogin :153-210`（ChannelKey 公式 :180、`BuildBaseAppLoginReply :181`、`chan98Frame :185`） | 對齊 ✓（canon 逐欄吻合，雙源 rid 皆進 handler）；**修正 P2a 文檔切片誤讀**：「0151e551 恆定欄」實為 [8:12]=0x51010000＋[12:16]=0x51e5 兩 u32 常數；「865d 隨 session 變」＝requestID | 無（9801 數量/時序偏差歸 P2a 9801 對齊案，pk-ff4b1eaa 已列 FAIL） |

（ChannelKey 派生公式 `(oldSkey*0x01010101)^0x52e55202` 以 LoginSessionKey 帶入驗算≠golden key 0xb106b184——oldSkey 來源未歸因，本表不引用該公式作證據，留待另案。）

## 4. 表 B：不補／不擴權項

| 項 | 不補原因 |
|---|---|
| a100/0001/0100 補「發」 | P2a 已證全 c2s，Go 不發＝正確（pk-ff4b1eaa） |
| 四 op 新 handler | 全部已有（表 A file:line），無缺口 |
| 伺服碼修改 | 任務邊界：只出報告＋fixture；三項偏離皆非 panic/死鎖級硬缺陷 |
| 9801 回應數量/時序對齊 | 屬 s2c 對齊案（byte_diff_report_2 已 FAIL 列管），本任務只管 c2s 入站 |
| a100 尾段 @75 token／@140 18B blob／@157 計數的語義 | corpus 無對應讀數（ParseLoginRequest.c 停在帳號 hex）；歸 corpus 缺口（pk-a49ecaf6 已列框架） |

## 5. 測試與驗證

- `go vet ./internal/protocol/` clean、`gofmt -l` 乾淨（新增檔）。
- `go test -run TestP2BI -v ./internal/protocol/`：**5/5 PASS**（OpCoverage/LoginRequestA1/Ping0104/StartBusiness/BaseAppLogin）。
- 全量 `go test -count=1 ./...`（src module）：**無新紅**——唯一 FAIL 仍為基線 `TestCheckBoatsLoopBodyGolden`（tx2/internal/server）；
  `tx2/internal/protocol ok 1.028s`。

## 6. 證據清單（file:line／實跑）

- fixture：`src/internal/protocol/testdata/p2bi_golden_frames.json`（9 實例，腳本生成）；生成器 `tools/frame_audit/gen_p2bi_golden.py`
- 測試：`src/internal/protocol/login_p2bi_golden_test.go`（TestP2BIOpCoverage/TestP2BILoginRequestA1Golden/TestP2BIPing0104Golden/TestP2BIStartBusinessGolden/TestP2BIBaseAppLoginGolden）
- Go 源碼：`server_core.go:282,370-374`；`server_login.go:27-48,50-146,146,80,129,153-210,180-185,225-237,240-242,272-288,1474-1502`；`protocol/login.go:99-172,141-164`；`protocol/parse.go:360,373-435`；`mercury/stubs.go:76-125`
- ORIG corpus：`miniclient--buildLoginRequest.c`（0x875640）、`miniclient--Session.startBusiness.c`（0x876b40）、`server--__*Server.onLoginPacketLocked.c`（:147/:177/:348/:403）、`server--__*Server.onLoginPacket.c`（0xa2cd20）、`server--__*Server.onBaseAppPacketLocked.c`（:183 ParseBaseAppPacketWith）
- golden：`capture/golden/session-v-20261218T002816.json`（idx0/2/3/8 往返鏈：a1→a4ff、0401→靜默、0100→00ff+9801×2、0001→9801 ticker）；`capture/golden-session-1222/analysis/frames.json`（四 op 全 dir=up）
- 基線紅佐證：`/tmp/p2b_gotest_full.log`（前人 19:21 全量，唯一紅同為 TestCheckBoatsLoopBodyGolden）

## 7. 收尾：時間解剖＋壓縮方案＋知識條目

- 時間解剖（續接後實際 ~15min vs 壓縮 ETA 1h）：遺留盤點＋源碼定位 ~5min；golden 三源對照＋ORIG 反編譯引註 ~4min；
  fixture 生成器＋測試（含 2 次 pinned 斷言實測修正：0401 假 ack=[1]、a100 幽靈 digest 形）~5min；全量 go test＋報告＋commit＋MCP ~3min。無超時重試。
- 壓縮方案：golden 資料「手抄進源碼」壓成「腳本生成 testdata＋讀檔測試」（硬約束即壓縮）；四 op×三源（ORIG corpus／golden JSON／Go 源碼）
  由逐 op 多會話壓成單代理一次跑完；引用行號先 `grep -n` pin 死再入文，回報層免再驗。
- 前人 20min 損耗點：把 326 字元 hex 手抄進 Go 測試檔（迴圈根因）——已由 fixture 管線根除。
- 知識條目：MCP `project-knowledge-create`（FINDING，candidate/unverified，source=cursor 子代理，idempotency `p2bi-knowledge-20261224`）；
  證據 `evidence-register`（idempotency `p2bi-evidence-20261224`）。主線重跑四 op 對照與兩項偏離後可升級 verified。
