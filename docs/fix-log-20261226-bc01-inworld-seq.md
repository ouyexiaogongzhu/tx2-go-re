# fix-log 2026-12-26 bc01 in-world echo（40/44/48B）seq 位置

- 分支：`fix/bc01seq`（worktree `/home/vincent/rea-work/tx2-go-re-wt-bc01seq`，
  base `b815794`；commit 見 git log，**不 push、不重建、不重啟**）
- 症狀：真機 sid=37539 進世界後 client 重送 bc01 in-world echo 共 **7038 顆**
  （40B×255／44B×6619／48B×164；`run/framelog-c0ack.log`）——ack echo 不被認。
- CF gate: tx2-bc01-inworld-seq count=0 opposing=false（無前例，屬新問題）
- 知識：`pk-b3c52c9e-85d9-431f-8902-170dfed3b60f`（bc01 與 b801 尾 seq 為同一
  共用可靠計數器）

## 根因

- 2026-12-25 修（`fix-log-20261225-worldentry-bc01.md` §A）把 bc01 一律讀頭
  seq `inner[0:4]`——對 15B/23B 控制幀正確（seq=86/89），但 in-world echo
  （40B/44B/48B）的 seq 在**幀中段**：頭 4B 讀到 `0200…`／`0302…` 前綴（垃圾），
  client 永不認 → 7038 次重送。
- framelog sid=37539 逐幀解碼（真 hex 已入測試）：seq 是共用計數器，b801 尾
  seq 與 bc01 內嵌 seq **連續**：
  - b801 280, 281 → **40B seq=282** → b801 283
  - **48B 373** → b801 374 → **44B 375** → b801 376 → **44B 377**
- offset（inner＝`body[6:]`）：40B inner 34B → `LE(inner[21:25])`
  （`1a010000`=282）；44B inner 38B／48B inner 42B → `LE(inner[29:33])`
  （`77010000`=375／`75010000`=373）。

## 修法（file:line 見 git show）

1. `src/internal/server/server_login.go` `onB8Channel` bc01 分支：seq 依
   inner 長度選位置（34→`[21:25]`、38/42→`[29:33]`、其餘維持 `inner[0:4]`）；
   仍 **ack-only、不拆 IE、不 dispatch**；`LastAckedClientSeq` 同步更新（不變）。
2. `bc01Envelope` slog：每幀一行 → **每 sid 首見才印**（`Server.bc01LogSeen`
   sync.Map；in-world 重送爆量 7038 顆，逐幀刷屏無意義）。
3. 測試 `bc01_seq_ack_golden_test.go`：四條真 hex（sid=37539 原文，wire key
   `b279c97e`）echo=**282/375/377/373** ＋負向 guard（頭讀≠真 seq）——對 HEAD
   舊碼實測恰 4 案例紅、其餘不動（offset 錯必紅）。
4. `protocol.json` bc01 行：layout／ack_shape 對齊、新增 `seq_offset_by_len`
   （34/38/42；default 仍 `seq_offset`＝`inner[0:4]`）、golden_seen／evidence
   補 sid=37539 與四條真 hex；status 維持 `inferred`（golden-1222 無 bc01 樣本）。
   `framewiremap_sync_test.go` 加 `seq_offset_by_len` DeepEqual 鎖。
5. `docs/frame-wire-map.md` bc01 行對齊（人讀一頁表）。

## 不變

- b801 路徑（尾 seq、ack、0xC0/C2/C3、manifest）逐字不變。
- bc01 `07 00 04` manifest 特殊路徑不變（1121B inner=1115 → default 頭讀，
  與 2026-12-25 行為一致；region 布局仍待證）。

## 追補 2026-12-26 第二波：36B echo（inner 30B）同 offset（fix/bc01sc）

### 症狀／邏輯

- 真機 sid=57190（01:17:35–01:18:39，de32355 上）：40B（inner 34）已修好
  （18 顆、dup=0），但出現新一族 **bc01 36B（inner 30）×255、dup=254**——
  switch default 跑 `inner[:4]`，echo=`0xc5795e02`（垃圾）→ client 重送 254 次。
- seq 位置由計數器夾逼確立（sid=57190 上行 b801 tail seq＋bc01 34 的 seq 構成
  單調 89..663、574 unique、只缺 **407**）：36B n=413 正好夾在 b801 seq=406
  （n=412, 01:17:55.788）與 seq=408（n=414, 01:17:55.920）之間；
  `inner[21:25]`=`97 01 00 00`=407 ✓。同 session 40B n=357 `inner[21:25]`=
  `5f 01 00 00`=351，已 ack（dup=0）——證明 inner 30B 與 34B 共用 `[21:25]`。
- CF gate: tx2-bc01-inworld-seq count=0 opposing=false（支持
  `pk-d12c939f-1655-4ece-a484-b4f8c404973c`；證偽：無前例）

