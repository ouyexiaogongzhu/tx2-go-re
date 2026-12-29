# fix-log 2026-12-27 — 缺陷① 任務接受下行幀結構錯誤

## 根因（golden + ORIG 雙重對質）

golden-1222 quest-1301 接受下行實序（frames.json，t=397.885，idx 即普查索引）：

| idx | wire | 長度 | 內容 |
|---|---|---|---|
| 4683 | 0x33 | 44B | DetailedPosition（float 位姿；我方已全線停發，非 accept 鏈一環） |
| 4685 | **0xf1** | **30B** | `9c01ba853d8a f1 000c 02000000 01 000000 15050000 6c050000 96020000 01` — quest-list push，body＝`[eid u32=2][u8 count=1][3×00][u32 LE 1301]` |
| 4687 | **0xbd** | **55B** | `9c01ba853d8a bd 0025 02000000 5d 1505 00×30 6d050000 96020000 01` — accept-quest ack，body＝`[eid u32=2][subID 0x5d][qid u16 LE 1301][30×00]` |

我方原下行三幀對質：

- **0x52 55B** — builder 存在（BuildAcceptQuest@0x7eef10）但 wire id 錯：ORIG `g_17255fc`
  runtime 值＝**0xbd**（golden idx 4687 wire[6]），catalog 序推測的 0x52 是錯的；
  subID `g_1725ac0`＝**0x5d**（golden body[4]），我方送 0x00。
- **0x59 43B** — ORIG accept 路徑（onAcceptQuestIE.c 行149/189/250/251/295）只送
  pushQuestList＋BuildAcceptQuest＋grantItems；0x59 builder（0x7e5472）呼叫者是
  repushQuestProgress／creditSceneKill／killMonsterBy。golden 全 session 0x59 只有
  124×15B ACK、零真實下行 → 43B placeholder 幀為自創，移除。
- **0xf1 30B** — 幀長對但 body 欄位錯：我方送 `[u8 count][3×00][u64 LE id]`（12B 湊巧同長），
  golden 三樣本（idx 4685＝1 quest／4976＝0／46995＝2，bodyLen=8+4×count）證明真形為
  `[eid u32][u8 count][3×00][count × u32 LE id]`（eid 前綴＋u32 id，非 u64）。

## 修法

- `protocol/methodids.go`：`mthAcceptQuest` 0x52 → **0xbd**（env `TW2_ACCEPT_QUEST_ID` 覆寫路徑不變）。
- `protocol/builders_a.go` `BuildAcceptQuest`：subID 0 → **0x5d**。
- `protocol/iteminfo.go` `BuildQuestsPropUpdate`：body 改 `[eid u32][count][pad][u32×n]`。
- `server/server_quest.go questAccept`：刪除 state=1 的 BuildQuestDataUpdate 下行。
- `protocol/reverse_gate_test.go`：decompCitedIDs 0x52 條目改 0xbd（gate 邊界維持）。

## 數據證據

- golden idx 4685／4976／46995 三樣本聯立解出 f1 body 欄位序（count=0/1/2 覆蓋空清單）。
- golden idx 4687 body 37B＝4+1+2+30，逐 byte 對齊 BuildAcceptQuest 產出。
- 0x52/0x59 census（72054 幀）：0x52 {15B:118}、0x59 {15B:124}，無任何大幀。
- 我方 22:42 實測：0xf1 30B（`010000001505000000000000` 舊形）、0x52 55B（sub=00）、0x59 43B。

## INFERRED / INCONCLUSIVE

- qid=1301（`15050000` LE）語義＝questID 推斷自東海來客測試同 ID — inferred。
- golden idx 4683 0x33 44B（DetailedPosition float 位姿）未隨 accept 鏈實作 — 我方已因
  crash 類（C0000005）全線停發 0x33，維持停發；ORIG 該幀語義列 INCONCLUSIVE。
- 0x59 QuestDataUpdate 的正確下行時機（creditSceneKill 等）不在本票範圍，維持原呼叫點。

## 測試

- `TestGolden1222QuestAcceptDownlink`（新）：builder 幀 [6:len-4] 對 golden idx 4685/4687
  wire [6:len-9] 逐 byte（chanWrap 映射）。
- `TestGolden169QuestFamily`：AcceptQuest 幀改 0xbd/0x5d 形（byte-exact）。
- `TestGolden169QuestsPropUpdate`：f1 body 改 eid 前綴形（byte-exact）。
- `TestReverseGateDownlinkIDsSubsetOfGolden`：gate 全綠（0xbd 已入表）。
- server 套件：b8_quest_accept／b8_quest_accept_repeat／key0 系列全綠；
  僅 TestCheckBoatsLoopBodyGolden、TestD20A7A11RawKeyFamily 為
  HEAD 既有失敗（stash 驗證與本 diff 無關）。
