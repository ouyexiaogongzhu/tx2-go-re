# Lane 61 integrate-next-r4：整合 56/57/㊻/51 四分支升級樹＋五閘（零部署）

日期：2026-12-30 ｜ worktree：`~/rea-work/tx2-go-re-wt-r4` ｜ branch：`proto/integrate-next-r4`
基：`c0722e4f2612c1c845723c7dfc643eafd32e6bc5`（㊳ integrate-next-r3 樹）
CF gate: integrate-r4 count=0 opposing=false（無前例，屬新問題）
台帳：pk-c1a3c201（51 live A/B）＋pk-8c57b27f（㊾ 入口切片）＋pk-2c516e45（56 emote 抑制）＋pk-6e4af3f1（57 BuildSpaceViewport）＋pk-dbaf4eac／pk-d13a517f
約束：純本樹升級，唔掂 VM／主 checkout／wt-e83／wt-rar／wt-sdv／在跑 worktree；唔 deploy、唔換 in-place binary、唔掂 protocol.json、唔寫 CF/MCP、唔 push。

## 1. 合併（四個 --no-ff，全部 git ort 自動、零文字衝突）

| # | lane | 分支 | sha | merge commit | 文字衝突 |
|---|------|------|-----|--------------|----------|
| a | 56 emote-reset-guard | `proto/emote-reset-guard` | `ea702f8f66f9fe1b6bba2a067083c23a39953030` | `f524161` | 0 |
| b | 57 viewport-0x21-builders | `proto/viewport-0x21-builders` | `34412a39cc025865ceac09323c088b88e95fec24` | `07e6df6` | 0 |
| c | ㊻ bd-nobuilder-scan | `proto/bd-nobuilder-scan` | `d0ba2eeaa01c1693a40714f2d343e22b3c66a0a0` | `8571a82` | 0 |
| d | 51 ab-live-intbin | `proto/ab-live-intbin` | `69055a0a586602c00d3e0a9d4c489e4eea26febd` | `c74f6ec` | 0 |

- 四線改動集互斥（a：`server_sync.go`＋guard test＋report；b：`builders_a.go`/`methodids.go`/`reverse_gate_test.go`＋vp21 test＋report；c：`re/bd-nobuilder-scan/` 全新 19 檔；d：`reports/ab-live-intbin-20261230/` 全新 11 檔 report＋evidence），零同檔衝突、零同函數語義衝突，無需停手。
- d（51）逐檔確認：全數係 `reports/ab-live-intbin-20261230/` 下 report＋evidence（含 2 張 png），**無 config 調整、無 src 改動**，照任務「report-only 照搬」全收。
- gofmt 新改動修復 commit：`3a10d65`（methodids.go 4 行註釋縮排，見閘 5）。

## 2. 衝突點／合併決策

- git 層面：**零衝突**（四 merge 全部 ort 自動完成）。
- 唯一需要動手嘅點（非 merge 衝突，係閘 5 揭出）：57 線喺 `methodids.go` `init()` 尾加嘅 4 行 0x09 註釋喺 column 0（函數內冇縮排）——57 線當時無 gofmt 閘所以走漏。本線以 `3a10d65` 最小修復（只縮排嗰 4 行，冇掂任何 HEAD 既有格式問題）。證據：`gofmt -d src/internal/protocol/methodids.go` 基線 `c0722e4` 無此 hunk，本樹有。
- `reverse_gate_test.go` `builderRegistry` 新行 `"BuildSpaceViewport"` 跟足同 block 鄰行縮排；gofmt 對整個 map 嘅重對齊投訴喺 `c0722e4` 已存在（base hunk `@@121,144` 同位）——判 HEAD 既有，唔計、唔硬修。

## 3. 五閘（指令照 ㊳/57 報告；exit code 實測）

| 閘 | 指令 | exit | 結果 |
|----|------|------|------|
| 1 go test src | `cd src && GOWORK=off go test ./...` | **0** | 全 ok（protocol 5.1s、server 70.5s 等） |
| 2 go test probe | `cd tools/probe && GOWORK=off go test ./...` | **0** | ok（fuzz 0.015s、fuzzgen 0.014s） |
| 3 schema-check | `python3 tools/probe/orig_prober.py schema-check` | **0** | `schemas=30 roundtrip_ok=20 failed=0 not_run=10`，`GATE: failed=0 — pass`；tracked log `git checkout --` 已還原（`git status --porcelain`＝0） |
| 4a 重放 movecap | `go test ./internal/server -run TestMovecapReplayOpRecognition`（預設 frames.tsv） | **0** | REPLAY-METRIC lines=**8399** parsed=**8399** badEnvelope=0；opaque 8334＋bdDispatch 36＋bdUnknownSub 1＋bdShort 0＋ieDispatch 27＋unknown 1＝recognized 8397——**逐 bucket＝int3/57 交付值，零退化** |
| 4b 重放 golden | 同 harness＋`TX2_MOVECAP_FRAMES_TSV=…/wt-bd16/reports/bd16-absorbed-20261230/golden-b801-up.tsv` | **0** | lines=**28928** parsed=**28928** badEnvelope=0；opaque 28688＋bd 0＋unknownSub 0＋short 0＋ieDispatch 238＋unknown 2＝recognized 28926——**逐 bucket＝交付值，零退化** |
| 5 gofmt | `gofmt -l` 逐個本樹新改動 .go 檔（6 檔） | 0 | 新改動行零投訴（methodids 註釋縮排已修於 `3a10d65`）；剩 4 檔投訴逐 hunk 對照 `c0722e4` 全數 HEAD 既有（唔計）：builders_a `@@147`、methodids `@@74/@@101/EOF`、reverse_gate_test `@@37/@@122/@@355/@@433`、server_sync `@@45/@@548/@@1879/@@2004`。builders_a 基線 `@@595` EOF 投訴反因 57 新內容補尾而消失 |

## 4. NOT_RUN／限制

- 零部署：int-bin 組裝／live A/B／部署留 Vincent 批（本線五閘唔含 parity/golden-registry 閘——任務五閘以外，照 ㊳ 慣例如實記錄為未跑）。
- `protocol.json` 零掂、CF/MCP 零寫、無 push。
- `go vet` 未跑（唔屬五閘；`go build ./internal/protocol ./internal/server` 已過＝BUILD_OK）。

## 5. Blocker

無。時間解剖：建樹＋四 merge ~4 分、五閘（src test 70s＋重放×2＋schema-check）~6 分、gofmt 稽核＋修復 ~8 分、報告＋commit ~5 分（壓縮 30 分目標內完成）。
