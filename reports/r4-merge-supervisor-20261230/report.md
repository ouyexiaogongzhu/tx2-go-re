# Lane 67 r4-merge-supervisor：supervisor 修補併入 r4 候選樹（零部署）

日期：2026-12-30｜線別：tree integration｜閘：`CF gate: r4-merge-supervisor count=0 opposing=false`（MCP `project-knowledge-search`；本 slug 無前例，支持 pk-274852b7＋pk-df6009c5＋pk-8d317c2b）

## 合併點

- merge commit：`5bf9173`（--no-ff，ort strategy，**0 衝突**）
- parents：`329f6e2`（r4 候選樹 head，lane 65 三閘深檢後）＋ `e08bf9f`（proto/supervisor-bootstrap-retry tip，lane 62）
- merge-base：`c0722e4`（integrate-next-r3）
- 內容：`src/cmd/tw2cluster/supervisor.go` +15/-1、新增 `supervisor_bootstrap_retry_test.go` 124 行、lane 62 report 60 行；共 3 檔 +198/-1
- gofmt 新改動修復 commit：`fa8bcd9`（test 檔 struct field 對齊 1 處，見閘 5）
- 註：並行 lane 66 `a424be8`（純 docs，只加其 report.md）落喺本線 merge 與 fix commit 之間同一 worktree，唔影響本線任何閘結果

## 五閘（全實跑）

| 閘 | 指令 | 結果 |
|---|---|---|
| 1 go test src | `cd src && GOWORK=off go test ./...` | **0 FAIL**，25 ok |
| 2 go test probe | `cd tools/probe && GOWORK=off go test ./...` | **0 FAIL**，2 ok |
| 3 schema-check | `python3 tools/probe/orig_prober.py schema-check` | `schemas=30 roundtrip_ok=20 failed=0 not_run=10`；`GATE: failed=0 — pass`；tracked log 已還原（`git status --porcelain` 非 untracked＝0） |
| 4a 重放 movecap | `go test ./internal/server -run TestMovecapReplayOpRecognition`（預設 frames.tsv） | PASS；REPLAY-METRIC lines=**8399** parsed=**8399** badEnvelope=0；opaque 8334＋bdDispatch 36＋bdUnknownSub 1＋bdShort 0＋ieDispatch 27＋unknown 1＝recognized **8397**（r3 已記載 reclassification）——**逐 bucket＝lane 61 交付值，零退化** |
| 4b 重放 golden | 同 harness＋`TX2_MOVECAP_FRAMES_TSV=~/rea-work/tx2-go-re-wt-bd16/reports/bd16-absorbed-20261230/golden-b801-up.tsv` | PASS；lines=**28928** parsed=**28928** badEnvelope=0；opaque 28688＋bd 0＋unknownSub 0＋short 0＋ieDispatch 238＋unknown 2＝recognized **28926**——**逐 bucket＝交付值，零退化** |
| 5 gofmt | `gofmt -l` 逐個新改動 .go 檔（2 檔） | `supervisor.go` CLEAN；`supervisor_bootstrap_retry_test.go` 1 投訴（`lg:` field 對齊）→ `fa8bcd9` 修復後重驗 CLEAN，該包 `-count=1` 重跑 ok 4.392s |

## NOT_RUN（契約：唔掂在跑實例，零部署）

- 部署／重啟：無——int-bin／int-bin2／int-bin3 零掂，無服務操作
- parity／golden-registry 閘：五閘以外，照 ㊳／65 慣例如實記錄未跑
- push：無；CF/MCP 寫入：無（本線唯讀 gate）
- protocol.json：零掂

## 時間解剖

合併＋取證 ~2 分、五閘（src test＋probe test＋schema-check＋重放×2＋gofmt 稽核）~6 分、gofmt 修復＋報告＋commit ~4 分（壓縮 15 分目標內完成）。
