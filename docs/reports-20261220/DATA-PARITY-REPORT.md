# tw2.db 深挖評估（tx2-go-re 數據面）

CF gate: tw2db-scout count=1 opposing=false
壓縮：原 ETA ~90 分 → ~35 分｜依據：單代理批次腳本掃兩側 db + `src/internal/store/store_impl.go` 表級 grep（無需多次登入；兩側 db 各一次只讀掃描）
壓縮偵察：知識庫=pk-37a66585（schema 語義兩側等價已驗）｜網上=無採用（盤點類任務，內建 python3 sqlite3 已是最輕工具，無同類 repo 可用）

掃描對象：
- 235 `~/rea-work/tx2-go-re/data/tw2.db`（962,560 B；165 表含 sqlite_sequence；meta 空）— 稱「235 側」
- 183 guest 正本副本＋WAL `~/rea-work/data-parity-scout/guest-data/`（tw2.db 864KB＋wal 4.1M；複本於 scratch 重放 WAL 後只讀掃描）— 稱「guest 側」
- 兩側 `schema.sql` md5 相同（29f59a0cabc4a89e7978a99828556f63，154 張 CREATE TABLE）；guest `meta.schema_hash=505515756425e981`、235 meta 空（語義等價已驗 pk-37a66585）
- Go store 層：原始 go.exe GoReSym 符號 `~/rea-work/zword-rescue-scout/out/tw2server-v1.1-goresym.json`＋repo `src/internal/store/store_impl.go`（2677 行）

---

## ① 表功能地圖

**總量**：164 張用戶表（155 張 `tbl_*`＋9 張核心運行時表）＋sqlite_sequence。
**關鍵結論：tw2.db 完全沒有靜態遊戲數據表**——無怪/物品/技能/任務/NPC/地圖任何一張靜態表。154 張 `tbl_*` 全是實體持久化/parity 存根，靜態數據全部由 repo 的衍生 JSON 提供（見 ②）。

### 核心運行時表（9 張；guest 側有真實運行數據）

| 表 | 欄數 | guest 行數 | 235 行數 | 讀寫模塊（Go store 層） | 定性 |
|---|---|---|---|---|---|
| characters | 41 | 60（WAL 由 49→60） | 98 | `store_impl.go` Migrate L1219；server_login.go（登入/選角）；原始符號 `store.Character` | 運行時-角色存檔（pos/spaceID/cash/exp/inventory/quests/questFlags/questProgress/equipment/skills/skillData/monsterSouls/friendList…） |
| accounts | 5 | 5（WAL 由 3→5） | 50 | store L1221；server_login.go | 運行時-帳號（pbkdf2/md5/plaintext 三代 credential 共存） |
| act_codes | 5 | 30 | 0 | store L1302；server_actcode.go；原始符號 `store.ActCodeRow` | 運行時-激活碼（guest batch 20261220-05 全未用） |
| consign_item | 15 | 0 | 0 | store L1315 ensureConsignTables L1313 / backfillConsignDBID L1392 / scanConsign L2000；原始符號 `store.ConsignRec` | 運行時-寄賣（兩側皆空，尚未產生寄賣樣本） |
| dak_bid | 12 | 0 | 2 | store L1331；server_dak.go（dakLoadOnce L91 / dakBidBook）；原始符號 `store.DakBidRec`、`protocol.DakBidRow` | 運行時-拍賣出價，PK(num,slot,outset) |
| dak_escrow | 7 | 0 | 1 | store L1332；server_dak.go dakEscrow L444；原始符號 `store.DakEscrowRec` | 運行時-拍賣託管，PK(roleName,num,slot,outset) |
| entities | 4 | 0 | 0 | store L1983-1988（count/kinds）、SaveEntity/LoadEntity | 運行時-通用實體 blob（未用） |
| maps | 2 | 0 | 0 | store L1645 讀、L2609 自 characters.spaceID 自動回填 | 系統-space 名映射（自動生成，勿種子） |
| meta | 2 | 4（schema_hash/version/legacy_json_imported/space_renumber_v2） | 0（空） | store L971 | 系統-遷移標記 |

