# fix-log 2026-12-26 short37-s1（verdict S1 十組形狀層入 golden inventory）

票面：依 `tx2/reports/golden-short37-verdict.md` 最小切片 S1，把十組 (dir,prefix,len) 形狀入 `golden/golden-inventory.json` short_37 群 `shapes_s1`（`provenance=short_37`、`status=inferred`）；不升 verified、不入 sync test、不回灌抽取器。另把 short_37 peer 分布（127.0.0.1×19）標註疑似腳本流量。protocol.json 不動。

## 邏輯

- **生成器為唯一真相**：`tools/golden_assets.py` 新增 `EXP_S1`（十組釘選計數）與 `build_s1_shapes()`——每次重生成從 L0 兩語料（short_37 session-*.json＋long_1222 frames.json）重算 `(dir,prefix,len)` 計數並逐組 assert，漂移即 fail loudly，不發布陳舊形狀數。9c01 以 ack 形計（len 15＋尾 byte 01，census keying）：short_37 331/331 全為 ack 形（額外 assert），long_1222 28,928（＝既有 `EXP_ACK`）。
- **判準來源釘選**：sources 新增 `tx2/reports/golden-short37-verdict.md`（sha256 `6426c0e9…`）；`TestGoldenInventoryFileSHA` 逐 pin 重算磁碟 SHA，verdict 檔變動即紅（預期防漂移行為）。
- **peer 標註**：`peer_breakdown = {127.0.0.1:19, 192.168.100.183:15, 192.168.100.235:3}`（assert 釘選）；127.0.0.1×19 會話於 note 標註疑似腳本流量（verdict：uniform 46 幀完整登入序列），入任何語料前須標註來源性質。
- **邊界不變**：sync test 仍只收 long_1222（`families` 36/145、gate 181 families 全由 long_1222 census 而來）；short_37 僅入 inventory 觀察層，欄位語義不得由 short_37 升格。

## 數據

`shapes_s1.entries`（count_short_37／count_long_1222，與 verdict S1 行逐數一致）：

| key | dir | short_37 | long_1222 |
|---|---|---|---|
| 00ff\|15 | down | 33 | 2 |
| a100\|163 | up | 87 | 1 |
| 0005\|3 | down | 209 | 4 |
| 0001\|6 | up | 67 | 4 |
| 0100\|20 | up | 32 | 2 |
| 0006\|10 | down | 39 | 6 |
| 0401\|6 | up | 60 | 1 |
| 9801\|10 | down | 78 | 386 |
| 9c01\|ack | down | 331 | 28,928 |
| a4ff\|40 | down | 35 | 1 |

- 重生成冪等：`python3 tools/golden_assets.py` 重跑輸出與工作樹逐位一致（`golden-inventory.json` sha256 `64781d0c…`）；diff 維持僅兩檔 +78/+74。
- **protocol.json 未被戳**（git status/diff 無此檔）：`TestProtocolCrossFileSHA` 的 frames.json×4 pin 與 `protocol_json_sha256` self-pin 原樣成立；pv／st／behavior-cases 同樣未動。全 repo 無任何檔案以 SHA 釘 golden-inventory.json 自身 → 無需重釘 pinned files。

## 測試（實跑，worktree tx2-go-re-wt-s1 @ 510031e）

- `go build ./...` → OK。
- `go test ./internal/protocol/... -count=1` → `ok tx2/internal/protocol 6.398s`。
- `go test ./internal/server/ -run 'TestProtocolCrossFileSHA|TestGoldenInventoryFileSHA' -count=1 -v` → 兩測 PASS。
- `go test ./internal/server/... -count=1` → 1 FAIL：`TestCheckBoatsLoopBodyGolden`。**基線既有紅**：`git stash` 後乾淨 HEAD 510031e 同樣 FAIL（stash pop 還原無誤）；與前票 fix-log-20261226-entryreplay-head9 所記同一紅（checkBoats RE 位址 goldens），不讀 golden-inventory.json，與本票無關。
- `python3 tools/golden_registry_gate.py /home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json`（自 worktree root）→ `OK: 181 families match … (sha d8c16d73…, 72054 frames)`，exit 0。worktree 內 `capture/golden-session-1222/` untracked，依 gate 合約以主 checkout 路徑顯式傳入（gate 亦驗 L0 SHA 一致）。

## 影響與風險

- 本票只動 L1 觀察資產＋生成器；L2 `protocol.json`／sync test／抽取器 0 修改 → 下游行為不變。無 push/merge/rebuild/restart。
- `shapes_s1` 為形狀層：任何人據此主張欄位語義即越界；status 固定 `inferred`。
- 127.0.0.1×19 會話若未來入任何語料，須先標註來源性質（腳本流量疑慮未排除）。
- 既有紅 `TestCheckBoatsLoopBodyGolden`（empty_npcs sort 斷言）待 RE 位址票修復，本票不含。

## 回滾

`git revert <本票 hash>`；或 `git checkout 510031e -- golden/golden-inventory.json tools/golden_assets.py` 後重跑 `python3 tools/golden_assets.py` 與上述測試。
