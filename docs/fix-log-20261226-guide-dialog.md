# fix-log 2026-12-26 guide-dialog（商人/技能 NPC 點擊無反應：headerless-0x80 len4 rescue ＋ onGuideUse 開對話）

## 根因（兩層，兩層都要修才會有反應）
- 實機：進入世界後點商人 NPC（王得力，江南 placeId=135，SystemTrader／商人，guide eid `0x210087`）完全無反應。
- 第 1 層（拆包）：客戶端點 guide 範圍 NPC 送的是 headerless compound `[id=0x80][len u16 BE=0x0004][eid u32 LE]`（21:55:44.830 frame `b8 01 c3 0c 85 32 80 00 04 87 00 21 00 03 01 …`）。`server_login.go` 的 `headerless-0x80-rescue` 只特判 `00 06`，len=4 落入 lenient `[id][len u8]` 拆成 phantom `IE{0x80,len=0}` → `onAcceptQuestIE: short body len=0`，下一 byte `04 87` 再拆成 phantom `IE{0x04,len=135}` → `unknown IE 0x04 len=135`。use payload 進不了 dispatch。
- 第 2 層（行為）：即使拆包正確，`routeIE80` 把 `0x210000-0x210FFF` 導到 `onGuideUse`（`server_login_g.go`），但它是 stub（只 log ＋ ack `clientInterface(0x05)`），不開對話。而現成的 `onNpcDialogC2S` 對話路徑要 IE 0x23 觸發——客戶端點 NPC 只送 0x80 use，guide 分支自己沒接。
- 鍵空間反例（修正派工單假設）：guide eid 低 12 位是 npcdata **placeId**（135=王得力），不是 `npcdata.BySpawnID` 的鍵——王得力 `clientIndex=122`，全 dataset 無任何 row `clientIndex=135`，`BySpawnID(135)` 會找不到（或找到別圖的錯 row）。故 row 以「玩家所在 space 內掃 placeId」取得（`guideSpawnByPlace`），family 由 row.Function（商人→shop／技能师傅→skill）走既有 `npcDialogOptions`。

## 修法（ponytail 最小 diff，3 檔 +63/−8 ＋新測試檔）
- `server_login.go`：`headerless-0x80-rescue` 泛化支援 len=0x0006 與 len=0x0004（`recLen=ieRegion[2]`，`end=3+recLen`，body=`ieRegion[3:end]` 交 `dispatchIE` case 0x80）；len6 語義逐位元組不變（含 dropped-tail evidence log，`op` 取 `ieRegion[end]`）。
- `server_dialog.go`：`onNpcDialogC2S` 開對話尾段抽成 `sendNpcDialogOpen(sess,e,spawnID,row)`（family options＋dialogGreeting＋`BuildNpcDialog2Text` 0xA6＋`BuildNpcDialog`＋`npc dialog:` log），0x23 路徑行為逐位元組不變；不導新抽象。
- `server_login_g.go`：`onGuideUse` 在 `isGuideEIDBodyLen(body)` 且有 world entry 時：`placeID=eid&0xFFF` → `guideSpawnByPlace` → faceable＋`sendNpcDialogOpen`；找不到 row 退回原 stub ack（Signal++ 行為保留）；補 `ZwordPortWiring()`（與 0x23 首次 NPC 互動同一契約）。
- 未做（後續票）：商店交易頁/選項點擊路由（`npcDialogAnswer` 接 guide 路徑）、`server_dialog.go:129` `BuildNpcDialog(...,0,0)` 帶 key=0 會被 KEY0 GATE 丟棄（既有 0x23 路徑同病，0xA6 內含 options 不受阻，本次不改發送形）。

## 測試（先紅後綠，`b8_guide_dialog_test.go` 新增）
- RED（修前）：`TestB8GuideUseTraderOpensDialog`／`TestGuideUseSkillMasterOpensDialog` 均 FAIL，逐字重現實機 log 對 `onAcceptQuestIE: short body len=0`＋`unknown IE 0x04 len=135 count=1`。
- GREEN（修後）：
  - 王得力 frame（15B 擷取前綴 verbatim＋合成尾）→ 無 phantom log、進 `onGuideUse len=4`、log `npc dialog: place=135 role="王得力"`、0xA6 幀 byte-exact 落 loopback、shop family 選項（打開商店/購買 #）。
  - 華西柳（`eid=0x210001`，placeId=1，SkillMaster）→ `npc dialog: place=1 role="华西柳"`、選項含「學習技能」。
  - 既有 len6 quest-accept rescue `TestB8QuestAcceptHeaderless` 仍 PASS。
- 全套：`cd src && go build ./...` OK；`go test ./internal/server/... -count=1` 唯一 FAIL＝基線紅 `TestCheckBoatsLoopBodyGolden`（與 1f59f0a 基線同，可擸）。
- golden gate：`python3 tools/golden_registry_gate.py <frames.json>` → `OK: 181 families match … sha d8c16d73… 72054 frames`（新 worktree 無未追蹤 frames.json，指主線路徑唯讀核對；protocol.json/golden 未動）。

## 交付
- 分支 `fix/guide-dialog`（worktree `~/rea-work/tx2-go-re-wt-guide-dialog`，基 `integration/w3-20261224@1f59f0a`）。
- 變更：`src/internal/server/server_login.go`（+18/−8）、`server_dialog.go`（+12）、`server_login_g.go`（+33）、新檔 `b8_guide_dialog_test.go`（約 130 行）。
- 未 push、未 merge、未重建/重啟 cluster（主線工作樹與運行中 cluster 未動）。

## 風險與備援觀察點
- 若客戶端對 0xA6 文字頻道不彈對話窗（只認 `BuildNpcDialog` entClientMethod 幀）：觀察 cluster log 的 `npc dialog: place=…` 行有無對應 client 重送 0x80 use；備援是把 guide 路徑的選項改走 stall/shop 幀（`server_stall.go:284` 既有招呼語＋stall_open 形）。
- keyed session 下 `BuildNpcDialog` 幀被 KEY0 GATE 丟棄（key=0，見上「未做」）——0xA6 仍到達且內含 options；若實機對話無選項按鈕，先查 `key0-drop` log 行。
- `guideSpawnByPlace` 以「玩家 space 內第一個 placeId 命中 row」為準；若同 space 出現重複 placeId（現 JSON 無），取到的 row 可能非點擊的那個——觀察 `role=` log 與點擊對象是否一致。
- len4 rescue 僅接受 `[80][00 04]`／`[80][00 06]` 開頭；其他 len 值維持 lenient 拆包，若日後出現新 len 形再泛化。
