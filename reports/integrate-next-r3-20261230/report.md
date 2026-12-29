# Lane ㊳ integrate-next-r3：合併 ㊱㉙㉞ 三補丁線＋五閘＋重放對照＋/tmp/int-bin3/ 重組

日期：2026-12-30 ｜ worktree：`~/rea-work/tx2-go-re-wt-int4` ｜ branch：`proto/integrate-next-r3`
基：`fd82e74`（㉘ integrate-next-r2 樹）｜ 樹 tip：`aed844d2319350299b085b4d1000b2a6a2382c4a`
CF gate: integrate-next-r3 count=0 opposing=false（無前例，屬新問題）
台帳：pk-9faba0f7（㉘ 流程）＋pk-81db7932（㊱）＋pk-92d31539（㉙）＋pk-ca783136（㉞）

## 1. 合併（三個 --no-ff，全部 git 自動、零文字衝突）

| # | lane | sha | merge commit | merge-base(與 fd82e74) | 文字衝突 |
|---|------|-----|--------------|------------------------|----------|
| 1 | ㉙ avatar-state-audit | `a1e5634` | `39be11d` | `001205e`（㉕） | 0 |
| 2 | ㊱ emote-f0-switch | `3857b57` | `28163ec` | `fd82e74`（直線後代） | 0 |
| 3 | ㉞ bd16-absorbed | `0e0bf2f` | `aed844d` | `001205e`（㉕） | 0 |

- ㉞ 合併連帶帶入 `e7083c1`（㉜ bd00-semantics）——核實該 commit 只新增
  `reports/bd00-semantics-20261230/report.md`（139 行文件，零 src 改動），無雙重套用風險。
- 逐 hunks 核對（照 ㉘ 流程，自動合併成功仍人工核）：
  - ㉙ `BuildAvatarStateAdd` guards（payloadLen∈{2,4}、stateID>0）→ `builders_a.go:195-201` 原樣在度。
  - ㊱ pushEmote 0xF0 switch → `server_sync.go:976-981`（`BuildEmotePropertyF0` 送出、0xEF 留做 regression
    reference）＋`reverse_gate_test.go` registry 兩條（0xf0 family、`BuildEmotePropertyF0` 註冊）原樣在度。
  - ㉞ `bdEquipBundleIEs` 記錄鏈走訪（terminal ∈{99,95,07}、bd twin 折疊、bytesEqual）→
    `server_login.go:720-790` 原樣在度；harness `inner[7]`（sub=body[4]）→
    `b8_movecap_replay_test.go:108` 原樣在度；`bd16_absorbed_test.go` 三測試＋golden tsv 帶入。
  - 三線落點函數互不重疊（builders_a.go 只 ㉙ 掂、server_sync.go 只 ㊱ 掂、server_login.go 只 ㉞ 掂），
    零同函數語義衝突，無需停手。
- test 檔與 wt-bd16 原版 `diff` 完全一致（IDENTICAL）。

## 2. 五閘（照 ㉘ 報告命令，exit code 以 pipefail 實測）

| 閘 | 指令 | exit | 結果 |
|----|------|------|------|
| go test src | `cd src && GOWORK=off go test ./...` | **0** | 全 ok（server 63.2s、protocol 4.2s） |
| go test probe | `cd tools/probe && GOWORK=off go test ./...` | **0** | ok |
| schema-check | `python3 tools/probe/orig_prober.py schema-check` | **0** | `schemas=30 roundtrip_ok=20 failed=0 not_run=10`，`GATE: failed=0 — pass`；tracked log `git checkout --` 還原 |
| parity | `make parity` | **0** | matched baseline=2508 fresh=**2538** OK；metric baseline=0.8723 fresh=**0.8828** OK；go_total drift WARN（唔閘） |
| golden registry | `python3 tools/golden_registry_gate.py` | **0** | `OK: 181 families match … (sha d8c16d73…, 72054 frames)`；frames.json 由 wt-int3 唯讀複製入 worktree（untracked，無掂主 checkout） |

## 3. 重放對照（REPLAY-METRIC，真實 go test）

### movecap（8,399 幀；harness body[4] 修正生效後）

| 指標 | 合併前基線（㉘，舊 harness） | 本樹（＝㉞ 交付值） | Δ |
|---|---|---|---|
| lines / parsed | 8399 / 8399 | 8399 / 8399 | 0 |
| opaque | 8334 | 8334 | 0 |
| bdDispatch | 37 | **36** | −1（harness 修正移位） |
| bdUnknownSub | 0（偽象） | **1**（真 0x7f） | +1 ✓ 任務預期 |
| bdShort | 0 | 0 | 0 |
| ieDispatch | 27 | 27 | 0 |
| unknown | 1 | 1 | 0 |
| recognized（test 印出） | 8398（99.9881%） | **8397（99.9762%）** | −1 |

