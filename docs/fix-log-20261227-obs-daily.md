# fix-log 2026-12-27 obs-daily（OBS 每日工作流：scripts/obs-run.sh ＋ docs/obs-daily.md）

票面：Vincent 指示 v3.2 的 L2/L3/L5 加入日常工作；現行啟動 env 靠手抄，本次 run 即漏寫 facts。基線 integration/w3-20261224 HEAD=432eb55，worktree `tx2-go-re-wt-obsdaily`，branch `docs/obs-daily`。不改業務碼、不重啟現行 cluster、不 push。

CF gate: obsdaily count=0 opposing=false

## 邏輯

- `scripts/obs-run.sh <run-id>`：cd repo 根；`run/<run-id>.pid` 或 `run/tw2cluster.lock` 已存在即報錯退出（防雙開）；export 8 個 env（TW2_RUN_ID、TW2_FRAMELOG=1、TW2_FRAMELOG_FILE=run/framelog-<id>.log、TW2_FRAMELOG_ECHO=1、TW2_FACTS_FILE=run/facts-<id>.jsonl、TW2_FACTS_B_FILE=run/facts-ent-<id>.jsonl、TW2_OTEL_ENDPOINT=127.0.0.1:4317、TW2_OTEL_SAMPLING=1）後 `nohup ./bin/tw2cluster run --conf conf-test/cluster.ini > run/cluster-manual-<id>.log 2>&1 &`，pid 寫 `run/<id>.pid`。env 名逐一對應源碼讀取點：TW2_FRAMELOG（src/internal/server/framelog.go:273）、TW2_FRAMELOG_FILE（src/internal/server/server_core.go:129）、TW2_FRAMELOG_ECHO（src/internal/logg/impl.go:33）、TW2_FACTS_FILE（src/internal/obs/facts.go:101）、TW2_FACTS_B_FILE（src/internal/obs/facts_ent.go:19）、TW2_RUN_ID（src/internal/obs/manifest.go:59、facts.go:105）、TW2_OTEL_ENDPOINT/SAMPLING（src/internal/obstrace/）。
- `docs/obs-daily.md`：五步 runbook（啟動→L1→L2→L5 Jaeger→L3 obs_diag）＋證據規則（派工票／修復報告必附檔名＋run-id）。L5 span 清單據 src/internal/server/server_login.go:36（session.auth）、:2244（session.enter_world）＋ game.stall_op（見 docs/fix-log-20261226-obs-l5.md）。
- 偏差一處：票面原文 `cd src && go test -json ./... > run/test-<id>.json` 的重導向會落在 `src/run/`；runbook 改寫為 `(cd src && go test -json ./...) > run/test-<id>.json`，產物仍集中 `run/`，語意不變。

## 數據

- 新增 3 檔，零 tracked 檔修改：scripts/obs-run.sh（+x）、docs/obs-daily.md、docs/fix-log-20261227-obs-daily.md。go.mod／golden／protocol.json／業務碼零改動。
- 驗證（235 實跑）：
  - `bash -n scripts/obs-run.sh` → OK。
  - 沙箱乾跑（暫存根目錄＋stub bin/tw2cluster，`bash -x`）：exit 0，stub 行程 env 列出全部 8 個 TW2_* 正確值；pid 寫入 `run/dryrun-demo.pid`；真 cluster 未啟動。錯誤路徑：無參數 exit 2；lock 存在 exit 1；同 id 重跑 exit 1。
  - L3 類比：`python3 tools/obs_diag.py --run-id demo <(echo '{"Action":"pass","Test":"X"}')` → PASS 摘要、exit 0。
  - go test 未跑（本票無 Go 改動，不適用）；現行 cluster（run/tw2cluster.lock 在）未重啟、未觸碰。

## 影響與風險

1. `run/` 只 ignore `run/incident-*/`：run-id 產物是未追蹤檔，commit 時只能明確 add（本票即如此），勿 `git add run/`。
2. lock 判斷是檔案存在性：cluster 異常退出殘留 lock 會誤擋啟動，需人工確認後移除（與現行手動啟動一致，未加自動清理——YAGNI）。
3. TW2_OTEL_SAMPLING=1 全採樣，Jaeger 容量未評估（見 fix-log-20261226-obs-l5 風險③）：調查期用，常駐另議。

回滾：`git revert` 本 commit（三檔刪除即回 432eb55 原狀，無其他牽動）。
