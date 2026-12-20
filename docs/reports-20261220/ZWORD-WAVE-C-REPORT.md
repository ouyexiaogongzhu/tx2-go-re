# Wave C：656 raw-C unstrip 配對升級＋cross-module 清理＋BSim 特徵前置（2026-12-21）

工具：unstrip v2.2.0 prebuilt（`bin/unstrip`）；對象 exe：`/home/vincent/code/tx2djserver/tw2106serverc-v1.{0,1}/bin/`（store bid sha256 已驗＝v1.1）。
repo `tx2-go-re` 零改動（唯讀）。腳本：`~/rea-work/zword-rescue-scout/wavec.py`。

## ① 656 條 raw-C 配對升級（`rawc-rename-v2.json`）

方法：656 條（`extract/reskip_matches.json`，土法 mangling 配對）逐條取回 decompile JSON 嘅真地址，
對 **v1.1 unstrip 函數表**（14 exe 全重跑，地址→start/size/name/簽名/來源檔）做 addr-in-range 配對；
另對 14 exe 跑 `unstrip --diff v1.0` 收 build 間穩定性摘要。

**結果：656/656 confirmed，0 renamed，0 真無名。**

- 每條地址都正正落入同名 v1.1 pclntab 函數入面 → mangling 土法配對全部正確（地址級驗證）。
- 其中 63 條 unstrip 返埋**完整函數簽名**（參數＋回傳，例 `(*Server).gmKickLocked(func(*session.Session) bool, string) ([]server.GmKickRow, int)`），已記 `note=signature-upgraded`。
- `--diff v1.0→v1.1` 摘要入 `meta.diff_summaries`：14 exe 全部「paired by name」為主；tw2server 有 5 renamed／65 added（v1.1 新函數）、tw2gate/map 各 6 renamed／~60 added。

## ② cross-module matched 嫂疑清理（`crossmodule-audit.json`）

- caveat（pk-f30f3e5e）記 61 條；**用 `parity_diff.py` 自己嘅 `module_of_orig`/`module_of_go` 重算＝64 條 MATCHED**（61 嘅 ad-hoc 計法重現唔到，Δ3；64 係可重現定義，全數入審）。
- 逐條對 Go src（`src/internal/*`、`src/cmd/*`）grep `func <name>(` 判真偽：

| verdict | 數 | 意思 |
|---|---|---|
| parity-wrong-right-impl-exists | 29 | parity 指錯 module；正確 module 有真 impl（例 `config.resolveRoot`→`config/config_impl.go:210`） |
| parity-wrong-right-stub-exists | 8 | 正確 module 只有 stub（例 `console.Exit`→`console/stubs.go:85`） |
| cross-confirmed | 8 | 名字只存在於被指嘅 module，係真 cross（例 `config.LoadAoiRadius` 真身喺 server） |
| no-impl-found | 7 | Go src 全樹無此函數定義 |
| orig-module-unattributed | 12 | ORIG 名解析唔出 module（`logg.(*Logger).*`、`main.*` 等），照 hit 列出 |

- 例證 caveat：`dakdata.Spaces` parity 指去 `npcdata/stubs.go:129`，審出 `npcdata` 真有 `Spaces` stub（cross-confirmed 類）。

## ③ BSim 特徵前置（`simdb-prep.json`）

- 從 `out/tw2server-v1.1-unstrip-xrefs.txt`（61,747 edges）抽取 2,508 條 parity-verified 函數嘅
  call-graph 特徵：`in_degree`／`out_degree`／`callees`（名集）＋`graph_node`／addr／module／hot／go_sr。
- Join 100%：2,151 條 `orig_name` 直配＋357 條經 unstrip 地址配對，0 unjoined。
- 分佈：in-degree median 1／max 433；out-degree median 5／max 288。無 BSim 環境下此檔即特徵向量準備檔。

## 產物（全喺 235 `~/rea-work/zword-rescue-scout/`）

- `rawc-rename-v2.json`（656 條 verdict＋簽名＋diff 摘要）
- `crossmodule-audit.json`（64 條逐條 src 判定）
- `simdb-prep.json`（2,508 條特徵）
- `out/rawc-unstrip-tables-v11.json`（14 exe v1.1 unstrip 表，~103k 函數）
- `wavec.py`（重跑腳本：`python3 wavec.py [tables|task1|task2|task3|all]`）
