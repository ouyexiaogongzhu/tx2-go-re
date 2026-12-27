# fix-log 2026-12-27 — replay ch=1 golden 世界 body vs live space1.json（fix/replay-ch1）

## 任務前提與實測結論

前提：`golden1222-entry.json` ch=1 711 幀 body 原封回放 golden 擷取角當天的世界
（server_login.go:2870-2892 只換信封 key/seq/echo），懷疑世界實體（NPC/怪名、
座標、eid）是擷取角專屬、與 live 不符。

**實測否定此前提**：golden ch=1 body 與 live 來源
`data/statics/space1.json`（source `capture/orig-live-20261218/orig_shop_world_entry.log`，
223 entities）**逐位元組等價**：

- golden ch=1 的 op 分布：0x0A createEntity **223 幀**、0x0C attrRow 223 幀、
  0x33 aspect 204 幀、其他 59 幀。0x0A 幀數 223 == space1 223。
- space1 全部 218 個唯一名（223 實體，5 個同名）在 golden body 全數出現；
  **wireeid（u20>>16）218/218**、**pos（3×f32 逐位元組）217/218** 吻合。
- 兩源擷取日相差四天（golden-1222 vs live-1218），eid/名/座標仍完全一致
  → ORIG eid 分配與 spawn 佈局是確定性的，golden body 就是 ORIG live 世界
  本身，不是「擷取角當天的私有世界」。

## 差異抽樣 20（全表 reports/ch1-golden-vs-space1.json）

| 名 | kind | fam | rid | pos | eid吻合 | pos吻合 | 出現 |
|---|---|---|---|---|---|---|---|
| 解问 | monster | 0x11 | 2009 | [910.9, 20.4, -695.4] | ✓ | ✓ | 1 |
| 贝照天 | monster | 0x11 | 1007 | [264.1, 17.2, 307.9] | ✓ | ✓ | 1 |
| 颜愁 | monster | 0x11 | 806 | [1244.6, 10.0, -1034.0] | ✓ | ✓ | 1 |
| 李爽 | monster | 0x11 | 1018 | [-1970.2, 20.8, -225.5] | ✓ | ✓ | 1 |
| 一屡幽魂 | monster | 0x11 | 811 | [-1192.2, 61.0, 2192.9] | ✓ | ✓ | 1 |
| 竹幺幺 | monster | 0x11 | 821 | [259.0, 21.1, -1137.9] | ✓ | ✓ | 1 |
| 草二郎 | monster | 0x11 | 831 | [229.3, 23.7, -1134.0] | ✓ | ✓ | 1 |
| 大花精 | monster | 0x11 | 1405 | [468.9, 27.4, -1348.7] | ✓ | ✓ | 1 |
| 妞妞 | monster | 0x11 | 1213 | [266.0, 33.0, -1612.5] | ✓ | ✓ | 1 |
| 张得近 | monster | 0x11 | 1008 | [423.5, 17.0, 372.7] | ✓ | ✓ | 1 |
| 小兰香 | monster | 0x11 | 637 | [1485.6, -0.3, -287.4] | ✓ | ✓ | 1 |
| 永宁镇镇民甲 | monster | 0x11 | 618 | [830.0, 22.1, -419.7] | ✓ | ✓ | 1 |
| 大汉 | monster | 0x11 | 628 | [119.1, 21.0, -39.7] | ✓ | ✓ | 1 |
| 东海异人 | monster | 0x11 | 703 | [1535.7, -2.3, -50.1] | ✓ | ✓ | 1 |
| 紫竹观 | static | 0x20 | 0 | [-966.0, 56.5, -1334.0] | ✓ | ✓ | 1 |
| 夭苦儿 | npc | 0x21 | 154 | [414.4, -179.8, 1443.3] | ✓ | ✓ | 1 |
| 桑老头 | npc | 0x21 | 0 | [1602.2, -1.0, -226.5] | ✓ | ✓ | 1 |
| 武勇 | npc | 0x21 | 0 | [727.2, 20.0, -668.1] | ✓ | ✓ | 1 |
| 龙贤 | npc | 0x21 | 0 | [370.6, -180.9, 1451.9] | ✓ | ✓ | 1 |
| 顾宝 | npc | 0x21 | 0 | [712.0, 20.0, -620.0] | ✓ | ✓ | 1 |

唯一 pos 不符：**云雾仙（fam=0x40）**，golden 值為 ORIG ground truth，
容許保留（移動態 NPC，取樣窗不涵蓋其當下座標）。