### tbl_* 實體表（155 張）

- **133 張 id-only 存根**（僅 `id INTEGER PRIMARY KEY AUTOINCREMENT`）：對應 go.exe 實體類型（Monster、QuestNpc、ShoppeMan、CityEngine1-8、CityWarrior2-8、SpanPoint/Trap/Ware…）。存在目的 = schema parity＋binary 探測不炸（`selfcheck/checks_sqlite.go` L37-47 明言：binary 0xbd2960 探測 `tbl_Avatar` 存在性）。**兩側 0 行**，沒有任何一張被寫過。原始符號側對應泛型 `store.Member[T]` / `store.ClientProp[T]` 實例（`_N_store_Member` / `_N_store_ClientProp`）＋ `store.TableMeta` / `store.BlobTypeRec`。
- **22 張有實質欄位**：見附錄逐表地圖。除 tbl_Avatar / tbl_Shortcut（+235 側 dak 表不屬 tbl_）外**全部 0 行**——schema 保留下來但舊二進制/new repo 都沒實際寫入。
- **tbl_Avatar（77 欄，guest 51 行）**：舊版角色完整存檔（aspect/physique/equipment/inv/booth/mart/quests/questFlag/questData/schoolQuest*/ringQuest*/skillMemory/henshin/bidRecord/formulas…）。guest 的 51 行是 go.exe 舊 save 路徑寫的（WAL 由 40→51）；repo **不讀不寫行內容**，只做存在性 selfcheck＋schema parity。角色數據新 canonical 是 `characters` 表（60 行 > 51 行，部分新角色沒有 Avatar 行）。
- **tbl_Shortcut（6 欄，guest 198 行）**：快捷欄 mirror，repo `SaveShortcutMirror`（store_impl.go L1925、INSERT L1438/L1933）在每次存角色時鏡寫。唯一一張 repo 主動寫的 tbl_* 表。

逐表地圖（155 行）見附錄 A。

---

## ② M1/M2 需求對照

**照 Go store 層實際讀取：tw2.db 只承擔 runtime persistence（帳號/角色/激活碼/拍賣/寄賣），M1/M2 的靜態需求 100% 由 repo 衍生 JSON 提供，與 tw2.db 零重疊。** repo 載入證據：`src/internal/server/*.go` 的 JSON loader 清單（worldclock/quest_chain_graph/item_attr/spawns/npc_override/loot/skills/shops/quest_items/quest_henshin/quest_fixed/quest_bonus_exp/quest_bonus/weapon_alias/stones/skill_states/skill_souls/skill_forms/rate_model/quest_need/pet_beasts/monsters/monster_skills/monster_protos/itemtips）。