### 修法（最小 diff，ponytail）

1. `server_login.go` bc01 switch：`case 34:` → `case 30, 34:`（同
   `inner[21:25]`），其餘不動；仍 ack-only、不拆 IE、不 dispatch。
2. `bc01_seq_ack_golden_test.go`：加 sid=57190 兩條真 hex（wire key
   `ea348d3a`）——36B echo=**407**、40B echo=**351**，併入負向 guard
   （頭讀必紅：36B 頭讀=0xc5795e02、40B 頭讀=0xc5c00002）。
3. `protocol.json` `seq_offset_by_len` 加 `"30"`；layout／golden_seen 對齊；
   `framewiremap_sync_test.go` DeepEqual 鎖同步加 `"30"`。
4. `docs/frame-wire-map.md` bc01 行補 36B。

### 證據（run/framelog-c0ack.log sid=57190）

- 36B n=413 01:17:55.849：`bc 01 ea 34 8d 3a 02 5e 79 c5 44 aa a8 bc be da
  9d 93 c3 f1 00 00 2b ff d8 5f 00 97 01 00 00 00 00 00 00 01`；同刻 ack
  echo=3313065474=`0xc5795e02`（＝`inner[:4]` 頭讀，即 bug 本體），其後
  dup 一路 +1 至 254。
- 40B n=357 01:17:52.288：`bc 01 ea 34 8d 3a 02 00 c0 c5 44 6c 28 b4 be 00
  00 97 c3 00 00 00 2e ff d2 27 00 5f 01 00 00 00 00 00 00 00 00 00 00 02`；
  同刻 ack echo=351（case 34 已正確）。

## 追補 2026-12-26 第三波：尾綴規則取代長度 switch（fix/bc01tr）

### 症狀／邏輯

- 真機 sid=35049（01:34，cd26b5a 上）：36B/40B 已 dup=0，但重送集中在三族
  復合 bc01 幀——**78B×591（dup 586）、74B×137（dup 136）、116B×129
  （dup 128）**；全場 bc01 1400 幀 dup=915/1405。這些長度都不落在
  `case 30,34 / 38,42`，switch default 跑 `inner[:4]` 頭讀 → 垃圾 echo →
  client 重送（dup 幾乎等於族大小）。
- **規則升級：seq 不是固定偏移，而是「緊貼 inner 尾部綴塊之前」**——
  - inner 以 `00 00 00 00 01` 結尾（tr9）→ seq = LE(inner[len-9:len-5])
  - inner 以 `00 00 00 00 00 00 00 00 02` 結尾（tr13）→ seq = LE(inner[len-13:len-9])
  - 其他（例：23B 控制幀尾 0x03）→ 頭讀 LE(inner[0:4])
  兩個尾綴互斥（末 byte 01 vs 02），判別順序無關。舊長度 switch
  （30,34→[21:25]；38,42→[29:33]）只是本規則的特例，直接被取代。
  15B（inner 9，尾綴 tr9 → inner[0:4]=86）、23B（尾 03 → 頭讀=89）與舊
  測試全部相容。
- 全量驗證：sid=35049 bc01 1400 幀（tr9 138、tr13 746）→ seq 0..549
  連續、缺 0、重送皆為純重送；sid=57190 bc01 255 幀 → seq 89..663、缺 0。
  四條真 hex 逐 byte 驗算：78B(293/434)、74B(411)、116B(419) 全對。

### 修法（最小 diff，ponytail）

1. `server_login.go` bc01 分支：長度 switch → 尾綴判別
   （`bytes.HasSuffix`，`import "bytes"`）；保留 default 頭讀與
   `07 00 04` manifest 舊分支；仍 ack-only、不拆 IE、不 dispatch。
2. `bc01_seq_ack_golden_test.go`：加 sid=35049（wire key `82bf0bbc`）
   78B(293/434)／74B(411)／116B(419) 四條真 hex；負向 guard 擴充——
   頭讀 guard 併入新幀，另加 `TestBc01NewFamiliesOldSwitchOffsetsAreNotTheSeq`
   （舊 switch offset [21:25]/[29:33] 在新族必為錯值）；舊測試期望值全保留。
3. `protocol.json` bc01：`seq_offset_by_len` → `seq_rule_expr`（尾綴規則
   文字；`seq_offset` 舊 key 保留）；layout／golden_seen／evidence 對齊；
   `framewiremap_sync_test.go` 同步改鎖 `seq_rule_expr`。
4. `docs/frame-wire-map.md` bc01 行改尾綴規則。

### 證據（run/framelog-c0ack.log sid=35049, wire key 82bf0bbc）