### golden 多出的 60 個名＝偽差異，非額外實體

初掃 golden 有 60 個 space1 沒有的名（护甲商人/货郎/工具商…），後證全是：

1. **NPC 職稱屬性字串**（35 個）：同一 0x0A 幀內第二組 `[len][GBK名]`，
   本體名都是 space1 實體——`罗三→护甲商人`、`顾宝→货郎`、`古枫→材料商`、
   `钟守元→工具商`、`马骏→马贩`、`高首→大夫`、`药师杜若→拜师入门`（幀 2392/
   2407/2900/2901/2399/2418/2415）。
2. GBK 隨機解碼垃圾（約 22 個：崧媚/挽砟/怫耐/钙耗吞…二進位 blob 撞上
   GBK 區間）與子字串（蒙学⊂蒙学先生等）。

因此 **0x0A 幀 223 == 223，無任何 golden 實體會在 live 生成中遺失或錯位**。

## ch=1 內零 self 身份（身份改寫是 no-op）

- 擷取角名「顶顶顶顶地方」GBK bytes 在 ch=1 body **出現 0 次**。
- 自我帳 `[00][d3|d6|d7][len][eid u32=2]` 在 ch=1 **0 個**；0007 mercFrame
  **0 個**；0x0A 幀 head 12B 內 eid==2 **0 個**（無 self 被建成世界實體）。
- self 身份全走 ch=0（op 07/d3/d6/d7/c3/c4/cb-cd/e3-e5 各 1 幀），已由
  `replaySelfIdentityRewrite`＋`replayCCPNameRewrite`（fix/entry-name @30f87b4）
  改寫為 live 身份。

## 做什麼／不做什么

- **不做 body 修改**：body 內容與 live 來源等價，無擷取角專屬資料可改寫；
  任務提議的紅測試「斷言至少一個實體名/座標為 live 來源非 golden 名」
  前提不成立——兩源本就相同，不存在「非 golden 名」。硬改（用 space1 重生成
  283/223 幀）會：重寫 0x0A/0x0C/0x33 幀合成器、冒 float-exact pos 與
  alias/batch 順序對不上 ORIG 的風險（即 server_login.go:2862-2869 註解記載
  的舊失敗，pk-b04ea584/pk-2c48f861 客戶端 C0000005 史），並破壞全部
  golden byte-parity 測試。收益為零，風險真實 → 依 ponytail 不改。
- **做**：新增驗證性測試 `replay_ch1_world_test.go`（不依賴任何行為修改，
  直接綠），鎖三個不變量防 golden 資產更新後悄悄破壞等價性：
  - `TestReplayCh1CarriesNoSelfIdentity`：ch=1 無擷取角名/自我帳/0007。
  - `TestReplayCh1WorldEntitiesMatchLiveSpace1`：0x0A 幀數 223==223，
    每個 space1 實體名/wireeid/pos f32 逐位元組出現（任一出現位置比對，
    防 张得⊂张得近 等同名子字串撞擊；pos 容許 1 個不符＝云雾仙）。
- 測試開發中實測撞過的坑（記錄給後人）：首出現位置比對會誤報 5 個 eid
  不符（张得/汤贵/月明山人/永宁/冰心堂——同名或子字串屬別幀）；「60 個
  多餘實體」斷言是職稱字串偽影。

## 測試

- `go build ./...` OK。
- `go test ./internal/server -run TestReplayCh1 -count=1`：2/2 PASS。
- `go test ./internal/server -count=1`：唯一紅 `TestCheckBoatsLoopBodyGolden`
  （基線 c7a491e 即紅，與本修無關），**無新增紅**。
- 未跑：真實客戶端進世界 E2E（需 cluster 重啟授權，未做；本修無行為變更，
  不影響 E2E 前提）。

## 變更清單／回滾

- 新增 `src/internal/server/replay_ch1_world_test.go`（僅測試）。
- 新增 `reports/ch1-golden-vs-space1.json`（全量對照表）。
- 本檔 `docs/fix-log-20261227-replay-ch1.md`。
- 回滾：`git revert` 本 commit 或刪除上述三檔即可，無碼路徑變更。

## 風險

- 等價性建立在現行兩份資產上；任一份更新（尤其 golden1222-entry.json 換
  擷取場景）測試會紅，屬預期守門，需重跑本 log 的比對流程。
- 云雾仙 pos 允差若日後擴大（>1）代表世界佈局漂移，需另查。
