# W9/T9 — v8 覆核交付紀錄（proto/w9-delivery）

日期：2026-12-29｜執行者：W9 子代理｜worktree：`~/rea-work/tx2-go-re-wt-w9` @ 9ef5e16（W8 tip）
主報告：`reports/tx2/v7-blindspot-resolution.md`
CF gate：plan-task-decomposition count=0 opposing=false

## 交付物

- **新**：`tools/v7/consistency_check.py`（三方對帳器：證據檔↔標記顏色↔v8 DOM；硬閘 conflicts>0 → exit 1）
- **新**：`reports/tx2/v7-blindspot-resolution.md`（10 項逐項＋普查差異 27 vs 31＋VLM 佐證）
- **修（最小 diff）**：`tools/v7/audit_v8.py` 檔頭 `#` 註解 → 同內容 module docstring
  （無參數時由印「None」改為印 usage；參數契約不變，仍 exit 1／帶兩參數 14/14 exit 0）
- **唔入 git**：`artifacts/tx2-map-v{7,8}.html`（唯讀複製自 wt-w8 artifacts/，sha 見主報告 §0）

## 機器重現（全部本 worktree 實跑）

```
$ cd ~/rea-work/tx2-go-re-wt-w9
$ python3 tools/v7/consistency_check.py tools/v7/evidence/SUMMARY.md artifacts/tx2-map-v8.html
checked=10 consistent=10 conflicts=0
exit=0
$ python3 tools/v7/consistency_check.py tools/v7/evidence/SUMMARY.md artifacts/tx2-map-v8.html; echo exit=$?   # Qwen4 獨立複跑用呢條
$ python3 tools/v7/audit_v8.py artifacts/tx2-map-v7.html artifacts/tx2-map-v8.html
AUDIT PASS: 14/14 checks passed
exit=0
$ python3 tools/v7/audit_v8.py        # 無參數＝印 usage、exit 1（正確契約；「無參數 exit 0」係錯報）
$ python3 tools/v7/migrate_check.py artifacts/tx2-map-v7.html artifacts/tx2-map-v8.html
total=31 migrated_green=10 kept=21 lost=0
exit=0
```

## 閘門負面測試（scratch /tmp/w9neg，唔動交付檔）

```
$ sed -i 's/| m03-gm-server-construct | resolved |/| m03-gm-server-construct | unresolved |/' /tmp/w9neg/evidence/SUMMARY.md
$ python3 tools/v7/consistency_check.py /tmp/w9neg/evidence/SUMMARY.md /tmp/w9neg/tx2-map-v8.html
CONFLICT m03-gm-server-construct [evidence] SUMMARY verdict='unresolved' not resolved
checked=10 consistent=9 conflicts=1
exit=1
```

## audit_v8.py CLI 契約（核實結論）

- 無參數 → 印 usage、**exit 1**（Qwen4 報「輸出 None exit 0」錯誤；「None」成因＝原檔無
  docstring，`print(__doc__)` 列印 None——已用最小 diff 轉 docstring 修復輸出）
- 正確調用＝`python3 tools/v7/audit_v8.py artifacts/tx2-map-v7.html artifacts/tx2-map-v8.html`

## 證據契約（OBS 3.2.2）四欄

**Proven**：三方對帳 10/10 一致 conflicts=0 exit 0；負面測試 exit 1 偵測有效；audit 14/14；migrate_check lost=0。
**Inference**：見主報告 §1／§5。
**Missing／缺口**：tooltip hover 未自動測；235 無頭截圖未做；視覺語義終審未做（等 Vincent）；
Qwen4 獨立複跑未做（plan 分工）。
**Verification result**：上述全部實跑，退出碼如列。

## HOLD — Step 4

等 Manager 轉呈 Vincent 視覺終審（材料同打開方式見主報告 §4）。W9 唔直接 contact 用戶。

## CF staging candidate（留 Manager 提交，W9 唔寫 MCP）

```json
{"record_type":"FINDING","title":"W9: v8 覆核交付——三方對帳 checked=10 conflicts=0（閘 PASS）＋audit_v8 CLI 契約核實",
 "summary":"tools/v7/consistency_check.py：SUMMARY verdict↔registry 綠色 replacement↔v8 DOM text 三方逐 file:line 對帳，checked=10 consistent=10 conflicts=0 exit 0；負面測試（tamper m03 verdict）conflicts=1 exit 1，閘有效。migrate_check 複跑 total=31 migrated_green=10 kept=21 lost=0。audit_v8 正確調用＝帶 v7+v8 兩參數 14/14 exit 0；無參數＝印 usage exit 1（Qwen4「無參數 exit 0」係錯報；「None」成因＝原檔無 docstring，已最小 diff 轉 docstring 修復）。普查差異：plan 引 ❓12/❌7/⚠️8=27 與原件權威普查 ❓7/❌14/⚠️10=31 不符（markers_registry.py 頭註釋記錄，31 為準）。視覺語義終審留 Vincent：v8＝~/rea-work/tx2-go-re-wt-w9/artifacts/tx2-map-v8.html（sha256 55a079b9dfcaa080）。",
 "evidence":[{"kind":"artifact","ref":"~/rea-work/tx2-go-re-wt-w9/artifacts/tx2-map-v8.html"},
             {"kind":"fileline","ref":"tools/v7/consistency_check.py"},
             {"kind":"fileline","ref":"tools/v7/audit_v8.py"},
             {"kind":"fileline","ref":"tools/v7/markers_registry.py"}],
 "idempotency_key":"w9-v8-review-delivery-20261229"}
```