逐項 bucket 對照 ㉞ 交付值：**全部一致**（36/1/0/27/1/8334/8399）。

### golden b801 up（28,928 幀，golden-b801-up.tsv 經同一 harness 重放）

| 指標 | 修正前（㉞） | 本樹 | ㉞ 交付值 |
|---|---|---|---|
| 可重放 | PANIC（10B empty bundle） | **28928/28928 全 parse，badEnvelope=0** | ✓ |
| opaque | 28688 | **28688** | ✓ |
| bdDispatch / bdUnknownSub | 0 / 0 | **0 / 0** | ✓ |
| ieDispatch | — | **238** | — |
| unknown | 2（0x7f×2） | **2（0x7f×2）** | ✓ |
| recognized | — | 28926（99.9931%） | — |

### ⚠ 百分比口徑唔一致（記錄在案，唔當紅閘）

任務條「認出率 ≥99.98%」源自 ㉞ 報告寫嘅「99.9881% Δ=0」。但 test 計法係
`recognized = opaque + bdDispatch + ieDispatch`（`b8_movecap_replay_test.go:118`，與 wt-bd16 原版逐 byte
一致）：harness 修正按任務要求把 1 幀由「偽 recognized」移去 `bdUnknownSub`，機械上 recognized 必然
8398→8397＝**99.9762%**。㉞ 報告自己嘅 bucket 表（bdDispatch 37→36）已蘊含此數，其百分比欄係內部
矛盾（99.9881% 需要將 bdUnknownSub 幀計入 recognized）。golden 側同理：㉞ 寫「100.0%（28928/28928）」，
test 實印 28926（99.9931%），差別全在 unknown=2 嗰兩條 0x7f。
**判定**：零能力退化——recognized 減少完全等於任務明文要求嘅 bdUnknownSub 0→1 重分類，bucket 逐項
合 ㉞ 交付值；五閘全綠，照任務「唔硬湊綠」原則如實記錄原字面口徑，留 Vincent 定奪口徑（唔擅自改
test 計法凑數）。

## 4. /tmp/int-bin3/ 重組（預組備用；int-bin／int-bin2 零掂）

`cd src && GOWORK=off go build -o /tmp/int-bin3/<bin> ./cmd/<bin>`，三支全建成功：

| binary | sha256 |
|--------|--------|
| tw2cluster | 73b92300b90a03ec7f81a5f8ca0d0ab800d92ee4e181dc64bdb99f2e8f40bb71 |
| tw2gate | 9b51bcf9721bd6ab1fb7861e426a0707f88ac92e9af9fb26679f1dc3e9d72563 |
| tw2game | 37baa7abfb548e6a602dfc872d2d48aeefc88543f6ee50d9aedbd86c42f04408 |

另存 `/tmp/int-bin3/sha256.txt`。唔 push、唔部署、唔啟動（待 Vincent 批）。

## 5. 契約收尾

- 工作流：取證＝git 合併＋逐 hunks 核對＋五項全量閘＋雙重放＋重組二進制；族＝integration。
- CF gate：integrate-next-r3 count=0 opposing=false。
- 證偽條款：任一閘唔綠即停手——五閘全綠未觸發；重放口徑差異如實記錄（§3 ⚠）。
- 壓縮：30 分 → 20 分（依據 pk-9faba0f7：㉘ 同規模實測 323s 流程照抄；實際三合併零衝突零人工解）。
- 契約⑮：源碼證據只用 ORIG 偽代碼／tx2-go-re 源碼；本 lane 未引新引擎行為結論。
- protocol.json：未掂 ✓｜CF/MCP：未寫（本 lane 禁，知識寫入歸主線）✓｜未 push ✓｜
  主 checkout／wt-map／VM／服務：零掂 ✓

## 6. 行為影響面

- 合併後 src 行為＝三線交付疊加：AvatarStateAdd guards（㉙）、emote 0xF0 proper form（㊱）、
  bd-bundle trailing 0x95/0x07 分派＋harness sub=body[4]（㉞）。無跨線新交互面。
- NOT_RUN：live tw2.exe 實機驗證（離線線禁 VM）；int-bin3 啟動驗證（待批）；重放口徑（≥99.98% vs
  99.9762%）嘅最終認可（主線決定）。
- blocker：無。
