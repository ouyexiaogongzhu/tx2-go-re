# fix-log 2026-12-27：OBS→族→圖→碼 工作流工具（feat/obs-triage @6bb39c6）

- 主機／路徑：235 `/home/vincent/rea-work/tx2-go-re-wt-obstriage`（worktree，分支 `feat/obs-triage`，基線 `integration/w3-20261224` @ `6bb39c6`）。未 push、未重啟任何服務。

## 變更清單

1. `scripts/obs-triage.sh <run-id> <keyword>`（新增，bash＋grep/sed/python3）：彙集 `run/facts-<id>.jsonl`（不存在則在 pack 註明）、`run/facts-ent-<id>.jsonl`（facts 全量）、`run/framelog-<id>.log` 與 `run/cluster-manual-<id>.log`（各 40 行上限，超出註記截斷）中含 keyword 的行，寫 `reports/obs-v3.2/packs/<run-id>-<安全化keyword>.md`；第四節固定附 Jaeger（`http://127.0.0.1:16686/trace?service=tx2-tw2gate`）與 L3（`python3 tools/obs_diag.py --run-id <id> <go test -json 檔>`）提示。
2. `tools/protocol_family.py <hex-opcode>`（新增，唯讀）：讀 `protocol.json` 的 `families`，列出 opcode 出現位置（key 前綴命中或任一 entry 的 inner0 觀測命中）、inner0 計數、handler、status；皆無印「不在族內」。不修改 protocol.json；單側觀測候選 status 維持 inferred，本工具不升級。
3. `docs/obs-daily.md`（末加一節「族＋圖聯查」）：三步配方——(a) `scripts/obs-triage.sh` 產 pack；(b) `tools/protocol_family.py` 查族；(c) map 平台 aoci-code MCP（183 本機 `http://127.0.0.1:3001/mcp`；235 實測連不上）curl 範例（`tools/list` 先確認參數，`tools/call` `aoci_search`，回應為 SSE，用 `sed -n 's/^data: //p'` 取出），先圈影響面再回 235 源碼行確認。

## 驗證（235 實跑原文）

1. `bash scripts/obs-triage.sh obs-6bb39c6c entry_decision`（run 資料以檔案級 symlink 接入 worktree，驗完移除，git status 已核對）→ 產出 `reports/obs-v3.2/packs/obs-6bb39c6c-entry_decision.md`（20 行，四節齊）：
   - facts-obs-6bb39c6c.jsonl →（檔案不存在：run/facts-obs-6bb39c6c.jsonl）（符合「不存在則註明」）
   - facts-ent-obs-6bb39c6c.jsonl → 命中 1 行：`{"action_id":"127.0.0.1:53688","attempt_id":"","character_ref":"d7ad3578bf43","decision":"deny","event":"entry_decision","event_seq":2,"reason":"no_char","session_epoch":1,"session_id":"127.0.0.1:53688"}`
   - framelog／cluster log → 0 匹配（已對源檔 `grep -cF entry_decision` 確認為真零：framelog=0、cluster-manual=0、facts-ent=1）
2. `python3 tools/protocol_family.py 0xa6` →
   `uplink[4]  key=b801|10  inner0: a6=2  handler=src/internal/server/server_login.go:598  status=inferred`
   （不帶前綴 `a6` 輸出相同）
3. `python3 tools/protocol_family.py 0xb6` → `0xb6: 不在族內`（b6 在所有 families key 與 inner0 皆缺席，作為「不在族內」路徑驗證）
4. `python3 tools/protocol_family.py 0x0008` → 三行：`uplink[4] inner0: 08=2`、`uplink[5] inner0: 08=6`、`downlink[3] key=0008`（key 命中路徑可用）
5. aoci-code MCP（183 本機實測）：`tools/list` 回 8 個 tool（含 `aoci_search`，參數 `keyword`／`tag_filter` 二擇一、`scope` 可選）；`tools/call aoci_search {"keyword":"b801"}` 回 `Search results (45): …`。

## 反例：0x99 驗收條款與基準矛盾（待 Manager 裁定）

派工驗收要求 `protocol_family.py 0x99` 印「不在族內」。實測 `protocol.json` @6bb39c6：

- `families.uplink[4]`（key=`b801|10`，class `other:onB8Channel`）的 `inner0` 是全量觀測直方圖，**同時含** `"a6":2` 與 `"99":2`（00–ff 幾乎全譜，另有 b6 缺席）。
- `envelopes[*].op_names`（b801: 0xc0/0xc2/0xc3；9c01-op: 0x05…0x82）與所有 families key 皆無 `0xa6` 亦無 `0x99`。

即 0xa6 與 0x99 在本檔的證據輪廓完全相同，任何誠實的結構匹配器無法「a6 命中」且「99 不在族內」。故 0x99 實際輸出為：

`uplink[4]  key=b801|10  inner0: 99=2  handler=src/internal/server/server_login.go:598  status=inferred`

「不在族內」語義改由 0xb6 驗證（見上）。若 Manager 維持 0x99 必須印「不在族內」，需改判準（例如僅 op_names／key 命中才算族內——但那會使 0xa6 也變「不在族內」）或換一個缺席 opcode 作為驗收例；未獲裁定前不改 protocol.json（golden 基準不可動）。

## 回滾

單 commit（未 push）：`git -C /home/vincent/rea-work/tx2-go-re-wt-obstriage reset --hard 6bb39c6` 即完全還原；或 `git revert <commit>` 保留歷史。protocol.json／gold 未動。
