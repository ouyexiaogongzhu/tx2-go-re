# fix-log 2026-12-25 進世界 bc01 seq/ack ＋ 31B `02 00` 位置幀誤拆

- 分支：`fix/bc01-seq-ack`（worktree `/home/vincent/rea-work/tx2-go-re-wt-bc01`，
  base `integration/w3-20261224` @ a57702f；commit 見 git log，**不 push**）
- 症狀：真機客戶端（sid=45535）登入 OK（token 1 次、echo=3），選角進世界後
  0.45s 崩 `C0000005@0x460CB3`（framelog `run/framelog-c0ack.log`）
- CF record：`pk-b3c52c9e-85d9-431f-8902-170dfed3b60f`（FINDING）
- 信封欄位字典：`docs/frame-wire-map.md`／`docs/frame-wire-map.json`
  （索引表；**真相在源碼**：`server/framelog.go` frameNames/clientOpNames/isAck9c01 ＋
  `server_login.go` onB8Channel 的 seq/ack 判定，分歧以源碼為準；
  `framewiremap_sync_test.go` 機器鎖定漂移）

## 根因

### §A bc01 信封 seq 讀錯位置

- client 進世界後送 15B `bc 01 f0 d4 62 d5 56 00 00 00 00 00 00 00 01`（inner[0:4]
  LE=86）與 23B `…59 00…00 03`（seq=89），各重送 13/11 次（中位 64ms）直到死亡。
- `onB8Channel`（server_login.go）對 b8/bc 一律 `seq = LE(inner[len-4:])` → 回
  echo=0x01000000/0x03000000，client 不認。
- 而 b801 的 seq 尾在 82..97 缺 86/89 —— bc01 的 seq 在 inner[0:4]，與 b801 尾 seq
  **同一計數列**（b801 31B 位置幀 seq 82..85 之後接 bc01 86/89）。
- bc01 幀被當 IE 拆 → 日誌 `unknown IE 0x56 len=0`／`0x59`。

### §B 31B `02 00` 位置幀誤拆 → 誤發 14B 幽靈幀

- 4 顆 31B b801（inner 開頭 `02 00`，後為 float 座標＋尾 seq 82..85）被
  `SplitIEsWith`（ieStart=2）把 float 位元組拆成 ghost IE 0xC0（長度溢位）→
  `dispatchIE` case 0xc0 → `onSaveShortcut`（server_sync.go）→ 誤發 14B
  `b8 01 00000000 05 00 01 00 00 00 00 00`（key=0）。
- golden-1222 frames.json（72054 幀）：down b801 = 0、up/down bc01 = 0 ——
  **伺服器從不發 b801**，14B 幀全是誤發。

## 修法（file:line 為本分支 commit 後行號，見 git show）

1. **bc01（§A）** `src/internal/server/server_login.go` `onB8Channel`：
   - `body[0]==0xbc` 分支：seq = LE(inner[0:4])（len≥4），以同族 15B
     `b8AckFrame`（走 `chanSeqSend`，ackId=B801ChanCtr pre-inc **不變**）回 ack；
     **不拆 IE、不 dispatch**，slog 記一顆 `bc01Envelope`；`sess.LastAckedClientSeq`
     同步更新。
   - bc01 的 `07 00 04` manifest burst 舊特殊路徑保留：record walk 抽成共用
     `manifestBurstWalk`（b8 行為逐字不變），echo seq 用頭讀值。
   - b801 路徑（seq 尾讀、ack、0xC0/C2/C3、manifest）**逐字不變**。
2. **strict split（§B）** 同檔 IE 拆分處：
   - `SplitIEsWith` 回傳 consumed；**僅 `02 00` header（ieStart==2）** bundle 要求
     嚴格：IE 無 Overrun/Truncated 且 consumed==len(ieRegion) 才 dispatch；
     否則 ack-only（`opaque-b801-bundle` log 一顆），不進 onSaveShortcut。
   - 無 header bundle 保留舊寬鬆拆分——enableEntities 線形是 `[08][d3×8]`
     （fixed 8B body、**無 len 位元組**，old-dial `tx2_handle_b8.py`；
     `fix9c01_bookkeeping_golden_test` 釘住），blanket 嚴格會殺它（實測第一次
     實作即紅，已縮限）。
3. `src/internal/server/framelog.go`：`clientOpNames`／`isAck9c01` 註解加
   frame-wire-map 索引引用（僅註解，判定邏輯零改動）。

## 測試

- 新增 `src/internal/server/bc01_seq_ack_golden_test.go`（表驅動，真 hex）：
  - bc01 15B seq=86／23B seq=89 → echo==86/89、ack 15B、尾=01、恰 1 幀、無 14B 幽靈；
  - 31B 位置幀（ghost IE 0xC0 重現）→ 只出 ack、不出 14B；
  - 10B poll（b801 舊路徑）→ ack echo=0＋0006 provision，行為不變。
