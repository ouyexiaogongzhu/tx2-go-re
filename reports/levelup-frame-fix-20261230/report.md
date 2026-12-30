# levelup-frame-fix：BuildLevelUp→0xBD/0x2D＋BuildLvPropUpdate→0xC1（升級顯示修復）

日期：2026-12-30｜Lane 77｜分支：proto/levelup-frame-fix｜基線：cb749d85f3c686f20990d95c754ed6fb24911a4f（r4 候選）
CF gate: levelup-frame-fix count=1 opposing=true（cfgate 實跑）
　→ opposing 命中＝pk-81135520 本身（lane 73 台帳兼支持證據，非反向結論），已 `cfgate.py --override` 記明後開工。
契約⑮：ORIG 證據＝tw2106serverc-v1.1 偽C（pk-81135520 lane 73 切解）；工作樹內改＋測試，唔掂在線 r4、唔 push、唔部署、唔掂 protocol.json／主 checkout、唔寫 CF（約束優先，收尾 CF record 留主線補）。

## 1. 修復內容（ponytail 最小 diff）

| # | 修改 | 檔:行 | 內容 |
|---|------|-------|------|
| 1 | BuildLevelUp 幀形 | internal/protocol/builders_b.go:499 | msg **0xBD**（mthAvatarChannel）＋sub **0x2D**（bdSubLevelUp），body [u32 eid][u8 0x2d] 零荷載；替換錯嘅 0x70＋[eid][u32 lv]（BuildEntityClientMethodSub 復用既有 0xBD family builder，無新抽象）。註解由「Inferred (no decompile)」改引 ORIG pushLevelCurve.c:140（fn @0x9a0320，g_19d6b48=0xbd／g_19d7058=0x2d，config--init.c；R240SmokeForTest @0xa9e780 逐 byte 斷言佐證）＋記 **CORRECTION 2026-12-30** |
| 2 | BuildLvPropUpdate 幀形 | internal/protocol/builders_b.go:511 | propType **1** → msg **0xC1**，值 **1B u8**（`[]byte{byte(level)}`，u8 截位）；替換錯嘅 propType 0x29→0xE9＋4B。ORIG：pushLevelCurve.c:103 BuildAvatarPropUpdate(eid,1,&lvByte,1,…)（fn @0x8113a0）；旁證 BuildLvPropUpdate@0x8115a0 body=[u8 lv]。exp 對照（0x28→0xE8 4B）不動＝反例確認框架啱只係 level 兩條猜錯。**CORRECTION** 已記註解 |
| 3 | 常量 | internal/protocol/methodids.go:67 | 新增 `bdSubLevelUp = 0x2d`＋subID 表註釋行；mthLevelUp 0x70 註釋改 RETIRED（:98-100） |
| 4 | 反向閘註釋 | internal/protocol/reverse_gate_test.go:86,95,106 | 0x70／0xE9 條目改 RETIRED 文本、新增 0xC1 條目（非靜默換，逐條列明） |
| 5 | 接線 kill path | internal/server/server_gameplay.go:324-325 | 順序對齊 ORIG（applyExpGain @0xa26660 §1.3）：**0xC1 level prop 先、0xBD 通知後**（原順序倒轉）；觸發條件＝curve walk 只在 lv 遞增時發（＝ORIG newLv>oldLv guard，pushLevelCurve :51），無需新 gate |
| 6 | 接線 quest path | internal/server/server_quest.go:300-301 | 同上順序修正；LvPropUpdate 維持帶 ChannelKey（與旁邊 exp push 一致） |
| 7 | 接線 GM path | internal/server/server_gmchat.go:551-552 | 同類順序修正（GM level 指令，同族一致性） |

world entry／sync 路徑（server_login.go:3792、server_sync.go:1060、server_grid.go:136）經 builder 修正自動變 0xC1 1B——與 server_grid.go:136 既有註釋「ORIG body=[u8 lv]」一致，屬修正紅利非額外改動。

## 2. 測試（RED→GREEN 實跑）

