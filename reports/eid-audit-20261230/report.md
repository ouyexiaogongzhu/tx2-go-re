# eid 交叉審計 — 假設 B / T1 falsifier（lane ③）

- 分支：`proto/eid-audit`（worktree `wt-eid`，基準 `9021ee3`）
- 日期：2026-12-30（UTC）｜純離線：無 VM、無 live server、無產品代碼改動；全部輸入唯讀
- **判定：假設 B ＝ FALSIFIED（T1 識別器觸發：毒窗交集＝0，六個停滯 session 全數一致）**

---

## 0. T1 準則（從 stall-rca report §⑦ :80–81 抽取，原文準則，無需自訂）

> **T1（證偽推論 B）**：靜態腳本列 doc 223 個 `0a` eid，與 live grid 該 space 的 eid allocator 狀態取交集。
> 交集空 → 推論 B 死刑；非空 → 直接命中毒幀候選。

毒窗（poison window）操作化定義（本審計落地版）：單一 session 內，client entity table 已載 identity
（charlist `0006` eid、entry `0006` createBasePlayer eid、`33` detailedPosition 自身錨）至 AoI 風暴
（`0a`/`0c` world bundle）完成之間——即假設 B 所指「world bundle 到達時 client entity table 衝突」的窗口。
Identity 衝突語義收窄：只有 **create 類 op（`0006`；`0007` 無 eid 欄）** 與 ghost eid 相等才算碰撞；
`000f` leaveAoI／`33` detailedPosition 對 ghost eid 是「引用已存在 entity」，屬語義正確，不算衝突。

## 1. 輸入（唯讀，sha256 實測）

| 輸入 | 路徑（235） | sha256（前 16） |
|---|---|---|
| golden capture | `/home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json` | `d8c16d73686a41b9`（全值 72,054 幀、10,209,285B，與任務書一致 ✓） |
| W2 live log | `/home/vincent/rea-work/tx2-go-re/run/cluster-manual-obs-b82a238-r1.log` | `574a1c1b28b4d651` |

stalled sid 全覆蓋：38540/45760/46995/56183/56812/59048（run log sid 行數 2108–2136/個）。
逐 sid 分窗，無鍵混算。

## 2. 抽取規則（全部由 tx2-go-re 源碼核實；解碼 length-prefix aware ＝ d63ea60 語義，pk-21af7a6d）

9c01 可靠幀（`src/internal/protocol/core.go:30` BuildClientInterface／`:50` BuildClientInterfaceFixed；
ack 判別 `src/internal/server/framelog.go` isAck9c01）：

```
len-prefixed 變體: [9c01][key u32 LE][msgID u8][len u16 BE][body][trailer 9B＝u32,u32,0x01]
Fixed 變體:       [9c01][key u32 LE][msgID u8][body][trailer 9B]
ack:             len==15 且 b[14]==0x01（跳過；byte6 是 ctr 低位，唔排除會假陽性判 0a）
```

eid 欄位 ＝ u32 LE @ body[0:4]：

| op | body 排版 | 源碼根據 |
|---|---|---|
| `0a` createEntity | [eid u32][type u16][3×f32 pos][3 angle][payload] | `src/internal/protocol/builders_b.go:208` |
| `0c` enterAoI | [eid u32][flags u8] | `src/internal/protocol/builders_a.go:449` |
| `33` detailedPosition | [eid u32][3×f32 pos][3×f32 dir] | `src/internal/protocol/builders_a.go:550` |
| `0f` leaveAoI | [eid u32]；bare 變體頂層 [00][0f][eid] | `src/internal/protocol/builders_a.go:492` |
| `0006` createBasePlayer | [eid u32][2B]（頂層 len-prefixed） | 實幀＋framelog.go frameEID 同規 |
| `0007` createCellPlayer | **無 eid 欄**（[spaceID u32][vehicleID u32][6×f32]…）→ 不抽取 | `src/internal/protocol/ccp.go:7–17`（G1 三格式） |

未知 op（`e5/e6/c3/c4/cb/cc/e9/da/…`）只計數不抽取（layout 未核實，不猜）。任何長度欄驗證失敗計入
`parse_fail`，唔會靜默移 byte。全部抽取先驗長度再切 body；trailer 變體（8B 尾、末 byte 非 01，
見 §5 殘留）在 eid 欄位仍處於 len 聲明範圍內時放寬接受並如實計數。

**幀示例**（live sess=46995 storm 第 1 個 0a，n=153，01:19:00.523，51B）：

