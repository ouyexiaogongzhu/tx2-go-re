# fix-log 2026-12-26 quest key0 residual（keyed session 的任務下行被 KEY0 GATE 靜默丟棄）

審計依據：`reports/inworld-fix-audit.md` §2 漏項 L2（ddd62d6 修了 headerless accept，
但同類 key0 下行尚餘三處未修）；gate excerpt `reports/gate-excerpts/key0.txt`。
branch `fix/quest-key0-residual`（基於 510031e）。

## 邏輯
- 根因：KEY0 GATE（`server_core.go:449`，predicate `server_core.go:496`）對
  `ChannelKey != 0` 的 session 丟棄一切 zero-key reliable 信封
  （`len≥6 && pkt[1]==0x01 && pkt[0]∈{0xb8,0x9c,0xbc} && pkt[2:6]==00000000`）。
  questAccept（ddd62d6）已改帶 channel key，但同一 class 的其餘任務下行發送點
  仍把 key slot 填 0 → keyed 玩家收不到：完成獎勵（cash/exp）、finish、
  progress(state=2)、鏈任務對話、擊殺進度、任務清單推送。
- 數據佐證：golden-1222 共 40,967 下行幀、key0 佔 0 幀——ORIG 伺服器從不發
  key0 下行；真機 ghost push（session key 5bec55ec、幀 key 00000000）使客戶端
  ~2s 後 C0000005@0x460CB3（gate 註釋原文）。故「帶 key 的 session 收到 key0
  幀」既收不到也不合法。
- 修法（3 檔 10 行改動，ponytail 最小 diff；每處僅把 `uint64(e.Sess.ChannelKey)`
  填進對應 builder 的 key 參數，對參 questAccept 既有形）：
  - `server_quest.go` questComplete：`BuildCashPropUpdate` a5(:259)、
    `BuildExpPropUpdate` a5(:265)、`BuildFinishQuest` a6(:275)、
    `BuildQuestDataUpdate` state=2 a6(:276)、`BuildNpcDialog` 鏈任務 a6(:280)。
  - `server_d2d3_questkill.go` creditSceneKill：`BuildQuestDataUpdate` a6(:208)。
  - `server_sync.go` pushQiXingReliveQuest(:774)／pushQuestList(:787)：
    `BuildQuestsPropUpdate` a5。
- 範圍：只動 inworld keyed session 的遊戲通道下行；pre-login／charlist 不動；
  無 key session（gate 不 arm，key0 clientInterface 幀合法）不受影響；
  未新增抽象／選項／設定。
- 非本次改動：questAccept(`server_quest.go:103`) 與 pushQuestListReal(:329)
  在 HEAD 已帶 key（ddd62d6），未重複修。

## 數據
- key slot 映射（審計 §2 已核對）：`BuildFinishQuest`/`BuildAcceptQuest` a6→core
  a4、`BuildQuestDataUpdate` a6→core a5、`BuildCashPropUpdate`/`BuildExpPropUpdate`/
  `BuildQuestsPropUpdate` key 走 a5——均落 frame[2:6]（b801 header key slot）。
- 測試用 channel key `0x5bec55ec`：取自 gate 註釋的真機 sid=36145 key，非任意值。
- ReqLv gate 語義（`server_quest.go:89`）：`rl := questdata.ReqLv(qid)`，
  `rl > 0 && e.Level > 0 && rl > e.Level+2` 時拒接（閂上）；其餘放行。

## 測試（TDD 紅→綠；新檔 `server_quest_key0_test.go`，loopback UDP 捕幀、位元組級斷言）
- `TestQuestCompleteKeyedDownlinkReachesLoopback`：finish＋progress(state=2)＋
  鏈任務 dialog 三幀位元組級到位、無 key0 形幀逃逸（`dropKeyZeroEnvelope` 全檢）、
  quest 自 `e.Quests` 移除。真實 quest_chain_graph 數據選鏈任務（優先帶 cash/exp）。
- `TestQuestKillProgressKeyedDownlinkReachesLoopback`：creditSceneKill 進度幀到位。
- `TestSyncQuestPushesKeyedDownlinkReachesLoopback`：兩支 push 恰 2 幀、皆 keyed。
- `TestQuestAcceptReqLvGate`（pin 測試，無行為改變；補審計指出的 gate 無測試覆蓋）：
  lv=1／req=10 → 拒接（0 幀、不持有）；lv=rl-2 → 放行（keyed accept 幀、持有）。
- 實跑（235，`/home/vincent/rea-work/tx2-go-re-wt-key0/src`）：
  - `go build ./...` OK。
  - 綠：`go test ./internal/server/ -run "Key0|Quest" -count=1 -v` → 4 支新測試
    全 PASS（含既有 quest 測試 8 支 PASS）。
  - 紅：`git stash push` 3 檔修正後同 pattern → 3 支 downlink 測試 FAIL
    （`completion frame 0 missing (captured 1)`／`kill-progress frame missing
    (captured 0)`／`want exactly 2 keyed pushes, captured 0`——key0 幀被 GATE
    丟於 wire 前，loopback 收不到，非假紅）；`TestQuestAcceptReqLvGate` 於 HEAD
    亦 PASS（accept 路徑 ddd62d6 已修，屬預期 pin）。`git stash pop` 還原無損。
  - 回歸：`go test ./internal/server/... -count=1`（35.7s）唯一 FAIL＝
    `TestCheckBoatsLoopBodyGolden`（GoldencheckBoats_test.go:346，
    `empty_npcs: insertion-sort branch = false, want true`）；stash 後於 HEAD
    單跑同 FAIL → 既有基線紅（aed3830 自報、審計 §5 機械歸屬），與本 diff
    零檔案重疊。
- `protocol.json` 未改動。

## 風險／殘留
- `server_sync.go` 尚有多處 0-key rawSend（:643/:728/:882 等 CashProp/LvProp/
  EntityProperty 族）：若其 builder 產 b8/9c/bc 信封則同被 GATE 丟——審計 L2
  僅列 quest 三處，不在本工單範圍，留待獨立盤點。
- live 真機重播未跑（本 run 無 tap）；現有證據為 loopback 位元組級＋紅綠，
  live 效果同審計 §2 口徑 INCONCLUSIVE。
- 未知 ReqLv 任務無等級閂（審計 §2 既有數據完整性問題，未動）。
