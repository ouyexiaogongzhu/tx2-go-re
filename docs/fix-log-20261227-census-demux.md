# fix-log 2026-12-27 — golden_census 0x80 平表 demux（stall_open／intonate_start／loginReply）

## 根因
`tools/golden_census.py` 下行分類走 `FRAME_NAMES` 平表（`0x80: "loginReply"`），
`classify_down` 的 9c01 分支只按 `pkt[6]` 查表，不看封裝與 body 長，於是
`9c01|80|30`（商店 stall_open）、`9c01|80|33`（intonate_start）與 plain `0080`
真 loginReply 全被灌成 `dispatch:loginReply`（status=inferred）。誤標源為
census 生成腳本，go-re 服務端源碼無涉。

## 證據
- `tx2/reports/obs-v3.2/shop-frames-verify.md` §1–§2（GLM 唯讀取證票，2026-12-27）：
  - `9c01|80|30` body 12B＝`[eid u32 LE][NPC_NO u16 LE][page u8][RATIO f32][ITEM_INFO u8]`，
    與 `protocol/build_stall.go:163-175 BuildStallOpen` 逐欄對齊；6/6 幀 npcNo
    與其後 0–7s ORIG `[玩家买入] placeId` 對窗一致。
  - `9c01|80|33` body 15B＝`[tgt u32][src u32][skill u16 LE][realm u8][cast f32]`；
    ORIG 日志兩處逐欄點名 `intonate_start(0x80) … 33B`（actions.md:2035、:2090）。
  - 真 loginReply 只在 plain 通道 `00800006…`（10B，world-entry-sequence.md:217,632、
    map-switch-sequence.md:421）。
- CF gate: censusdemux count=0 opposing=false（無前例，屬新問題；
  支持 pk-7bb0a872-b8ac-49e0-9bbb-f47ee2ed8b71 對白形狀取証）。

## 修法（最小 diff，僅 classify_down 9c01 分支）
op==0x80 時按 varlen `[80][len BE16]` 的 body 欄 demux：
body==12 → `dispatch:stall_open`；body==15 → `dispatch:intonate_start`；
其餘 body 長與 plain `0080` 通道維持 `dispatch:loginReply`。
族 key（`9c01|<op>|<len>`）不變 → R2 v1.1 家族計數正典（145/120）不受影響；
status 一律維持 `inferred`（R4），晉升待獨立 replay 核對。

## 紅→綠驗證（同一 worktree @ed982d7）
- 紅（修前）：三個合成幀（9c01 30B／9c01 33B／plain 0080）經 `classify_down`
  全回 `dispatch:loginReply`。
- 綠（修後）：同一三幀分回 `dispatch:stall_open`／`dispatch:intonate_start`／
  `dispatch:loginReply`；對 frames.json（sha256 d8c16d73…a47ad，72054 幀）全量重放，
  9c01 通道 0x80 recorded 計數＝stall_open 12／intonate_start 8（另 112 為
  15B ack 幀，先於 op 判定分流，不受影響），與 shop-frames-verify.md 逐項一致。

## 修前後計數對照（同基線 ed982d7，frames.json 72054）
| family key | recorded/logical | 修前 class | 修後 class |
|---|---|---|---|
| 9c01\|80\|30 | 12/6 | dispatch:loginReply | **dispatch:stall_open** |
| 9c01\|80\|33 | 8/4 | dispatch:loginReply | **dispatch:intonate_start** |
| 0080（plain） | 10/6 | dispatch:loginReply | dispatch:loginReply（不變） |

- 家族集合與全部 key 不變（逐 key 斷言）；變更族僅 2，且只動 `class` 欄；
  meta 完全相同。工具自檢（幀數/方向/邏輯去重/家族數 181＝36+145）全過。
- `python3 tools/golden_census.py /home/vincent/rea-work/tx2-go-re/capture/
  golden-session-1222/analysis/frames.json` → EXIT=0；重寫
  `golden-census-families.json`、`golden-w2-census.md`（二者非 sealed、非
  protocol.json／golden1222-entry.json，已先確認）。
- 未改 Go 碼／測試 → go 測試 NOT_RUN（本票範圍外）。未 push。

## 回滾
`git revert <commit>` 或還原 `tools/golden_census.py` 至 ed982d7 後重跑同命令即可
重生舊產物；commit 前狀態另存於 235 `/tmp/census-prefix-ed982d7.json|.md`。
