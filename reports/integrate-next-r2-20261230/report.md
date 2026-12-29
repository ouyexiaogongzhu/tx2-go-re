# Lane ㉘ integrate-next-r2：合併 ㉓㉕ 落 proto/integrate-next-r2＋四閘＋重放驗證＋/tmp/int-bin2/ 重組

日期：2026-12-30 ｜ worktree：`~/rea-work/tx2-go-re-wt-int3` ｜ branch：`proto/integrate-next-r2`
基：`3614ed8`（㉒ integrate-next 樹）

## 1. 合併

| # | lane | sha | 主題 | 文字衝突 |
|---|------|-----|------|----------|
| 1 | ㉓ f2-quest-flags | `7272090` | f2 補送＋0xF0 proper-form emote builder | 0 |
| 2 | ㉕ bd-dispatch-model | `001205e` | 0xBD＋subID dispatch 建模＋13 builder 修正 | 0 |

雙改檔語義核對（git 自動合併成功，仍逐 hunks 人工核對）：
`builders_a.go`／`builders_b.go`／`golden169b_test.go`／`reverse_gate_test.go` 兩邊都掂。

- ㉓ 嘅 eid-prefix 修正（builders_b.go:304 註釋＋golden f2 hex `f2001007…`）與
  `BuildEmotePropertyF0`（builders_a.go:135）合併後原樣喺度。
- ㉕ 嘅 0xBD/subID 修正（ItemCoolDown 4B body、OrderCoolDown sub 0x2e、KoboldSummon
  零參 sub 0x14、StoneBind golden `bd0018…0f…` 等）合併後原樣喺度。
- 兩邊 hunks 落喺唔同函數／唔同 test case，零重疊——符合「⑱/㉕ op byte 修正優先於
  ㉓ 形修正，兩者唔重疊」嘅預期，無誤判，無需停手。

## 2. 四閘＋重放（照 ㉒ 流程原件）

| 閘 | 指令 | exit | 結果 |
|----|------|------|------|
| go test src | `cd src && GOWORK=off go test ./...` | 0 | 全 ok（server 69.5s、protocol 5.0s） |
| go test probe | `cd tools/probe && GOWORK=off go test ./...` | 0 | ok |
| schema-check | `python3 tools/probe/orig_prober.py schema-check` | 0 | `schemas=30 roundtrip_ok=20 failed=0 not_run=10`，`GATE: failed=0 — pass`；tracked log 已 `git checkout --` 還原 |
| parity | `make parity` | 0 | matched baseline=2508 fresh=**2538** OK；metric baseline=0.8723 fresh=**0.8828** OK；go_total drift WARN（唔閘） |
| golden registry | `python3 tools/golden_registry_gate.py` | 0 | `OK: 181 families match … (sha d8c16d73…, 72054 frames)`（frames.json 由主 checkout 唯讀複製入 worktree，untracked，無掂主 checkout） |
| movecap 重放 | `go test -run TestMovecapReplayOpRecognition ./internal/server/` | 0 | `lines=8399 parsed=8399 badEnvelope=0`；**recognized=8398（99.9881%）** ＝ opaque 8334＋bdDispatch 37＋ieDispatch 27；bd unknownSub=0 short=0；與 ㉕ 基線逐項相同，**零退化**，≥99.98% 過閘 |

## 3. /tmp/int-bin2/ 重組（下一輪 A/B／部署備用；今晚 A/B 照用 /tmp/int-bin/）

`cd src && GOWORK=off go build -o /tmp/int-bin2/<bin> ./cmd/<bin>`，三支全建成功：

| binary | sha256 |
|--------|--------|
| tw2cluster | 19dd9369358f6902756294fe332daa98bb682d25cda1cc3e8923e8c7f1cb683c |
| tw2gate | a6ccb2fde8e32eedbd73e9038caaba98447e0e7a7b3e3a7ff0a3ce5e3335603f |
| tw2game | 68d8b33ea3735b5e26bd21e1925759c1102e2a971d7ca2318820b1dc5041e5fc |

另存 `/tmp/int-bin2/sha256.txt`。唔 push、唔部署、protocol.json 正冊／gold／驗收基準零掂。

## 4. 契約收尾

- 工作流：取證＝git 合併＋五項全量閘＋重放＋重組二進制；族＝integration；台帳＝pk-77bd1c4e＋pk-e05418e3。
- CF gate：integrate-next-r2 count=0 opposing=false（無前例，屬新問題）。
- 證偽條款：任一閘唔綠即停手——未觸發，全綠。
- 壓縮：30 分 → 25 分（依據 ㉒ 同規模實測 535s 流程照抄；實際合併零衝突零人工解）。
- 知識寫入由主線負責（本 lane 契約：唔寫 CF/MCP）。

NOT_RUN：無（四閘＋golden＋重放＋build 全實跑）。blocker：無。
