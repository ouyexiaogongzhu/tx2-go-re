# Wave 0 審計返工報告 — proto/w10-fixes（base 435a070）

日期：2026-12-29（235）｜worktree：~/rea-work/tx2-go-re-wt-w10fix｜分支：proto/w10-fixes
台帳：pk-c996888f-ab32-4de5-86ec-23f36f3b4d8f｜gate：plan-task-decomposition count=0 opposing=false

## 項目 1：dod 掃描範圍排除 reports 快照複本

- **取證**：修前 `python3 tools/verify/gate_integrity.py` →
  `FAIL gate_hash=22e9d9c84963 (baseline 22e9d9c84963) skips_existing=14
  new_skips=['reports/p0-20261229/gate_integrity.py:3', 'reports/p0-20261229/gate_integrity.py:46'] exit=1`；
  紅項全部來自 W1 報告目錄 reports/p0-20261229/ 內嘅工具快照複本
  （`reports/p0-20261229/gate_integrity.py`，自我掃描命中 `t.Skip(`/`KNOWN_FAIL` 字面字串）。
  gate_hash 與 baseline 一致 → gate 定義冇弱化，純掃描範圍假陽性。
- **族**：返工清理（dod 掃描範圍）
- **閘**：修法 = `tools/verify/gate_integrity.py` scan_markers() 豁免列表加 `reports`（1 行 diff，
  行號零位移避免 baseline 行號漂移）；註解唔加落程式（why 記錄於此報告＋commit message）。
  修後 `gate_integrity=PASS exit=0`（skips_existing=12 new_skips=[]）；
  `make dod` → `dod=PASS failed_checks=0 not_run=0`（/tmp/w10fix-dod3.log，EXIT=0）；
  `make gate` 獨立複跑 → `GATE: PASS (build OK, vet OK, test OK, parity OK vs docs/parity.json baseline)`
  EXIT=0（/tmp/w10fix-gate.log）——閘無弱化。
- **台帳**：pk-c996888f；事實=fod 6 項、修前紅項 1（gate_integrity）；ORIG=不適用；反例=NOT_RUN

備註（過程發現，非交付項）：
- 首輪 dod 內 `tx2ops_equivalence=FAIL`：全新 worktree 缺未 tracked 嘅 runtime fixture
  `run/cluster-manual-w3.log`（5MB W3 靜態 log，tests/test_tx2ops_equivalence.py:304 需要落
  sandbox）。處理：由主 checkout 唯讀複製入本 worktree `run/`（run/ 喺 SKIP_DIRS，唔入 commit）。
- 中輪 dod 內 `gate=FAIL`：判定為本機 race——fixture 複製與 gate 測試階段重疊（test 有讀 run/）。
  無並行操作後複跑 `make gate` PASS、`make dod` PASS，非程式缺陷。

## 項目 2：分支歸屬補正（cherry-pick 到 fix/user-5issues-20261229）

- **取證**：`git worktree add ~/rea-work/tx2-go-re-wt-w10fixb fix/user-5issues-20261229`（tip b82a238）。
  parent 鏈：`a68d9d6^ = b82a238`（fix tip）、`f7582db^ = a68d9d6` → 兩 commit 本來就起喺 fix 鏈上，
  cherry-pick 預期乾淨。實跑：`git cherry-pick a68d9d6` OK、`git cherry-pick f7582db` OK，零衝突。
  樹驗證：`49e5521^{tree} == a68d9d6^{tree} = 0986cc27…`、`231442d^{tree} == f7582db^{tree} = e292bde7…`
  → 內容與原 commit 完全一致。
- **族**：返工清理（分支歸屬）
- **閘**：新 commit（本地，未 push）：
  - a68d9d6 → `49e55211fcce34f91f4084e363ab634387cf0166`（recon(P0) 11-item recon baselines）
  - f7582db → `231442d2e7f29f3afcbe4c2ceab5b9d98dc7c77b`（T10b migrate 6 ops scripts）
  `git log --oneline fix/user-5issues-20261229 -4`：
  ```
  231442d T10b: migrate 6 ops shell scripts to scripts/tx2ops.py (thin stub layer)
  49e5521 recon(P0): tx2 protocol-crack rev7 Task 1 W1 — 11-item recon baselines
  b82a238 fix(quest): level walk on quest exp + session quest-done offer filter + world-entry exp/cash rows
  47be9a5 Merge fix/v32-nonblocking-clearance: v3.2 non-blocking findings clearance …
  ```
- **台帳**：pk-c996888f；事實=2 cherry-pick、0 衝突；ORIG=不適用；反例=無

## 項目 3：CF 錨點漂移記錄（pk-36dcbc29）

- **取證**：pk-36dcbc29 錨定 `48755e0`（48755e03772778ceaebea0e0b0ef1c54bf536175）— 該對象存在但
  `git branch --contains 48755e0` 空 → 任何 branch 不可達（amend 前懸空版本）。
  實存於分支嘅對應 commit 係 `f7582db`，完整 hash
  `git rev-parse f7582db` = `f7582db4d266de2c012f3fd12e1387d4c5e2434b`。
- **族**：返工清理（引用錨點修正）
- **閘**：正確錨點 = **f7582db4d266de2c012f3fd12e1387d4c5e2434b**。CF record 更新屬 Manager 後續動作，
  本 lane 唔寫 MCP（規則照辦）。
- **台帳**：pk-c996888f；事實=1 錨點漂移（48755e0→f7582db4d266…）；ORIG=不適用；反例=無

## 變更清單（proto/w10-fixes）

- `tools/verify/gate_integrity.py`：scan_markers() 豁免列表加 `reports`（1 行）—
  why：reports/ 係 W1 報告目錄慣例放工具快照複本，掃到會自我命中 needle 產生假陽性。
- `reports/w10-fixes-20261229/REPORT.md`：本報告。
- 未碰：W3 wt-w3/W7 wt-w7 worktree、collector.sh（只改唔跑—本輪無需改）、235 live cluster 進程。
