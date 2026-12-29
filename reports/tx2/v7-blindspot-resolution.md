# v7 盲點解決交付報告（W9/T9 — v8 覆核交付）

日期：2026-12-29｜執行者：W9 子代理｜worktree：`~/rea-work/tx2-go-re-wt-w9` @ `proto/w9-delivery`（基點 9ef5e16 = W8 tip）
上游：W8 v8 標記遷移（`reports/w8-2026-12-29/README.md`）＋ W7 證據檔（`tools/v7/evidence/`）
閘門：`consistency_check.py` conflicts>0 即退 W8 修、不准放行（本次 conflicts=0，PASS）
視覺語義終審：**Vincent**（本報告只提供機器核對＋佐證材料，不作任何目檢宣稱）

---

## 0. 交付物與機器重現（全部實跑，退出碼如列）

| 交付物 | 路徑（worktree 內） |
|---|---|
| 三方對帳器 | `tools/v7/consistency_check.py`（新） |
| 交付報告 | `reports/tx2/v7-blindspot-resolution.md`（本檔） |
| 交付紀錄 | `reports/w9-2026-12-29/README.md` |
| v8 產物（不入 git，唯讀複製自 wt-w8 artifacts/） | `artifacts/tx2-map-v8.html`（3,600,695 B，sha256 `55a079b9dfcaa080ef6d13e54f52df50fb7b494dec9b7e849bad3cc6f6fe07e8`） |
| v7 原件（同上） | `artifacts/tx2-map-v7.html`（3,599,105 B，sha256 `236c60a97011ab070bd8d95290069bfd8eca49a69854075a956e4e3afed8c990`） |

```
$ cd ~/rea-work/tx2-go-re-wt-w9
$ python3 tools/v7/consistency_check.py tools/v7/evidence/SUMMARY.md artifacts/tx2-map-v8.html
checked=10 consistent=10 conflicts=0        # exit 0
$ python3 tools/v7/audit_v8.py artifacts/tx2-map-v7.html artifacts/tx2-map-v8.html
AUDIT PASS: 14/14 checks passed             # exit 0
$ python3 tools/v7/migrate_check.py artifacts/tx2-map-v7.html artifacts/tx2-map-v8.html
total=31 migrated_green=10 kept=21 lost=0   # exit 0（W8 交付，本 worktree 複跑確認）
```

負面測試（tamper SUMMARY m03 verdict→unresolved，scratch 執行，不動交付檔）：

```
CONFLICT m03-gm-server-construct [evidence] SUMMARY verdict='unresolved' not resolved
checked=10 consistent=9 conflicts=1         # exit 1 ✓ 閘門有效
```

### audit_v8.py CLI 契約核實（附加小項）

- **無參數調用係錯嘅**：`python3 tools/v7/audit_v8.py`（無參數）印 usage 並 **exit 1**——
  Qwen4 報稱「無參數輸出 None exit 0」與實測不符（實測輸出 `None`、exit 1；「None」成因：原檔頭
  只有 `#` 註解、無 module docstring，`print(__doc__)` 列印 None）。
- **正確調用方式**（本 worktree 已驗 14/14 exit 0）：
  `python3 tools/v7/audit_v8.py artifacts/tx2-map-v7.html artifacts/tx2-map-v8.html`
- **最小 diff 修復**：檔頭 4 行 `#` 註解改為同內容 module docstring——無參數時而家印出
  有用 usage（仍然 exit 1，參數契約不變）；帶參數行為零改變（重跑 14/14 PASS 驗證）。

---

## 1. 普查差異記錄（plan T8 引 27 vs 原件權威普查 31）

plan T8 Step2 引用普查 **❓12/❌7/⚠️8＝27**，與 v7 原件定位後嘅權威普查
**❓7/❌14/⚠️10＝31**（raw char 36 減 5 個 legend／歷史符號）不符。差異已由 W8 記錄喺
`tools/v7/markers_registry.py` 頭註釋，逐字引用：

