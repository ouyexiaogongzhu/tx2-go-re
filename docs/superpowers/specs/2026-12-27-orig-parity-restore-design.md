# Go 服務復刻 ORIG 級｜設計與分波路線（2026-12-27）

> 規格文件（spec）。本檔不動 protocol.json／golden／客戶端協議；各波另寫實作計劃。

## 目標
讓 tx2 Go 服務在可觀測、可驗收的範圍內達到 ORIG 行為水平：玩家可見功能（登入→進世界→場景／坐騎／戰鬥／任務／技能／背囊商店／土地房屋／拍賣／社交）逐項可玩、可保存、可重登、可對證 ORIG；新手問題一律照六步工作流（OBS 取證→family_parity 對族→ORIG 對質→反例→GLM 最小 diff→Qwen4 獨立審計→合入重建重啟→新 run 驗收）。

## 現狀基線（235 實檔量測）
- 協議 builder：98/98 對 golden byte-exact（docs/golden-169-coverage.md）；dispatch IE 50/50（re/dispatch-parity.tsv）。
- 符號層：Go↔ORIG 0.872；HOT gaps 109；STUBBED 470；MISSING 347（docs/parity-report.md）。
- protocol.json：36 uplink（33 有 handler）；145 downlink（107 class=unknown、僅 3 有 handler）；全部 inferred、0 verified；defect 1（b801 ghost）。
- 實機：登入→選角→進世界→過圖→重登為現有範圍；0xA6 NPC 對話崩潰根因已定位（server_dialog.go:141 key 槽 0 被 KEY0 GATE 丟 companion），修復審計中。
- golden 語料：capture/golden-session-1222（72054 幀）＋ short_37（37 session／3278 幀）＋ attr。

## 邊界
- 不改 protocol.json、golden/*、密封標答、客戶端；不新增外部依賴（Python 只用 stdlib，Go 只用 stdlib／既有依賴）。
- 新增協議形／新功能要另開決定並留證據；無契約者依雙軌分級：A（有 golden／ORIG 對照）＝相容復刻；B（只有客戶端契約）＝隔離領域測試，不標原版；C（無契約）＝不做。
- 單側觀測候選 status=inferred；未實跑不報 PASS；缺證據 verdict=INCONCLUSIVE。
- 治理：DeepSeek 管理／分析／審核／台帳（不寫交付碼、不自批）；GLM 實作（獨立 worktree，先紅後綠，最小 diff）；Qwen4 唯讀獨立審計；正式放行與實機驗收歸 Vincent。

## 單一進度真相：ORIG 復刻台帳
`docs/orig-parity-ledger.md` 由 `tools/parity_ledger.py` 從 protocol.json ＋ `docs/orig-parity-domains.json` 生成，每列＝族 key（up/down）→ 域與玩家功能 → class → Go handler 指向 → status（inferred／verified）→ 證據。每張票、每個 commit 後重生；`--check` 不允許域未歸屬（unclassified）。

## 域（8 域 + unknown）
world（場景／進世界／物體／過圖）、move_mount（移動／坐騎）、combat_monster（怪物／戰鬥／掉落）、npc_quest（NPC／對話／任務）、skill_attr（技能／屬性／稱號）、item_shop（背囊／裝備／商店／倉庫）、land_house（土地／房屋）、auction_social（拍賣／擺攤／郵件／隊伍幫派）。證據不足時可填 unknown 但須附 reason 與 evidence。

## 分波路線（每波另發一份 superpowers 實作計劃）
| 波 | 內容 | 完成判準 |
|---|---|---|
| P0 台帳 | parity_ledger 工具＋域對照表＋分類 107 個 unknown downlink＋parity_gate 嚴格閘 | ledger --check 0 unclassified；每族有域與證據；gate 在 real run 上實跑 |
| P1 進世界穩定 | 0xA6 修復上線、extras=0 週期化、fixture 角色取證修正、5 條主線 abc 全綠 | 新 run family_parity extra=0、facts/span 有記、Vincent 上機目視通過 |
| W1 場景／移動／坐騎 | 進圖物體齊全、過圖、上落坐騎移動、重登位置 | 每功能走完六步；域內族 live verified（雙源同形）|
| W2 戰鬥／怪物／NPC | 對話、接交任務、打怪、死亡重生、掉落拾取 | 同上 |
| W3 技能／任務／裝備商店 | 學技能施放、任務進度保存、裝備穿戴、背囊、商店買賣、倉庫 | 同上 |
| W4 土地／拍賣／社交 | 土地房屋、擺攤／拍賣、郵件、隊伍／幫派 | 同上 |
| GM（並行）| 切片① tw2gm 9 proxy、②mon tab、③7 小 tab | 每片獨立驗收 |
| P3 符號 parity | HOT 109→0 → STUBBED 470 → MISSING 347 burn-down | parity 0.872 → 0.95 |

## 每功能完成定義（DoD）
族已歸屬並標域；ORIG 對質（GoReSym/decomp/unstrip/aoci/map）有 file:line；先紅測試；GLM 最小 diff；Qwen4 審計 PASS（自己重跑）；合入；重建 8 binary；重啟新 run；`parity_gate --run <id>` PASS（extras=0）；facts 行＋span 出現；abc 回歸案例＋fix-log＋CF record；protocol.json 對應族可在雙源同形後升 verified（僅限該族欄位，本人不改 golden）。

## 指標
time-to-root-cause、首次審計通過率、extras=0 連續 run 數、family verified 數、parity 分數、HOT gaps、盲測 27/27、Vincent 實機通過。

## 風險
- 107 unknown 中部分域（坐騎／土地／拍賣）golden 1222 未必覆蓋 → 走 ORIG 對質或補 golden 採集；判不出就依雙軌 B/C，不把自創規則標原版。
- golden/short_37 與 long_1222 覆蓋範圍不同：族 key 來自 long_1222，短 session 的形只作變體證據。
- 現有工具誤報：framelog 同毫秒交錯（假 extra）、uplink[4].inner0 直方圖非正式族、len-in-key 新 len 列 extra — 判定前先排除。
