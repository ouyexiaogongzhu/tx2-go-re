# probe-register 20261230 — Lane ④ Task 6: 59 個 probe-expand case 註冊入正式 registry

CF gate: probe-register count=0 opposing=false（0 命中，無前例，屬首次批量註冊）

## 改動

`tools/probe/orig_prober.py`：+6 行（CASES 表尾 extend）。59 個新 case（35 uplink w5p11-45 +
24 downlink w5e05-28）以**引用方式**註冊——內容本身係 probe-expand lane 落嘅
evidence-locked JSON（`tools/probe/probe_cases/*_probe_expand.json`，sha256 golden refs），
registry 不複製內容，`list` 計數因此覆蓋全 73-case 庫。無新抽象；FAMILIES（wire 族）零改動；
baseline／gold／驗收基準零改動。

## 註冊計數

- CASES：14 → **73**（59 新註冊，註冊點單一：CASES 表，orig_prober.py:118）
- probe_cases/ 磁碟 JSON：73（14 原有＋59 expand），與 registry 一一對應

## 驗收（離線，235）

| 命令 | 退出碼 | 結果 |
|---|---|---|
| `GOWORK=off go test ./...`（tools/probe） | 0 | `ok w5probe/fuzz`、`ok w5probe/fuzzgen`（go_test.log） |
| `python3 orig_prober.py list` | 0 | `cases: 73 (hold=true, ...)`（probe_list.log） |
| `python3 orig_prober.py probe` | 0 | cases=73，live=False，`LIVE sent`＝**0**（probe_dry.log） |
| `env -u W5_LIVE_WINDOW python3 orig_prober.py probe --live` | 0 | `LIVE sent`＝**0**；11 HOLD（port+template 嘅 case，hold=true 短路於 env 檢查之前）＋62 SKIP plan-only（probe_live_refused.log） |
| `python3 orig_prober.py schema-check` | 0 | `schemas=19 roundtrip_ok=9 failed=0 not_run=10`；`GATE: failed=0 — pass`（schema_check.log） |

零撥號：dry 同 live-refused 兩次實跑 `LIVE sent` 均為 0，HOLD_NOTE 條款不變。

## Registry↔磁碟一致性（機器驗證）

- 59 expand 條目逐字段 == 磁碟 JSON（verbatim）：59/59
- 14 原有條目按 cmd_cases_gen enrichment 契約（dict＋hold/window/channel_tag/keys）== 磁碟：14/14
- 全部 hold=true：73/73；無重複 case_id

## 證據契約

- **支持**：pk-357df1c6（probe-expand case 庫 14→73，59 case 錨定齊）＋pk-01284db4（offline prep 就緒）
- **矛盾（已解）**：probe-expand 報告稱註冊留 Task 6——本 lane 以單點 extend 註冊後，`list` 計數 73 與
  pk-357df1c6 覆蓋聲稱一致，矛盾消除
- **證偽**：無前例（首次批量註冊）；預設證偽條件（list≠73 或 schema-check 失敗）均未觸發
- **facts**：gate log sess=46995 frameSummary needle 實測命中；orig_prober.py CASES 表 :118 已核
- **ORIG**：NOT_RUN（本 lane 不涉 ORIG 偽代碼）
- **反例**：NOT_RUN

## 已知 caveat（唔改 gen 邏輯，僅記錄）

case 庫磁碟上 session_epoch 係混合（14 舊 case=20261229，59 expand=20261230）；
`cases-gen` 重跑會用 REPORT_DATE=20261229 重蓋 keys.epoch，對 59 個 evidence-locked JSON
唔係 byte-idempotent。本 lane 唔跑 cases-gen、唔改 gen 邏輯；如需重生成，先處理 epoch 對齊。

## 台帳

pk-357df1c6 / pk-01284db4；commit 落 proto/probe-register（base proto/integrate-wave4 829e6eb）。