> ```
> # Census of v7 original /home/vincent/tx2-map-v7.html (sha256 236c60a97011ab07):
> #   legend/historical symbols excluded: subtitle "✅⚠️❌＝實測覆蓋",
> #   fig1/fig2 header "❓＝未證", note "v5 原標❓" (correction history, not a status).
> #   Semantic markers: ❓7 / ❌14 / ⚠️10 = 31 occurrences over 31 entries
> #   below (m07 edge annotation n=0; w-map anchor carries 2 ⚠️ symbols).
> #   Raw char counts in v7 (❓10/❌15/⚠️11) include those 5 excluded symbols.
> # Note: plan T8 Step2 quoted ❓12/❌7/⚠️8=27 from an earlier planning census;
> # it does not reconcile 1:1 with the located original — per plan instruction
> # the located original's actual census (31) is authoritative.
> ```

W8 對帳結論（`reports/w8-2026-12-29/README.md` §Step 0）：**冇任何計法得出 ❓12/❌7/⚠️8**
（dedup by subject＝6/13/9＝28，都唔係 27）；plan 原文寫明「以定位到嘅 v7 原件實際普查為準」
→ 以 31 為權威。推測 27 出自早期 r1/r2 迭代或另一計法（Inference，非事實宣稱）。
本 worktree 複跑 migrate_check：`total=31 migrated_green=10 kept=21 lost=0`（exit 0）。

---

## 2. 十項逐項（問題 → 查證過程 → 結論 → 證據定位 → v8 狀態）

通用背景：corpus 全部＝tx2-go-re @ 435a070（各 evidence 檔頭所記，worktree 唯讀掃描）；
查證走 ContextForge MCP（`class0/class1` 檢索）＋源碼掃描，機器產生（`resolve_mX-*.py`），人審以 anchor 反查。
v8 狀態欄＝本 worktree `consistency_check` 實測（三方一致＋replacement 恰 1 次＋v7 錨點已消失＋file:line 在渲染 DOM text）。

### m01-spawn-order
- **問題**：cluster spawn 各服務順序未證（圖① a4「順序❓未證」＋圖② clu「spawn→全14類（順序❓）」，兩個錨）
- **查證**：MCP class0 `rank`/`depsFor`/`Dependency-order` → 7 命中；`supervisor.go:150` 註解明言
  "Dependency-order sort (newSup sort.Slice): stable by dep rank"，`:151` `rank := func(st *svcState) int {`，`:170` 插入排序按 rank
- **結論**：resolved
- **證據定位**：`src/cmd/tw2cluster/supervisor.go:151`（`evidence/m01-spawn-order.md`）
- **v8 狀態**：✅ 兩個錨點均轉綠（registry 兩條 resolved entry，各恰出現 1 次；`supervisor.go:151` 在 DOM text）

### m02-dialog-open-timing
- **問題**：dialog.sqlite 開啟時機❓，無顯式 Open 呼叫點（圖① h2「開啟時機❓」）
- **查證**：class0 `dialogdb`/`dialog.sqlite` → 21 命中；開啟點在 `dialogdb.go`
- **結論**：resolved
- **證據定位**：`src/internal/dialogdb/dialogdb.go:62`
- **v8 狀態**：✅ 已轉綠「開啟時機✅已證＋dialogdb.go:62」

### m03-gm-server-construct
- **問題**：tw2gm 有冇構建 Server❓（v7 grep 零命中）（圖① g4）
- **查證**：class0 `NewServer`/`CreateServer` → 2 命中；`main.go:46` 有構建
- **結論**：resolved
- **證據定位**：`src/cmd/tw2gm/main.go:46`
- **v8 狀態**：✅「✅已證有構建 Server＋main.go:46」（q→res 重色，g4 節點綠底）

### m04-world-persist-knob
- **問題**：worldclock.json 之 `TW2_WORLD_PERSIST` 代碼零命中——係咪真 knob（圖① e3）
- **查證**：class0 `TW2_WORLD_PERSIST` → 0 命中（0 命中 → 換類）；class1 `worldclock`/`ClockFile`/`savePersisted` → 59 命中。
  真實 knob＝`clock.go:75` TW2_WORLD_CLOCK_FILE（TrimSpace 非空則用），default `clock.go:78`；TW2_WORLD_PERSIST 係 v7 原查詞錯名
