# Lane ㉞ bd16-absorbed — bd16 trailing 記錄（0x95/6＋0x07/4）ORIG 驗證＋harness body[4] 修正＋重放對照

- 日期：2026-12-30｜分支：`proto/bd16-absorbed`（base e7083c1ecf4ac6cdadfa11884fda1e04cc7b57c3）
- CF gate: bd16-absorbed-defect count=0 opposing=false
- 台帳：pk-49565adb（㉛ FINDING）＋pk-77bd1c4e；驗證＝ORIG 偽代碼（契約⑮：ORIG tw2106serverc 偽代碼）
- 判定：**缺口（branch a）**——ORIG 有處理 trailing 0x95/0x07，Go 吸收屬真 defect，已微補。

## 1. ORIG 驗證（偽代碼檔:行）

| 問題 | ORIG 證據 | 結論 |
|---|---|---|
| trailing 0x95/6 會否分派 | `re/decomp/tw2server/server.(_Server).onBaseAppPacketLocked__9502c0.c:855-856`：`else if (bVar3 == 0x95) { func_0x00b01a60(...) }`（onUseCommonItem） | **會** |
| trailing 0x07/4 會否分派 | 同檔 :1039/:1042（switch default 臂）：`func_0x00945d60`（= `aoiProbeOn0x07Locked`，extract/decompiled/server--__*Server.aoiProbeOn0x07Locked.c，addr 0x945d60）＋`func_0x009535a0`（= `logUnknownIe`）；ORIG 無 0x07 專臂，但 default 臂逐 IE 走 aoiProbeOn0x07Locked——entity-report 補現照做 | **會**（default/aoi-probe 路徑） |
| bundle 解包規則 | `extract/decompiled/protocol--SplitIEsWith.c`（0x7e0fa0，`tx2/internal/protocol.SplitIEsWith`）：`while (len > cursor)` 逐記錄——id byte → `runtime_mapaccess2(g_b40b20)` 定長表查；miss → var-len `[id][len u16 BE][body]` newobject IE、`v10 = end` 推進；hit → 定長 IE。**每條記錄各自成 IE，ORIG 全無 trailing 吸收** | bd 之後的 0x95/0x07 一定跳出 opaque context 入 dispatch |

另：onC2SSubSlot `0xa7b3e0` 讀 sub 於 `*(rec+4)`（3B header 後第 4 byte＝body[4]）——harness 修正依據。

## 2. 判定：Go 缺口（branch a）→ 微補

Go `bdEquipBundleIEs`（server_login.go:725）只解 rec2=0x99；`[bd][bd][95/6]`、`[bd][bd][07/4]` 落入
`isOpaqueMovementBundle`（bd 00 10）被 opaque ack-only 吸收——與 ORIG 逐記錄分派相反，實錘 defect。

### 嚴格記錄鏈 census（[id u8][len u16 BE][body]，bd 記錄鏈走到底）

| capture | bd 00 10 領頭幀 | 新分派 | 明細 |
|---|---|---|---|
| golden b801 up（28,928 幀） | 758 | **42** | bd*2+95/6 ×40、bd*2+07/4 ×2（全部 boundsOK，terminal len 零不符） |
| movecap（8,399 幀） | 290 | **1** | bd*2+07/4 ×1 |

- 既有 0x99 形不變：golden ×14、movecap ×1（bdEquipBundleIEs 原本已解）。
- movement-terminal（03/02/83 terminal，含全部 boundsOK=False 形）→ 仍 nil → opaque，零行為變化。
- **修正 pk-49565adb 一處**：movecap「+11 幀 0x07 吸收」係 `07 00 04` 子串計數偽象——20 幀含子串中 19 幀係
  領頭 07 burst（既有 entityReportBurst 分支處理，無吸收），嚴格鏈 census 實際只 1 幀 bd*2+07/4。

### 補丁（Ponytail 最小 diff，兩檔）

