# T10b sh→py 統一入口：等價測試報告（2026-12-29）

任務：rev7 plan Task 10b／拆解 W10b。6 支運維 shell scripts 遷移 Python
（`scripts/tx2ops.py` 單一入口），原 .sh 改薄轉介殼。

## 交付物

| 檔案 | 說明 |
|---|---|
| `scripts/tx2ops.py` | 統一入口，6 subcommand：stage / triage / incident / obs / e2e / extract（＋`snapshot --baseline`） |
| `scripts/{stage-data,obs-triage,incident,obs-run,e2e}.sh`、`tools/extract.sh` | 薄 stub：`TX2OPS_PROG="$0" exec python3 "$ROOT/scripts/tx2ops.py" <sub> "$@"`（原路徑保留，舊引用不斷） |
| `tests/test_tx2ops_equivalence.py` | 等價測試 7 tests（A/B 同沙箱路徑，stdout/stderr 逐字節＋exit code＋副作用 delta） |
| `tests/fixtures/tx2ops_orig/*.sh` | 遷移前原腳本凍結副本（等價測試 OLD 側） |
| `reports/t10b/baseline-*.json` | Step 1 LOC 基準，`baseline_loc_total=723`（與 pk-bafe5447 台帳一致，wc -l 口徑） |

## LOC 基準（Step 1）

```
180 scripts/e2e.sh        49 scripts/obs-run.sh      124 scripts/stage-data.sh
250 scripts/incident.sh   64 scripts/obs-triage.sh    56 tools/extract.sh
723 total
```

## 等價測試結果（7/7 PASS）

`python3 -m pytest tests/test_tx2ops_equivalence.py -q` → `7 passed`

| probe | 覆蓋 | 結果 |
|---|---|---|
| stage-data | 全量 staging 沙箱（copy/ok/MISSING、npc glob、R4 merge、spawned glob、summary 行），stdout 逐字節 | PASS |
| obs-triage | pack 產生（facts 全量、framelog 40 行截斷行、缺檔行、時間戳正規化）＋ usage exit 1 | PASS |
| obs-run | usage exit 2、lock 檔拒絕 exit 1、活 pid 拒絕 exit 1（共享 sleeper，pid 字節一致）、happy path（pid 正規化，副作用 delta 一致） | PASS |
| incident | 凍結 w3 log 全 bundle：window 39525/53941 行、frames.tsv/stats、session_diff、env.txt、manifest（時間戳＋sha 正規化）＋ usage exit 2 | PASS |
| e2e | 無 toolchain FATAL 路徑（exit 1，stderr 逐字節）；活 cluster/inprocess 實跑 NOT_RUN（235 有 W10 lane 活 cluster，強跑會 pkill 中斷 W10 證據） | PASS |
| extract | 沙箱路徑補丁後全 SKIP 路徑（13 exe）＋ `=== EXTRACTION COMPLETE ===`；真抽取（GoReSym/zword）NOT_RUN | PASS |
| stub thinness | 6 stub 均 exec tx2ops.py | PASS |

正規化僅限真正非確定欄位（pid、ISO 時間戳、manifest 內 sha hex），exit code 與
副作用集合一律硬斷言，無放寬。

## NOT_RUN 清單（誠實欄）

- e2e 全流程（build→stage→seed→boot→run）：NOT_RUN — 保護 W10 lane 活 cluster
  （tw2dbmgr/tw2gate×3/tw2map）；僅驗證無副作用 FATAL 分支。
- extract 真抽取管線：NOT_RUN — GoReSym 13 exe × timeout 600s 屬長任務，且沙箱
  無真 exe；SKIP 分支＋輸出格式已逐字節驗證。
- Step 6（watchdog cron/schtasks）：未授權，跳過。

## 過程中修掉的移植 bug（等價測試抓到）

1. `crashdump.txt` 行切片：`_head(...,2)[1:3]` 只取到第 2 行 → head 3 行再切。
2. `frames.tsv` 大小檢查寫成嵌套條件表達式 → 改 `exists and getsize>0`。
3. `env.txt` branch 行：shell `$(git symbolic-ref -q HEAD 2>&1 || echo detached)`
   會保留 fatal 文本再 append `detached`；manifest 行用 `2>/dev/null` 變體只印
   `detached` — 兩處分別按 shell 語義移植。
4. `sweep-prepare` subprocess `capture_output` 與 `stderr=DEVNULL` 互斥會拋
   ValueError → 改 capture 後忽略。
5. LOC 計數與台帳口徑對齊（wc -l；3 檔末行無換行符）。

## 舊引用兼容（GC7）

`docs/STATUS.md`、`docs/fix-log-*` 引用的 `scripts/*.sh`／`tools/extract.sh`
路徑全部保留（僅檔身換 stub），usage 行 `$0` 經 `TX2OPS_PROG` 原樣回顯。