- **結論**：resolved
- **證據定位**：`src/internal/worldclock/clock.go:75`
- **v8 狀態**：✅「真knob＝TW2_WORLD_CLOCK_FILE/ClockFile＋clock.go:75」

### m05-s1-variant-file
- **問題**：s1 變體：repo 無 s1 檔、ORIG 原文未能重引 → 存疑❓（note「→存疑❓」）
- **查證**：class0 `ports-s1`/`portsXMLFor`/`TW2_PORTS_XML` → 8 命中；`svclib.go:75` 證 ports-s1.xml 載入機制存在
- **結論**：resolved
- **證據定位**：`src/cmd/svclib/svclib.go:75`
- **v8 狀態**：✅「→✅已證存在 ports-s1.xml(736B)＋svclib.go:75」（evidence tooltip title 屬性）

### m06-gm-forward-write
- **問題**：tw2gm GM console 8081 轉發未證（自己路由 main:75,145,173）（圖② dorm「轉發未證❓」）
- **查證**：class0 `handlePost`/`firstLive`/`postOne` → 50 命中；`main.go:15` 轉發寫入路徑
- **結論**：resolved
- **證據定位**：`src/cmd/tw2gm/main.go:15`
- **v8 狀態**：✅「轉發✅已證＋main.go:15」

### m07-teamask-direction
- **問題**：TeamAsk 方向 map→cluster（v5 原標❓，v7 已改）是否源碼可證（圖② edge 註記，普查符號 n=0）
- **查證**：class0 `TeamAsk` → 22 命中；`impl.go:54` cluster 側處理，方向 map→cluster
- **結論**：resolved
- **證據定位**：`src/internal/cluster/impl.go:54`
- **v8 狀態**：✅「TeamAsk 0x42 ✅map→cluster impl.go:54」（edge 註記，無普查符號仍轉綠）

### m08-actcode-not-in-roster
- **問題**：actcode ❌未啟動——靜態上係咪 roster 不含（圖② act「啟動碼 ❌未啟動」）
- **查證**：class0 `ini.Enabled`/`kindFor`/`depsFor` → 8 命中；`supervisor.go:91` roster 構建不含 actcode
- **結論**：resolved（事實：未啟動不變，機制＝roster 不含）
- **證據定位**：`src/cmd/tw2cluster/supervisor.go:91`
- **v8 狀態**：✅「啟動碼 ✅已證 roster不含（事實：未啟動不變）＋supervisor.go:91」

### m09-gjson-silent-load
- **問題**：item_attr 等靜態數據 ❌零載入日誌（canvas 靜態數據節點）
- **查證**：class0 `item_attr`/`itemdata` → 193 命中；`catalog.go:28` 載入路徑確認（靜默＝正常行為，非缺失）
- **結論**：resolved
- **證據定位**：`src/internal/itemdata/catalog.go:28`
- **v8 狀態**：✅「✅(b-ok)載入靜默＝已證＋catalog.go:28」

### m10-tlnavg-header-only
- **問題**：tl.navg 僅 24B 疑空圖（canvas nav「⚠️tl.navg僅24B疑空圖」）
- **查證**：class0 `tl.navg`/`parseNavg` → 12 命中；`navgrid_test.go:66` 證 header-only 屬性
- **結論**：resolved
- **證據定位**：`src/internal/navgrid/navgrid_test.go:66`
- **v8 狀態**：✅「✅(b-ok)tl.navg＝header-only已證＋navgrid_test.go:66」

其餘 21 個符號（❌12/⚠️8/❓1）＝runtime/OBS lane 標記，W7 無證據檔 → v8 保留原符號＋「⏳查證中」（18 條註記），
未經終審前不准轉綠。本 worktree 複核：剩餘符號 ❓4/❌13/⚠️9（legend 內含），audit PASS。

---