| 需求 | 需要的數據 | repo 來源（實際讀） | tw2.db 有無對應表 | 對照結論 |
|---|---|---|---|---|
| **M1 實體顯示** | 怪物外觀/名字/id | `monsters.json`（1912 條）、`monster_protos.json`、`npc_override.json`、`itemtips.json` | **無**（tbl_Monster 是 id-only stub） | JSON 完備；db 無增量 |
| **M1 移動/尋路** | navmesh、space 幾何 | `nav/`、`statics/space1.json`、`mapimg/`（已處理，不重做） | **無**（maps 表是 space→name 自動回填） | JSON/檔案完備 |
| **M1 怪物分佈** | spawn 點 | `spawns.json`（1361）＋`spawned/spawned_1..5.json`（運行時 glob 載入，server_core.go L1613-1624，空間 2-5 有 798/1004/510/569 行） | **無** | 完備；spawned/ 是運行時持久化，非 db |
| **M2 打怪** | 怪物屬性/AI/技能 | `monsters.json`、`monster_skills.json`、`skill_states.json` | **無** | JSON 完備 |
| **M2 技能** | 技能表/形態/魂 | `skills.json`、`skill_souls.json`、`skill_forms.json`、`item_attr.json`；角色技能狀態在 `characters.skills/skillData/shortcut` | **無**（statics 全 JSON；角色態在 db characters） | 靜態=JSON，角色態=db ✓ 分工清晰 |
| **M2 拾取** | 掉落表 | `loot.json`（1982）；背包在 `characters.inventory` | **無** | JSON 完備 |
| **M2 任務** | 任務鏈/物品/獎勵 | `quest_chains.json`（1567）、`quest_items.json`（719）、`quest_bonus.json`、`quest_bonus_exp.json`、`quest_chain_graph.json`、`quest_need.json`、`quest_fixed.json`、`quest_henshin.json`；進度在 `characters.quests/questFlags/questProgress` | **無** | 靜態=JSON，進度=db ✓ |
| **M2 經濟** | 商店/石頭/匯率 | `shops.json`、`stones.json`、`rate_model.json`；現金在 `characters.cash`；拍賣=dak_bid/dak_escrow（db）、寄賣=consign_item（db） | dak/consign 表在 db | 拍賣/寄賣走 db ✓，其餘 JSON |
| **登入/帳號** | 帳號/角色/激活碼 | `accounts`/`characters`/`act_codes`（db） | ✓ 在 db | 全走 db |

**db 有而衍生檔無**：無（靜態面 tw2.db 是空集）。
**讀 db 定讀 json**：靜態一律 JSON；db 只在 login/存檔/dak/consign 路徑被 store 層讀寫。

---

## ③ dak_bid / dak_escrow 成交樣本

**guest WAL 無任何 dak 活動**：重放 4.1M WAL 後 dak_bid=0、dak_escrow=0；raw WAL 409 萬位元組內 `dak_bid`/`dak_escrow`/`consign_item`/`tbl_Dak` 字串出現 0 次（唯一痕跡是 schema 頁裡 `bidRecord` 欄名 ×38）。即 guest 期間無人開過拍賣攤、無出價、無託管。

**現成樣本在 235 側**（2026-12-20 dak probe 寫入，非真實玩家成交，但欄位語義完整）：

- `dak_bid` num=573, slot=0, outset=1797249600, bidder=Dak测员160737(DBID 3), **offer=500**, feePaid=0, price=120, income=0, incomePaid=0 — 有 bidder 的出價行
- `dak_bid` num=458769, slot=4, outset=1797249600, bidder 空, **price=1122601** — 掛牌無人出價行
- `dak_escrow` roleName=Dak测员160737, roleDBID=6, num=573, slot=0, **amount=500**（=offer，託管押金語義），updatedAt 與 bid 行同秒

對 dakBidBook 實現（server_dak.go 已有 dakLoadOnce/dakEscrow，`dak_bid has no seller column — seller is memory-only` L109）的對照點：offer≠price（出價 vs 底價）、escrow.amount 對齊 offer、成交 income/incomePaid 未觸發（樣本停在出價階段）。**結論：夠做欄位語義對照，唔夠做「成交→income 發放」全流程對照；無真實成交樣本。**

---

## ④ 行動建議

1. **靜態種子 import：不做（無東西可 import）。** tw2.db 154 張 tbl_* 無任何靜態遊戲數據；repo 的 monsters/loot/skills/quest_*/spawns JSON 已完備且是 store 層實際讀取路徑。任何「把 tw2.db import 入種子」的想法可結案為不適用。
2. **運行時表全部不種子**：accounts/act_codes/characters/consign_item/dak_bid/dak_escrow/entities/maps/tbl_Shortcut/tbl_Avatar 都不進種子。235 側的 50 accounts/98 characters 是探針測試數據（g5probe3/gmprobe/shoppprobe/ProbeChar…），勿帶入任何正式環境。
3. **navg/mapimg 不重做** ✓（已是檔案態，db 無對應）。
4. **schema.sql parity 維持現狀**：154 張 tbl_* 存根＋schema_hash 校驗是 binary 兼容必需（selfcheck 機器斷言 tbl_Avatar 存在），不要「清理」0 行存根表。
5. **dak 全流程驗證缺口**：現有樣本停在出價/託管，無成交→income 發放樣本；若要驗 dakBidBook 結算，需一次有意的 e2e（出價→到點→income/incomePaid 翻轉→escrow 清除），並把結果行留作參照。
6. **guest 角色遷移**（如需）：guest characters 60 行是含完整技能/背包/任務態的真實測試角色，已有 legacy import 路徑（meta.legacy_json_imported 標記）；235 側不建議回灌。

