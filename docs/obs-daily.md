# OBS 每日工作流（L1/L2/L3/L5）

每個 run 用唯一 `<run-id>`（建議 `日期-序號`，如 `20261227-1`），產物都落在 `run/`。

1. **啟動**：`scripts/obs-run.sh <run-id>` —— 自動帶齊 L1 framelog／L2 facts／L5 OTel env 啟動 cluster；pid 寫 `run/<run-id>.pid`，主 log 在 `run/cluster-manual-<run-id>.log`。同 id 已有 pid 檔或 `run/tw2cluster.lock` 在（舊 run 未停）會報錯退出。
2. **L1 幀日誌**：看 `run/framelog-<run-id>.log`；echo 到 stdout 的部分同步在 `run/cluster-manual-<run-id>.log`。
3. **L2 facts**：看 `run/facts-<run-id>.jsonl`；實體層在 `run/facts-ent-<run-id>.jsonl`。（L2 寫入接線由 fix/l2facts 票負責，本檔只管使用面。）
4. **L5 trace**：開 Jaeger `http://127.0.0.1:16686` 查 trace（現有 span：`session.auth`、`session.enter_world`、`game.ie_op`、`db.query`、`db.exec`；後三者 l5spans 合入後上線。跨服務無 trace 槽，皆 root span。`server_stall.go:242` 仍有 `game.stall_op` span site，未見於實測 run）。
5. **L3 診斷**：`(cd src && go test -json ./...) > run/test-<run-id>.json`，再 `python3 tools/obs_diag.py --run-id <run-id> run/test-<run-id>.json` 取診斷摘要。

**證據規則**：每條派工票／修復報告必附對應證據行——明寫哪個檔／哪個 run-id
（例：`run/framelog-20261227-1.log:123`、`run/facts-20261227-1.jsonl`、Jaeger run `20261227-1`）。

族／域台帳：`python3 tools/parity_ledger.py --check`（每個 commit 後必 0 problems）
run 簽收閘：`python3 tools/parity_gate.py --run <run-id>`（extras=0 PASS；無 TX 幀 FAIL）＋ `python3 tools/p1_mainline.py --run <run-id>`（五主線判定）
新 opcode／未知族先填入 `docs/orig-parity-domains.json`（附證據）再開票

## 族＋圖聯查（OBS→族→圖→碼）

L1/L2/L5 跑完後，三步把 log 證據接到源碼：

1. **一鍵證據 pack**：`bash scripts/obs-triage.sh <run-id> <keyword>` —— 彙集 `run/facts-<run-id>.jsonl`（不存在會註明）、`run/facts-ent-<run-id>.jsonl`（facts 可全量）、`run/framelog-<run-id>.log`、`run/cluster-manual-<run-id>.log` 中含 `<keyword>` 的行（其餘各檔 40 行上限，超出註記截斷），寫到 `reports/obs-v3.2/packs/<run-id>-<keyword>.md`，末節附 Jaeger／L3 提示。
2. **查 protocol.json 族**：`python3 tools/protocol_family.py <hex-opcode>`（吃 `0xa6` 或 `a6`）—— 唯讀列出該 opcode 在 families（uplink/downlink）的出現位置、inner0 計數、handler、status；key 與 inner0 都沒有就印「不在族內」。inner0 是觀測直方圖，列出不代表正式命名；不改 protocol.json，單側觀測候選 status 維持 inferred。
3. **map 平台圈影響面（aoci-code MCP）**：MCP 聽在 183 本機 `http://127.0.0.1:3001/mcp`（235 實測連不上，就到 183 本機執行）。先用 `tools/list` 確認參數，再 `tools/call` `aoci_search`（2026-12-27 實測參數：`keyword` 或 `tag_filter` 二擇一，`scope` 可選 all/project/meta/code/database）：

   ```bash
   curl -s -X POST http://127.0.0.1:3001/mcp \
     -H 'Content-Type: application/json' \
     -H 'Accept: application/json, text/event-stream' \
     -d '{"jsonrpc":"2.0","id":2,"method":"tools/call","params":{"name":"aoci_search","arguments":{"keyword":"<opcode 或函數名>"}}}' \
     | sed -n 's/^data: //p'
   ```

   先圈影響面，再回 235 用 handler 欄（如 `src/internal/server/server_login.go:598`）對源碼行確認。protocol.json 只是索引（見其 meta.note），源碼為準。