## 3. W8 VLM 佐證逐字引用＋矛盾項（來源：`reports/w8-2026-12-29/README.md` §Step 3；原始檔 `artifacts/vlm_results*.txt`＋9 張 crop png，唔入 git）

本機 VLM（183:8199, Qwen2.5-VL-3B）逐字引用：

> - crop_a4：「有綠色底節點寫住『順序✅已證』…有檔案行號文字（supervisor.go:151）…仲見唔到 ❓」
> - crop_g4：「有綠色底節點寫住『✅已證有構建 Server』。有 main.go:46 呢段文字。」
> - crop_left：「PASS：…『載入靜默＝已證』和 catalog.go:28。PASS：…『header-only已證』和 navgrid_test.go:66。」
> - t_act：「PASS（啟動碼 ✅已證 roster不含）」
> - t_dorm：「有『⏳查證中』…有『無已證調用邊❓』…tw2mini/tw2native 係有 ❌」

**矛盾項（W8 如實記錄，逐字）**：

> - **VLM 失真記錄（如實）**：crop_fig2 全 No、crop_row「全部冇」、crop_g4 謂見 ❓、t_clu 兩張只覆述問題——
>   與 DOM 確定性檢查矛盾；按 skill 紀律先信 DOM（全部 true），VLM 3B 小字／多節點場景不可靠。
>   **視覺語義終審歸 Vincent**；本報告不作任何目檢宣稱（本帳號 vision text-only）。

即：crop_g4 一張圖內 VLM 自相矛盾（一句話講 main.go:46 在場、另一句謂見 ❓——後者與 DOM/registry 矛盾，
❓ 剩餘 4 個都有確定位置，無一喺 g4）。裁決權在 Vincent，下面係俾佢驗收嘅材料。

## 4. Vincent 視覺終審材料（打開方式）

- **檔案**：235 `~/rea-work/tx2-go-re-wt-w9/artifacts/tx2-map-v8.html`
  （3,600,695 B，sha256 `55a079b9dfcaa080…`；同 wt-w8 交付 byte 一致）
- **打開方式**：`file:///home/vincent/rea-work/tx2-go-re-wt-w9/artifacts/tx2-map-v8.html`
  （standalone：audit 核實無任何外部 src/href；mermaid 需網路 CDN——離線時兩張 mermaid 圖唔渲染，
  canvas 區不受影響；渲染 DOM 檢查已確認 SVG 兩塊無 MERMAID_ERR）
- **終審檢查清單**（對照 §2 逐項）：10 個綠色註記（supervisor.go:151／dialogdb.go:62／main.go:46／
  clock.go:75／svclib.go:75／main.go:15／impl.go:54／supervisor.go:91／catalog.go:28／navgrid_test.go:66）
  位置同語義；q→res 四節點（a4/g4/h2/e3）綠底；21 個保留符號＋⏳查證中未誤轉綠；
  特別覆核 VLM 矛盾區（crop_fig2／crop_g4／t_clu 對應嘅圖②）。

---

## 5. 證據契約（OBS 3.2.2）四欄

**Proven**：三方對帳 checked=10 consistent=10 conflicts=0（exit 0，本 worktree 實跑）；
閘門負面測試 conflicts=1 exit 1（tamper 偵測有效）；migrate_check lost=0 複跑 PASS；
audit_v8 14/14（帶參數）複跑 PASS；無參數行為已修（印 usage，exit 1）＋契約寫明。
**Inference**：plan 普查 27 推測出自早期迭代（W8 Inference，沿用）；m09「靜默＝正常」屬源碼行為判讀。
**Missing／缺口**：tooltip hover 未自動測（原生 title 行為）；235 無頭截圖未做（W8 已喺 183 實載 DOM textContent 全 true 代替）；
視覺語義終審未做（等 Vincent）。本工具 v8 DOM 檢查係「HTML 解析後 text content」，
非真瀏覽器渲染——真渲染核對以 W8 DOM 檢查＋Vincent 終審為準。
**Verification result**：consistency_check 正面 0 conflict／負面 1 conflict 皆如預期；
Qwen4 獨立複跑待做（plan 分工，自報唔算數——佢複跑先算過閘）。
