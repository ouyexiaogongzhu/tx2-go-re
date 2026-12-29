# Lane ⑬ integrate-dec30：合併 10 條 dec30 lane 落 proto/integrate-dec30

CF gate: integrate-dec30 count=1 opposing=false
Worktree：`~/rea-work/tx2-go-re-wt-int`（branch `proto/integrate-dec30`，base `435a070` obs/t10-jaeger-coverage）
全部 merge `--no-ff`，commit 訊息格式 `integrate lane <N> <branch> <full-sha>`。

## 0. 併入前例（ContextForge）

- 支持：pk-a03df28d（⑫ schema-check EXIT=0 failed=0）＋pk-e65fa08e（wave4 合併先例）
- 矛盾處理：pk-e65fa08e 先例——同檔交疊按依賴序；本輪**零衝突**（見 §1），⑫ ch9c01 糾正完整落入合併樹。
- lane ③ 實名：`git branch` ＋ report 自證——`proto/eid-audit`（`reports/eid-audit-20261230/analyze_eids.py:2`「lane ③」）。

## 1. 合併清單（依賴序，逐宗）

| 序 | lane | branch | sha（full） | 衝突 |
|---|---|---|---|---|
| 基 | ⑤ | proto/orig-digest | 98498902e48c80a40b1c8762f46ce65a89314110 | 無 |
| 基 | ⑨ | proto/movecap-digest | dfe8289e4524542983646575526eb064d5a89fe0 | 無 |
| 鏈 | ⑧ | proto/props-rca | f519616e2b9ac6aed1db793c0e318bbe378b41a1 | 無 |
| 鏈 | ⑪ | proto/props-entry-fix | b1d535b125c48e1251a94afc023ccc49c6d09dac | 無 |
| 集成 | ① | proto/w2b-canonical（=wave4 集成 commit） | 829e6eb8789193af9900860bd8e79a66e503239f | 無 |
| 後 | ③ | proto/eid-audit | 9a424a4628068dc229ba7b213fd061d1eea7a3fb | 無 |
| 後 | ④ | proto/probe-register | a162bc4a9622587b253ea2d5330a875b4901fea7 | 無 |
| 後 | ⑥ | proto/worldentry-map | afbb503140dd1d92886cfff480080ba7da5e417e | 無 |
| 後 | ⑩ | proto/probe-epoch-fix | 5eca58dc170df8d0219b63bb54eb6997b7f68916 | 無 |
| 後 | ⑫ | proto/ledger-sync | 8fd4b1c77fa3ad09459a3fc9124fecc43629a074 | 無 |

**衝突解法：全輪 0 宗衝突**（每宗 merge exit 0，無 CONFLICT 行）——各 lane 改動檔面交疊但無同檔同區交疊（⑫ 只掂 protocol.json＋golden/protocol-variants.json；⑪ 只掂 src/internal/server；①wave4 樹未含上述兩者新改動）。無需最小解，無需列逐宗取捨。

## 2. 合併版全量驗證（喺 wt-int，全部實跑）

| 檢查 | 命令 | 退出碼 | 結果 |
|---|---|---|---|
| go test src | `cd src && GOWORK=off go test ./...` | 0 | 全 ok（含 server 58s 級長測） |
| go test probe | `cd tools/probe && GOWORK=off go test ./...` | 0 | ok（fuzz / fuzzgen 等） |
| schema-check | `python3 tools/probe/orig_prober.py schema-check` | 0 | `schemas=19 roundtrip_ok=9 failed=0 not_run=10`，`GATE: failed=0 — pass` |
| parity | `make parity` | 0 | matched baseline=2508 fresh=**2538** OK；metric baseline=0.8723 fresh=**0.8828** OK；go_total drift WARN（唔閘） |
| golden registry gate | `python3 tools/golden_registry_gate.py` | 0 | `OK: 181 families match … (sha d8c16d73…, 72054 frames)`（借主 checkout 唯讀 frames.json，untracked 資產） |

## 3. Build 產物（A/B 預組）

`cd src && GOWORK=off go build -o /tmp/int-bin/<bin> ./cmd/<bin>`，三支全建成功：

| bin | sha256 |
|---|---|
| /tmp/int-bin/tw2cluster | 7fbe2ae083957c8381ae515d2fcbd74308a7263c4088a0a51ead9169d1ddd848 |
| /tmp/int-bin/tw2gate | b26038f7aded6417178f6c2aa0dde71c40714b124f4463e5ece6c9db0d70cc00 |
| /tmp/int-bin/tw2game | 0cc18f86f6b26f7d2c4deb230b14a375447c079aa8e89a32d63b3772b64744b9 |

重啟手冊／探測命令／判準：見同目錄 `ab_rehearsal.md`（照抄 lane ⑪ report §3 四項）。

## 4. NOT_RUN

1. live A/B 驗證（bb 族入口窗、ack>60s 判決、tradeGrant 回歸、m1_check/cross_check Golden 對照）：唔掂 VM／唔重啟服務，由 manager 按 ab_rehearsal.md 執行。
2. push／部署：約束禁 push，分支僅落本地 235。
3. verified 晉升（⑫ ch9c01-data 糾正回寫 9c01-op 等）：manager 獨立晉升輪（⑫ report §5 原判）。

## 5. 時間解剖

合併+驗證+build+文檔 ≈ 40 分（原估 60 分）；主要耗時 go test src 長測與 parity 重算；依據 lane ⑪（58.9s 全量）＋⑫（schema-check EXIT=0）單分支已綠，本線僅合併後重跑同套閘。
