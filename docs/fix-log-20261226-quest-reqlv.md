# fix-log：questdata local_id 命名空間碰撞（quest:1301 被 school:1301 覆蓋）

日期：2026-12-26｜分支：fix/quest-reqlv（自 integration/w3-20261224 @ 1f59f0a）｜主機：235

## 症狀

玩家實機（char="G2P678625" lv=1）能與 NPC 對話但接不了任務。日誌
`run/cluster-manual-1f59f0a.log`：

```
21:43:46.796450  npc interact wire=0x113d51 quest="东海来客"
21:43:46.796473  quest accept: level gate q=1301 req=10 char="G2P678625" lv=1
```

## 根因

`src/internal/questdata/chains.go` 的 `loadChainsLocked` 只按 `n.LocalID` 作鍵寫入
`chainNames/chainReqLv/chainNext/chainPrem`；`data/quest_chain_graph.json` 中同一
local_id=1301 有兩個節點：

- `quest:1301`（东海来客，req_lv=1）
- `school:1301`（云游，req_lv=10）

JSON 節點順序讓 school 行後寫入覆蓋 quest 行 → `ReqLv(1301)==10`；
`server_quest.go:89` 的 level gate `rl > e.Level+2`（10 > 3）拒掉 lv1 角色。
`Name(1301)` 同理回傳「云游」而非「东海来客」。

## 修法（最小 diff，不改呼叫方介面）

`loadChainsLocked` 改兩輪載入：第一輪只處理 `prefix=="quest"` 行並記錄 claimed
local_id；第二輪處理 ring:/school: 行，僅填無 quest 行認領的 id。效果：

- 冲撞 id（多 prefix 共存）：quest:* 行勝出（name/req_lv/next/premises）。
- 僅有 ring/school 行的 id（2481 個）：維持原值，行為不變。
- 呼叫方（server_quest.go / server_dialog.go）零改動。

## 測試（先紅後綠）

| 測試 | 修正前（紅） | 修正後（綠） |
|---|---|---|
| `questdata.TestChainPrefixCollisionQuestWins`（新，chains_prefix_test.go） | `ReqLv(1301) = 10, want 1` | PASS |
| `server.TestQuestAccept1301Lv1NotGated`（新，server_quest_reqlv_test.go） | `ReqLv(1301) = 10` → gate 拒 | PASS（lv=1 接受 1301） |

全套：`cd src && go build ./... && go test ./internal/questdata/... ./internal/server/... -count=1`
→ questdata ok；server 僅基線紅 `TestCheckBoatsLoopBodyGolden`（1f59f0a 上即紅，與本修無關）。
既有 `TestQuestAcceptReqLvGate`、`TestItemSlotSemantics` 等全綠。
`tools/golden_registry_gate.py` → EXIT=0。

## 冲撞統計（data/quest_chain_graph.json @1f59f0a）

- 節點總數 5848；distinct local_id 3838。
- 同 local_id 跨 prefix 冲撞：**1665 個 local_id**（涉及 3675 節點）。
  組合：quest+school 1012、ring+school 308、quest+ring+school 345。
- 有 quest 行的 local_id 1357；僅 ring/school 的 2481（不受本修影響，值不變）。
- 受影響 quest:* qid：1357 個中 1357 全數曾受覆蓋風險；實測 ReqLv 被覆蓋者為
  與 school/ring 同 id 的 1357 個 quest 行（含 q=1301）。

## 回滾

`git revert <commit>` 或 `git checkout 1f59f0a -- src/internal/questdata/chains.go`
並刪除兩個新測試檔；無資料檔／protocol.json／golden 變更。
