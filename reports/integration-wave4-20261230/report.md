# Wave4 整合報告 — Lane ①（proto/integrate-wave4，2026-12-30）

Worktree：`~/rea-work/tx2-go-re-wt-merge`　Base：`9021ee3bb553da248d83c9cead5109eeec3fb424`

## 1. 血緣分析（merge-base）

| 分支 | HEAD（完整 sha） | merge-base(9021ee3, br) | base 差異備註 |
|---|---|---|---|
| proto/w2-capture | `9199b0a22b2f3e9dcb09e9227783fd605d8e6abd` | `435a0708a84390b5b3fda121c52c274d022aa6f1` | **真實 base ≠ 9021ee3**：435a0708 係 9021ee3 嘅祖先；分支早於主線新增 probe/schemas/reports，故 diff 9021ee3..branch 有 ~150 檔，其中只有 19 檔係分支自身新增（三方 merge 自動保留兩側） |
| proto/stall-rca | `0a5ca502c3dbb0697e18be2d7cff65af5d151caa` | `9021ee3bb…424` | base = 9021ee3 |
| proto/probe-expand | `f707e8bf2b16904151cfdfc00af86d1239723b7f` | `9021ee3bb…424` | base = 9021ee3 |
| proto/decoder-verify | `213c9705b59467076e763f418eb9f63856dd39a4` | `9021ee3bb…424` | base = 9021ee3。**任務書寫 d63ea60，實際 HEAD 係 213c970**（d63ea60 `probe: add u16be body length…` 為其祖先，已包含在內，merge 到 HEAD 213c970） |

## 2. Merge matrix（由舊至新）

