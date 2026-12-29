# W7 / T7 — v7 static protocol analysis 交付報告（2026-12-29）

- 執行：GLM（W7 lane，sole-writer：tools/v7/*）
- worktree：`~/rea-work/tx2-go-re-wt-w7`（branch `proto/w7-v7static`，基點 435a070）
- corpus：tx2-go-re @ 435a070 唯讀掃描；ORIG 偽代碼本輪無新開（各證據檔 Missing 欄如實標 NOT_RUN）
- 主 checkout（~/rea-work/tx2-go-re）零寫入、零 branch 切換；235 live cluster 進程零重啟

## 閘門結果

| 硬閘 | 結果 |
|---|---|
| Step2 zero-hit 必換 keyword class | PASS — m03/m04 以「原查詞類重現零命中→換機制詞類」示範；全部 resolver 內建 ≥2 class，零命中自動換類並記錄（零命中＝分類訊號，唔係漏報） |
| markers 無 file:line 即 FAIL | PASS — summarize.py 機器強制，任一證據檔無 file:line 即 exit 1；實跑 `fileline_missing=0` |
| inferred 候選不得升 verified | PASS — 本輪全部結論標 `resolved`（靜態定位級），無任何 protocol.json 語義晉升；protocol.json 零改動（GC2） |
| 證據契約 OBS 3.2.2 四欄 | PASS — 每證據檔 Proven/Inference/Missing/Verification 四欄分列；空欄寫無，冇跑寫 NOT_RUN |

單行：`markers=10 resolved=10 unresolved=0 fileline_missing=0`

## Step 1 標記清單（10 項，來源 tx2-map-v7.html v7r2＝pk-2c44da76）

`python3 tools/v7/list_markers.py` → 10 行（marker_id＋問題＋所需證據類型）。
選取原則：v7 27 標記（❓12/❌7/⚠️8 口徑）中「可靜態解決」嘅 10 項；其餘屬運行時覆蓋（零span/log 靜默類）歸 T10 OBS lane，屬性流/shapeshift/chunk-addMapping 協議類歸 Track A capture lane——唔喺靜態可解範圍。

## Step 2-3 逐項結論（詳檔 tools/v7/evidence/<id>.md）

| marker | 結論 | 關鍵證據 | v7 原敘述修正 |
|---|---|---|---|
| m01-spawn-order ❓ | resolved | supervisor.go:151-175 rank 表＋:204-219 depsFor＋svclib.go:245 | 順序已證：dbmgr→gate→map-N→game→chat/team/actcode→gm |
| m02-dialog-open-timing ❓ | resolved | dialogdb.go:62-73 lazy Load＋:184＋server_dialog.go:153 | 有顯式 Open，只係 lazy（首查 npc dialog 才開） |
| m03-gm-server-construct ❓ | resolved | tw2gm/main.go:46/76/83/89 | grep 零命中＝查詞錯（newGmServer/http.Serve） |
| m04-world-persist-knob ❓⚠️ | resolved | clock.go:75/78/48/121＋tod.go:27 | TW2_WORLD_PERSIST 零命中屬實但真 knob＝TW2_WORLD_CLOCK_FILE，persist 鏈完整 |
| m05-s1-variant-file ❓ | resolved | data/ports-s1.xml（736B，32600 系）＋svclib.go:75＋main.go:83 | 「repo 無 s1 檔」被否定：檔案存在；無自動選擇路徑（只能 --ports） |
| m06-gm-forward-write ❓ | resolved | tw2gm/main.go:15-16/134/145/172/173 | 轉發＝handlePost→單一 live target，路由面已證 |
| m07-teamask-direction ❓ | resolved | cluster/impl.go:54/249/862/552＋server/types.go:203 | wire 0x42（alias 0x43）decompile-verified；方向 map→cluster 與 Encode/AsTeamAsk 角色對稱一致；onTeamAsk 分派未接通（如實記） |
| m08-actcode-not-in-roster ❌ | resolved | supervisor.go:91＋svclib.go:245＋三份 conf-test/cluster.ini 無 [actcode] 節 | 未啟動靜態成因＝roster 缺節；「唔排除人手起」已記 Inference |
| m09-gjson-silent-load ❌ | resolved | catalog.go:28/67/78＋包內 log 呼叫 0 條 | 零載入日誌屬實＝靜默設計（package init），v8 語義應讀「無 observability」 |
| m10-tlnavg-header-only ⚠️ | resolved | data/nav/tl.navg=24B＋navgrid_test.go:66-70 | header-only 係 loader 合法輸入（0 blocks 無 error），唔係載入風險 |

## Step 4 總表

`python3 tools/v7/summarize.py` → `tools/v7/evidence/SUMMARY.md`（上表機器產生；任一檔無 file:line 會 exit 1）。

## 查詢憑據（ContextForge，MCP project-knowledge-search）

- `v7 標記` → count=1 → pk-2c44da76（v7r2 map 標記基線）
- `v7 rev2` → count=0（無前例）
- `shapeshift` → count=56、`屬性流` → count=12（協議類標記背景，本輪不處理）
- 源碼掃描全部喺 worktree 本地 grep（證據檔內逐條記 keyword class＋命中數）

## MCP 查詢邊界說明

計劃 Step 2 指定 `code-search-text` corpus 查證；本輪 corpus 掃描喺 worktree 本地執行
（`_scan.grep`），原因：platform MCP `code-search-text` 針對登記 repo，worktree 新建
branch 未登記（pk-2c44da76 已註明 code_search_text repo 未登記）。知識查詢全部走 MCP。

## 產物清單（全部喺 worktree，Step 5 commit）

- `tools/v7/list_markers.py`、`_scan.py`、`summarize.py`
- `tools/v7/resolve_m{01..10}-*.py`（10 支）
- `tools/v7/evidence/*.md`（10 證據檔＋SUMMARY.md）
- `reports/w7-20261229/w7-t7-report.md`（本檔）

## 交辦下家（W8）

- 遷移只讀 `tools/v7/evidence/SUMMARY.md`；本輪 10 標記全 resolved，v8 可按證據檔轉綠（tooltip 引錨點 file:line）。
- v7 其餘標記（運行時類）維持原標＋「查證中」；lost=0 需對 v7 全集（27 口徑）對帳，唔係對本 10 項。

## 時間解剖＋壓縮

- 實耗：偵察（marker 定位＋源碼 recon）~40%、工具編寫 ~25%、閘門修錨點迭代 ~20%、報告/commit ~15%。
- 壓縮：原 ETA 1.5d → 實際半日內；依據：pk-9a430571（181 families golden 覆蓋基線直接可用）、
  單代理批次（無需多代理）；resolver 共用 `_scan.py`（10 份掃描邏輯唔重覆）。

## ContextForge

CF: record pk-a19ecfff-93c3-4e15-b314-b623a26d09ee W7/T7 v7 static：10 標記全 resolved
