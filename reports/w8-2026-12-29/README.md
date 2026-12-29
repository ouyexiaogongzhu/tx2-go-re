# W8/T8 — v8 標記遷移報告（proto/w8-v8migrate）

日期：2026-12-29｜執行者：W8 子代理｜worktree：`~/rea-work/tx2-go-re-wt-w8` @ bfb6c44（W7 tip）
壓縮：原 ETA 1d → 1d｜依據：pk-039ddc24（Step2 lost=0 硬閘）

---

## Step 0 — v7 原件定位（找到，冇造假）

Manager 已掃：tx2-go-re repo、git 全歷史、`~/rea-work/tx2/reports` — 都冇。W8 補掃：

1. **235 `~/rea-work/` 全域掃**（`find . -name 'tx2-map*'`）：只有 `tx2-map/`（地圖資產目錄，非 html）。
2. **跨 repo git 歷史** `git log --all --diff-filter=A --name-only -- '*.html'`：
   - `tx2-go-re`：0 命中
   - `tx2-map`：0 命中
   - `tx2`：僅 `bc69fa9e4`（cursor 交付，gm/dataview/quest UI html，同 map 無關）
3. **W7 `tools/v7/list_markers.py:6` 寫明來源**：
   `# Source of markers: file:///home/vincent/tx2-map-v7.html (v7r2, pk-2c44da76)`
   → 唔喺 235 `$HOME`，係 **183 本機** `/home/vincent/tx2-map-v7.html`。
4. **產生腳本都搵到**：183 `~/.hermes/profiles/qwen4/cache/scratch/build_v7b.py`（v7r2）
   ＋ `cf_record_v7r2.py`（pk-2c44da76 payload）。

**原件驗證（機器可重現）**：

```
$ python3 - <<'EOF'   # build_v7b.py in-memory 重跑（唔覆寫原件）
repro bytes: 3599105 sha: 236c60a97011ab07
current bytes: 3599105 sha: 236c60a97011ab07
identical: True
EOF
$ sha256sum artifacts/tx2-map-v7.html
236c60a97011ab070bd8d95290069bfd8eca49a69854075a956e4e3afed8c990  artifacts/tx2-map-v7.html
```

→ `build_v7b.py` 逐 byte 重現現存 v7；`md5(v7@183) == md5(v7@235 artifacts/) == d9f37a3d046a85796ff9fecbbc7057bf`。

注意：pk-2c44da76 記嘅 sha（321b650398e7c37f, 3598577B）同現存檔（236c60a9…, 3599105B）唔同——
記錄係 r2 早期迭代；`build_v7b.py` 係 r2 之後再修嘅版本（加咗 s1 存疑❓等），重現現存檔。溯源以 generator＋現存 byte 為準。

### Step 0 第一條問題：普查對帳

plan T8 Step2 引用嘅普查 **❓12/❌7/⚠️8＝27** 同 v7 原件對唔上：

| 計法 | ❓ | ❌ | ⚠️ | 總 |
|---|---|---|---|---|
| v7 原件 raw char count | 10 | 15 | 11 | 36 |
| 減 legend／歷史引用（5 個：subtitle「✅⚠️❌＝實測覆蓋」、圖①②header「❓＝未證」×2、note「v5 原標❓」） | 7 | 14 | 10 | **31** |

**冇任何計法得出 ❓12/❌7/⚠️8**（ dedup by subject ＝ 6/13/9＝28，都唔係 27）。
plan 原文寫明「以你定位到嘅 v7 原件實際普查為準」→ **以 31 為權威普查**，
差異已寫入 `tools/v7/markers_registry.py` 頭註釋，等 Manager 考慮更新 plan 引用。

W7 嘅 10 個 resolved marker 對帳（全部喺 31 入面）：

| marker_id | v7 錨點（marker_registry 同款） |
|---|---|
| m01-spawn-order | 圖① a4「順序❓未證」＋圖② clu「spawn→全14類（順序❓）」 |
| m02-dialog-open-timing | 圖① h2「開啟時機❓」 |
| m03-gm-server-construct | 圖① g4「有冇構建 Server❓」 |
| m04-world-persist-knob | 圖① e3「⚠️TW2_WORLD_PERSIST」 |
| m05-s1-variant-file | note「→存疑❓」 |
| m06-gm-forward-write | 圖② dorm「轉發未證❓」 |
| m07-teamask-direction | 圖② TeamAsk edge（歷史❓已修正，無普查符號，n=0） |
| m08-actcode-not-in-roster | 圖② act「啟動碼 ❌未啟動」 |
| m09-gjson-silent-load | canvas 靜態數據「❌零載入日誌」 |
| m10-tlnavg-header-only | canvas nav「⚠️tl.navg僅24B疑空圖」 |

