# fix-log｜OBS-L3 AI 診斷摘要工具（obs/l3-diagnose @1292f89）

MAP task task-4dc3af89-f6a5-4c1e-aa0e-3ef78dc2a5ca。基線 integration/w3-20261224 HEAD=1292f89。
日期 2026-12-26。範圍依 reports/obs-v3.2/PLAN.md OBS-L3 段（L3）與驗收段。遵守 ponytail：
最小 diff、stdlib only、不新增依賴、不改 protocol.json/golden/業務源碼、不 push。

## 需求 → 實作

| 需求 | 實作 | 位置 |
|---|---|---|
| 1. 輸入 go test -json（檔/stdin）＋metadata | 逐行 json.loads；處理 run/output/pass/fail/skip/build-*；非 JSON 行計數保留不丟棄；--run-id/--commit/--golden-sha/--protocol-sha/--known-fail/--meta(JSON) | obs_diag.py parse_stream/main |
| 2. 失敗動作（包/測試/子測試） | failures[] 帶 pkg/test（子測試為 TestX/sub 全路徑）；counts.subtests | analyze |
| 3. 首個有證據差異（預期/實際） | 窗口觸發四形：not equal/mismatch、expect+actual 鄰行、`want X, got Y`、`x = v, want v`；輸出 expected/actual＋原始行；恆標注 first diff ≠ root cause | extract_evidence |
| 4. 逐層判定 7 態 | test：fail→FAIL（名含 deny/reject/expectfail 或 metadata expected_reject→PASS(expect-reject)）、pass→PASS、skip→NA、run 無終態→PENDING；pkg：build-fail→BLOCKED、fail→FAIL、pass 無測試→NOT_RUN；verdict 優先序 FAIL>BLOCKED>PENDING>NOT_RUN>PASS；UNKNOWN 僅作 first_diff/missing_evidence 欄位，永不覆蓋 proven FAIL | analyze |
| 5. 違反規則／缺失證據／源碼引用 | RULE_RE（rule/violat/invariant/gate/forbidden/must not/違反/規則）取首行；FAIL 無 expected/actual → missing_evidence[]；SRC_REF_RE 自 sanitized 行抽 file.go:N ≤5 | analyze |
| 6. 下一個查核點 | 首 FAIL→單測重跑指令＋起始 file:line；BLOCKED→先修 build；PENDING→重收流；NOT_RUN→查零樣本；PASS→進下一層 | analyze.next |
| 7. 脫敏 | password/pwd/secret/token/*key/auth=值→`<redacted>`（≤8 位 0x 小 hex 豁免，保 golden diff）；/home/…→`<HOME>`；≥32 hex→`<HEX>`；行 240 截斷；src_refs 亦自 sanitized 行抽取（修過一次洩漏） | sanitize |
| 8. 大小上限（run 1–3KB／異常 1–5KB） | cap_fit 四級遞減（evidence 6→3→1→0 行、rule/src 遞減），verdict/counts/失敗名稱/首差異永不刪；超限加 [truncated] 註記 | cap_fit/render_text |
| 9. --json 穩定模式 | sort_keys＋緊湊分隔；不注入時間，同輸入 byte-identical（有測試） | main |
| 10. 表驅動測試 | unittest 12 項：7 態判定表（全 PASS/單 FAIL/零樣本/缺證/skip/PENDING/BLOCKED/空流）、首差異四形、FAIL+UNKNOWN+BLOCKED 共存、expect-reject（名稱與 metadata 兩路）、known-regression、子測試、大小上限、PASS≤3072B、脫敏、JSON 穩定、meta 合併、CLI 檔模式 | obs_diag_test.py |

## 檔案與行數

新增 2 檔共 640 行：tools/obs_diag.py(400)、tools/obs_diag_test.py(240)。
業務源碼、protocol.json、golden、Makefile：未動（git status 僅此 2 個新檔）。

## 實跑測試（235 wt-obs-l3；PATH=/usr/local/go/bin:/home/vincent/go/bin，TMPDIR=/home/vincent/tmp-go）

- `python3 tools/obs_diag_test.py` → Ran 12 tests, OK（RC=0）。
- `go test ./internal/server/... -json -count=1`（src @1292f89）→ 套件 FAIL 37.431s；原始流
  547,943 bytes 存 tx2/reports/gate-excerpts/obs-l3.txt（340 pass＋1 test fail＋1 pkg fail）；
  stderr 僅主機既有 GOPATH==GOROOT 警告。
- 摘要實跑：`python3 tools/obs_diag.py <流> --run-id obs-l3-20261226 --commit 1292f89
  --golden-sha 2c72345c8831d667 --protocol-sha f90a64cebaee9a55
  --known-fail TestCheckBoatsLoopBodyGolden` → tx2/reports/obs-v3.2/diag-sample.txt
  （939 bytes／15 行）：verdict FAIL、tests=341 pass=340 fail=1、唯一紅
  TestCheckBoatsLoopBodyGolden [known-regression (baseline red)]、
  first diff expected:true|actual:false、src GoldencheckBoats_test.go:346、
  next 含 `go test tx2/internal/server -run '^TestCheckBoatsLoopBodyGolden$' -count=1 -v`。
- `--json` 模式同流 → 合法 JSON、verdict FAIL、failures=1、first_diff true/false。

## 邏輯（判定規則）

- verdict 只由事件決定：任一 test/pkg FAIL → FAIL（proven 不可被 UNKNOWN 覆蓋；
  UNKNOWN 僅出現在 first_diff.status 與 missing_evidence）。
- 零樣本：pkg pass 無測試事件或空流 → NOT_RUN。skip → NA，不影響 verdict。
- 預期拒絕：名稱/metadata 標註 → 該 FAIL 計 PASS 並標 expect-reject；詳列保留原始失敗證據可查。
- 縮減只刪 evidence 細節行；verdict/counts/失敗名稱/首差異行永不刪（不為縮小刪必要證據）。

## 數據（實測）

- 原始流 547,943 bytes → 摘要 939 bytes（約 584:1），無資訊性欄位被刪。
- 表驅動 12/12 OK；CLI RC=0；--json byte-stable 重放一致。
- 基線紅正確被捕獲且首差異與源碼行相符（GoldencheckBoats_test.go:346：branch=false, want true）。

## 假設（未驗證／範圍外）

- golden/protocol sha 傳 16-hex 前綴即可（sha256(protocol.json)；golden 為 find|sort|xargs
  sha256sum 鏈式雜湊）；工具不驗證 sha 格式，調用端可傳全長。
- 「預期拒絕」依測試名/metadata 判定；go test 無原生 expectFail 機制。
- first_diff 為行形啟發式（覆蓋四形）；其他斷言庫輸出形落 UNKNOWN → 進 missing_evidence，
  不誤報 OK。
- 歷史回歸以 --known-fail/--meta 標註；工具不自建歷史庫（PLAN 歷史回歸項由調用端供基線）。

## 風險與回滾

- 風險：裸 `key=` 廣譜遮罩可能遮掉部分 golden 差異值（已豁免小 hex；若遮蔽必要證據，
  收窄 token 清單）。罕見斷言輸出形可能 UNKNOWN（降級不誤判）。
- 回滾：單 commit revert 即完全回退；工具為獨立新檔，無既有碼路徑依賴。
- 未做（範圍外）：未接 CI/Makefile；樣本摘要不含 100+ 行原始輸出（規範禁止）；
  未 push/merge/rebuild/restart。
