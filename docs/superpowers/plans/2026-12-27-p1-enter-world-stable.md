# P1 進世界穩定 — 實作計劃（superpowers plan）

> Spec: `docs/superpowers/specs/2026-12-27-orig-parity-restore-design.md`
> 台帳基準：`docs/orig-parity-ledger.md`（181 族 / 36 unknown，Qwen4 auditledger PASS）
> 前置：P0 三 Task 已併（`203ac09`）；`fix/keystamp @3d48043`、`feat/parity-gate` 待審計合入。
> 執行方式：每 Task 交 GLM 實作（獨立 worktree、先紅後綠、遵守 ponytail：最小 diff），Qwen4 唯讀審計，Manager 合入。

## Goal
新 run 登入→進世界通道乾淨（`family_parity extra=0`、`key0-drop=0`）、5 條主線活體回歸有客觀判定、fixture 角色取證固定、Vincent 上機一次通過。成功 = `parity_gate --run <id>` PASS 且五條主線全 PASS 且實機目視無斷線。

## 範圍邊界
- 不改 `protocol.json`／golden／密封標答；`status=inferred` 不升級；缺證據 verdict=INCONCLUSIVE。
- P1 只做「已存在功能的穩定性與可驗證性」，不新增域功能（屬 W1–W4）。
- 每張票引台帳族 key（`docs/orig-parity-ledger.md` 域小節）＋235 絕對路徑。

## 五條主線（P1 驗收案例）
| # | 主線 | 期望（framelog/facts） | 依據族（台帳） |
|---|---|---|---|
| M1 | 登入→選角→進世界 | 0080/0081/0082 uplink 決策有、downlink 進世界 bundle 齊（0005/0006/0007/0008/9c01|0a 各族） | world: 0080/0081/0082/0005/0006/0007/0008/9c01|0a|* |
| M2 | NPC 對話 0xA6 | 0xA6 文字幀與 companion b801 同幀帶 `sess.ChannelKey`（非 0） | npc_quest: a6（若台帳 key 名稱不同，以 ledger 為準） |
| M3 | 場景物件 full spawn | AoI 進場物件 9c01|0a 各族數量與 golden 範圍一致、無 key0-drop | world: 9c01|0a|48..80 |
| M4 | 移動／過圖 | chan98|33、0008 spaceData、000f leaveAoI 出現且 keyed | world: 9801|39、0008、000f |
| M5 | 重新登入（位置延續） | 二次 enterWorld 仍 keyed、extra=0、facts 行有實體決策 | world + npc_quest |

## Global Constraints
- 只改 235（全部命令經 `ssh desktop`）；不 push 由 GLM 做（Manager 合入後 push）。
- 先寫會紅的測試／判定器，再落最小修法；已知紅清單：`TestCheckBoatsLoopBodyGolden`（base 同紅）。
- 每個 Task 完成交付：fix-log（`docs/fix-log-20261227-*.md`，根因/數據分節）＋CF record＋commit。
- 18 個 env 由 `scripts/obs-run.sh` 出；Jaeger `127.0.0.1:16686`；aoci-code MCP `127.0.0.1:3001` 需 POST JSON-RPC（GET 回 405 非故障）。

---

### Task 1: 上線 keystamp＋登入 live 驗證（執行中，等 Qwen4 auditkeystamp）
**Files:** 無新碼；`docs/fix-log-20261227-keystamp.md`
**Steps**
- [ ] Qwen4 `auditkeystamp.md` PASS（或列 FAIL 項退回 GLM）
- [ ] Manager 合入 `fix/keystamp` → 重建 9 binary（8 cluster + tw2gm）→ 重啟 `obs-run.sh obs-<sha>`
- [ ] Vincent 上機登入（試用 fixture 角）；或 GLM 以既有 probe 走一封包流（不改客戶端）
- [ ] 驗收：`grep -c "key0-drop" run/cluster-manual-obs-<sha>.log` == 0（ghost 0x05 除外，寫明數字）；framelog 抽查 dak 0x63／聊天 0x8c／HP 0xef 出現且 pkt[2..5]==ChannelKey；`python3 tools/parity_gate.py --run obs-<sha>` → PASS
- [ ] `docs/STATUS.md` 更新 run-id 與數字；commit

