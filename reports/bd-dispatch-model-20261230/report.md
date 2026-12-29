# Lane ㉕ bd-dispatch-model：Go 0xBD＋subID dispatch 建模審計＋修正＋movecap 重放驗證

CF gate: bd-dispatch-model count=0 opposing=false
日期：2026-12-30（UTC）｜branch：`proto/bd-dispatch-model`（base `proto/integrate-next` 3614ed81e95c6ddbde005efb29d025970fe1e071）
台帳：pk-675c9b51（⑱ 38 行枚舉表＋建模糾正）＋pk-5d4b1fda（⑨ 0x03 28B 移動表）＋⑧ f519616e（bd 橋接線現狀）
facts：`re/bd-handlers-20261230/method_table.csv` 37 資料行＋header＝38 行；movecap `frames.tsv` 8,399 幀

---

## 1. 審計判定：分層結論（唔係單一答案）

**表述錯定運行時錯：分層混合——運行時 dispatch 層啱、protocol 建構器層錯、methodids.go 常數/表述錯。**

### 層 1：methodids.go per-method op 建模——**錯（表述＋常數）**
- 舊建模：avatar 家族 13 個方法各自一個 wire op（0x54/0x55/0x56/0x57/0x58/0x59/0x5a/0x5e/0x5f/0x60/0x6d/0x6e/0x6f），subID 全送 0；檔頭自認「Defaults follow the message catalog ordering」＝目錄序猜測。
- ⑱ 證據（config.init be8c7450@0x5292e0 35 對＋golden-1222 wire＋⑭ pcap 三點鎖）：avatar entity-client-method 共用 **op 0xBD＋subID 選擇子**（body＝[eid u32][subID u8][args]）。例外：npc_dialog 0xb3/0xb4（真獨立 op，Go 已啱）＋accept_quest 0xbd（Go 湧巧啱，sub 0x5d）。

### 層 2：運行時 uplink dispatch（client→server 0xBD）——**啱，零改動**
- `server_login.go:1507` case 0xbd → `onC2SSubSlotOp`（ORIG onC2SSubSlot 0xa7b3e0，D20 A5）：sub 讀 body[4]，16-handler 表（<0x17 team／0x6a-0x75 trade／0x78-0x7e／0x80-0x83／0x85/0x86／0x88-0x8b）＋`isOpaqueMovementBundle` bd 00 10 opaque compound 家族——全部已在 ORIG 模型上。
- 伺服器層下行回包已行 0xBD+sub：`server_sync.go:48-51,612` res_exchange/res_move_whole/res_move_part＝0xbd/1,2,3；`server_sync.go:399` order_cool_down 0xBD/sub46(0x2e)；`server_login_g.go:642-646` kobold_summon 回包 0xbd/0x14 零參（並註明 builders_b 0x57 形「線形不符，留置不動」——本線正式修正）。
- ⑨ 冇衝突確認：0x03 係 uplink 移動 op（movecap 7,690 例），0xbd/0x03 係 downlink res_move_part slot——兩個 namespace，無碰撞。

### 層 3：protocol 建構器（server→client 下行）——**運行時都錯（有 live caller 的 4 個）**
有運行時 caller 而發錯 wire op 的建構器（呼叫點＝實際外發幀）：
| 建構器 | 舊 wire | 新 wire | live caller |
|---|---|---|---|
| BuildFinishQuest | op 0x54+sub0 | **0xBD+sub 0x5e** | server_quest.go:314 |
| BuildItemDurUpdate | op 0x56+sub0 | **0xBD+sub 0x06** | server_sync.go:1025 |
| BuildQuestDataUpdate | op 0x59+sub0 | **0xBD+sub 0x23** | server_quest.go:315、server_d2d3_questkill.go:208、server_sync.go:1380 |
| BuildAvatarStateAdd | op 0x5e+sub0 | **0xBD+sub 0x2c** | server_sync.go×4、server_gameplay.go×2 |

零 caller 但建模一樣錯的：BuildAvatarItemCoolDown（0x55）、Kobold/MammonSummon（0x57/0x58 plain 無 sub）、OrderCoolDown/WarmUp（0x6d/0x6e）、StoneBind（0x5f plain 無 sub）、StoneWhere（0x60）、ProgressBegin（0x6f）、ReliveQuest（0x5a）——表述＋形態一併修正。

