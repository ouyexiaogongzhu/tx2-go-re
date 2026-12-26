# fix-log 2026-12-27 P1 Task 4：obs-run.sh 簽收提示＋obs-daily 第 6 步

base=3ea89ee，分支 chore/p1-gate-hook（worktree tx2-go-re-wt-p1hook）。

## 變更
- `scripts/obs-run.sh`：`echo started …` 之後加一行
  `echo "verify: python3 tools/parity_gate.py --run ${run_id} && python3 tools/p1_mainline.py --run ${run_id}"`，不改其他邏輯。
- `docs/obs-daily.md` 行 15（六步第 6 步，簽收閘）：在 parity_gate 並列補上
  `python3 tools/p1_mainline.py --run <run-id>`（五主線判定）。僅改該行。

## 驗證
- `bash -n scripts/obs-run.sh` → OK（exit 0）。
- `python3 tools/parity_gate.py --run obs-6bb39c6c` → 實跑
  `PARITY GATE: PASS run=obs-6bb39c6c extras=0`（exit 0）。
- `python3 tools/p1_mainline.py --run obs-6bb39c6c` → **未實跑**：`tools/p1_mainline.py`
  在 base 3ea89ee 不存在（該工具在 feat/p1-mainline 分支，worktree tx2-go-re-wt-p1main@89ce81d），
  待合入本 base 後再實跑。未自行拷碼。

## 回滾
`git revert` 本 commit，或 `git reset --hard 3ea89ee`（worktree 內）。
