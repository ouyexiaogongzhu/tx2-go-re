# fix-log 2026-12-26 b8 上行運動族 opaque（39B 03 01/03 02／05 02／bd 00 10 誤拆 IE）

- 分支：`fix/b8opaque`（worktree `/home/vincent/rea-work/tx2-go-re-wt-opaque`，
  base `5613df8`；commit 見 git log，**不 push、不重建、不重啟**）
- 症狀：真機 sid=45890（183:45890，走 5613df8）進世界正常（出生 1582,1,-302，
  走了 40 秒：31B `02 00` 位置幀 X 1582→1549）。一旦客戶端轉送 39B `03 01`／
  復合 `bd 00 10` 幀，onB8Channel 的 legacy lenient split 把內部 byte 當 IE
  序列拆（cluster log 逐行可見 `unknown IE 0xfe len=140` 等），實證：
  - `run/cluster-manual-c0ack.log` 02:10:41.383309 `onAccountLogin: account
    entity sent for "v"`（與 39B n=1088 同 ms）
  - 02:10:41.450132 `selectCharacter: blank name from "v" dropped`（n=1089）
  - 02:10:43.071000 `sendLoginFail "192.168.100.183:45890": select: no char`
  - 02:10:46.44 session dropped → 02:10:46.51 重連（同 tag、同 key
    `50893e89`）→ 之後 client 只重複送同一顆 39B `05 02 …`：sid=45890 窗口
    3,173 顆；framelog 全檔 ≥02:10:46 計 **11,164 顆**（首顆 02:10:46.632），
    位置凍在 1445.56,-1.78,-274.2 → 「角色不見、全綠、不能操作」。
  - 另證：bd 幀之後 synth 誤發 18B `b8 01 key=00000000 0b 00 05 00 03 …`
    push（framelog sid=45890 n=1598 **dup=12**）＝ghost IE dispatch 殘留。
- CF gate: tx2-b8opaque-movement count=0 opposing=false（無前例，屬新問題）；
  支持 `pk-d12c939f-1655-4ece-a484-b4f8c404973c`
- golden 對照（`capture/golden-session-1222/analysis/frames.json`）：上行 b801
  39B `03 02`×13356、`03 01`×11516、31B `02 00`×2620（39B 合計 24,872 已核）；
  14,464 個 echo 全部命中、**零拆 IE 跡象** → ORIG 對整個運動族只 ack。
  `05 02` 前綴 golden 0 顆（卡死時的自造體）。

## 根因

- `onB8Channel` 只對 `02 00` 開頭開 strict（STRICT-SPLIT FIX 2026-12-25）；
  `03 01`/`03 02`/`05 02`/`bd 00 10` 前綴 ieStart=0 → strict 必 false →
  落入 legacy lenient 迴圈逐 IE `dispatchIE`：inner[0]=0x03→len 1，往下
  0xc3→onSelectCharacter、0x01→onAccountLogin、0x10→onSetSignal、
  0xbd→onC2SSubSlot（亂子 op）。
- sid=45890 上行長度直方（framelog-c0ack.log 收向）：39×8975、31×668、
  44×37、48×26、77×14、69×8、58×8 —— 44/48/52/55/58/69/77/116B bd 複合族
  同一病灶（44B 成員實為 bc01 包裹 `03 01`，bc01 分支本就 ack-only）。

## 修法（file:line 見 git show）

1. `server_login.go` 新增 `isOpaqueMovementBundle(ieRegion []byte) bool`：
   head `02 00`/`03 01`/`03 02`/`05 02`（≥2B）或 `bd 00 10`（≥3B）→ true。
2. `onB8Channel` 在 `SplitIEsWith`／strict 判定**之前**：命中 → 與 31B
   `02 00` 非 strict 同一條 opaque 路徑——更新 `LastAckedClientSeq` +
   15B `b8AckFrame` ack + `opaque-b801-movement` log（每 sid 首見才印，
   沿用 `bc01LogSeen` map、`mv:` key 前綴）→ return；**不拆 IE、不
   dispatch**。C0/C2/C3、`07 00 04` manifest、bc01、10B poll、headerless
   enableEntities 分支全部不動；原 strict 區塊對 `02 00` 自此不可達
   （留作證據鏈，已註明）。

## 測試

- 新 `b8_opaque_movement_test.go`（表驅動，全真 hex）：
  - `TestB8OpaqueMovementAckOnly`：7 幀真實捕獲（golden 39B `03 01`/`03 02`、
    live sid=45890 n=743 39B `03 01`、sid=51897 n=9 39B `05 02`、sid=57190
    n=356/n=390 bd 50B/69B、sid=45890 n=810 bd 77B）→ 每幀**恰 1 顆 15B
    9c01 ack**（key／ctr pre-inc／echo=尾 seq／trailer 01 全對）+
    `SentCharList=false`，無任何 dispatch 幀上線。
  - `TestIsOpaqueMovementBundle`：家族邊界表（C0 token／`07 00 04`
    manifest／08 enableEntities／C2 select／raw bd 非 `10` → 不 opaque）。
- 舊測試：`go test ./internal/server/ -run "Bc01|FrameWireMap|ProtocolJSON|
  C0Token|C2C3|D20|Parity|D18|B8|Opaque" -count=1` → `ok tx2/internal/server
  8.042s`，0 FAIL。
- `go build ./...` OK。

## 回滾

`git -C /home/vincent/rea-work/tx2-go-re-wt-opaque revert <commit>`；或整個
worktree：`git -C /home/vincent/rea-work/tx2-go-re worktree remove
../tx2-go-re-wt-opaque && git -C /home/vincent/rea-work/tx2-go-re branch -D
fix/b8opaque`。