新增（byte 級 golden，對照 ORIG R240SmokeForTest 斷言形）：
- `internal/protocol/levelup_frame_fix_20261230_test.go`：TestBuildLevelUpNotifyFrameBD2D（逐 byte：`b801 00000000 bd 0005 [eid LE] 2d 00000000`）、TestBuildLevelUpCarriesNoLevelValue（lv1≡lv99 幀相同＝零荷載）、TestBuildLvPropUpdateC1OneByte（`…c1 0005 [eid] 07…`＋u8 截位 257→0x01）
- `internal/server/levelup_frame_order_20261230_test.go`：TestApplyExpGainLevelupFrameOrder、TestQuestCompleteLevelupFrameOrder（loopback 捕幀：0xC1/0xBD 都在場且 C1 先於 BD）

**RED（修正前實跑）**：
- protocol 3 測 FAIL——實帧 `b8010000000070 000c [eid][u32 lv]…`／`…e9 0008 [eid][u32 lv]…`（正係被證偕嘅舊形）
- server 2 測 FAIL——`ORIG order violated: 0xC1 level prop must precede 0xBD notify (c1=2 bd=1)`（kill）／`(c1=3 bd=2)`（quest）

**GREEN（修正後實跑）**：protocol 3/3 PASS、server 2/2 PASS。

**全閘（wt-lfix src 實跑）**：
- `go build ./...` OK；`go vet ./internal/...` 零輸出；gofmt：兩個新測試檔 `gofmt -w` 後 clean（註：builders_b.go／methodids.go／server_gameplay.go 等 gofmt -l 命中係 base commit 已有嘅 go1.26 重排噪音——base 版同檔實測一樣命中，非本 diff 引入，未動）
- `go test ./internal/... -count=1`：**EXIT=0，19 pkgs ok，0 FAIL**（含 protocol 反向閘 TestReverseGateDownlinkIDsSubsetOfGolden、golden169、quest/kill 既有迴歸釘）
- golden movecap 閘 TestMovecapReplayOpRecognition：**PASS，8399/8399 parsed，badEnvelope=0**（＝lane 67 r4 候選基線 8399/8399，零退化）

## 3. golden 對照結果

goldenDownlinkIDs 白名單**有 0xC1、無 0x70／0xE9**——舊幀形從來唔喺 golden corpus 入面（0x70/0xE9 只係 decompCitedIDs 註釋條目），所以本修正**零 golden 矛盾**，仲由白名單外移入白名單內（0xBD 已有條目、0xC1 golden+decomp 雙憑據）。無樣本需要逐條列差異；decompCitedIDs 0x70/0xE9 條目已改 RETIRED 註釋留檔。

## 4. 部署候選說明

- 本分支 base 就係 r4 候選 cb749d8，diff 自包含（7 檔：2 builder 檔＋1 常量檔＋1 閘測試檔＋3 發送點＋2 新測試檔；**零 protocol.json、零新抽象、零 schema 改動**）。
- 五閘（src 全測／vet／gofmt 新檔／movecap golden／反向閘）全綠，可作 r4 部署候選增量；部署前建議補一次 live 升級幀捕包驗證（NOT_RUN，見下）。
- 修復效果：升級時客端會收到 0xC1 u8 等級＋0xBD/0x2D 通知幀（T01 症狀「lv=2 已 persist 但畫面無升級」的 wire 根因）。lane 73 已證缺呢兩條幀**唔會**觸發斷線彈窗，只係顯示唔同步——本修正唔預期改變斷線行為。

## 5. 與 76 線合併順序建議

1. **先併 lane 77（本線）**：diff 細、自包含、base 已係 r4 候選；levelup builder 幀形以本線為 canon。
2. lane 76 之後 rebase／merge 喺本線之上；若 76 有掂 BuildLevelUp／BuildLvPropUpdate 呼叫點，衝突面只限 server_gameplay.go:324-325／server_quest.go:300-301／server_gmchat.go:551-552 三個發送點，取本線順序（C1→BD）。
3. 合併後重跑 `go test ./internal/... ＋ TestMovecapReplayOpRecognition` 兩閘即夠（本線已證基線零退化）。

## 6. NOT_RUN

- 實捕封包驗證（離線修復線，禁動在線 r4／VM；ORIG 側證據已由 lane 73 偽C＋R240 自測釘死）
- pushCurveOnly ORIG 33-call 全函數對照（lane 73 已記未驗，本線無觸及）
- 28928 全量 golden tsv 重放（本樹現行閘為 movecap 8399；28928 屬 lane 整合線 corpus，唔喺本 worktree）
- CF 收尾 record（約束「唔寫 CF/MCP」優先，留主線補寫）

## 7. blocker

無。
