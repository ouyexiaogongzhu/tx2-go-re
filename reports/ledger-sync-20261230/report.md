# Lane ⑫ proto-ledger-sync：ORIG 三批包已證 op 結構寫入 protocol.json

CF gate: proto-ledger-sync count=0 opposing=false
Worktree：`~/rea-work/tx2-go-re-wt-ledgersync`（branch `proto/ledger-sync`，base `435a070`）

## 0. 來源（三份 report，全部唯讀引用）

| lane | report | 包數 |
|---|---|---|
| ⑤ orig-digest | `~/rea-work/tx2-go-re-wt-movecap/reports/orig-digest-20261230/report.md`（98498902） | 93,737 |
| ⑧ props-rca | `~/rea-work/tx2-go-re-wt-props/reports/props-rca-20261230/report.md`（f519616e） | bb 53／bd 60／c7 28／c1 67 |
| ⑨ movecap-digest | `~/rea-work/tx2-go-re-wt-movecap/reports/movecap-digest-20261230/report.md`（dfe8289e） | 23,273 |

下文縮寫：MV＝movecap report、OD＝orig-digest report、PR＝props-rca report（行號為各檔實測 grep 行）。

## 1. 新增表（8 個 envelope 條目，全數 `status=inferred`，families 未掂）

| # | prefix | op／方向 | 已證結構（照 report 原文） | 樣本數 | evidence（檔:行） |
|---|---|---|---|---|---|
| 1 | `b801-move02` | up 0x02 | 全幀 31B＝信封 11B＋body 20B（pos f32×3＋8B tail，**無 eid 前綴**）；tail 逐欄 UNKNOWN | movecap 703 rec／687 dg＋OD 2,028×31B | MV:44,49,50；OD:39 |
| 2 | `b801-move03` | up 0x03 | body 28B＝eid u32＋pad u32＋pos f32×3＋8B tail（全幀 39B）；與 0x02 唔可互換 | movecap 7,328＋362＋OD 28,544×39B | MV:45,49,50；OD:38 |
| 3 | `b801-83-summoncast` | up 0x83 | payload 11B `00000000 b9000004 000000`，欄位 UNKNOWN；同 datagram 重複×2 | 1 事件（496.1s） | MV:26,57 |
| 4 | `b801-bd-petcmd` | up 0xbd | 攻擊 `[u32 0][8a][eid u32 LE]`／跟隨 `[u32 0][88][02]`／防禦 `[u32 0][88][01]`／召回 `[u32 0][89]` | 5／7／8／13 | MV:28,58-61 |
| 5 | `b801-bd-emote` | up 0xbd | 0x78/0x79 坐企 toggle 候選；0x7a/7b/7c/7e/7f 表情候選（個別名稱 UNKNOWN） | 3＋3；1/2/2/2/2 | MV:69-70 |
| 6 | `9c01-33-position` | dn 0x33 | 44B＝ch9c01 信封＋content 28B（eid u32＋pos f32×3＋dir u32×3）；ledger 已有 verified 名（9c01-op op_names）＋golden family `9c01|33|44`，本條目只加 ORIG 欄位級 layout | movecap 4,786/4,786＋OD 18,675 | MV:47；OD:26；probe 73-case（pk-357df1c6） |
| 7 | `ch9c01-data` | dn 通道 | **糾正格式**：`[9c01][key u32LE][mid u8][len u16 BE][content][seq u32][ack u32][flag u8=01]` | 208/208 len==len(content)＋資料幀 22,548 | PR:15-21；`src/internal/server/server_login.go:3709` chanMethodFrame；OD:17-19 |
| 8 | `9c01-props` | dn bb/bd/c7/c1 | bb res_insert 欄位表（50/53 命中 Go BuildResInsertBBBody；3 例 85B pickle「cdur」變體 Go 缺）；bd prop 61 多形（0x06 耐久形×13＋47 例 Go 無對應）；c7 `[eid u32][f32]`；c1 `[eid u32][u8 flag∈{2,3,6,7,8,10,0x46}]` | 53／60／28／67 | PR:23,25,47,61,67；ORIG 偽代碼 BuildResInsert 0x7eca20／BuildItemDurUpdate 0x7ebc20／flushInventoryPend 0xa23d80（契約⑮） |

## 2. 修改表（3 處，protocol.json 最小 diff：137+/2−）

