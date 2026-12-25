# fix-log 2026-12-25：C2/C3 頻道 ack 子型仲裁（name-tail vs plain seq）

分支 `fix/c2c3-nameack`（基底 29fb79e = integration/w3-20261224 HEAD）。
仲裁對象：`docs/fix-log-20261224-p2c-keepalive15.md` §5 開口（pk-6b30a47f 留下的
「12-18 與 12-22 兩份 live 證據衝突」）。本檔只動 C2/C3 ack 一處接線，不動
wire spec、不動其他協議行為。

## 邏輯

### 結論

**ORIG 只有一個無條件的 9c01 ack 構幀器，沒有 name-tail 子型，也沒有按名字
分流的條件。** ack 尾 4B = 客戶端上行幀自己的最後 4B（packet+0x14）逐字回顯：

- 真 client 的 C2/C3 幀以可靠 seq u32 收尾 → 回顯值「恰好是」seq
  （12-22 golden 的 (a) 解讀）。
- 12-18 harness replay 的 C2/C3 幀以名字收尾（無尾 seq）→ 回顯值「恰好是」
  名尾 4B（12-18 的 (b) 解讀）。

兩份 live 證據不是衝突，是同一條規則的兩個特例。任務選項判 **(a)（seq＝真
client 常態）為主、(c) 不成立**：不存在「按名編碼/長度/flag」的條件；12-18 的
「名尾」收據由「幀本身名字收尾」解釋。

### ORIG 靜態證據（任務 1，四步管道第 1 步即命中，免補編）

構幀器 = `onBaseAppPacketLocked`（tw2gate **0x9502c0**），語料
`extract/decompiled/server--__*Server.onBaseAppPacketLocked.c`
（binary_id be8c7450…，1337 行，pseudocode 抽出後行號）：

- **:333** `uint8_t *v87 = v86 + 0x14;` — packet+0x14＝客戶端上行尾 4B
- **:335-337** `v88 = v84 + 0x58; v89 = *(u32*)v88; *(u32*)v88 = v89 + 1;`
  — sess+0x58 通道計數器，取舊值再 ++（pre-inc）
- **:343** `v93 = *(u32*)(v84 + 0x34);` — sess+0x34 通道 key
- **:344-356** `makeslice(0xf)`；`*(u16*)buf = 0x19c`（[9c 01]）；
  `buf+2 = key`；`buf+6 = ctr（pre-inc 全 u32）`；`buf+0xa = packet+0x14 回顯`；
  `buf+0xe = 1` — 15B，rawSend/rawSendQuiet
- **:725-727**（分派區，在 ack **之後**）：
  `v226 == 0xc2 → onCreateCharacter(...)`；`v226 == 0xc3 → selectCharacter(..., -1)`
  — **兩個分支都不構幀 ack，全程未讀名字**。

即 ORIG 對每個 b801 包（flag packet+0x12≠0）先無條件回 15B ack，再分派
opcode。zword 語料現有件直接命中，無需 GoReSym 定位／Ghidra 補編（步驟 2-4
不觸發）。

### 兩份 live 證據在回顯規則下的逐欄位對賬

| 幀 | 上行（收尾 4B） | ORIG ack | 尾 4B 解釋 |
|---|---|---|---|
| golden-1222 C2 create（sniff.log:1206→:1208-1209） | `b801ba853d8ac200160c 顶顶顶顶地方(b6a5…b5d8b7bd) 02 010000803f 0002 01 b6000000`（35B，收尾＝seq u32 **182**） | `9c01 ba853d8a ba000000(ctr=186) b6000000 01` | **182＝帧尾回顯＝seq**（若按名尾規則應為 b5d8b7bd，實測不是） |
| golden-1222 plain poll（sniff.log:1249-1250，[+361.043s]） | `b801ba853d8abe000000`（seq=190） | `9c01 ba853d8a c2000000(ctr=194) be000000 01` | 190＝回顯＝seq |
| 12-18 create（orig_fresh_20261218.log:51→:52） | `b80184b106b1c209 "ProbeChar"`（17B，**名字收尾，無尾 seq**） | `9c01 84b106b1 10000000(ctr=16) 43686172 01` | **"Char"＝帧尾回顯＝名尾**（幀收尾就是名字） |
| 12-18 select（同檔 :55→:56） | `b80184b106b1c309 "ProbeChar"` | `9c01 84b106b1 12000000(ctr=18) 43686172 01` | 同上 |

輔證：keepalive15_golden_test.go 頭註早已記錄同一構幀器欄位表
（+2=key、+6=ctr pre-inc、+0xa=packet+0x14 client echo、+0xe=01），主族
14,464 幀「echo seq == 上行尾 u32 逐一對齊 14464/14464」就是回顯規則在
plain poll 上的全量驗證。

### 為什麼舊碼錯

`b8NameAckFrame`（已刪）：C2/C3 走 `[9c 01][key][ieId u8][00 00 00][名尾 4B][01]`
（12/13B）。三重偏差：

1. **對真 client 送名尾**：golden-1222 真 client 的 C2 ack 尾是 seq（b6000000），
   名尾規則會送 b5d8b7bd — 純發明形。
2. **ctr 截到 1 byte**：與 b8AckFrame 註釋同病，「ctr≥256 起與 ORIG 分歧」
   （golden keepalive ctr 單調跑到 20442）。
