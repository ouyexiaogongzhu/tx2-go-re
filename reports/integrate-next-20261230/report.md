# Lane ㉒ integrate-next：合併 ⑯⑰⑳ 落 proto/integrate-next（⑬ 樹之上）

CF gate: integrate-next count=0 opposing=false（無前例；cfgate.py 唔喺 235，改經 ContextForge MCP `project-knowledge-search` q=integrate-next 直查，total=0）
Worktree：`~/rea-work/tx2-go-re-wt-int2`（branch `proto/integrate-next`，base `582b80f9` proto/integrate-dec30 tip）
全部 merge `--no-ff`，commit 訊息格式 `integrate lane <N> <branch> <full-sha>`。
離線約束照守：唔掂 VM／主 checkout（只唯讀借 frames.json）／唔重啟服務／唔掂 /tmp/int-bin/（另開 /tmp/int-bin2/）。

## 0. 併入前例（ContextForge）

- 支持：pk-2d9a31c9（⑬ 首輪合併 11 分支零衝突四項全綠，方法可重用）＋pk-91a91d31（⑯ moveop-impl @ae3adb2e 測試全綠）＋pk-743cd32b（⑰ props-deep-fix @1fd67336 golden 逐字節同形）＋pk-0c085add（⑳ probe-expand2 @8615e208 schema-check exit 0）
- 矛盾預警處理：⑯⑰ 基於 integrate-dec30 582b80f9、⑳ 基於 f519616（props-rca tip，已喺 ⑬ 樹入面）——⑳ 三宗 merge 全部自動合併成功，特別係 `tools/probe/orig_prober.py` ⑬ 側與 ⑳ 側都有改動，`ort` 自動合併零衝突（merge3 exit=0，無 CONFLICT 行）。
- 本輪事前 gate 無前例，方法照抄 ⑬（`reports/integrate-dec30/report.md`）。

## 1. 合併清單（依賴序，逐宗）

| 序 | lane | branch | sha（full） | 衝突 |
|---|---|---|---|---|
| 基 | ⑬ | proto/integrate-dec30（base） | 582b80f9（tip merge commit） | — |
| 1 | ⑯ | proto/moveop-impl | ae3adb2e3007d0a563cb4493fb2b68b08d6095ad | 無（merge exit 0） |
| 2 | ⑰ | proto/props-deep-fix | 1fd673360fa32bfae0c911e10f54f3968068061a | 無（merge exit 0） |
| 3 | ⑳ | proto/probe-expand2 | 8615e208e6fd9b96729ac8b8c2f2476fa0a8debb | 無（merge exit 0；orig_prober.py 自動合併） |

**衝突解法：全輪 0 宗衝突**（每宗 merge exit 0，無 CONFLICT 行）。⑳ 帶 tools/probe 框架最後併，符合指示。

## 2. 合併版全量驗證（喺 wt-int2，全部實跑，退出碼原件）

| 檢查 | 命令 | 退出碼 | 結果 |
|---|---|---|---|
| go test src | `cd src && GOWORK=off go test ./...` | 0 | 全 ok（長測含 server 級） |
| go test probe | `cd tools/probe && GOWORK=off go test ./...` | 0 | ok（fuzz / fuzzgen 等） |
| schema-check | `python3 tools/probe/orig_prober.py schema-check` | 0 | `schemas=30 roundtrip_ok=20 failed=0 not_run=10`，`GATE: failed=0 — pass` |
| parity | `make parity` | 0 | matched baseline=2508 fresh=**2538** OK；metric baseline=0.8723 fresh=**0.8828** OK；go_total drift WARN（唔閘） |
| golden registry gate | `python3 tools/golden_registry_gate.py` | 0 | `OK: 181 families match … (sha d8c16d73…, 72054 frames)`（借主 checkout 唯讀 frames.json 複製入 worktree，untracked 資產，無掂主 checkout） |

schema-check tracked log 收據：跑完 `git checkout -- reports/w5-20261229/step1_schema_check.log` 還原，`git status` 確認無入 diff（淨返 untracked：capture/ 借入 frames.json、run/parity-gate/ 執行殘留，兩者都唔入 commit）。

⑳ 新 schema 生效見證：schemas 19→30、roundtrip_ok 9→20、failed=0（同 ⑳ 單分支 report `pk-0c085add` 一致，合併樹無甩案例）。

## 3. Build 產物（A/B 預組備用，/tmp/int-bin2/）

`cd src && GOWORK=off go build -o /tmp/int-bin2/<bin> ./cmd/<bin>`，三支全建成功（`sha256sum` 原件，另存 /tmp/int-bin2/sha256.txt）：

| bin | sha256 |
|---|---|
| /tmp/int-bin2/tw2cluster | 9ff2e2bb3e63d3037fbb23f61d8c07ba985553571816a485637a9c5228d56e80 |
| /tmp/int-bin2/tw2gate | d868f48af2fba1c0fadd3d5fb0c82efa536798f9ff3739823ed83a925c82d7e9 |
| /tmp/int-bin2/tw2game | a1b20f0bbb0935075b129cafad7e840f0a17896bb9a7f0b77f1bb5967bd200b6 |

今晚 A/B 仍然用 /tmp/int-bin/（⑬ 樹；⑯⑰⑳ 唔入今晚版）；呢套係過關後或下一輪 A/B 備用。

## 4. 與 ⑬ 樹 diff 摘要（582b80f9 → HEAD）

- src：9 檔，+278/−9（⑯：server_login.go +54、b8_movement_pos_test.go、b8_opaque_movement_test.go；⑰：build_stall.go、pickle.go、server_grid.go、server_sync.go、cdur_golden_test.go 新增、c1_entprop_test.go 新增）
- tools/probe：orig_prober.py +69、probe_cases +26 檔、schemas +10 檔（.ksy）
- reports：⑯⑰⑳ 三份 report ＋ ⑳ log/case 附件
- 全樹合計：53 檔，+1814/−11

## 5. NOT_RUN

1. live A/B 驗證：唔掂 VM／唔重啟服務（約束），二進制只預組備用。
2. push／部署：約束禁 push，分支僅落本地 235。
3. CF knowledge 寫入：本輪約束「唔寫 CF/MCP」，結論由 manager 回寫。

## 6. 時間解剖

worktree＋三宗 merge＋四項全量測試＋build＋report ≈ 實跑 22 分（原估 30 分；壓縮依據 ⑬ lane 同規模實測 406s 流程照抄）。主要耗時 go test src 長測與 parity 重算；合併本身零衝突零人工解。
