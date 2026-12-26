# OBS 審計返工 F1–F4（branch obs/rework-audit-f1f4）

- 基線：integration/w3-20261224 @ 8e9c3dd（worktree tx2-go-re-wt-obs-rework）
- 依據：Qwen4 審計 reports/obs-v3.2/audit-l1-l4.md §2/§5；MAP task-94b6c3ef-bc75-44c8-948a-7d2d926adaa8 返工項
- 規模：10 檔 +204/−19；不改 protocol.json、不改 golden、不改業務行為（facts 只補觀測欄位）
- ponytail：最小 diff；LIM-5 維持不修（原因見下）；未動 blackbox.Release 呼叫點（L6 另票）

## 邏輯（逐項修法）

### F1（High）tools/obs_diag.py — 有證據 FAIL 不得計預期拒絕
- 原缺陷：REJECT_RE 只按測試名匹配 deny|reject|expectfail → 帶 want/got 證據的真 FAIL 被計成
  expect_reject→PASS。
- 修法：analyze() fail 分支三分——
  1) 名稱／meta 命中但 extract_evidence 解析出 want/got（status==OK）→ 一律 FAIL，tag
     `expect-reject override: evidenced diff`（名字與 expected_reject 名單都不是免死金牌）；
  2) 名稱命中且輸出含拒絕證據（新 REJECT_EVIDENCE_RE：denied/rejected/expect_fail 等詞）
     或 metadata expected_reject 明示 → expect_reject→PASS（照舊）；
  3) 名稱命中但輸出無拒絕證據 → 不確定，FAIL，tag `expect-reject unconfirmed`。
- 文件頭 docstring 同步改寫。

### F2（Medium）src/internal/blackbox/blackbox.go — mask 遮冒號／空白形
- 原缺陷：sensitiveKV 只認 `key=value`；`password: hunter2`、`pwd: secret123` 全外洩。
- 修法：鍵名抽成 sensitiveKeys 常數，三條 regex：
  sensitiveJSON（`"key":"value"`，原有）、sensitiveKV 擴成 `\b(key)\b\s*[:=]\s*"?value"?`
  （等號／冒號／帶引號值）、新增 sensitiveBare `\b(key)\b\s+"?value"?`（空白分隔形）。
  大小寫不計；值類別 `[^\s",;}{]+`（裸形最少 2 字元）。遮罩順序 JSON→KV→bare→longHex 不變。

### F3（Medium）server_stall.go no_item deny＋rules R-PUR-01 — 缺快照不得偽造 0
- 原缺陷：no_item deny（server_stall.go:417-430）不取快照 → Fact 序列化 cash_before/after=0、
  inv_len=0（真實 Cash=5000）→ R-PUR-01 把偽造零讀成「未被動」判 PASS。
- 修法（兩側）：
  - 發射側：no_item 路徑補 `cashBefore, invBefore := e.Cash, len(e.Inventory)` 真快照並填入
    decision fact；deny-cash 與 accept 兩個 decision 發射點同步標記（見下）。
  - 表示側：obs.Fact 末尾新增 `SnapKnown bool json:"snap_known"`（循 *Rows 先例：未知必須與
    真零可區分；struct 尾端附加，既有 JSON 鍵序不動）。三個 decision 發射點設 SnapKnown=true
    （shopBuy legacy 路徑只讀 cash 未讀 inv → 保持 false＝部分未知，誠實）。
  - 規則側：r01DenyInvariant 對 deny 缺 SnapKnown → UNKNOWN「deny without cash/inv snapshot」
    （不得 PASS），排在 mutation 檢查之前（零快照比大小沒有意義）。

### F4（Low-Med）rules.go r01DenyInvariant — 請求無 decision → UNKNOWN
- 原缺陷：R01 只鍵於 decision；流中僅 purchase_requested → 全 NOT_RUN 無人標記。
- 修法：deny 掃描（FAIL/UNKNOWN 優先，已證明失敗不被覆蓋）之後，掃每個
  purchase_requested：同 ActionID 無任何 purchase_decision／response_sent →
  UNKNOWN「purchase requested without decision/response」（dispatch→decision crash 窗）；
  `if !anyDecision → NOT_RUN` 移到掃描之後，零樣本（空流／無 purchase 事件）仍 NOT_RUN。

