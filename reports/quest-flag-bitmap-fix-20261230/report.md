# Lane 76 quest-flag-bitmap-fix report（2026-12-30）

CF gate: quest-flag-bitmap-fix count=0 opposing=false（manager 派工單已附 cfgate 實跑收據；cfgate.py 只在 183 本地，235 無此工具）
Base：cb749d85f3c686f20990d95c754ed6fb24911a4f（r4 候選）
Worktree：`~/rea-work/tx2-go-re-wt-qfix`　Branch：`proto/quest-flag-bitmap-fix`
台帳：pk-c3bb3db7（72：G1-G7 缺口表＋三幀格式＋flag 位圖演算法）、pk-81135520（73）
反例：T01 session（完成 1301 後 NPC 再供 1301；`reports/t01-session-20261230/session-extract.log` persistRoleData T01 id=16 兩行）
契約⑮源碼證據：ORIG 偽代碼 `extract/pseudo-text/server/__*Server.onQuestCompleteIE.c`、`extract/pseudo-text/protocol/BuildQuestFlagPropUpdate.c`＋tx2-go-re 源碼。

## 修復清單（G1/G2/G3/G4）

**G1 核心：完成即蓋 flag 位圖＋即推 f2**（`src/internal/server/server_quest.go:308-325`）
- 位圖寫入按 ORIG onQuestCompleteIE.c:283-336：slot=qid>>5、bit=1<<(qid&31)、word slice 長到 slot+1 零填充（server_quest.go:310-316）。
- 位圖即推：`BuildQuestFlagPropUpdate(e.WireEID, e.QuestFlags, key, 0)` 於 BuildFinishQuest 之前 rawSend（server_quest.go:324），ORIG 順序 f2(:341-392)→FinishQuest(:506)。
- f2 線形沿用 builders_b.go:309（[eid u32][count u8][pad 3][words...]，BuildClientInterface(0xfffffff2)），lane ㉓ 已 CORRECTION 過 eid 前綴，本線零改動。

**G2：done 位接持久化欄 QuestFlags**（斷線重登保留）
- 完成改寫入 `e.QuestFlags`（持久欄，types.go:430；store_impl.go:1944 SaveCharacterQuests 寫 questFlags column、:1780 unmarshalCol 讀回；server_login.go:2602 登入投影 QuestFlags: c.QuestFlags）——roundtrip 全鏈現成，零新增持久化碼。
- 刪 session-scoped `QuestDone []int` 欄（types.go 原 432-436）：
  - server_sync.go:1100 `questFlagsForPush`（全零→nil，保留「無 done 位不送 f2」規則；legacy [0,0] 污染列不觸發 f2）＋server_sync.go:1128/1145 兩個 login push 改推 `e.QuestFlags`。
  - server_dialog.go:248 NPC 供應過濾改 `questDoneBit(e, q)`（server_sync.go:1112，位圖讀取）。
- ORIG 無 QuestDone list——位圖就係唯一 done 狀態，本線把 go-re 收斂返 ORIG 模型。

**G3：移除 0x59 QuestDataUpdate 多送幀**（server_quest.go:326-329 註釋釘位）
- 對照 72 report §5＋ORIG onQuestCompleteIE.c：完成路徑 = pushQuestList(:267)/clearQuestHenshin(:282)/f2(:341)/cash(:400)/exp(:434)/BuildFinishQuest(:506)/consumeItems(:572)/grantItems(:593)——**無任何 QuestDataUpdate**。舊 `BuildQuestDataUpdate(eid,qid,2,{1:1},…)` 已刪（原 server_quest.go:315-316）。

**G4：移除 chain-next auto-offer**（同上註釋釘位）
- ORIG 完成路徑無 NPC dialog push；舊 `NextInChain→BuildNpcDialog(継続任務:…)` 已刪（原 server_quest.go:317-321）。`questdata.NextInChain` 本身保留（dialog 供應鏈＋key0 測試工具仍用）。

唔動：G5（accept gate 回覆方式）、G6/G7（供應邏輯重構）——另案。

## RED→GREEN 測試原件