| # | Merge | Commit（結果） | 檔案變化 | 衝突 | 解法 |
|---|---|---|---|---|---|
| 1 | proto/w2-capture → integrate | `ff7e94bc9da9605e15b65005f9df2c4797e4d30d` | +19 檔（tools/capture/* 11 檔 + tools/ 頂層重複 8 檔），1924 insertions | **0** | 無衝突：分支自 base 435a0708 起只新增檔案，無改動主線既有檔 |
| 2 | proto/stall-rca → integrate | `a6bb461f0add6cfbb314fefcd408e26c6e6a88ce` | +1 檔（reports/stall-rca-20261230/report.md） | **0** | 純新增 |
| 3 | proto/probe-expand → integrate | `1f4e85b025a0ede1e6fdf78729015d4e9249d915` | +95 檔（probe_cases w5e05–w5e28/w5p11–w5p45 + reports/probe-expand-20261230/ 5 檔） | **0** | 純新增；與 decoder-verify 嘅 0006/0007/0008 無重疊 |
| 4 | proto/decoder-verify → integrate | `adf7b7671b81b784c3042d77804f66968b6501b7` | 11 檔（+3 reports、+1 semantic_verify_test.go、改 3 fuzzgen decoder +3 ksy + orig_prober.py） | **0** | 預期 0006/0007/0008 會撞，實際冇撞：decoder-verify 係唯一改動方（9021ee3 線上無人掂過呢三組檔），ort 直接取其語義（u16be length prefix）。**無 revert tools/probe 語義**，與 pk-21af7a6d 一致 |

**結論：四分支檔案集互斥成立，零衝突，無任何 guessed resolution。**

## 3. R-W2-1 解決 — 證據 commit `fd0238b2c22706f3d141bab88ea51ba83de5d7ab`

主 checkout（唯讀）`reports/w2-20261230/` 13 檔 **copy**（無 mov）入整合分支同路徑：

| 檔案 | sha256 |
|---|---|
| REPORT.md | b1ef8b3701763eb10250b21bb02b0adbc5e219363c2f30386021d1873bb4a382 |
| capture-joiner.py | da71b8dbf92d3dfa90eb053519663e1b037834eeaf3ac19374c17f3d97f8d744 |
| cross_check.py | de384c361fa8685f86ad050b99b7b687892d2bd04d02609e81d06c715a9b1445 |
| framelog_sessions_45760_56183_46995.log | 01e298fdb1dacf96e64f0d1ebd33261d41bf5c8a6a3a0e96dc40df9b5fff5598 |
| gate_sessions_summary.log | 180c5809670dd3b6bc60b00b5f2ee1fbe6054eff02260cf894f1da075e0648db |
| m1_check.py | 815e6e702bbb1ed544e95b4eac2404002005c7f6eeda4c52ec2f79ae55d8d534 |
| park_watchdog.py | 4f21f9d6853881f78021ef09d1af557c858f39b81ffd3a63761ca79fe02e8226 |
| rolelist_inject.js | f589347993e59cee44785af308c72c5d8eb359e167d9796f95553cd11210bf23 |
| session_schema.py | 2ca70a172c47cdfe7ca12ccf34ab62f3f4f6c0f007e7713d01b680372789be8b |
| tools_list.txt | 1f9d09352c68cbf85bfbd9477e6d8d5abce29ea38f90d2a4fbb9d450becabd8c |
| w2_capture.py | 840e26a0e3dae7b2690ebd84b1f756869a2bc06885790d58ed6962c90da68aaa |
| w2_fwd.py | 650efb864a9717b2705f97e5b2ef4489d1f2168f4555b964a79cc5ca25227fb9 |
| w2_probe_run.py | 8ac213930922f5257061938c9decee8c729b0f43b7850053db0d92084af5c92a |

## 4. 重複工具檔清理 — commit `9d601becd3b2ccad291b08260b656973d5456e59`

Canonical 選擇：**`tools/capture/…`**。理由：(a) 與 R-W2-1 證據 sha256 逐檔一致；(b) 係修正版語義——`cross_check.py` 用 `">H"` 網絡序讀 IP header（頂層版錯用 pcap endian `end`）、`w2_probe_run.py` 用 `session.pid`（頂層版 `_pid`）；(c) w2 REPORT.md 引用嘅係 `tools/capture/` 路徑；(d) 獨有檔 `click_ok.py` 只喺 `tools/capture/vm/`。刪前 grep 全 repo（reports 除外）零引用頂層路徑。

**Keep**：`tools/capture/{capture-joiner,cross_check,m1_check,park_watchdog,rolelist_inject,session_schema}.{py,js}`（6）、`tools/capture/vm/{click_ok,w2_capture,w2_fwd,w2_probe_run}.py`（4）
**Delete**：`tools/{capture-joiner,cross_check,m1_check,park_watchdog,session_schema}.py`、`tools/rolelist_inject.js`（6）、`tools/vm/{w2_capture,w2_fwd,w2_probe_run}.py`（3）— 共 9 檔（git rm 一個 commit）
**Keep（證據，非代碼）**：`reports/w2-20261230/*.py` 5 檔屬 R-W2-1 證據副本，按任務要求保留不動。

## 5. 測試（離線，235 非交互 SSH，`export PATH=$PATH:/home/vincent/go/bin`）

| 命令 | 退出碼 | 輸出尾 |
|---|---|---|
| `cd tools/probe && GOWORK=off go test ./...` | **0** | `ok w5probe/fuzz 0.021s` / `ok w5probe/fuzzgen 0.010s` |
| `cd tools/probe && GOWORK=off go test -v ./...` | 0 | 5 個 test func `--- PASS`（含子測試 61 個 RUN） |
| `cd src && GOWORK=off go test ./... -count=1 -timeout 300s` | **0**（pipefail 單獨覆核） | 25 個 `ok` package、0 FAIL（`tx2/internal/server` 70.7s 最重） |
| `make parity`（worktree 根） | **0**（實跑成功，非 NOT_RUN） | `parity matched baseline=2508 fresh=2538 OK`；`parity_metric 0.8723→0.8828 OK`；`go_total 5708→11395 WARN(drift, not gated)`（輸出寫 `run/parity-gate/`，未 commit） |

註：任務書預期 `make parity` 需 live psql 而 NOT_RUN；實際由 235 經 `MAP_PM_PSQL` ssh 隧道到 183 map-pm-pg 跑通（exit 0，指標全部達標），如實記錄實測結果，無 fake。

「舊合流驗證入口」`grep -rn "34 passed" docs reports scripts Makefile`：**0 命中**（worktree 同主 checkout 均無落地檔案含此字串；該數字只存在於 pk 條目文字）。改以最接近嘅可重跑入口——src 全量 `go test ./...` ＋ `tools/probe go test ./...`——作為合流驗證，兩者全綠，與 pk-01284db4「34 passed 零衝突」方向一致（無法逐字對照，係本報告唯一對唔上嘅點）。

## 6. NOT_RUN / 限制

- `NOT_RUN`：無（離線可跑嘅全部實跑）。Live 對 VM 嘅 re-capture／probe_live 屬「唔掂 VM」禁區，本 lane 範圍外（沿 pk-9054fe78 probe_live_refused 口徑）。
- 主 checkout `~/rea-work/tx2-go-re` 全程唯讀；髒檔（data/ run/ conf-test/）無 add、無碰。`reports/w2-20261230/` 只 copy 無 mov。

## 7. Verdict

**PASS**。四分支以零衝突合入 `proto/integrate-wave4`（base 9021ee3）；R-W2-1 以證據 commit 解決（13 檔＋sha256 台帳）；重複工具檔收斂為 `tools/capture/` 單一 canonical；離線測試（src 全量 + tools/probe + parity 實跑）全綠；無 revert decoder 語義，pk-21af7a6d／pk-9054fe78 無被抵觸。

### Commit 鏈（base 之後）
- `ff7e94bc9da9605e15b65005f9df2c4797e4d30d` integ: merge proto/w2-capture
- `a6bb461f0add6cfbb314fefcd408e26c6e6a88ce` integ: merge proto/stall-rca
- `1f4e85b025a0ede1e6fdf78729015d4e9249d915` integ: merge proto/probe-expand
- `adf7b7671b81b784c3042d77804f66968b6501b7` integ: merge proto/decoder-verify
- `fd0238b2c22706f3d141bab88ea51ba83de5d7ab` w2: commit capture evidence (R-W2-1)
- `9d601becd3b2ccad291b08260b656973d5456e59` integ: dedupe capture tooling
- （本報告 commit 見 git log 頂端）