| 檔 | 改動 | 依據 |
|---|---|---|
| `protocol.json` | `meta.updated` 2026-12-26→2026-12-30；`meta.notes` 追加一句 ledger-sync 摘要 | 版本紀律 |
| `protocol.json` | envelopes 5→13（§1 八條），families 36/145＝181 **未掂**，verified 條目一律未掂 | 任務約束（單源觀測＝inferred；唔覆蓋 verified） |
| `golden/protocol-variants.json` | `families_summary.protocol_json_sha256` 重釘 `f90a64ce…`→`ff074152…` | GP-08.1：改 protocol.json 必須重釘（`TestProtocolCrossFileSHA` 機制）；`sources[]` 內 `46a0200` provenance sha 為歷史事實，未掂 |

## 3. 衝突表（逐條，仲裁以 pcap 原始 hex 為準）

| # | 衝突 | 仲裁／處理 |
|---|---|---|
| 1 | **ch9c01 資料幀格式 vs verified `9c01-op` layout**：現行 `"[9c 01][key u32 LE][ieId u8][BE16 len][body ...][01]"` 冇列 seq/ack 欄 | ORIG 實包 208/208（PR:15-21）證明 content 後有明示 `[seq u32][ack u32][flag u8=01]`，現行 `[01]` 尾byte實為 flag；Go 發送端 `server_login.go:3709` 逐欄一致。→ 照 ORIG 實包以新條目 `ch9c01-data` 登記糾正格式（commit message 註明「糾正」）；**verified `9c01-op` 條目未掂**，修正晉升歸 manager 獨立輪 |
| 2 | **0x02 長度：movecap「20B」vs orig-digest「31B」** | 非矛盾：31B＝全幀（b8 01 2B＋key 4B＋op 1B＋body 20B＋seq 4B），20B＝body；movecap frames.tsv 原始 hex 樣本（MV:49 `0d52c744…`）與 OD 31B 均值吻合。→ 兩種口徑並存，條目內已雙寫 |
| 3 | **ledger 現行 0x02 描述（b801 envelope golden_seen「31B `02 00` position」＋family `b801|31` opaque-ack）vs ORIG 20B body** | 無欄位級矛盾：「02 00」係 Go 端內層含 op byte 嘅口徑，兩側全幀長度一致 31B；ORIG 實包證實 ORIG 確實送 up 0x02（糾正舊「從不送」結論——該舊結論喺 CF 台帳，唔喺 protocol.json）。→ protocol.json 內 0x02 無需改動，免「糾正」 |

三份 report 之間同一 op 描述：0x02/0x03/0x33 逐一對照（§1 樣本數欄），無互相矛盾，唔使 CONFLICTED 標記。

## 4. 驗證（全數實跑）

| 檢查 | 結果 |
|---|---|
| `protocol.json` JSON 解析 | OK（round-trip 與原格式一致，indent=2 ensure_ascii=False） |
| `tools/probe/orig_prober.py schema-check`（73 case 庫，借 wt-movecap tools/probe 複本，未 commit） | `schemas=19 roundtrip_ok=9 failed=0`，**GATE: failed=0 — pass，EXIT=0** |
| `tools/golden_registry_gate.py`（借主 checkout 唯讀 frames.json） | `OK: 181 families match … sha d8c16d73…` |
| `go test ./src/internal/server/`（全 package，含 framewiremap/protocol_families sync tests） | **ok 58.9s**（先決：`TestProtocolCrossFileSHA` 要求重釘 pv sha——§2 已做） |
| op 總數 | families 181→181（up 36／dn 145 不變）；envelopes 5→13 |

## 5. NOT_RUN

1. verified 晉升（ch9c01-data 糾正格式回寫 9c01-op 等）：manager 獨立晉升輪。
2. bd len16 週期 keepalive（611 rec）、up 0x99、表情個別名稱、0x02/0x03 tail 8B 逐欄語義：UNKNOWN，未入冊（任務清單外）。
3. `tools/recon/p0_state/*` 12 檔內舊 `protocol_json_sha256` 歷史快照：未重釘（唔入 gate）。
4. CF／MCP 台帳：manager 代提。
5. 唔 push、唔部署、VM／主 checkout 未掂。

## 6. 驗收重跑

```
ssh desktop 'cd ~/rea-work/tx2-go-re-wt-ledgersync && python3 tools/probe/orig_prober.py schema-check | tail -2 && cd src/internal/server && ~/go/bin/go test -count=1 -run "TestProtocol" . '
# 期望：GATE: failed=0 — pass；ok
```
