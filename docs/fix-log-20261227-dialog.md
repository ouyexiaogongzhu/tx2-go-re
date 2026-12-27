# fix-log 2026-12-27：ORIG NPC 對白 wire 對齊（fix/dialog-orig）

CF gate: dialogfix count=0 opposing=false（~/rea-work/tx2/reports/gate-excerpts/dialogfix.txt）
基線：integration/w3-20261224 @ed982d7；worktree tx2-go-re-wt-dialog。
証據：reports/obs-v3.2/orig-dialog-shape-evidence.md（§1 golden 三幀、§2 ORIG builder、§3 0xA6、§4 刪除提案）。

## 根因

go-re 的 NPC 對白下行與 ORIG wire 真相有三層分歧：

1. **method ID 錯**：`mthNpcDialog=0x51`、`mthNpcDialog2=0x50`（zword 形），
   golden-1222 實測 wire 為 **0xb3 / 0xb4**（frames idx 44574/44692/37801）。
2. **多一條 0xA6 自創對白頻道**（`BuildNpcDialogText`/`BuildNpcDialog2Text`，
   BW-CKS 推導形）：ORIG goresym 無 `BuildNpcDialogText`、golden 下行
   payload-a6=0 幀（前票 P3 實掃）——ORIG 無此發送路徑。
3. **builder 形錯**：`BuildNpcDialog` 是 `[u8 count][u32 npcID][pickle]`；
   ORIG 0x80b4e0 decompile + golden 逐 byte 是
   `[param u32][u8 textLen][GBK 文本 cap 0xff][u8 flag][packedShort(pickle)]`；
   `BuildNpcDialog2` 用 `PyPickleLootItemList`，ORIG 0x80b820 實呼叫
   `PyPickleNpcOptions`（golden 幀 A blob 即 5 個對白選項 tuple）。

## 修法 vs 証據

| 修改 | 依據 |
|---|---|
| `methodids.go`：0xb4/0xb3（env 覆寫 `TW2_NPC_DIALOG_ID` 保留不動） | golden idx 44574/44692 mid byte=b3、idx 37801=b4（已證） |
| `pickle.go` PyPickleNpcOptions：去掉 0x71 BINPUT；**每列尾去掉多餘 0x2e**（`74 2e`→`74`，`e` 只在結尾） | 報告 §1.2 三 blob；0x71 前票已證自創；**0x2e 是本票 golden 逐 byte 對比新揪出的第二個自創 byte（報告未列）** |
| `tagged.go` BuildNpcDialog → ORIG 形（EncodeGBK cap 0xff / packedShort） | decompile 0x80b4e0（`v27>0xff→0xff`、growslice +9、memmove）＋golden 幀 B/C 逐 byte |
| `tagged.go` BuildNpcDialog2 → `[p1 u32][p2 u32][flag][packedShort(PyPickleNpcOptions)]` | golden 幀 A 逐 byte（p1=0x0090006c、p2=22、flag=3）；ORIG 呼叫 PyPickleNpcOptions（decompile 已證） |
| plain 變體 key slot：`entClientMethod(..., a5, 0, a6)`（key 走末參→header slot） | plain BuildEntityClientMethod slot 交換（core.go:83 註解）；維持與舊 sub 變體相同的 key-in-header 位元佈局；TestQuestCompleteKeyedDownlinkReachesLoopback 鎖住 |
| 刪 0xA6：`build_stall.go BuildNpcDialogText`、`MarshalPyV2NpcOptions`、`MarshalPyV2Str`（死鏈）、`build_npc_dialog2.go` 全檔、呼叫點 `server_stall.go`（招呼语塊）、`server_dialog.go`（0xA6 發送+qGBK 塊） | 報告 §3/§4：ORIG 無 stall/dialog 0xA6 發送路徑、golden payload-a6=0 |
| `server_dialog.go` / `server_quest.go` 改接 BuildNpcDialog(b3)，question=grounded 文本 | 報告 §4「真需對白的呼叫點改接 BuildNpcDialog/BuildNpcDialog2」 |
| 測試：golden169 兩測改 golden-1222 逐 byte 向量＋短幀＋edge（空文本、300 字 cap 0xff）；stall_golden 兩個 0xA6 測試刪除；reverse_gate 註冊表刪 2 死條目、白名單 0x51→0xb3/0xb4（附 decomp 位址） | 幀 hex 原件（frames.json idx 37801/44574/44692）；reverse_gate 規則「decompCitedIDs 需 builder+decomp 位址」 |

## 語義狀態（依契約分欄）

- 已證：method 0xb3/0xb4、body 逐欄位位元形、pickle blob 逐 byte、文本 GBK、
  cap 0xff、0xA6 不存在於 ORIG 下行。
- inferred（不可升 verified）：param 的 `[u16][u16]` 拆讀語義、flag（b3=2/b4=3
  為 golden 觀察值）、p1/p2 語義（decompile partial/low confidence，
  abi_assumed_calls=13）。server 呼叫點 flag 固定 2（b3 golden 觀察值）。
- 缺證：T3 客戶端隔離重放（需 L4 授權）——NOT_RUN；live 重放未做（本票限
  離線測試，不重啟 cluster）。

## 驗證（235 實跑）

```
cd src && go build ./...                                   → BUILD_OK
go test ./internal/protocol/ ./internal/server/ -count=1   →
  ok  tx2/internal/protocol   7.909s
  FAIL tx2/internal/server    僅 TestCheckBoatsLoopBodyGolden
```
TestCheckBoatsLoopBodyGolden 於基線 ed982d7 同樣紅（stash 後重跑證實，
insertion-sort branch 斷言）——既有紅，票面排除，與本票無關。
先紅後綠：三個 golden 幀測試在修 pickle 列尾 0x2e 前為紅（diff 見上），
修後 byte-exact 綠。

## 與報告不符的發現

1. 報告 §2 註 0x71 是唯一自創 byte——實際 **每列尾 0x2e 也是自創**
   （pickle 列間只有 `74`、`e` 只出現一次），golden 逐 byte 對比揪出。
2. 報告未提 plain/sub 變體 key slot 交換差異；0x51→0xb3 換 carrier 變體後
   key 掉 trailing slot 會被 KEY0 GATE 語義破壞（測試紅後修正）。

## 回滾

`git revert <本 commit>`（單 commit，含測試與文件）；或 worktree 直接刪除。