**唔掂（⑱ 表冇覆蓋／另一 config 區）**：mthServerTime(0x5b)、mthSightAlterPos(0x5c)、mthSkillsUpdate(0x5d)、mthDispatchClient(0x53)、mthOnMonsterKill(0x6c monster 家族)、mthLevelUp(0x70)、boat/dak/stone-bound/monster 家族、BuildMonsterShowItem（已用 config.LootShowItemMsgID）。0x6c 兩義：⑱ slot 0x6c＝soul_push_end_time（avatar 表）≠ Go mthOnMonsterKill 0x6c（monster/quest 家族，另一 slot 區）——註釋標明。

## 2. 修正清單（檔／行，Ponytail 最小 diff）

| 檔 | 改動 |
|---|---|
| `src/internal/protocol/methodids.go` | 檔頭 ⑱ CORRECTION-1 聲明＋avatar 38 行對映表註釋；新增 `mthAvatarChannel=0xbd`＋13 個 `bdSub*` 常數＋`bdSubFinishQuest` var（保留 TW2_FINISH_QUEST_ID_ env override 語義，改指向 sub slot）；刪除 13 個 retired per-method 常數（mthFinishQuest/mthAvatarItemCoolDown/mthItemDurUpdate/mthAvatarKoboldSummon/mthAvatarMammonSummon/mthQuestDataUpdate/mthReliveQuest/mthProgressBegin/mthAvatarStateAdd/mthAvatarStoneBind/mthAvatarStoneWhere/mthAvatarOrderCoolDown/mthAvatarOrderWarmUp）；init() finish_quest override 改寫 bdSubFinishQuest。其余家族常數不動 |
| `src/internal/protocol/builders_a.go` | BuildAvatarStateAdd→(0xBD,0x2c)；BuildAvatarStoneBind plain→Sub(0xBD,0x0f)；BuildItemDurUpdate→(0xBD,0x06)；BuildProgressBegin→(0xBD,0x2a)；BuildReliveQuest→(0xBD,0x30 pushQiXingReliveQuest)；BuildQuestDataUpdate→(0xBD,0x23)；BuildFinishQuest→(0xBD,0x5e)。body 形全部不變（⑱ 無 body 糾正） |
| `src/internal/protocol/builders_b.go` | BuildAvatarItemCoolDown：**5B→4B**（[u16le itemID][u16le 0]，CORRECTION-2，簽名 slot+ms→itemID，零 caller）；Kobold/MammonSummon：plain→Sub **零 payload**（0x14/0x15）；OrderCoolDown/WarmUp→(0xBD,0x2e/0x2f)；StoneWhere→(0xBD,0x0e) |
| `src/internal/protocol/golden169_test.go` | ItemDurUpdate/AvatarStateAdd/QuestFamily(Finish/Relive/QuestData)/ProgressBegin/AvatarCoolDownSummon(ItemCoolDown/Kobold/Mammon/Order×2/StoneWhere) hex pin 全部改 ⑱ 模型；新增 `TestGolden1222AvatarFamilyByteLevel`（真 golden 幀逐 byte，見 §3） |
| `src/internal/protocol/golden169b_test.go` | TestGolden169BAvatarStoneBind hex pin →(0xBD,0x0f) |
| `src/internal/protocol/reverse_gate_test.go` | decompCitedIDs 0x54/0x56/0x59 條目加 ⑱ RETIRED 註（0xbd 條目擴展）；白名單 key 保留（gate 語義不變，新發出 msgID 0xbd 本來在白名單內） |
| `src/internal/server/b8_movecap_replay_test.go`（新） | movecap 8,399 幀重放閘（§4） |

**唔掂**：protocol.json 正冊／gold capture／驗收基準；uplink dispatch；server 層 inline 0xBD 回包（已啱）；運行時零路由改動。

## 3. golden byte 級驗證（有 golden 對照嘅 method 逐個驗）

新增 `TestGolden1222AvatarFamilyByteLevel`：以 golden-1222 真實下行幀（`capture/golden-session-1222/analysis/frames.json`，eid=2，key ba853d8a）對修正後 builder 逐 byte 比對（golden1222Wire helper，builder[6:len-4] ↔ wire[6:len-9]）：

