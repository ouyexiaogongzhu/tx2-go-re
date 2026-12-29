# W4/T4 candidate audit — protocol_family_audit（獨立覆核 W3 73 families）

- 審計者：W4 subagent（獨立於 W3 產出線）；工作區 `~/rea-work/tx2-go-re-wt-w4`（branch `proto/w4-audit`，base `64072f7`）
- 輸入：`staging/matrix_serverimpl_candidates.{json,csv}`（W3 tip 內含）＋ `reports/w3-20261229/w3-joiner-mapping.md`（唯讀）＋ corpus 原件
- 工具：`tools/verify/audit_candidates.py`（stdlib only；機器可重現，見各步命令）
- CF gate：`CF gate: plan-task-decomposition count=0 opposing=false`（開工前無前例，屬新問題）

## 結論一行

`verified=2/2 CONFIRMED（無反例）｜inferred sampled=8 confirmed=8 rejected=0（不觸發全批降級）｜no_match=0（空表如實記錄，73/73 全有候選）`

## Step 1 — verified 級全量覆核（2/2）

```
cd ~/rea-work/tx2-go-re-wt-w4
python3 tools/verify/audit_candidates.py --level verified
# 退出碼 0；原始輸出：reports/w4-20261229/step1_verified.log
```

獨立重跑 joiner：`families_equal=True ids_same=True drift_ids=[]`（staging JSON 與
`w3_joiner_map.py candidates` 重跑輸出逐 family 相等）。

| id | msg_id | name | 判定 | level | refs | hex |
|---|---|---|---|---|---|---|
| 66 | 0xB8 | baseAppLogin(tx2) | **CONFIRMED** | ok（雙源＋joiner_check 重放重算一致） | ok（go case 0xC0/0xC2/0xC3 逐行含 case token；`joiner_check.json;b801/token`、`;selectChar` checks 全 true；ORIG VA 錨點存在） | ok（golden envelope `protocol.json:envelopes/b801` 存在） |
| 69 | 0xC2 | createCharacter | **CONFIRMED** | ok | ok（`server_login.go:842/:1220` 含 case；supplement `server--__*Server.onCreateCharacter.c` glob 命中；`joiner_check.json;createChar` checks 全 true） | ok（無 golden-hex 樣本項，envelope 不適用） |

REJECTED：無 → 無反例需列。

## Step 2 — inferred 級抽驗（8 條 ≥10%×71=7.1）

```
python3 tools/verify/audit_candidates.py --level inferred --sample 8 --seed 20261229
# 退出碼 0；原始輸出：reports/w4-20261229/step2_inferred.log
```

`sampled=8 confirmed=8 rejected=0`

抽中（seed=20261229，機器可重現）：id 4, 16, 24, 25, 29, 46, 61, 63 ——
覆蓋 strength=exact（4, 16, 61）、prefix（24, 25, 29, 46）、無（63 propertyDataID）。
每條 level 規則重算一致；全部 file:line 錨點存在且內容核對通過（cheatsheet 行含對應
msg_id；go case 行含 case token）；golden-hex 樣本與 live `protocol.json` `sample_hex[:32]`
逐字相等且 dir=down。

rejects=0 → 硬閘「全批降級複審」**不觸發**；71 條 inferred 維持原級。

## Step 3 — 漏項搜尋（no_match）

```
python3 tools/verify/audit_candidates.py --level missing
# 退出碼 0；原始輸出：reports/w4-20261229/step3_missing.log
```

`missing-search denominator=73 file_ids=73 covered=73 missing_ids=0`

**no_match 表：空**（count=0）——如實記錄：73/73 全部族至少有一個 handler 候選
（單源上限 inferred），與 W3 自報 no_match=0 一致；冇跑嘅欄冇填假行。

### Task 5 探測優先序（weakest-first；排序＝缺欄數多者先、strength 低者先、id 小者先）

| 序 | id | msg_id | name | strength | 缺ORIG | 缺go |
|---|---|---|---|---|---|---|
| 1 | 63 | 0x40\|propertyDataID | propertyChannel(lv/aspect/physique) | 無 | 是 | 是 |
| 2 | 70 | 0xFF | replyEnvelope | 無 | 是 | 是 |
| 3 | 58 | 0x39 | versionPointIdentity | exact | 是 | 是 |
| 4 | 59 | 0x3a | versionPointSummary | exact | 是 | 是 |
| 5 | 60 | 0x3b | resourceFragment | exact | 是 | 是 |
| 6 | 5 | 0x04 | setGameTime | heuristic | 否 | 是 |
| 7 | 54 | 0x35 | controlEntity | heuristic | 否 | 是 |
| 8 | 55 | 0x36 | voiceData | heuristic | 否 | 是 |
| 9 | 56 | 0x37 | restoreClient | heuristic | 否 | 是 |
| 10 | 57 | 0x38 | restoreBaseApp | heuristic | 否 | 是 |

其餘 61 條照 `tools/verify/audit_candidates.py --level missing` 輸出順序。

## 回歸測試

```
python3 -m pytest tests/test_joiner_evidence.py -q   # 12 passed in 0.39s
```

## 證據 contract（OBS 3.2.2 四欄）

- client／go／orig／reproduced 四欄本輪全部有實跑核對；**無 NOT_RUN 項**。
- 審計隔離：235 主 checkout 未動；其他 worktree 未動；本輪全部寫入只在
  `tx2-go-re-wt-w4`（新檔 `tools/verify/audit_candidates.py`、`staging/protocol_family_audit.md`、
  `reports/w4-20261229/`）。

## CF record candidates（留 Manager 提交，W4 subagent 不寫 MCP）

```json
[
  {"record_type": "FINDING", "idempotency_key": "w4-audit-verified-2-confirm-20261229",
   "title": "W4 獨立審計：verified 2 條（66 b801/token、69 createChar）CONFIRMED，joiner 重跑逐 family 相等",
   "body": "tools/verify/audit_candidates.py --level verified → sampled=2 confirmed=2 rejected=0；refs/hex/level 三檢全過；反例無",
   "source": "reports/w4-20261229/step1_verified.log", "status": "unverified"},
  {"record_type": "FINDING", "idempotency_key": "w4-audit-inferred-sample-8-pass-20261229",
   "title": "W4 抽驗 inferred 8/71（seed=20261229）：sampled=8 confirmed=8 rejected=0，不觸發全批降級",
   "body": "抽中 id 4,16,24,25,29,46,61,63；level 規則重算一致；golden-hex 與 live protocol.json 相等",
   "source": "reports/w4-20261229/step2_inferred.log", "status": "unverified"},
  {"record_type": "FINDING", "idempotency_key": "w4-audit-no-match-0-20261229",
   "title": "W4 漏項搜尋：no_match=0（空表），73/73 全有 handler 候選；Task5 探測序 weakest-first（63,70,58,59,60,5,54,55,56,57）",
   "body": "denominator=73 covered=73 missing_ids=0；排序＝缺欄數→strength→id",
   "source": "reports/w4-20261229/step3_missing.log", "status": "unverified"}
]
```