1. `src/internal/server/server_login.go` bdEquipBundleIEs：rec1 起走 bd 記錄鏈，terminal ∈ {0x99,0x95,0x07}
   才解包（全數 bounds 檢查）；terminal 其餘（03/02/83/…）→ nil（opaque 不變）。byte-identical 連續 bd
   twin 折疊一次——ORIG onDoEmote 0xa7bec0 對相同 (eid,emote) 去重，Go pushEmote 無去重，不解折會雙推
   ORIG 不發的 emote property（源碼否決即補，契約⑩）。
2. `src/internal/server/b8_movecap_replay_test.go`：(a) sub 讀 `inner[4]`→`inner[7]`（＝body[4]，ORIG
   0xa7b3e0 真模型；舊 inner[4]=body[1] eid 低位 byte 恒中 sub<0x17——harness artifact）；(b) 空 inner
   （10B empty bundle）守衛→opaque，golden 重放不再 panic。

## 3. 重放對照（REPLAY-METRIC，真實 go test）

### movecap（8,399 幀）

| 指標 | 修正前 | 修正後 | Δ |
|---|---|---|---|
| parsed | 8399 | 8399 | — |
| opaque | 8334 | 8334 | 0 |
| bdDispatch | 37 | 36 | −1 |
| bdUnknownSub | **0**（偽象） | **1**（真實 0x7f 幀） | +1 |
| bdShort | 0 | 0 | 0 |
| ieDispatch | 27 | 27 | 0 |
| unknown | 1 | 1 | 0 |
| 幀級認出率 | 99.9881% | 99.9881% | **0（唔退化）** |

### golden b801 up（28,928 幀，golden-b801-up.tsv）

| 指標 | 修正前 | 修正後 |
|---|---|---|
| 可重放 | **PANIC**（b8_movecap_replay_test.go:96，10B empty bundle index-out-of-range） | 28928 全 parse |
| opaque | （鏡像推算 28688） | 28688 |
| bdDispatch / bdUnknownSub | 0 / 0 | 0 / 0 |
| unknown | （鏡像推算 2＝0x7f×2） | **2（0x7f×2，與 ORIG unknown-sub 桶一致）** |
| 幀級認出率 | — | **100.0%**（28928/28928） |

預測兌現：bdUnknownSub＝真實值、golden 0x7f ×2 幀落 unknown（ORIG a7b3e0 同桶）、幀級認出率無退化。

## 4. 新增測試（src/internal/server/bd16_absorbed_test.go，真幀 hex 逐 byte）

- `TestBdBd16TrailingRecordsUnwrap`：golden bd*2+95/6、movecap bd*2+07/4、既有 99 形——解包 IE id/len/body 逐 byte 斷言。PASS
- `TestBd16MovementCompoundsStayOpaque`：bd+03 movement、bd+83 echo、bd*2+03 movement → nil（opaque 不變）。PASS
- `TestBd16SubIndexModel`：sub=body[4] 模型（inner[7]）、95 body=[eid u32][u16]。PASS

## 5. 驗證

- `GOWORK=off go test ./...`（src）：**exit 0**
- `GOWORK=off go test ./...`（tools/probe）：**exit 0**
- `python3 tools/probe/orig_prober.py schema-check`：**exit 0**（`GATE: failed=0 — pass`；step1 log 已 `git checkout` 還原）
- protocol.json：未掂 ✓｜CF/MCP：未寫（本線禁）✓｜未 push ✓

## 6. 行為影響面（如實列明）

- 新分派的 42+1 幀：0x95→onUseCommonItem（D20 A8 既有 handler）、0x07→onEntityReportIE（與領頭 burst 同一
  reconciliation handler）、bd emote（twin 折疊後每幀 1 個，與現行 99 形路徑一致）。
- 新解包形同樣跳過 movement tail 的 movementFramePos——與既有 14 幀 99 equip bundle 路徑同一取捨（tail
  無消費者），無新退化。
- NOT_RUN：live tw2.exe 實機驗證（離線線禁 VM）；onUseCommonItem/onEntityReportIE 對 42 幀 body 的深語義
  核對（本線只證「到達 handler」＝ORIG 拓撲，欄位語義屬後續 lane）。