其餘 21 個符號（❌12/⚠️8/❓1）＝ runtime/OBS lane 標記，W7 冇證據檔 → 唔准轉綠。

---

## Step 1 — 遷移規則實作（證據驅動，硬閘）

交付檔（全部 commit 喺 `tools/v7/`，tools/v7/* sole writer＝W8）：

- `markers_registry.py` — 31 條 marker 註冊表（id／kind／anchor／replacement／n），census 規則寫死喺頭註釋
- `build_v8.py` — v7＋registry＋evidence → v8；**硬閘**：每個要轉綠嘅 marker 必須
  (a) `evidence/SUMMARY.md` 有 `resolved` 行、(b) `evidence/mX-*.md` 存在、(c) registry 與 SUMMARY resolved id 集合完全相等，否則 abort（exit 2）
- `migrate_check.py` — Step 2 硬閘比對
- `audit_v8.py` — Step 3 確定性審計

規則：resolved → ✅＋file:line（evidence tooltip `title="evidence/mX.md"`）＋圖① q-class 四節點重色為綠 `res`；
unresolved → 保留原符號＋「⏳查證中」註記。

**硬閘負面測試（實跑）**：

```
$ # tamper SUMMARY: m03 verdict=unresolved
BUILD FAIL: m03-gm-server-construct: SUMMARY verdict=unresolved not resolved   (exit 2)
$ # rm evidence/m03-gm-server-construct.md
BUILD FAIL: m03-gm-server-construct: no evidence file … — 硬閘：無證據唔准轉綠   (exit 2)
```

---

## Step 2 — 機器比對（硬閘 lost=0）

```
$ cd ~/rea-work/tx2-go-re-wt-w8
$ python3 tools/v7/migrate_check.py artifacts/tx2-map-v7.html artifacts/tx2-map-v8.html
total=31 migrated_green=10 kept=21 lost=0
exit=0
```

- total 31＝v7 權威普查（❓7/❌14/⚠️10），一個唔少
- migrated_green 10＝W7 resolved 10 個 marker_id 全部有證據檔先轉綠（m01 兩個錨、m07 為 edge 註記 n=0）
- kept 21＝其餘標記原符號保留＋⏳查證中
- lost=0 → 硬閘 PASS；registry↔SUMMARY id 集合逐個對帳 PASS

## Step 3 — v8 產生＋本機確定性審計

```
$ python3 tools/v7/build_v8.py artifacts/tx2-map-v7.html tools/v7/evidence artifacts/tx2-map-v8.html
total=31 migrated_green=10 kept=21 lost=0
wrote artifacts/tx2-map-v8.html bytes=3600695 sha256=55a079b9dfcaa080
exit=0
$ python3 tools/v7/audit_v8.py artifacts/tx2-map-v7.html artifacts/tx2-map-v8.html   # 14/14 PASS, exit 0
```

審計要點：mermaid blocks 2=2、canvas nodes 26=26、script 3=3、addEventListener 25=25（互動綁定無變）、
external refs 均無（standalone 不變）、剩餘符號 ❓4/❌13/⚠️9 如預期、查證中 18、
**v8 == v7＋registry 記錄嘅 transform 逐一重放（無其他 drift）**、確定性：同 input 重跑兩次 byte-identical。

**瀏覽器渲染 DOM 確定性檢查（183 實載 v8，非目檢）**：
兩個 mermaid SVG 渲染成功、無 MERMAID_ERR；渲染後 `textContent` 逐字含全部 11 個綠色註記
（supervisor.go:151／main.go:46／dialogdb.go:62／clock.go:75／svclib.go:75／main.go:15／impl.go:54／
supervisor.go:91／catalog.go:28／navgrid_test.go:66）＋「⏳查證中」＋保留符號（⚠️靜默、❌零span、❌未啟動）全數 true。

**本機 VLM（183:8199, Qwen2.5-VL-3B）逐字引用**（完整原文見 `artifacts/vlm_results*.txt`）：
- crop_a4：「有綠色底節點寫住『順序✅已證』…有檔案行號文字（supervisor.go:151）…仲見唔到 ❓」
- crop_g4：「有綠色底節點寫住『✅已證有構建 Server』。有 main.go:46 呢段文字。」
- crop_left：「PASS：…『載入靜默＝已證』和 catalog.go:28。PASS：…『header-only已證』和 navgrid_test.go:66。」
- t_act：「PASS（啟動碼 ✅已證 roster不含）」
- t_dorm：「有『⏳查證中』…有『無已證調用邊❓』…tw2mini/tw2native 係有 ❌」
- **VLM 失真記錄（如實）**：crop_fig2 全 No、crop_row「全部冇」、crop_g4 謂見 ❓、t_clu 兩張只覆述問題——
  與 DOM 確定性檢查矛盾；按 skill 紀律先信 DOM（全部 true），VLM 3B 小字／多節點場景不可靠。
  **視覺語義終審歸 Vincent**；本報告不作任何目檢宣稱（本帳號 vision text-only）。

## Step 4 — 產物與 commit

- **入 git**（本 worktree）：`tools/v7/{markers_registry,build_v8,migrate_check,audit_v8}.py`＋本報告
- **唔入 git**（artifacts/，untracked）：
  - `~/rea-work/tx2-go-re-wt-w8/artifacts/tx2-map-v7.html`（3,599,105 B, sha256 236c60a97011ab07…）
  - `~/rea-work/tx2-go-re-wt-w8/artifacts/tx2-map-v8.html`（3,600,695 B, sha256 55a079b9dfcaa080…）
  - `artifacts/vlm_results.txt`／`vlm_results2.txt`＋9 張 crop png（VLM 原始佐證）

## 證據契約（OBS 3.2.2）四欄

**Proven**：v7 原件定位＋byte 級溯源（build_v7b.py 重現）；遷移 lost=0（機器比對 exit 0）；
10 resolved marker 全部有 SUMMARY resolved 行＋evidence file 才轉綠（負面測試 exit 2）；
v8 渲染 DOM 含全部註記（textContent true）。
**Inference**：plan 普查 ❓12/❌7/⚠️8 推測出自早期 r1/r2 迭代或另一計法；原件 31 為準（plan 原文授權）。
**Missing／缺口**：v8 瀏覽器 tooltip hover 行為未測（title attr 屬原生行為）；235 無頭渲染截圖未做（183 實載代替）。
**Verification result**：migrate_check exit 0；audit 14/14；硬閘負面測試 2/2 abort；VLM round1 3/5 可讀、round2 2/4 可讀，其餘與 DOM 矛盾已記錄。Qwen4 Step1 三方核對待跑。

## CF staging candidate（留 Manager 提交，W8 唔寫 MCP）

```json
{"record_type":"FINDING","title":"W8: v7 原件定位於 183 /home/vincent/tx2-map-v7.html＋v8 遷移 lost=0",
 "summary":"v7 原件＝183 /home/vincent/tx2-map-v7.html（sha256 236c60a97011ab07，3,599,105B），由 scratch/build_v7b.py 逐 byte 重現；pk-2c44da76 記嘅 321b6503 係早期 r2 迭代。普查對帳：plan 引 ❓12/❌7/⚠️8=27 與原件對唔上；權威普查＝❓7/❌14/⚠️10=31（減 5 個 legend/歷史符號）。v8（tx2-map-v8.html sha256 55a079b9dfcaa080）證據驅動遷移：10 resolved 全轉綠、21 kept＋⏳查證中、migrate_check total=31 migrated_green=10 kept=21 lost=0（exit 0）；硬閘負面測試 exit 2。審計 14/14 PASS＋渲染 DOM textContent 全 true。",
 "evidence":[{"kind":"artifact","ref":"~/rea-work/tx2-go-re-wt-w8/artifacts/tx2-map-v8.html"},
             {"kind":"fileline","ref":"tools/v7/migrate_check.py"},
             {"kind":"fileline","ref":"tools/v7/markers_registry.py"}],
 "idempotency_key":"w8-v8migrate-20261229"}
```