### Task 2: 五條主線判定器 `tools/p1_mainline.py`＋`docs/superpowers/p1-mainline-cases.md`
**Files:** Create `tools/p1_mainline.py`, `tools/p1_mainline_test.py`, `docs/superpowers/p1-mainline-cases.md`
**Step 1（紅）** 測試以合成 framelog 行驗五案 M1–M5 判定：每案回 `PASS/FAIL reason=missing:<key>`；以 `run/framelog-obs-6bb39c6c.log` 實跑（應 FAIL：無 TX）
**Step 2** 實作：讀 framelog 行解析（重用 `tools/family_parity.py` 的 `parse_down`；uplink 族群以 key match），＋`key0-drop` 計數（排除 ghost 14B 0x05／18B 0x0b）＋`facts-ent-<run>.jsonl` 存在性；輸出 `P1 MAINLINE: PASS/FAIL M1..M5`
**Step 3** `python3 tools/p1_mainline_test.py` → OK；對 6bb39c6c→FAIL、對 30b456d→FAIL（extras 存在）
**Step 4** commit `feat/p1-mainline`

### Task 3: fixture 角色取證固定（試用 fixture 角）
**Files:** `docs/superpowers/p1-fixture-char.md`
**Steps**
- [ ] 讀 `characters` 表（MCP/game SQLite 工具或既有 probe）釘出一個試用 fixture 角：列出 id/name/level/位置與是否 hasChar
- [ ] 寫一頁「已知限制與如何使用」：登入帳密不落檔（[REDACTED]）；charlist 選擇流程；取證期望（M1 用）
- [ ] 若 charlist→enterWorld 期間出現 `entry_deny no_char`（e2e smoke 殘留 14 pass/12 fail 未查），先立 bug 票再修
- [ ] 更新 ledger feature 對應（不需改 status）

### Task 4: extras=0 週期化（每次重啟後自動閘）
**Files:** `scripts/obs-run.sh`（尾部提示）、`docs/obs-daily.md`
**Steps**
- [ ] `scripts/obs-run.sh` 啟動後印出 `tw2 verify: python3 tools/parity_gate.py --run <run-id> && python3 tools/p1_mainline.py --run <run-id>`（一行提示，不改既有邏輯）
- [ ] `docs/obs-daily.md` 六步第 6 步改指向 `parity_gate`＋`p1_mainline`
- [ ] 驗：`bash -n scripts/obs-run.sh`；下一次重啟實際跑一次閘並貼輸出到 `docs/STATUS.md`
- [ ] commit `chore/p1-gate-hook`

### Task 5: Vincent 上機驗收（最後）
**Files:** `docs/superpowers/p1-acceptance.md`（驗收清單＋結果）
**Steps**
- [ ] 清單：登入→選角→進世界→看場景物件→開 NPC 對話（0xA6）→走動→過圖→重登，逐步「看到什麼／截圖」
- [ ] 收集：新 run `family_parity --run <id>` extras=0、`parity_gate` PASS、`p1_mainline` 5/5、key0-drop=0、Jaeger span 有 `session.auth`/`session.enter_world`
- [ ] 記錄 Vincent 目視結果；未過即開缺陷票回六步流程
- [ ] 完成則更新 spec 指標並開 W1 計劃

## 驗收（P1 完成定義）
- `python3 tools/parity_gate.py --run <new>` → `PARITY GATE: PASS ... extras=0`
- `python3 tools/p1_mainline.py --run <new>` → M1..M5 全 PASS
- `key0-drop` == 0（ghost 除外，數字寫明）
- Vincent 實機目視通過（截圖/回報）
- docs/STATUS.md 收據＋CF record

## 風險
- 試用 fixture 角登入可能撞 `entry_deny no_char`（Task 3 先查）。
- golden 對 ack 回顯 key 的舊契約：keystamp 已裁定只蓋零槽（非零不動），live 驗收要確認非零 ack 是否仍符合客戶端期望。
- `parity_gate` 依賴 framelog 行格式；格式若在 obstools 後改變，需同步 parser test。