- 78B seq=293：`bc0182bf0bbcbd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e0202a0c544a9a8bcbe4fbc95c3ef00002dffd4ffc525010000000000000000000002`（inner[59:63]=`25 01 00 00`）
- 78B seq=434：`bc0182bf0bbcbd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e027140c544a9a8bcbe95148fc31000002affe18c00b2010000000000000000000002`（inner[59:63]=`b2 01 00 00`）
- 74B seq=411：`bc0182bf0bbcbd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e022e47c544a9a8bcbe803790c32b00002affdf75049b0100000000000001`（尾綴 tr9；inner[59:63]=`9b 01 00 00`）
- 116B seq=419：`bc0182bf0bbcbd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012ebd001000000000830a80024b004b008671012e020271c544a9a8bcbe42ee8fc39900002bffe07d00a3010000000000000000000002`（inner[97:101]=`a3 01 00 00`）
- CF gate: tx2-bc01-inworld-seq count=0 opposing=false（支持
  `pk-d12c939f-1655-4ece-a484-b4f8c404973c`；證偽：無前例）

## 追補 2026-12-26 第四波：52B（N=3）→ 一般化 N 公式（fix/bc01gen）

### 症狀／邏輯

- 真機 sid=51897（01:47–01:50，跑在 0da9992 上）：prev 兩族已 dup=0，但重送集中在
  **bc01 52B（inner 46B，尾 `00 x12 03`）×508、dup=504**——兩條舊尾綴
  （`00 x4 01`／`00 x8 02`）都不中，switch default 跑 `inner[:4]` 頭讀 →
  echo=`0x103`（259，垃圾）→ client 重送。全場 bc01 計數器 0..1661 只缺
  **seq 1405／1407**，正好等於這兩顆 52B unique（其餘 506 顆為純重送）。
- **規則一般化：N = inner[len-1]（1..3）定尾塊＝4N 個 0＋byte N（長度 4N+1）**——
  若 `len(inner) >= 4N+5` 且 `inner[len-4N-1:len-1]` 全 0 →
  seq = LE(`inner[len-4N-5:len-4N-1]`)；否則頭讀 LE(inner[0:4])。
  N=1／N=2 與舊兩條 HasSuffix 位元等價（尾綴互斥的長度 switch 本就是其特例）；
  N=3 是 52B 族新增覆蓋；17B 控制（inner 17、尾 03）走 N=3 落 `inner[0:4]`=89、
  15B（inner 9、N=1）落 `inner[0:4]`=86，皆與舊行為同值。
- 三場全量驗證（seq 零缺口）：sid=51897 0..1661 缺 0；sid=35049 0..549 缺 0；
  sid=57190 89..663 缺 0。

### 修法（最小 diff，ponytail）

1. `server_login.go` bc01 分支：兩條 `bytes.HasSuffix` → 單一 N 公式 if
   （全零比對 helper `bc01TailZeros`＝`bytes.Count`）；default 頭讀保留；
   `07 00 04` manifest 舊分支不動；仍 ack-only、不拆 IE、不 dispatch。
2. `bc01_seq_ack_golden_test.go`：加 sid=51897（wire key `fee650e7`）52B
   echo=**1405／1407** 兩條真 hex（log 原件逐 byte 核對；注意：派工貼文 hex
   offset 15 多一個 00，以 log 原件為準）；舊 14 子測試期望值零改動；
   負向——頭讀 guard 併入 52B（頭讀=259≠真 seq），舊 offset guard 52B 只釘
   `[21:25]`（`[29:33]` 在此族是新規則的正位，不能當負向）。
3. `protocol.json` bc01：`seq_rule_expr` 改寫為 N 公式（`seq_offset` 舊 key 保留）；
   layout／ack_shape／golden_seen／evidence 對齊；status 維持 `inferred`；
   `framewiremap_sync_test.go` 同步改鎖新 expr。
4. `docs/frame-wire-map.md` bc01 行改 N 規則、補 52B。

### 證據（run/framelog-c0ack.log sid=51897, wire key fee650e7／wire bytes fe e6 50 e7）

- 52B seq=1405（n=1411，01:49:04.132，log 行 39715）：`bc01fee650e70301000000000000008883bd44636b99bfc98f8dc3c4de0001ecfee4577d05000000000000000000000000000003`（inner[29:33]=`7d 05 00 00`；舊碼頭讀 `inner[:4]`=`0x103`=259）
- 52B seq=1407（n=1413，01:49:04.257，log 行 39748）：`bc01fee650e7030100000000000000506fbd44ca3297bf31888dc3c4030001ebfee4597f05000000000000000000000000000003`（inner[29:33]=`7f 05 00 00`）
- CF gate: tx2-bc01-inworld-seq count=0 opposing=false（支持
  `pk-d12c939f-1655-4ece-a484-b4f8c404973c`；證偽：無前例）
