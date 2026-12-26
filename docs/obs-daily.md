# OBS 每日工作流（L1/L2/L3/L5）

每個 run 用唯一 `<run-id>`（建議 `日期-序號`，如 `20261227-1`），產物都落在 `run/`。

1. **啟動**：`scripts/obs-run.sh <run-id>` —— 自動帶齊 L1 framelog／L2 facts／L5 OTel env 啟動 cluster；pid 寫 `run/<run-id>.pid`，主 log 在 `run/cluster-manual-<run-id>.log`。同 id 已有 pid 檔或 `run/tw2cluster.lock` 在（舊 run 未停）會報錯退出。
2. **L1 幀日誌**：看 `run/framelog-<run-id>.log`；echo 到 stdout 的部分同步在 `run/cluster-manual-<run-id>.log`。
3. **L2 facts**：看 `run/facts-<run-id>.jsonl`；實體層在 `run/facts-ent-<run-id>.jsonl`。（L2 寫入接線由 fix/l2facts 票負責，本檔只管使用面。）
4. **L5 trace**：開 Jaeger `http://127.0.0.1:16686` 查 trace（現有 span：`session.auth`、`session.enter_world`、`game.stall_op`）。
5. **L3 診斷**：`(cd src && go test -json ./...) > run/test-<run-id>.json`，再 `python3 tools/obs_diag.py --run-id <run-id> run/test-<run-id>.json` 取診斷摘要。

**證據規則**：每條派工票／修復報告必附對應證據行——明寫哪個檔／哪個 run-id
（例：`run/framelog-20261227-1.log:123`、`run/facts-20261227-1.jsonl`、Jaeger run `20261227-1`）。