## 附錄 A：tbl_* 逐表地圖（155 張；行數=guest（WAL 重放後）/235）

| 表 | 欄數 | guest | 235 | 定性 |
|---|---|---|---|---|
| tbl_Academe | 2 | 0 | 0 | 有欄位 stub |
| tbl_AcademeMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity AcademeMan 持久化；guest/probe 從未寫入） |
| tbl_AcademeMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity AcademeMng 持久化；guest/probe 從未寫入） |
| tbl_Account | 6 | 0 | 0 | 舊版帳號（playerName,password,characters BLOB）— stub，0 rows |
| tbl_Alchemist | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Alchemist 持久化；guest/probe 從未寫入） |
| tbl_Armory | 2 | 0 | 0 | 有欄位 stub |
| tbl_ArmoryMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ArmoryMan 持久化；guest/probe 從未寫入） |
| tbl_ArmoryMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ArmoryMng 持久化；guest/probe 從未寫入） |
| tbl_ArrestBoard | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ArrestBoard 持久化；guest/probe 從未寫入） |
| tbl_ArrestStub | 2 | 0 | 0 | 有欄位 stub |
| tbl_AttendTent | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity AttendTent 持久化；guest/probe 從未寫入） |
| tbl_AttendTentMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity AttendTentMan 持久化；guest/probe 從未寫入） |
| tbl_Avatar | 77 | 51 | 0 | 角色舊版完整存檔（aspect/physique/equipment/inv/booth/quests/questFlag/questData/ringQuest/schoolQuest/skillMemory/bidRecord…）— go.exe 舊 save 路徑 |
| tbl_Bait | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Bait 持久化；guest/probe 從未寫入） |
| tbl_Bank | 2 | 0 | 0 | 有欄位 stub |
| tbl_BankMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity BankMan 持久化；guest/probe 從未寫入） |
| tbl_BankMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity BankMng 持久化；guest/probe 從未寫入） |
| tbl_Barrack | 3 | 0 | 0 | 有欄位 stub |
| tbl_BarrackMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity BarrackMan 持久化；guest/probe 從未寫入） |
| tbl_BarrackMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity BarrackMng 持久化；guest/probe 從未寫入） |
| tbl_BaseStub | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity BaseStub 持久化；guest/probe 從未寫入） |
| tbl_Begetter | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Begetter 持久化；guest/probe 從未寫入） |
| tbl_Bird | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Bird 持久化；guest/probe 從未寫入） |
| tbl_BizStub | 2 | 0 | 0 | 有欄位 stub |
| tbl_Boatyard | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Boatyard 持久化；guest/probe 從未寫入） |
| tbl_Boss | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Boss 持久化；guest/probe 從未寫入） |
| tbl_BossManager | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity BossManager 持久化；guest/probe 從未寫入） |
| tbl_BoutPole | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity BoutPole 持久化；guest/probe 從未寫入） |
| tbl_BuildingPoint | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity BuildingPoint 持久化；guest/probe 從未寫入） |
| tbl_Captor | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Captor 持久化；guest/probe 從未寫入） |
| tbl_Channel | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Channel 持久化；guest/probe 從未寫入） |
| tbl_City | 13 | 0 | 0 | 城市戰（cityNo,hpRate,costRate,grounds,clanDBID…）— stub |
| tbl_CityEngine | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityEngine 持久化；guest/probe 從未寫入） |
| tbl_CityEngine2 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityEngine2 持久化；guest/probe 從未寫入） |
| tbl_CityEngine3 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityEngine3 持久化；guest/probe 從未寫入） |
| tbl_CityEngine4 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityEngine4 持久化；guest/probe 從未寫入） |
| tbl_CityEngine5 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityEngine5 持久化；guest/probe 從未寫入） |
| tbl_CityEngine6 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityEngine6 持久化；guest/probe 從未寫入） |
| tbl_CityEngine7 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityEngine7 持久化；guest/probe 從未寫入） |
| tbl_CityEngine8 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityEngine8 持久化；guest/probe 從未寫入） |
| tbl_CityFlag | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityFlag 持久化；guest/probe 從未寫入） |
| tbl_CityGate | 2 | 0 | 0 | 有欄位 stub |
| tbl_CityGuard | 13 | 0 | 0 | 城市守衛（guardSort,guardLevel,roadID,liveTime…）— stub |
| tbl_CityPortal | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityPortal 持久化；guest/probe 從未寫入） |
| tbl_CitySentinel | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CitySentinel 持久化；guest/probe 從未寫入） |
| tbl_CitySoldier | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CitySoldier 持久化；guest/probe 從未寫入） |
| tbl_CityStub | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityStub 持久化；guest/probe 從未寫入） |
| tbl_CityWarrior | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityWarrior 持久化；guest/probe 從未寫入） |
| tbl_CityWarrior2 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityWarrior2 持久化；guest/probe 從未寫入） |
| tbl_CityWarrior3 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityWarrior3 持久化；guest/probe 從未寫入） |
| tbl_CityWarrior4 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityWarrior4 持久化；guest/probe 從未寫入） |
| tbl_CityWarrior5 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityWarrior5 持久化；guest/probe 從未寫入） |
| tbl_CityWarrior6 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityWarrior6 持久化；guest/probe 從未寫入） |
| tbl_CityWarrior7 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityWarrior7 持久化；guest/probe 從未寫入） |
| tbl_CityWarrior8 | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity CityWarrior8 持久化；guest/probe 從未寫入） |
| tbl_Clairvoyant | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Clairvoyant 持久化；guest/probe 從未寫入） |
| tbl_Clan | 26 | 0 | 0 | 幫派（tenet,bulletin,fisc,logo…）— stub |
| tbl_ClanATM | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ClanATM 持久化；guest/probe 從未寫入） |
| tbl_ClanCreator | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ClanCreator 持久化；guest/probe 從未寫入） |
| tbl_ClanSatrap | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ClanSatrap 持久化；guest/probe 從未寫入） |
| tbl_ClanStub | 7 | 0 | 0 | 幫派創立（founders,sponsors,rels,warfares,battles）— stub |
| tbl_Custos | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Custos 持久化；guest/probe 從未寫入） |
| tbl_Dak | 9 | 0 | 0 | 拍賣場攤位（spaceNo,typeNo,estabTime,records,inClose）— stub，guest 0 rows |
| tbl_Dawdler | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Dawdler 持久化；guest/probe 從未寫入） |
| tbl_DefyTent | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity DefyTent 持久化；guest/probe 從未寫入） |
| tbl_DefyTentMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity DefyTentMan 持久化；guest/probe 從未寫入） |
| tbl_Demiurge | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Demiurge 持久化；guest/probe 從未寫入） |
| tbl_DepotHouse | 2 | 0 | 0 | 有欄位 stub |
| tbl_DepotMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity DepotMan 持久化；guest/probe 從未寫入） |
| tbl_DepotMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity DepotMng 持久化；guest/probe 從未寫入） |
| tbl_Doraemon | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Doraemon 持久化；guest/probe 從未寫入） |
| tbl_EquMakingNpc | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity EquMakingNpc 持久化；guest/probe 從未寫入） |
| tbl_EttendTent | 9 | 0 | 0 | 攻城報名（holderName,holderDBID,alreadyEttend）— stub |
| tbl_ExitPoint | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ExitPoint 持久化；guest/probe 從未寫入） |
| tbl_Fish | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Fish 持久化；guest/probe 從未寫入） |
| tbl_Flock | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Flock 持久化；guest/probe 從未寫入） |
| tbl_GateMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity GateMng 持久化；guest/probe 從未寫入） |
| tbl_GateWatcher | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity GateWatcher 持久化；guest/probe 從未寫入） |
| tbl_GemMakingNpc | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity GemMakingNpc 持久化；guest/probe 從未寫入） |
| tbl_Hall | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Hall 持久化；guest/probe 從未寫入） |
| tbl_HallMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity HallMan 持久化；guest/probe 從未寫入） |
| tbl_HallMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity HallMng 持久化；guest/probe 從未寫入） |
| tbl_Host | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Host 持久化；guest/probe 從未寫入） |
| tbl_House | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity House 持久化；guest/probe 從未寫入） |
| tbl_HouseMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity HouseMan 持久化；guest/probe 從未寫入） |
| tbl_HouseMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity HouseMng 持久化；guest/probe 從未寫入） |
| tbl_InlayMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity InlayMan 持久化；guest/probe 從未寫入） |
| tbl_InlayMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity InlayMng 持久化；guest/probe 從未寫入） |
| tbl_InlayShop | 2 | 0 | 0 | 有欄位 stub |
| tbl_ItemExchanger | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ItemExchanger 持久化；guest/probe 從未寫入） |
| tbl_ItemStub | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ItemStub 持久化；guest/probe 從未寫入） |
| tbl_Jailer | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Jailer 持久化；guest/probe 從未寫入） |
| tbl_Jailor | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Jailor 持久化；guest/probe 從未寫入） |
| tbl_KillPoint | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity KillPoint 持久化；guest/probe 從未寫入） |
| tbl_Kobold | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Kobold 持久化；guest/probe 從未寫入） |
| tbl_Lightning | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Lightning 持久化；guest/probe 從未寫入） |
| tbl_MachineTool | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity MachineTool 持久化；guest/probe 從未寫入） |
| tbl_MagicField | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity MagicField 持久化；guest/probe 從未寫入） |
| tbl_Mammon | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Mammon 持久化；guest/probe 從未寫入） |
| tbl_Mentor | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Mentor 持久化；guest/probe 從未寫入） |
| tbl_MinePoint | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity MinePoint 持久化；guest/probe 從未寫入） |
| tbl_MineStub | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity MineStub 持久化；guest/probe 從未寫入） |
| tbl_MngStub | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity MngStub 持久化；guest/probe 從未寫入） |
| tbl_Monster | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Monster 持久化；guest/probe 從未寫入） |
| tbl_MsgStub | 3 | 0 | 0 | 有欄位 stub |
| tbl_PlaceHolder | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity PlaceHolder 持久化；guest/probe 從未寫入） |
| tbl_PlayerPackage | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity PlayerPackage 持久化；guest/probe 從未寫入） |
| tbl_Probe | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Probe 持久化；guest/probe 從未寫入） |
| tbl_Puppet | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Puppet 持久化；guest/probe 從未寫入） |
| tbl_QIExchanger | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity QIExchanger 持久化；guest/probe 從未寫入） |
| tbl_QMCreator | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity QMCreator 持久化；guest/probe 從未寫入） |
| tbl_QuestBox | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity QuestBox 持久化；guest/probe 從未寫入） |
| tbl_QuestNpc | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity QuestNpc 持久化；guest/probe 從未寫入） |
| tbl_QuestObject | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity QuestObject 持久化；guest/probe 從未寫入） |
| tbl_QueueStub | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity QueueStub 持久化；guest/probe 從未寫入） |
| tbl_RQMUNpc | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity RQMUNpc 持久化；guest/probe 從未寫入） |
| tbl_RankStub | 4 | 0 | 0 | 有欄位 stub |
| tbl_Relic | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Relic 持久化；guest/probe 從未寫入） |
| tbl_RelivePoint | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity RelivePoint 持久化；guest/probe 從未寫入） |
| tbl_ReliveWare | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ReliveWare 持久化；guest/probe 從未寫入） |
| tbl_RingQuestBox | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity RingQuestBox 持久化；guest/probe 從未寫入） |
| tbl_RingQuestNpc | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity RingQuestNpc 持久化；guest/probe 從未寫入） |
| tbl_RoadSign | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity RoadSign 持久化；guest/probe 從未寫入） |
| tbl_RollStub | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity RollStub 持久化；guest/probe 從未寫入） |
| tbl_SQMonsterCreator | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SQMonsterCreator 持久化；guest/probe 從未寫入） |
| tbl_SchoolQuestBox | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SchoolQuestBox 持久化；guest/probe 從未寫入） |
| tbl_SchoolQuestNpc | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SchoolQuestNpc 持久化；guest/probe 從未寫入） |
| tbl_SecondSkillMaster | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SecondSkillMaster 持久化；guest/probe 從未寫入） |
| tbl_Shoppe | 5 | 0 | 0 | 商店（products,ratio,store,stock）— stub |
| tbl_ShoppeMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ShoppeMan 持久化；guest/probe 從未寫入） |
| tbl_ShoppeMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity ShoppeMng 持久化；guest/probe 從未寫入） |
| tbl_Shortcut | 6 | 198 | 0 | 快捷欄 mirror（dbid,name,seq,val,ival）— repo store SaveShortcutMirror L1925 寫 |
| tbl_SkillMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SkillMan 持久化；guest/probe 從未寫入） |
| tbl_SkillMaster | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SkillMaster 持久化；guest/probe 從未寫入） |
| tbl_SkillMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SkillMng 持久化；guest/probe 從未寫入） |
| tbl_SkillSchool | 2 | 0 | 0 | 門派技能（extra）— stub |
| tbl_Space | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Space 持久化；guest/probe 從未寫入） |
| tbl_SpaceMarker | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SpaceMarker 持久化；guest/probe 從未寫入） |
| tbl_SpanPoint | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SpanPoint 持久化；guest/probe 從未寫入） |
| tbl_SpanTrap | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SpanTrap 持久化；guest/probe 從未寫入） |
| tbl_SpanWare | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SpanWare 持久化；guest/probe 從未寫入） |
| tbl_SpawnBoss | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SpawnBoss 持久化；guest/probe 從未寫入） |
| tbl_SpawnPoint | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SpawnPoint 持久化；guest/probe 從未寫入） |
| tbl_Stone | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Stone 持久化；guest/probe 從未寫入） |
| tbl_SummonedBeast | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SummonedBeast 持久化；guest/probe 從未寫入） |
| tbl_SwiftHorse | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SwiftHorse 持久化；guest/probe 從未寫入） |
| tbl_SystemTrader | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity SystemTrader 持久化；guest/probe 從未寫入） |
| tbl_Temple | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Temple 持久化；guest/probe 從未寫入） |
| tbl_TempleMan | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity TempleMan 持久化；guest/probe 從未寫入） |
| tbl_TempleMng | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity TempleMng 持久化；guest/probe 從未寫入） |
| tbl_Thunder | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Thunder 持久化；guest/probe 從未寫入） |
| tbl_Tinker | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Tinker 持久化；guest/probe 從未寫入） |
| tbl_Trap | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Trap 持久化；guest/probe 從未寫入） |
| tbl_Turnkey | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity Turnkey 持久化；guest/probe 從未寫入） |
| tbl_WeatherSystem | 1 | 0 | 0 | id-only 存根（模擬 go.exe entity WeatherSystem 持久化；guest/probe 從未寫入） |