- 新增 `src/internal/server/framewiremap_sync_test.go`：讀
  `docs/frame-wire-map.json`，斷言 op_names ≡ `clientOpNames`／`frameNames`、
  ack_rule ≡ `isAck9c01` 探針（15B+trailer01 才是 ack）、bc01/b801 seq_offset 字串。
- 定向：`go test ./internal/server/ -run "C0Token|Frame|Fix9c01|D20|C2C3|D18|Parity|Bc01" -count=1`
  → **ok 9.570s**（含 D20/C2C3/D18/Parity/0x82 attack uplink 全綠）。
- 全套：`go test ./...` → 唯一紅 `TestCheckBoatsLoopBodyGolden`（已知基線紅，與本修無關）。
- `go build ./... && go vet ./internal/server/` → 0 錯誤。

## 實跑驗證（隔離 cluster，不動 live）

- 模式：worktree-local bin ＋ `conf-s1/cluster-s1-bc01.ini`（TW2_ROOT=wt/run/s1-root、
  login 32600／registry 32610／db 32620；`run/s1-root/data/ports.xml` 改用隔離埠表）。
  live cluster（32200 族）全程未動。
- `botv43 -host 127.0.0.1 -port 32600 -account botv43 -replay capture/golden/d18-c0-login-v.json -hold 2s`
  （420 c2s 幀）：
  - fixed：`opaque-b801-bundle: len=31 consumed=21/21 ies=1 (ack-only, no dispatch)`；
    framelog `b8010000000005` 出現次數 = **0**；
    `frameSummary rx=420 tx=1166 dup=229 unacked=0`（ack 帳本健康，無 wedge）。
  - **A/B 對照**（base a57702f 二進位、同 root 同重放）：`onSaveShortcut` 觸發 152 次，
    wire-gate 觀察到 14B `b801000000000500010000000000`（`擋=false`）——live 事故的
    誤發在 base 重現、fixed 消失。
  - c3 selectChar → `loginReply status=6 放行进世界` → createEntity 流（896 幀）正常；
    manifest `entityReportBurst records=3/10` 正常。
- **未解風險**：botv43 的 golden validator 報 `missing [charlist charcount]` ——
  base a57702f **同樣失敗、observed 序列一致**（對照實驗），屬既有環境/驗證器問題
  （重放 token 重認證 KEY_ERROR＋validator 期待 charlist 階段），與本修無關；
  根因待查（另案）。
- 真機（tw2.exe）驗證未跑（本票無真機環境）；bc01 頭 seq 規則僅 live sid=45535
  capture 單一來源（golden-1222 雙向 0 顆）。

## 回滾

- `git -C /home/vincent/rea-work/tx2-go-re-wt-bc01 checkout integration/w3-20261224 -- src/internal/server/server_login.go src/internal/server/framelog.go`
  並刪除新增測試／docs 三檔；或整個 worktree `git worktree remove`。
- 未重建正式 bin／未重啟 cluster／未動 8090／未動正式 DB。

## protocol.json（機讀登記處）（2026-12-25 後續，branch `chore/protocol-json`）

- repo 根新增 `protocol.json`＝**單一機讀協議登記處**：`docs/frame-wire-map.json`
  全部 6 條 envelopes 1:1 遷入並升級——每條加 `status`（`verified`＝golden+live
  雙邊對上；`inferred`＝單一來源）與 `evidence` 陣列（file:line／sid／golden t／
  pk-id），頂層加 `meta`（`schema_version`=1、真相在源碼之 note、generated/updated）。
- status 分佈：`verified`＝b801、9c01-ack、9c01-op、9801（golden
  `capture/golden-session-1222/analysis/frames.json` ＋ live `run/framelog-c0ack.log`
  sid=45535 雙邊都有）；`inferred`＝bc01（頭 seq 規則僅 live sid=45535 單一來源，
  golden 雙向 0）、b801-ghost-14B（僅 live 缺陷實測＋golden 恆 0 的禁形釘）。
- 兩份避免：`docs/frame-wire-map.json` 刪除（內容已遷入）；`framewiremap_sync_test.go`
  改讀 `../../protocol.json`，原 op_names／ack_rule 斷言不變，另加
  `TestProtocolJSONRegistryFields`（schema_version 必填、每條必須有
  status ∈ {verified, inferred} 與非空 evidence、bc01 釘在 inferred）。
- `docs/frame-wire-map.md` 保留為人讀一頁表，頂部註明機讀登記處是 repo 根
  `protocol.json`。
- 驗證：`go test ./internal/server/ -run "FrameWireMap|Bc01" -count=1` PASS
  （worktree `/home/vincent/rea-work/tx2-go-re-wt-proto`；不 push、不重建、不重啟）。
