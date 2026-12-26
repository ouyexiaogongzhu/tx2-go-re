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


## 二波（fix/b8mv02, 2026-12-26）：31B 位置族 head-byte 判別＋key=0 保險欄

### 症状

- live sid=36145（d5bea7d）08:03:45 一移動：31B 位置幀 inner[1] 由 0x00 變 0x11
  （X=1557.25 → f32 BE `44 c2 a8 11`），`02 00` 字面比對落空 → 落入 legacy
  SplitIEs/lenient 拆 IE → 08:03:48.674 `onDiscardEquipment:
  tag="192.168.100.183:36145" len=0`（cluster-manual-c0ack.log:811429）→ 同一 ms
  噴 key=0 幽靈幀 14B `b8 01 00000000 05 00 01 …`（framelog-c0ack.log sid=36145
  n=1449 08:03:48.675）→ 2s 後客戶端定格（rx n=730, 08:03:50.316）→ 用戶報
  C0000005 @ 0x460CB3。

### 邏輯（兩處最小 diff）

1. `isOpaqueMovementBundle`（server_login.go）：head pair 比對
   `02 00/03 01/03 02/05 02` 改為 **head byte `inner[0]∈{0x02,0x03,0x05}`**。
   `len<2` guard 與 `bd 00 10` 條不動。31B 族是
   `[02][X f32][Y f32][Z f32][8B][seq4]`，inner[1] 是浮點數前綴會隨位置變——
   golden-1222 31B inner[:2] 實測 `02 39`×1050、`02 00`×526、`02 2c`×520、
   `02 2b`×138、`02 7d`×90、`02 56`×14＋長尾：只有 20% 是 `02 00`，80% 早已
   落入 dispatch。
2. `rawSend`（server_core.go）入口加 `dropKeyZeroEnvelope` 保險欄：
   `[b8|9c|bc] 01` 信封且 pkt[2:6] 全 0 → 丟棄＋log `key0-drop`。
   **閘門只在 `sess.ChannelKey != 0` 時武裝**——事故 session 有 key
   （5bec55ec）而幽靈幀帶 key0；無 key session（pre-b801、direct-dispatch
   測試）合法發 key0 clientInterface 幀，`audit_c3r2_signal_test.go` 釘住
   rawSend 的 drops-but-counts 契約（首版無此條件弄紅 C3R2/D20A6/Parity3
   FriendTP 共 5 測，加條件後全綠）。

### 證據

- framelog-c0ack.log sid=36145：n=702 08:03:48.666 收包
  `b801ec55ec5b0211a8c244185462bf76df90c3c7000015ffde9400b8020000`
  （head `02 11`）→ n=1449 08:03:48.675 幽靈 14B `op=0x05 key=00000000`。
- 同形前例：sid=57190 n=1449 幽靈 18B `op=0x0b key=00000000`
  `b801000000000b0005000300000000000000`。
- frames.json（golden-1222）複核：31B uplink 2620 幀 inner[:2] 分佈見上；
  下行 40,967 幀中 `[b8|9c|bc] 01`＋key=00000000 為 **0 顆**。

### 測試

- `b8_opaque_movement_test.go`：+4 幀真 31B（golden `0239`/`022c`/`0200`、
  live sid=36145 `0211`）入 `TestB8OpaqueMovementAckOnly` → 每幀恰 1 顆
  15B 9c01 ack、零 dispatch、零 key0；`TestIsOpaqueMovementBundle` 加
  `0239/022c/0211/03xx/05xx` 邊界（既有 `{"short","02",false}` 由保留的
  len<2 guard 滿足，零改動）；新 `TestDropKeyZeroEnvelope` 真值表
  （14B 05／18B 0b／15B key0 ack → true；31B 正常幀／真 9c01 ack／
  len<6／非 01 子 op → false）；新 `TestRawSendKeyZeroGate`
  （keyed session 幽靈幀入口即丟 AvatarUpdates 不動、正常幀過閘、
  keyless session 照計數）。
- `go test ./internal/server/ -count=1`：唯一紅＝既有
  `TestCheckBoatsLoopBodyGolden`；`go build ./...` OK；
  gofmt（go1.25.11）：server_core.go／b8_opaque_movement_test.go clean，
  server_login.go 的既有 skew 不在本次 hunk。

### 回滾

整個 worktree 未合併未 push：`git -C /home/vincent/rea-work/tx2-go-re
worktree remove ../tx2-go-re-wt-mv02 && git -C /home/vincent/rea-work/tx2-go-re
branch -D fix/b8mv02` 即完全回滾；或保留 worktree 用
`git -C /home/vincent/rea-work/tx2-go-re-wt-mv02 revert <本 commit>`。