RED（基準 cb749d8＋新測試，生產碼未改）：
1. `go test ./internal/server -run TestQuestCompleteKeyedDownlinkReachesLoopback` → FAIL：`completion frame 0 missing on loopback … want inner f2000802…`（f2 缺；captured 7 幀內含舊 0x59/dialog）。
2. quest_flags_test.go（新三測試）→ 編譯紅：`undefined: questDoneBit`。

GREEN（生產碼落地後）：
- 6 條目標測試全 PASS（TestQuestCompleteFlagBitmapPush／TestQuestFlagPersistRoundtrip／TestQuestDoneBitReadsBitmap／TestQuestCompleteKeyedDownlinkReachesLoopback／TestCompletedQuestNotReOffered／TestQuestCompleteLevelsUpOnExpThreshold）。
- Golden：1301→slot40 bit21 (0x200000)、陣列長 41（families.csv 真實 f2 幀位），與 questFlagSlots 時代 golden 一致；+1302→0x600000 由既有對照涵蓋。
- 全量：`go test ./... -count=1` → **exit 0，25 packages ok，0 FAIL**（log：worktree `src` 一次實跑；首次全跑僅 `TestD1TurninHeaderless81` 紅——該測試釘住舊合約「turn-in 後 QuestFlags 空」，按 G1 新合約更新為 41 word/slot40=0x200000 後轉綠；D1 原意（len(body) stub 污染不得出現）由新斷言繼續涵蓋）。
- `go vet ./...` → 乾淨；`gofmt -l` → 本線新改動檔（types.go＋三個測試檔）乾淨；server_quest.go/server_sync.go/server_dialog.go 三檔 gofmt-dirty 係基線已有（`git show HEAD:<file> | gofmt -l /dev/stdin` 實證 base-dirty，註釋 reflow 風格，非本線引入），按「gofmt 只修新改動」慣例不整檔重排。

## 修改檔案（+159/-74，8 檔）
| 檔 | 改動 |
|---|---|
| src/internal/server/server_quest.go | G1 位圖＋f2 push；G3/G4 刪兩幀（:308-330） |
| src/internal/server/server_sync.go | questFlagSlots→questFlagsForPush＋questDoneBit；兩 call site 改推 QuestFlags（:1100-1146） |
| src/internal/server/server_dialog.go | 供應過濾改位圖讀取（:228-252） |
| src/internal/server/types.go | 刪 QuestDone 欄 |
| src/internal/server/quest_flags_test.go | 新三測試（位圖 golden／f2 推幀／持久化 roundtrip／questDoneBit） |
| src/internal/server/server_quest_key0_test.go | 完成路徑 key0 測試改釘 f2+Finish、0x59/dialog 缺席 |
| src/internal/server/quest_levelup_done_20261229_test.go | QuestDone→位圖設定 |
| src/internal/server/four_defects_20261228_test.go | D1 斷言更新為 ORIG 位圖（污染防護保留） |

## 部署候選說明
- Base 即 r4 候選樹 cb749d8；本分支為 r4 候選的**追加候選**：審計通過後可 merge 入 r4 候選樹（與其他 lane 逐條獨立 review，勿 batch merge），再按現行部署配方部署 235。本線未部署、未掂 r4 在線服務、未 push。
- 部署後需真機回歸：T01 場景（accept 1301→完成→NPC 應不再供 1301）＋斷線重登 done 位保留＋客戶端接 f2 後任務日志顯示（Vincent 視覺終審）。

## NOT_RUN
- make gate／parity gate：NOT_RUN（需 183 tunnel＋live psql；本線未觸協議抽取面，parity 面無交互）。
- 真機（客戶端）回歸：NOT_RUN（紅線：本線唔掂 VM／在線服務）。
- golden capture 對照（f2 幀 vs families.csv 逐 byte）：單元級以 golden bit 位＋既有 builders 測試涵蓋；capture 級對照未跑。

## 風險
- 1301 以外鏈任務完成後 f2 陣列長度隨 max slot 增長——與 ORIG 相同（grow to slot+1），但 go-re 未見 slot>40 樣本；首次高 qid 完成時線形屬推論。
- legacy questFlags=[0,0] 列在下次完成時被 copy-grow 保留前導零 word——與 ORIG grow 語義一致，無需清洗。