### LIM-5（Low，可選項）— 維持不修，理由記錄
- 同元組合法複購誤 FAIL（factAttemptID=fnv(sess,item,page,pos,count) 不含 action/nonce）。
- 不修原因：把 per-call action id／nonce 掺入 attempt 鍵，會連「同一 attempt 的重送幀」也拿
  到新 attempt id → R-PUR-06「同 attempt 二次扣款」的偵測目的（重送幀偵測）被整個中和，
  換掉一個誤報換掉整條偵測，不合比例。維持現狀並由本行文件化；正控若含同元組複購，
  驗收文件須註明（審計原文要求）。

## 數據（同版重現，先紅後綠）

紅（基線 8e9c3dd＋新測試，未修前實跑）：
| 項 | 測試 | 紅結果 |
|---|---|---|
| F1 | tools/obs_diag_test.py::test_f1_evidenced_diff_beats_reject_name／test_f1_reject_name_without_output_evidence_is_fail | 兩者 AssertionError: 'PASS' != 'FAIL'（14 tests, 2 failures） |
| F2 | internal/blackbox TestMaskColonAndBareForms | `F2: 冒號/空白形敏感值 "hunter2" 外洩`（快照含明文 4 值） |
| F3 | internal/server TestL2StallSellFactsNoItemDeny | `F3: no_item deny 偽造零快照: cash 0→0, want 5000→5000`（fact 實錄 CashBefore:0 InvLenBefore:0） |
| F3/F4 | internal/obs/rules TestR01DenyWithoutSnapshotUnknown／TestR01RequestWithoutDecisionUnknown | got PASS / got NOT_RUN |

綠（修後）：
- F1 重現流實跑（audit-l1-l4.md 原流：TestShopRejectsOversizedStack＋
  `stack_test.go:88: inventory count mismatch: want 5 got 6`）：
  `obs_diag.py --json` → verdict=FAIL、counts fail=1／expect_reject=0、
  tags=['expect-reject override: evidenced diff']、first_diff expected=5 actual=6。
- 既有行為不迴歸：test_expected_reject_counts_pass（輸出含 rejected → 仍 PASS；
  metadata 明示 → 仍 PASS）保持綠。

## 驗證（235 實跑，go1.25.11，TMPDIR=/home/vincent/tmp-go）

| 命令 | 結果 |
|---|---|
| `cd src && go build ./...` | OK |
| `go test ./internal/obs/... ./internal/blackbox/... -count=1` | 全 ok（obs、obs/entrules、obs/rules、blackbox） |
| `go test ./internal/server/... -count=1` | 唯一失敗＝TestCheckBoatsLoopBodyGolden（與 931351d/8e9c3dd 基線一致之基線紅，審計 §1 已 capture） |
| `python3 tools/obs_diag_test.py` | exit 0，14 tests OK |
| 新測試逐條 -run 實跑 | TestMaskColonAndBareForms、TestR01DenyWithoutSnapshotUnknown、TestR01RequestWithoutDecisionUnknown、TestL2StallSellFactsNoItemDeny 全 PASS；TestSnapshotFileAndMask／TestL2RulesDeniedFlow 等既有測試同步 PASS |
| F1 重現流 obs_diag.py 實跑 | verdict=FAIL（不再 PASS，見上） |

## 未解風險／移交
- shopBuy legacy 路徑（server_dialog.go:426）decision 只有 cash 快照、未讀 inv → SnapKnown=false；
  其為 accept 不進 R01 判定，行為不變（記錄在案）。
- obs.Fact 新增 `snap_known` 鍵：消費端（未來 live 規則 runner）須在 deny 上提供該欄位，
  舊流（無此欄位）的 deny 一律 UNKNOWN——刻意設計，寧 UNKNOWN 不誤 PASS。
- LIM-5 維持誤報（見上）；L6（blackbox.Release 零呼叫點）本票未動。
- live 驗證（審計 §4 五項 INCONCLUSIVE）仍待 live 驗證票，本票禁重啟未補。
- 回滾：`git revert <commit>` 或 worktree 直接棄置（未 push、未 merge、未重啟服務）。
