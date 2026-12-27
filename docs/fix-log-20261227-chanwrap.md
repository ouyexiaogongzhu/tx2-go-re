# fix-log 2026-12-27 chanWrap：下行 b8 01 方法幀封裝為 9c01 通道幀

分支 `fix/chanwrap`（base `f88453d7916854e5c87b64d0c7137a08678e6f13`，worktree
`/home/vincent/rea-work/tx2-go-re-wt-chanwrap`）。工單：修復客戶端下行封裝，
使 NPC 對白（b3）與任務接取等推送可被真機顯示。

## 邏輯

### 症狀
- golden-1222 下行 40,967 幀全為 9c01 信封、**0 個 b8 01**（`frames.json`
  逐幀掃描 `hex.startswith("b801")` = 0）。
- live gate log `run/cluster-manual-obs-9da78db.log` n=30726（19:35:18.116）：
  對白幀以 b8 直送 136B，wire-gate 自判 `bad-length … nearest=0x019c`。

### ORIG 依據（pseudo，非 BigWorld 源碼）
`extract/decompiled/server--__*Server.chanWrap.c`（0x978500，binary_id
be8c7450…）：
- guard：`g_19744b8 == 0 || sess == 0 || len == 0` 或 `pkt[0] != 0` 或
  `*(u32*)(sess+0x34) == 0`（無 channel key）→ 原樣返回；
- 輸出：`[9c 01][sess+0x34 key][pkt[1:]]`，trailer `[seq u32][echo u32][01]`；
- seq 讀 `*(u32*)(sess+0x58)` **後自增**（`v32 = *v31; *v31 = v32+1`）＝
  Go `sess.B801ChanCtr` 的 pre-inc 慣例；echo 讀 `sess+0x60` ＝
  `sess.B8EchoTail`。
- b8 形（Go builder：`src/internal/protocol/core.go:30 BuildClientInterface`
  `[b8 01][key][msgID][BE16 len][body][a6]`）映射：頭 6B 換
  `[9c 01][sess.ChannelKey]`、`pkt[6:len-4]` 原樣保留、尾端 a6 捨棄。

### golden 逐 byte 對照（frames.json，python 解碼）
| idx | op | len | bodylen | seq | echo | 備註 |
|---|---|---|---|---|---|---|
| 4683 | 0x33 | 44 | —（0x33 無 BE16 len） | 1387 | 96020000 | detailedPosition |
| 4685 | 0xf1 | 30 | 0x0c（12） | 1388 | 96020000 | `9c01ba853d8af1000c0200000001000000150500006c0500009602000001` |
| 4687 | 0xbd | 55 | 0x25（37） | 1389 | 96020000 | 同 bodylen 逐 byte 驗證 |
| 44574 | 0xb3 | 217 | 0xc7（199） | 12973（0x32ad） | 56210000 | NPC 對白，GBK 本文＋options blob |

- seq 1387→1388→1389：**跨 op 共用同一 session channel counter**（0x33 是
  頻道推送、f1/bd 是方法推送，計數不分子帳本）。
- echo==最後上行 b8 幀尾 4B：2,697/2,710 抽樣符合（99.5%，miss 集中在
  0x0a/e5/e6 等高頻 AoI 幀的計時縫隙）。⇒ `sess.B8EchoTail`。
- 工單所稱「bd 0x25 55B」＝op 0xbd、BE16 bodylen 0x25。

### 變更（最小 diff，唯一下行出口）
`src/internal/server/server_core.go`：新增 `chanWrapB801`（35 行），在
`rawSend` 入口（nil/空檢查後、keystamp／KEY0 GATE／wire-gate 之前）呼叫。
不逐呼叫點改；`chanWrap`（server_gameplay.go:1679 pass-through）不動。
- 封裝條件：`sess.ChannelKey != 0 && pkt[0..1]==b8 01 && key 槽 pkt[2:6] != 0`。
  零槽 b8 不封裝——14B op=0x05／18B op=0x0b ghost 黑名單與 fix/keystamp
  「只蓋零槽」行為原樣保留（Manager 裁定 2026-12-27）。
- 輸出：`[9c 01][sess.ChannelKey][pkt[6:len-4]][B801ChanCtr pre-inc]
  [B8EchoTail][01]`；`B801ChanCtr++`。

## 數據（TDD）

### 紅（改碼前，`go test -run TestChanWrap`，exit 1）
```
got:  b801ba853d8af1000c02000000010000001505000000000000
want: 9c01ba853d8af1000c0200000001000000150500006c0500009602000001
```
（rawSend 原樣通過 b8 → 3 golden 向量＋live 幀全 FAIL；keyless passthrough
PASS。）

### 綠（改碼後同版）
- `TestChanWrapGolden9c01Downlink` f1/bd/b3：wrapped 幀與 golden hex 逐 byte
  相等，`B801ChanCtr` pre-inc 後 = seq+1。
- `TestChanWrapLiveDialogFrame`：live 136B b8 幀 → 9c01 146B，結構與 golden
  同形。
- 全量：`go test ./...`（`$HOME/go/bin/go`，src/）exit 1，僅剩 2 個既有基線紅
  `TestCheckBoatsLoopBodyGolden`、`TestD20A7A11RawKeyFamily`（以
  `git stash` 於 base f88453d 重跑確認為既有紅）；23 個包 ok。

### 受影響測試更新為真線形（未放寬 golden 向量）
| 檔 | 變更 |
|---|---|
| chanwrap_golden_test.go（新） | golden f1/bd/b3 逐 byte 向量＋live 幀＋keyless passthrough；helper `chanWrapWant`／`chanWrapMatchCount` |
| b8_guide_dialog_test.go | 對白幀 tag 斷言 b8→9c01（op 位移不變 [6]） |
| b8_quest_accept_test.go | 以 `chanWrapMatchCount` 驗封裝後 accept 幀 |
| npc_dialog_key_test.go | 信封 tag 斷言 b8→9c01，key 槽 [2:6] 不變 |
| key_stamp_test.go | (f) b8 非零槽改驗封裝形（9c01/bc 非零槽不動由 bc01_seq_ack_golden_test 另錨） |
| server_quest_key0_test.go | 4 測試改以真線形（封裝後）比對 |

## 指令與退出碼
```
ssh desktop cd …/src && $HOME/go/bin/go test ./... -count=1   # EXIT=1（僅基線紅）
$HOME/go/bin/go test ./internal/server/ -count=1              # 基線紅前同形
$HOME/go/bin/go vet ./internal/server/                        # 乾淨
$HOME/go/bin/go build ./...                                   # OK
```

## 風險與未解缺口
- `BuildAcceptQuest` 內形（op 0x52、37B body）與 golden f1（op 0xf1、12B body
  `[eid][1][qid]`）不同源——接取推送的 wire op/body 語義未對齊 golden，屬
  既有 builder 差異，本修只在出口封裝、不改 body（工單範圍外，未動）。
- echo 抽樣 17/2710 不符集中於 AoI 高頻幀，成因（上行尾更新時序）未深查。
- 真機顯示驗證需另開 Run（本輪未重啟服務、未 push）。

## 回滾
`git revert <commit>` 或 worktree 直接刪除（base f88453d 無其他相依）。