```
9c01 2604b304 0a 0021 | 01004000 | 2a00 | 79a128c4 142e9241 52f02c45 | 000000
      | 020006 d4c6ceedcfc9 0100 | 2f000000 24000000 01
→ eid=LE(01 00 40 00)=0x00400001=4194305, type=42, pos≈(-1059.8, 18.28, 2759.0), GBK 名 6B
```

成對 enterAoI（21B）：`9c01|key|0c|01004000 0a|…` → 同 eid 4194305、flags 0x0a ✓。
golden frames.json 同形（proxy flow t=361.985 51B，`9c01ba853d8a` 頭，同一 eid 4194305）。
自身錨 `33`：golden eid=2（t=361.755），live eid=9（doc@1161 重寫 2→9，與 stall-rca §① 一致）。

**交叉驗證**：抽取器對六個 session 每個 tx 幀嘅分類與 Go framelog 自身 op 標籤零分歧
（mismatch=0；`parse_fail=0`），獨立實現對質機器輸出。

## 3. eid 集合統計

### 3a. golden（ORIGINAL 行得通 session，client 見過＝dir=down）

- 72,054 幀；down 69,903；`0a`×1164、`0c`×1164、`33`×7696、`0006`×6、`0007`×4、`0f`/`000f`×82；parse_fail=0
- **ghost eid（0a∪0c）＝582 個 unique**，min **1121358**（0x11212E）、max 9437292、**0 個 <4096**
- 自身/grid eid（0006∪33∪000f）：**0006＝{1, 2}**（base player 1、cell player 2）；33 自身錨 eid=2
- **golden 自身 create-conflict（{1,2} ∩ ghost）＝∅**——ORIG 行得通時同樣零碰撞

### 3b. W2 live（Go server，六個停滯 session 逐 sid）

| sid | storm 窗（tx `0a` 223 幀） | pre 0006（charlist, entry playerEidSeq） | ghost unique | ⊆golden | 毒窗交集 | post create 衝突 |
|---|---|---|---|---|---|---|
| 45760 | 00:18:07.250→08.761 | 1, **4** | 223 | 223/223 | **∅** | ∅ |
| 56812 | 00:26:34.728→36.239 | 1, **5** | 223 | 223/223 | **∅** | ∅ |
| 59048 | 00:33:15.826→17.337 | 1, **6** | 223 | 223/223 | **∅** | ∅ |
| 38540 | 00:47:55.880→57.391 | 1, **7** | 223 | 223/223 | **∅** | ∅ |
| 56183 | 01:04:10.045→11.552 | 1, **8** | 223 | 223/223 | **∅** | ∅ |
| 46995 | 01:19:00.523→02.034 | 1, **9** | 223 | 223/223 | **∅** | ∅ |

每 session 另有：`0005` resetEntities×1、`0007`×1、`33` 自身錨×1、storm `0c`×220（3 個 ghost 無成對
enterAoI——六 session 一致，不影響判定，因 0a 單獨已 223 unique）。六 session ghost 集完全相同
（min 1121364），且 **223 ⊆ golden 582**——doc replay verbatim 實證。
playerEidSeq 4→9 隨時間單調（45760 00:17 → 46995 01:18），與
`src/internal/server/server_login.go:2492–2497` 的 per-server 序列吻合。

## 4. 交集判定（T1）

- **毒窗交集＝0/6 session**：ghost 集（min 1121364）與 client 已有 identity（{1}∪{4..9}∪{self 錨}）
  完全分離。**無任何具體碰撞 eid 可列（樣本＝無）**。
- post-storm create 衝突＝0/6；`000f` leave batch（36 幀，01:21:00.58，凍結之後）eid ∈ NPC/geo band
  （4114…10544），與 ghost 集交集＝0——即 leave 的是 grid 自spawn entity，非 ghost，亦非 identity 衝突。
- 引用一致性（非衝突，旁證 bundle 自洽）：storm 窗 33 mover 128/129 引用 ghost entity；
  post 窗 73/109 引用 ghost。
- **golden vs W2 eid 使用模式同構**：兩邊都係「低段自身 id（1..9）× 高段 ghost id（0x112xxx–0x90xxxx）
  完全分離、零 create 衝突」。行得通的 golden 同凍結的 W2 在 eid 空間上無任何判別差異。

**判定：FALSIFIED**——按 stall-rca T1 內建準則「交集空 → 推論 B 死刑」。碰撞唔存在（毒窗內外皆無），
故「毒窗內碰撞與 freeze 一致」呢個 CONFIRMED 條件不成立，假設 B（Go eid 撞 client 已見 ghost/stale id
導致 world bundle 到達時 entity table 衝突）被證偽。凍結原因須往假設 A（毒幀/時序）或假設 C（movement
應答）方向繼續查。

