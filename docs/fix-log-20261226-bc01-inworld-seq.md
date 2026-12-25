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
