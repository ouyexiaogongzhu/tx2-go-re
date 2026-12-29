# probe-epoch-fix — cases-gen 重跑 byte-idempotent 修復（2026-12-30）

Branch：`proto/probe-epoch-fix`（base＝`proto/probe-register` tip `a162bc4a`，worktree `~/rea-work/tx2-go-re-wt-epoch`）
Gate：`CF gate: probe-epoch-fix count=1 opposing=false`（pk-5c6adf0a 台帳）
範圍：僅 `tools/probe/orig_prober.py`；唔掂 73 個 probe_cases JSON 內容、唔掂 baseline/gold。

## 1. 問題（源碼＋實測雙證）

- 源碼：`tools/probe/orig_prober.py` `cmd_cases_gen`（修復前 :322-325）每次執行都寫
  `keys.session_epoch = REPORT_DATE`（模組常數，git 全史固定 `"20261229"`），無條件覆蓋既有 JSON。
- 磁碟現狀：14 舊 case epoch=20261229，59 expand case epoch=20261230（evidence-locked）。
- **修復前實測重蓋**：`python3 tools/probe/orig_prober.py cases-gen` → exit 0，
  `diff before.sha256 prefix.sha256` → 59 檔被重蓋（與預測一致）；之後
  `git checkout -- tools/probe/probe_cases` 還原（git status 歸零）。

## 2. 修復（ponytail 最小 diff：+7/−2，單檔）

`tools/probe/orig_prober.py:322-331`（核心 :325-327）：`cmd_cases_gen` 改為先看目標
JSON 是否存在，存在則讀返 `keys.session_epoch` 保留現值；只有新 case 先用 `REPORT_DATE`。
無新選項、無新抽象、無新設定：

```diff
-        c2["keys"] = {"player": "v", "session_epoch": REPORT_DATE,
-                      "action_id": c["case_id"], "attempt_id": 1}
         p = CASE_DIR / (c["case_id"] + ".json")
+        # byte-idempotent rerun: keep the epoch already on disk
+        # (evidence-locked JSONs); only brand-new cases take REPORT_DATE.
+        epoch = REPORT_DATE
+        if p.exists():
+            epoch = json.loads(p.read_text()).get("keys", {}).get("session_epoch", epoch)
+        c2["keys"] = {"player": "v", "session_epoch": epoch,
+                      "action_id": c["case_id"], "attempt_id": 1}
         p.write_text(json.dumps(c2, indent=2, ensure_ascii=False) + "\n")
```

`python3 -m py_compile tools/probe/orig_prober.py` → ok。

## 3. 證據契約（四欄：證據／命令／退出碼／結果）

| 證據 | 命令（235，worktree wt-epoch） | 退出碼 | 結果 |
|---|---|---|---|
| 修復前基線（73 檔 sha256） | `cd tools/probe/probe_cases && sha256sum *.json \| sort -k2 > /tmp/epoch-before.sha256` | 0 | 73 行；彙總 sha256 `fe283ddc…857eaed7` |
| 缺陷重現（修復前） | `python3 tools/probe/orig_prober.py cases-gen` 後 `diff before prefix` | 0 | **59 檔變更**（epoch 20261230→20261229）；已 `git checkout` 還原 |
| 修復後重跑 ① | `cases-gen` 後 `sha256sum *.json \| sort -k2 > /tmp/epoch-after1.sha256 && diff before after1` | 0 | **無 diff（0 位元組變化）** |
| 修復後重跑 ②（冪等性） | `cases-gen` 再跑一次，`diff before after2` | 0 | **無 diff（0 位元組變化）**；after2 彙總 sha256 ＝ before `fe283ddc…857eaed7` |
| 工作樹狀態 | `git status --porcelain` | 0 | 僅 `M tools/probe/orig_prober.py`；73 個 JSON 零改動 |
| go test（src 模組） | `cd src && GOWORK=off go test ./...` | **0** | 25 個 package `ok` |
| go test（probe 模組） | `cd tools/probe && GOWORK=off go test ./...` | **0** | `ok w5probe/fuzz`、`ok w5probe/fuzzgen` |

## 4. 證偽條件檢查

「cases-gen 已有 epoch 參數化」→ 否：`grep -n REPORT_DATE orig_prober.py` 全史無 CLI
flag／env 進入點，epoch 寫入只有 `REPORT_DATE` 常數一路。證偽不觸發，「重蓋」論成立並已修。

## 5. 範圍與 NOT_RUN

- ORIG：NOT_RUN（工具修復，唔涉 ORIG 偽代碼）
- 反例：NOT_RUN
- 唔掂：73 個 probe_cases JSON 內容（重跑驗證產生嘅改動已 `git checkout` 還原）、
  baseline、gold、驗收基準、其他 worktree、主 checkout。

## 台帳

pk-5c6adf0a（probe 73 case 台帳）；本 lane 修復唔寫 CF（manager 代提）。
commit 落 `proto/probe-epoch-fix`（base `proto/probe-register` `a162bc4`）。