## 5. 殘留疑點（不翻轉判定）

1. trailer 變體：每 session 5 個 64B `0a`（帶雙 GBK 名 payload），trailer 8B 且末 byte 0x00（其餘 218 個
   為 9B+0x01）。eid 欄位在 len 聲明範圍內照抽（樣本 eid=2164863＝0x21017F，ghost band 內），已計數如實
   記錄；唔影響集合大小（223 unique 不變）。
2. 未知 op（`e5×72/e6×114/da×124/…`）body 未抽取——均為 stat/attr 類（stall-rca §① 同類），golden client
   對同類全數消化正常；若佢哋帶 eid 亦只會引用已存在 entity，唔構成 create 衝突。
3. `0c`=220 vs `0a`=223（3 ghost 無 enterAoI）成因未查（不影響 eid 交集）。
4. leave batch 引用 client 未見過嘅 36 個 grid entity——客戶端忍受性未驗證（ORIG golden 亦有同形引用）。

## 6. Go 源碼 eid 分配點（file:line，基準 9021ee3）

| band | 分配點 | 說明 |
|---|---|---|
| player 2..4095 | `src/internal/server/server_login.go:2492–2497`（`playerEidSeq++`，min 2） | band 常數 `src/internal/server/server_core.go:69`（`npcEidBase=4096`，players own 2..4095） |
| NPC 4096.. | `src/internal/server/server_core.go:1830–1838`（`avatarIDAlloc`）＋`:69` | NPC spawn 用：`server_npc.go:28`、doc ghost/statics：`server_statics.go:145` |
| geo/monster 8192.. | `src/internal/server/server_core.go:1753–1759`（`nextGeoEntry`）＋`:70`（`geoEidBase=8192`） | |
| XOR 旋轉（死碼） | `src/internal/server/server_grid.go:391–412`（`rotateEIDs`/`rotateOne`/`rotateForReentry`） | **零 production caller**（grep 實測，僅定義）——live 無 XOR 旋轉介入 |

ORIG 對質：`extract/pseudo-text/server/__*Server.selectCharacter.func4.c:81–86`（afterEnterForcedPosition
無條件 → aoiSpaceBoot 條件鏈；本審計未動該鏈，引用 stall-rca §② 行級定位）。

## 7. 修法方向

**不適用**（判定＝FALSIFIED，無 eid 碰撞可修）。stall-rca §⑥.3 提議嘅 ghost-eid 碰撞檢查
（`server_space.go:32`）按本審計數據屬無靶修復，建議唔做（Ponytail：最小 diff＝零 diff）。

## 8. 驗證結果欄（證據契約四欄）

- **已證**：§3 兩集合統計（72,054 幀＋6 session 幀級解析）；§4 交集全∅（逐 sid）；抽取規則源碼行級
  （§2 表）；golden/W2 幀位元形同構（§2 示例）；storm 窗時間與 stall-rca §① 逐字吻合
  （46995：00.523–02.034）；playerEidSeq 單調 4→9；抽取器與 Go framelog 標籤零分歧。
- **推論**：假設 B 證偽嘅「 freeze 另有成因」屬推論（本審計只證死 eid 碰撞呢一條路）。
- **缺證**：client 實際 entity table 狀態（需 client VM pcap/assert，禁撥號未取）；
  `e5/e6/…` 類 body layout；3 個缺 enterAoI 成因。
- **NOT_RUN**：T2（毒幀二分，需 live 撥號）、T3（movement 應答 ORIG 解碼）、§5.4 client 忍受性驗證、
  任何修復實作。

## 9. 重現（235 上對同一輸入跑即重建 §3/§4 全部數字）

```bash
ssh desktop 'cd /home/vincent/rea-work/tx2-go-re-wt-eid && \
  python3 reports/eid-audit-20261230/analyze_eids.py \
    --frames /home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json \
    --runlog  /home/vincent/rea-work/tx2-go-re/run/cluster-manual-obs-b82a238-r1.log \
    --sids 38540,45760,46995,56183,56812,59048 \
    --out reports/eid-audit-20261230/eid_audit_numbers.json'
# 退出碼 0；JSON 內 verdict_inputs.any_poison_collision == false 即重現本判定
```

腳本 sha256 見 commit 內 `analyze_eids.py`（`sha256sum` 為準）；中間數字快照 `eid_audit_numbers.json` 隨
commit 附上（可刪，腳本可重建）。