3. **幀長 12/13B**：ORIG 全捕獲只有 15B 形；m0v41 的 12/13B 已實證凍住客戶端
   網路線程（D13）。

D13 的「11B ctr-only」空白分支同樣是 ORIG 不會送的形——ORIG 構幀器無條件，
m0v41 空白 poll（`b8 01 key c3 00 00 00`）自己的尾 4B 是 c3000000，照規則回
`9c01 key ctr c3000000 01`。11B 之所以「能跑」是因為客戶端對 ack 寬容；15B
plain echo 是唯一有靜態＋golden 雙證據的形。

### 程式碼位置（本次修改）

`src/internal/server/server_login.go`：

- `case 0xC2, 0xC3:`（~:613-640）：兩支 `b8NameAckFrame(...)` 改為一支
  `s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))`；
  空白/NUL 名仍**只 ack、不派發** create/select（D13 語義原樣保留）；
  帶名才進 `onCreateRoleWrapped`／`onSelectCharWrapped`。`seq` 本來就解析自
  `inner[-4:]`，正是 packet+0x14 的 Go 對應。
- `b8NameAckFrame` 函數刪除（無其他調用者；grep 全 repo 僅 :529/:532 定義與
  :625/:628 兩處調用），原位留方向註釋指向新測試。
- ~:495-505 區塊註釋的 C2 create ack 形狀更正為回顯規則。

`src/internal/server/c2c3_nameack_golden_test.go`（新增，TDD）：

- `TestC2C3AckGolden1222CreatePlainEcho` — golden 35B C2 帧逐字重放，
  鎖 `9c01ba853d8aba000000b600000001`（ctr=186 預置）。
- `TestC2C3AckGolden1222PollSeq190` — 主族控制組
  `9c01ba853d8ac2000000be00000001`（修前即綠，鎖「C2/C3 與主族同形」）。
- `TestC2C3AckLive1218CreateNameTerminated` / `…SelectNameTerminated` —
  12-18 名字收尾幀逐字重放，鎖 `…10000000 43686172 01`／`…12000000 43686172 01`
  （修前綠——舊名尾形碰巧同字節；修後由回顯規則繼續綠＝規則換了結論不變）。
- `TestC2C3AckBlankNulNameC3PlainEcho` — D13 m0v41 空白 poll
  `b80184b106b1c3000000`，鎖 15B `…05000000 c3000000 01`（修前紅：11B 形）。
- `TestC2C3AckCtrNotTruncated` — ctr=308 重放 golden 幀，鎖
  `…34010000 b6000000 01`（修前紅：舊形截到 0x34）。

### TDD 過程

RED（修前，`-run TestC2C3Ack`）：CreatePlainEcho FAIL、PollSeq190 PASS、
Live1218Create/Select PASS（舊名尾形對這兩支碰巧同字節）、BlankNulName FAIL、
CtrNotTruncated FAIL → 3 紅 3 綠，紅的正是三個缺陷。改碼後 GREEN：6/6 PASS。

## 數據

### 測試結果（235 /tmp/wt-c2c3）

- 目標測試：`go test ./src/internal/server/ -run TestC2C3Ack -count=1 -v`
  → **6/6 PASS**（修前 3 FAIL：CreatePlainEcho／BlankNulName／CtrNotTruncated）。
- 回歸閘：`make gate`（完整輸出 /tmp/wt-c2c3-gate.log，235）→ 見下方閘門節；
  已知基線唯一紅 `TestCheckBoatsLoopBodyGolden` 不算新紅。

### 影響面

- 只有 `case 0xC2, 0xC3:` 的 ack 構幀換了（兩支合一）；ack 之後的派發條件
  （空白名不派發）原樣。主族（b801 plain poll／bc01／enableEntities／manifest）
  路徑零改動。golden-1222 對拍中 C2/C3 相關 3 類幀（p2c §5 開口）由本修閉合。
- 12-18 型（名字收尾幀）行為逐字節不變（同名尾輸出，經由回顯規則自然得出）。

### 殘餘

1. **D8 的 create 第二 ack（9c01/03，`chanFrame(ck, 0x03, u32le(0)+00000101)`，
   server_login.go ~:3666）形狀未在本輪複核**：m0v31/t10 收據是 15B
   `[9c01][key][03][0][00 00 01 01]`，與 onBaseAppPacketLocked 的無條件構幀器
   不同形——它可能來自 ORIG create 專路（onCreateCharacter 內），屬另一條
   語料缺口，未動、不影響本輪判定。
2. **m0v41 空白 C2/C3 對 15B ack 的實機反應無 ORIG 實捕收據**（golden-1222
   沒有真空白 C2 幀；當年 11B 收據只能證明客戶端寬容）。靜態構幀器無條件是
   本修依據；若日後 m0v41 類客戶端對 15B 空白 ack 有異常，先查此點。
3. `keepalive15_golden_test.go` 的 82 幀抽樣＋3 窗已鎖主族；C2/C3 的
   golden 3 幀（seq 182/194/195）現由本測試檔鎖死，p2c §5 開口可閉。

## 時間解剖

- 壓縮：原 ETA 40 分｜實際 ~35 分｜依據：pk-6b30a47f（golden 值已逐幀定位）
  ＋ keepalive15 測試頭註直接給出構幀器位址 0x9502c0，語料一步命中免補編。
