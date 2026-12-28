# fix-log 2026-12-28 — obs L2/L3/L4 審計發現修正

分支 `fix/obs-l234-findings`（base `34eb646`＝執行中 obs-a9de545-r5 同版）。
票源：`tx2/reports/obs-v3.2/audit-l1-l4-reaudit.md`（§2 L6、§4 OBS-1）＋
`auditobsdailyl2.md`（§2 M3）＋ v3.2「使用現況」缺口（obs-run.sh 無注入 TW2_BLACKBOX）。

## 邏輯（根因／修法）

### L6 — blackbox.Release 零呼叫點
- 根因：obs-l4 實作票隻接咗 Record/Snapshot 讀取路徑；Release 從來無畀人-call，
  session ring buffer 要等 idleTTL sweep 先至回收。
- 修法：dropSessionLocked（s.sessions 刪除嘅唯一收口，覆蓋 idle sweep／斷線／
  relogin 替換／GM kick／parity tail-drop 全部拆卸路徑）喺 ss != nil 時
  blackbox.Release(bbID(ss))。
- 安全論證：TW2_BLACKBOX 無啟用時 Release 即時返回 false（零開銷）；relogin 路徑
  倚賴 Tag key 唯一（否則既有 map 語義早爆，D4 已實測同名列案例）；Tag 指派前
  嘅舊 req-<id> ring 仍由 TTL sweep 處理（既有有界行為，無擴大）。

### OBS-1 — R-PUR-07「只有 grant 無 debit」空真 PASS
- 根因：r07DebitGrantSync 喺 debits==0 且 grants>0 時直落 PASS——
  「無 debit Half 證據」被當「已驗證同步」。
- 修法：debits==0 且 grants>0 → UNKNOWN（"grant without debit evidence"）；
  debits>0 路徑唔動（迴圈已保證每筆 debit 有匹配 grant，無即 FAIL）。
- 語義對齊：rules.go 原則「缺證據→UNKNOWN（永不 PASS/FAIL）」；
  deny 場景（debits==0 且 grants==0）仍係 NOT_RUN，不受影響。

### M3 — wire_facts guard 硬編碼四條路徑
- 根因：guard test 列四條固定 cmd 路徑；第五個服務呼叫 server.New 會靜默漏 facts。
- 修法：掃描 src/cmd/ 全部目錄，main.go 含 server.New( 者一律要求 EnableFacts(；
  found==0 時 fatal（防 guard 自廢）。

### L4 啟用 — obs-run.sh 注入 TW2_BLACKBOX
- 根因：obs run 入口由來無注入 TW2_BLACKBOX，L4 黑匣子喺日常 run 永不生效。
- 修法：export TW2_BLACKBOX=1 ＋ TW2_BLACKBOX_DIR=run/blackbox-${run_id}
  （同 facts/framelog 嘅 run-binding 慣例一致）。
- 邊界：只對往後經 obs-run.sh 起嘅 run 生效；執行中 r5 不受影響。

## 數據（證據）

- RED：TestR07GrantWithoutDebitUnknown @ 未修改 34eb646 →
  `grant without debit: want UNKNOWN got PASS`（rules_test.go:326）FAIL
- GREEN：修正後 → `--- PASS: TestR07GrantWithoutDebitUnknown (0.00s)`
- rules 全套：`ok tx2/internal/obs/rules 0.010s`
- blackbox 全套：`ok tx2/internal/blackbox 0.010s`
- obs 全套：ok ×3（obs／entrules／rules）
- M3 guard：`scanned 4 server-building cmds, all require EnableFacts` PASS
- L6 機械驗證：`grep blackbox.Release` → `internal/server/server_core.go:700`
  （唯一生產呼叫點；另一喺 protocol 測試檔）
- build＋vet：`go build ./... && go vet ./internal/server/ ./internal/obs/rules/ ./cmd/tw2gate/`
  → BUILD_VET_OK
- gofmt：改動檔 0 違規（順帶修復 server_core.go:463/507 兩處 34eb646 既有註釋縮排）
- server 全套（68.7s）：2 FAIL — TestCheckBoatsLoopBodyGolden＋TestD20A7A11RawKeyFamily；
  **stash 對比**：純 34eb646 基線（git stash 後重跑）兩個 FAIL 消息逐 byte 相同
  （GoldencheckBoats_test.go:346、d20_dispatch_keys_test.go:350）
  → 判定：pre-existing 缺陷，本修改零回歸。
- bash -n scripts/obs-run.sh：見 commit 前輸出

## 未驗證（live 證據缺口，要 run 窗口）

- L2 facts jsonl 真實樣本（要業務事件／客戶端連線先會發射）
- L4 blackbox live snapshot＋session 結束 ring 釋放行為
  （obs-run.sh 已接，下次 run 自動帶）
- OBS-2／OBS-3／OBS-4、LIM-5、M1：審計定級低／極低／保守方向／故意設計，
  本票無修（理由見 audit 原文）
