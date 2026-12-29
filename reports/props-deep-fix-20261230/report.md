# Lane ⑰ props-deep-fix：bb cdur pickle str2＋AoI entprop c1 等級同步（兩細補丁）

CF gate: props-deep-fix count=0 opposing=false（無前例，屬新問題）

## 0. 台帳／來源

| 項 | 值 |
|---|---|
| 分支 | `proto/props-deep-fix`（worktree `~/rea-work/tx2-go-re-wt-pfix`，base `proto/integrate-dec30` 582b80f9） |
| 支持知識 | pk-9eca2ba0（⑫後二輪解碼：cdur pickle 缺口＋c1 雙錨）＋pk-a03df28d（schema-check） |
| 事實基座 | ⑭ `wt-pdeep/reports/props-deep-20261230/report.md`（bb 逐欄表＋c1 flag 表＋bd 14 形）＋ golden 幀 loopcap2 t=1798573932.206（sock 63597，103B 全幀重解析） |
| 源碼錨 | `build_stall.go:265`（str2 恆空串實查）＋`server_login.go:3794`（self c1 實查，非 3790 整函）＋`server_sync.go:590`（bd 06 耐久同形先例）＋ ORIG `protocol--BuildItemDurUpdate.c` @0x7ebc20、`protocol--BuildLvPropUpdate.c` @0x8115a0、`miniclient--Session.onPropPacket.c` @0x87ca60（契約⑮） |
| 離線約束 | 唔掂 VM／主 checkout／wt-w2b2／wt-mvop；未重啟服務；未改 protocol.json；未掂 /tmp/int-bin；未 push；未寫 CF/MCP |

## 1. 補丁 A：bb str2 cdur pickle（build_stall.go:265 恆空串 → 真實 cdur）

**Golden 位元形重驗**（本線從 pcap 重生成 frames.tsv 再抽出全幀，非僅抄 ⑭ 報表）：

```
9c01 d43d9423 bb 0055 02000000 | 02 01 | 06 ccd2c4bebda3 | 2404 | 0107 |
68010000 | 5a000000 | 1e00 | 0a | 0100 | 0100 | 00000000 |
10 80027d7100285504636475724b63752e | 00 05 | pad30 …
```

- str2 欄＝**[len u8][pickle]**：空串單 `00`；cdur 變體 `[0x10]` + 16B pickle（85B＝69 純形＋16）。
- pickle＝`80 02 7d 71 **00** 28 55 04 "cdur" 4b 63 75 2e`＝{'cdur': 99}；
  **ORIG 帶 BINPUT(0)（`71 00`）**——Go 既有 dict 形（PyPickleIntMap/pyItemAttrPairs）無此字節，
  故新開 encoder，不復用舊形。

**Diff（+30/-2）**：
- `src/internal/protocol/pickle.go`（尾）：新增 `PyPickleCdurDict(dur uint32)` —
  `80 02 7d 71 00 28` + `pickleStr("cdur")` + `pickleIntBytes(dur)` + `75 2e`。
- `src/internal/protocol/build_stall.go:251`：`BuildResInsertBBBody` 加 variadic
  `cdur ...uint16`（既有 5 個 caller 零改動）；str2 分支：cdur>0 → `[len(p)][p]`，否則原樣單 `00`。
- `src/internal/server/server_sync.go:603`：kind=2 裝備位插入傳 `uint16(slot.Dur)`
  （EquipSlot.Dur 實查 store/types.go:154）。背包格（kind=0 三處 caller）不接——ORIG 捕獲
  50 純形全無 cdur、3 cdur 例全為 kind=2，證據一致。

## 2. 補丁 B：AoI entprop c1（grid dispatch enter 路徑）

- `src/internal/server/server_grid.go` dispatch() enter 分支：createEntity 之後雙向補送
  `0xc1`，body＝`[eid u32LE][lv u8]`，幀形＝`chanSeqSend(sess, chanMethodFrame(sess, 0xc1, body))`
  — 與捕獲實例 `9c01d43d9423 c1 0005 c60c5000 02 …` 逐欄同形（eid=0x00500cc6 lv=2）。
- self 路徑（server_login attrBlock `mk(0xc1, …)`）未掂。
- 發送條件 `Level > 0`：monster 入格時 `Level: max1(m.Lv,1)`（server_entity.go:67）必有值；
  Level 未設（=0）的 entity 不發，避免 lv=0 垃圾幀。
- 語義雙錨照 ⑭ §2：BuildLvPropUpdate@0x8115a0（body=[u8 lv] → wire op 0xC0|1=0xC1）＋
  onPropPacket@0x87ca60 case prop==1 → key "lv"、非 self eid → entprop 欄。

## 3. Golden fixture 證據（逐字節）

`src/internal/protocol/cdur_golden_test.go`：
- `TestPyPickleCdurDictGolden`：encoder(99) hex **逐字節**＝
  `80027d7100285504636475724b63752e` ✓（證偽線不通過——commit 准）。
- `TestResInsertBBCdurGolden85B`：103B ORIG 全幀（hex 內嵌）切出 85B body，
  `BuildResInsertBBBody(2, 1060, 桃木劍GBK, info, 2, 0, 5, 99)` 輸出 **bytes.Equal 逐字節同形** ✓；
  另驗無 cdur 純形 body=69B、str2 位仍單 `00` ✓。

`src/internal/server/c1_entprop_test.go`：
- `TestC1EntpropOnAoIEnter`：grid noteCreated 雙實體＋dispatch → 捕獲
  `0xc1` 幀 body＝`[101,0,0,0][05]`（eid=101 lv=5）✓；第二隻 lv=0 monster 無任何 c1 ✓。

## 4. 閘（全部實跑）

| 閘 | 結果 |
|---|---|
| `src` `GOWORK=off go test ./...` | **EXIT=0**（25 ok，含本線 2 個新 golden 測試） |
| `tools/probe` `GOWORK=off go test ./...` | **EXIT=0**（2 ok） |
| `python3 tools/probe/orig_prober.py schema-check` | **EXIT=0**，`schemas=19 roundtrip_ok=9 failed=0 not_run=10`，`GATE: failed=0 — pass` |

註：schema-check 會重寫 `reports/w5-20261229/step1_schema_check.log`，已 `git checkout --` 還原（不入本 diff）。

## 5. NOT_RUN

1. 補丁 B 只接 grid dispatch enter 路徑（re-entry/teleport/movement）；首次世界入口的
   NPC 9c01 storm（server_c2r2.go autoEnterAfterCreate）與 monster spawn 推送
   （spawnedPushTo @0xb2d040）未加 c1 發送點——該兩路 ORIG 是否送 entprop c1 未證。
2. EquipSlot.Dur=0（從未磨損）維持空串 str2；ORIG 對 dur=0/未磨損裝備是否仍發 cdur 未證
   （捕獲只有 dur=99 一種實值）。
3. cdur>255 的 pickle 形（4d/4a）encoder 已按 pickleIntBytes 支援但無 golden 樣本。
4. bd 12 個 UNKNOWN 形不動（本線約束）；bd_1d 的 `80025d710028…` 亦帶 BINPUT(0)，
   與 Go 既有 list 形無 `71 00` 的差異未修（屬 bd 族，另一線）。

## 6. Blocker

無。