| method | golden 幀（t） | 比對 | 結果 |
|---|---|---|---|
| accept_quest (0x5d) | idx 4687 t=397.886（既有測試） | [eid][5d][qid 1301][30×00] | ✓（修正前已啱，維持） |
| item_dur_update (0x06) | t=466.041 | [eid][06][slot 05][8200][8200][3e000000] | ✓ byte-exact |
| progress_begin (0x2a) | t=1242.98 | [eid][2a][f32 3.0][stage 1][total 0] | ✓ byte-exact |
| finish_quest (0x5e) | t=402.259 | [eid][5e][qid 1301][30×00] | ✓ byte-exact |

golden frames.json 0xBD 下行 sub 直方圖（實測）：00×132、06×16、1d×56、20×2、2a×4、2b×4、2c×4、2d×4、5a×2、5b×2、5d×6、5e×2——與 method_table.csv slot 表吻合，且 **0 個舊建模 op（0x54/0x55/0x56/0x57/0x58/0x59/0x5a/0x6d/0x6e/0x6f）出現在真 golden 下行**——舊建模在真 wire 上零出現率，反向證實 retired 正確。

## 4. movecap 重放驗證（8,399 幀，修正前後對照）

重放閘：`src/internal/server/b8_movecap_replay_test.go`（`TestMovecapReplayOpRecognition`）——frames.tsv 逐幀 [b8 01][key4] envelope 拆包＋真 `isOpaqueMovementBundle`＋onC2SSubSlotOp sub 表＋dispatchIE case 集（71 heads）分類。

| 指標 | 修正前（base 3614ed8） | 修正後 | Δ |
|---|---|---|---|
| lines / parsed / badEnvelope | 8,399 / 8,399 / 0 | 8,399 / 8,399 / 0 | 0 |
| opaque（02/03/05/83＋bd0010） | 8,334 | 8,334 | 0 |
| bdDispatch（sub 命中 16-handler 表） | 37 | 37 | 0 |
| bdUnknownSub / bdShort | 0 / 0 | 0 / 0 | 0 |
| ieDispatch | 27 | 27 | 0 |
| unknown | 1（0xc1 自體 stat 幀，up_other 家族） | 1 | 0 |
| **op 認出率** | **8,398/8,399＝99.9881%** | **99.9881%** | **0** |

認出率零退化、零 routing 變化——與 diff 範圍一致（本線只掂 protocol 下行建構器，uplink 感知層一行未動）。證偽條款未觸發。

## 5. 測試

- `GOWORK=off go test ./...`（src，worktree wt-bdm）：**exit 0**（修正前 baseline 亦 exit 0）
- `GOWORK=off go test ./...`（tools/probe）：**exit 0**
- schema-check：`python3 tools/probe/orig_prober.py schema-check` → `schemas=30 roundtrip_ok=20 failed=0 not_run=10`，GATE failed=0，**exit 0**；`reports/w5-20261229/step1_schema_check.log` 覆寫後已 `git checkout --` 還原（工作區乾淨）
- protocol 包逐項：13 個修正 builder 的 golden169 pin＋3 個真 golden 幀 byte-level＋reverse gate 全過

## 6. 附帶觀察（唔屬本線範圍，記錄唔改）

- `BuildAvatarStateAdd` 的 6 個 live caller 有 5 個傳 kind=0 → builder 返 nil（kind 限 2/4）→ 實際上無幀出街；golden bd_2c 幀 count byte=00＋payload 非空，與 Go `count<=0→nil` guard 有張力。⑱ 無 state_add body 糾正，本線不動，留待後線。
- movecap 有 1 幀 uplink 0xc1（self-stat 上行）無 dispatch case——單幀，唔構成退化。
- gofmt -l 對 protocol 包大部分檔案報未格式化（含未掂檔）＝repo 既有狀態，非本線引入。

## 7. NOT_RUN

- ⑧ A/B（/tmp/int-bin／int-bin2）今晚唔掂（任務明示）
- server 層 live 進程驗證／實機客戶端對照：未跑（離線審計＋細補丁線；唔啟動任何服務）
- monster/boat/dak/stone/server_time/skills 等 ⑱ 表外家族嘅同類建模覆核：未做（⑱ 無該範圍糾正）
- bd_00×132（golden 下行 sub=00）語義：未查（超出 38 行表）
- ⑫ 0x1d/0x2b builder 定位收尾：⑱ NOT_RUN 項，維持

## 8. 產物

- `reports/bd-dispatch-model-20261230/report.md`（本檔）
- branch `proto/bd-dispatch-model` commit（6 修改＋1 新測試檔）
