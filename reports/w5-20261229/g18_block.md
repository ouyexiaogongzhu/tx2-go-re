### G18 — Step 1.5 三方差分：工具前題不符（W5/T5，2026-12-29）🟡 OPEN

- 任務指定 `python3 tools/parity_diff.py --sources orig,go,miniclient`（用記錄幀做輸入，
  期望輸出 `pairs=N diverged=D`）。
- 實際倉內 `tools/parity_diff.py` = **symbol-graph parity 工具**（postgres `map_platform_dev`：
  zword↔Go↔ORIG 符號比對）；無 `--sources` flag、唔接受幀輸入、三方係 zword 唔係 miniclient。
- 已如實跑既有工具（235 W5 worktree，`MAP_PM_PSQL` 經 ssh tunnel 到 183 map-pm-pg）：
  `parity_metric=0.8828（2538/2875）`、RENAMED=27、STUBBED=194、MISSING=310、HOT gaps=55、
  edges=73859（`reports/w5-20261229/step15_parity/{parity-report.md,parity.json,run.log}`）。
  同 Task H 基準 0.872~0.8828 一致，非退步（本 task 無新符號 ingest）。
- **幀級 orig/go/miniclient 三方差分＝NOT_RUN**：倉內無對應工具；唔阻塞其他 W5 步。
  等定奪：(a) 起細幀 diff 工具（讀 protocol.json sample + golden，輸出 pairs/diverged），或
  (b) 接受 symbol parity 做 Step 1.5 代理指標。
