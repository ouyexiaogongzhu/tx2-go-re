# HOT 85 校對報告（Wave A proofing，2026-12-20）

CF gate: proofing-hot85 count=0 opposing=false（無前例，屬新問題）
基準：`docs/parity-goresym.json`（pk-f30f3e5e，hot_missing=85：missing 16＋stub-MATCHED 69）
管道：pk-e53ff1b6＋skill tx2-zword-ghidra-rea-pipeline。本輪全程 corpus 定點＋binary 字串直讀，無需 Ghidra 補編（16 條 MISSING 全數已有 corpus 件）；ORIG 實捕未做（無新 session），全部 bit-form 級證據。

## A. 優先四項結論

### A1. load=str*20（ccp.go:299）— 現式否決成立，已改
- ORIG 專函 `config.MaxLoadFinal`（0x5203a0）呼叫 `config.DerivedOfAttr`（0x51f980）後 **return 恰好 -0x58 槽**；該槽在 DerivedOfAttr 內 = `(v13 + v13*4) << 2` = **str×20**（純整數乘，legacy 旗標不影響此槽）。
- 舊式 `(str+con/2)*40/3` 在 DerivedOfAttr 全函數無對應組合 → 否決確立。
- 雙錨點在新式下仍全中：lv1 school9 str=6→120（0x0078✓）、lv70 school0 str=10→200（0x00c8✓）。兩錨點皆 str==con，故「str≠con 實例」仍未有 → bit-form 已定、實捕錨 pending。
- 其他 DerivedOfAttr 槽（供後續 wave）：str×115/200（signed magic 0xa3d70a3d70a3d70b>>7）、con×3/4、dex/10×2、str/10×5 等，legacy 模式（global=="legacy"）改為 x/10*5 加 x。
- **改動**：`src/internal/protocol/ccp.go` load := uint16(strA * 20)；protocol golden 測試全過（120/200 錨點在內）。

### A2. attackRoll.missPermille（0xa1e740）— bit-form 已補，Tier2
- `forced==false` → `config.MissPerMilleOfDodge`（Go 已有，config_impl.go:1555）。
- `forced==true` → 全域 `g_19d71f0`×10‰，clamp [0,0x320=800]；`g_19d71f0` = `EnvInt("TW2_COMBAT_SLIP", default 12)`（binary 字串直讀 0xcdcad4，15B）。
- 同式亦內聯於 `config.ResolveAttackState`（0x51bd00）"doc" mode 分支。
- **改動**：`src/internal/server/server_gameplay.go` attackRoll_missPermille(forced, dodge) 真身；無既有呼叫者，零風險。unverified（Tier2 命中先驗）。

### A3. skilldata.ParseMight / PetNOOf — 已補，Tier2/Tier3
- **ParseMight**（0x81ea20）：TrimSpace→分欄→每欄 TrimSpace；含 `*` 者=值×次數（次數 Atoi>0，否則整體失敗）；純數欄直接 Atoi；**任何失敗 → nil**。呼叫者 `server.skillResolveDamage`（0xb0a000）：nil → 預設 120（0x78），非 nil 逐項 skillRollAtk。資料面（data/skills.json 491 技）格式佐證："100*2"、"120*3"、"120+命加成"。分隔符 decompile 隱藏，採 '+'（資料唯一多欄分隔符；因 malformed 欄整體回 nil→預設 120，呼叫者行為與分隔符選擇無關）。
- **PetNOOf**（0x81e8c0）：guard==4 且數值>0 → 回數值，否則 0。binary 名稱表確有欄位名 "PetNO"（0x80ada6 區），但 skills.json 無 pet 欄（create_type 全 0）→ 現資料下恆回 0。Type/CreateType、PetNO/CreateID 對應 unverified，Tier3。
- **改動**：新檔 `src/internal/skilldata/proofing.go`（ParseMight＋PetNOOf；scratch test 10 案全過後移除）。

### A4. dakBidBook 13 條 schema 校對 — PASS（證據升級為 binary SQL 直讀）
ORIG store 層 SQL（.rdata VA 直讀，非 decompile 推斷）：
- `dak_bid`：INSERT 12 欄（num,slot,outset,bidderTag,bidderName,bidderDBID,offer,feePaid,price,income,incomePaid,updatedAt）ON CONFLICT(num,slot,outset) upsert；SELECT 11 欄 ORDER BY num,slot,outset；DELETE WHERE num+slot+outset；COUNT(*)。
- `dak_escrow`：INSERT 7 欄（roleName,roleDBID,num,slot,outset,amount,updatedAt）ON CONFLICT(roleName,num,slot,outset)；SELECT 6 欄同序；DELETE WHERE 4 鍵；COUNT(*)。
- Go `src/internal/store/store_impl.go:1331-1332` 兩表 CREATE TABLE **欄位、序、PK 完全一致** → schema 校對 PASS。
- 13 個 dakBidBook 方法 corpus 全有（server--__*dakBidBook.*.c），但 decompile 多為 arguments-inferred 低信心 → 帳務語義（corpusAmounts/incomeCells/take* 等數學）不在本輪校對深度，歸並行 agent 源碼補完；本輪只鎖 schema 面。
- 旁證字串：log 格式「写 dak_bid=%v / dak_escrow=%v」、「dak_bid=%d(%v) dak_escrow=%d(%v)」、"SELECT COUNT(*) AS n FROM dak_escrow"。

## B. 85 條全表（tag A*=優先項；MATCHED=Go stub 與 ORIG 函數對上、MISSING=Go 無實作）

| tag | status | addr | ORIG symbol | go_sr |
|---|---|---|---|---|
|  | MATCHED | 0x7d9580 | tx2/internal/aoi.(*Space).leaveLocked | /repo/src/internal/team/stubs.go:274 |
| A4 | MISSING | 0x9d0980 | tx2/internal/server.(*dakBidBook).corpusAmounts | - |
| A4 | MISSING | 0x9c65a0 | tx2/internal/server.(*dakBidBook).corpusLocked | - |
| A4 | MISSING | 0x9c4340 | tx2/internal/server.(*dakBidBook).dropBidLocked | - |
| A4 | MISSING | 0x9c4160 | tx2/internal/server.(*dakBidBook).dropEscrowLocked | - |
| A4 | MISSING | 0x9d0ee0 | tx2/internal/server.(*dakBidBook).incomeCells | - |
| A4 | MISSING | 0x9c7940 | tx2/internal/server.(*dakBidBook).incomeCellsForIntervalLocked | - |
| A4 | MISSING | 0x9c6b80 | tx2/internal/server.(*dakBidBook).incomeLocked | - |
| A4 | MISSING | 0x9c3be0 | tx2/internal/server.(*dakBidBook).persistBidLocked | - |
| A4 | MISSING | 0x9c3ee0 | tx2/internal/server.(*dakBidBook).persistEscrowLocked | - |
| A4 | MISSING | 0x9c6940 | tx2/internal/server.(*dakBidBook).takeCorpusLocked | - |
| A4 | MISSING | 0x9c7240 | tx2/internal/server.(*dakBidBook).takeIncomeLocked | - |
| A4 | MISSING | 0x9d1480 | tx2/internal/server.(*dakBidBook).takeSpecIncome | - |
| A4 | MISSING | 0x9c74e0 | tx2/internal/server.(*dakBidBook).takeSpecIncomeLocked | - |
| A2 | MISSING | 0xa1e740 | tx2/internal/server.attackRoll.missPermille | - |
|  | MATCHED | 0x81d220 | tx2/internal/session.(*Session).Expired | /repo/src/internal/session/stubs.go:26 |
|  | MATCHED | 0x7dde20 | tx2/internal/dakdata.AllNums | /repo/src/internal/stonedata/stubs.go:73 |
|  | MATCHED | 0x7ddc00 | tx2/internal/dakdata.ByNum | /repo/src/internal/stonedata/stubs.go:64 |
|  | MATCHED | 0x7de320 | tx2/internal/dakdata.PathsDst | /repo/src/internal/dakdata/stubs.go:130 |
|  | MATCHED | 0x7de1a0 | tx2/internal/dakdata.PathsFor | /repo/src/internal/dakdata/stubs.go:145 |
|  | MATCHED | 0x7ddb80 | tx2/internal/dakdata.Spaces | /repo/src/internal/npcdata/stubs.go:129 |
|  | MATCHED | 0x7e3320 | tx2/internal/guidenpc.OfSpace | /repo/src/internal/guidenpc/stubs.go:262 |
|  | MATCHED | 0x7e3a40 | tx2/internal/guidenpc.ShopOf | /repo/src/internal/guidenpc/stubs.go:281 |
|  | MATCHED | 0x7eb4a0 | tx2/internal/looks.BirthplaceByClientSpaceNo | /repo/src/internal/looks/stubs.go:96 |
|  | MATCHED | 0x7ee7c0 | tx2/internal/mercury.BuildPacket | /repo/src/internal/mercury/stubs.go:33 |
|  | MATCHED | 0x7ee040 | tx2/internal/npcdata.BySpawnID | /repo/src/internal/npcdata/stubs.go:120 |
|  | MATCHED | 0x81c780 | tx2/internal/questdata.FixedSpawns | /repo/src/internal/questdata/stubs.go:329 |
|  | MATCHED | 0x81c000 | tx2/internal/questdata.SpawnMonsters | /repo/src/internal/questdata/stubs.go:336 |
| A3 | MISSING | 0x81ea20 | tx2/internal/skilldata.ParseMight | - |
|  | MATCHED | 0x7dc580 | tx2/internal/boatdata.ByCity | /repo/src/internal/boatdata/stubs.go:99 |
|  | MATCHED | 0x7dcc80 | tx2/internal/boatdata.FrontOf | /repo/src/internal/boatdata/stubs.go:114 |
|  | MATCHED | 0x7dc960 | tx2/internal/boatdata.Reachable | /repo/src/internal/boatdata/stubs.go:150 |
|  | MATCHED | 0x7dc720 | tx2/internal/boatdata.Traffic | /repo/src/internal/boatdata/stubs.go:162 |
|  | MATCHED | 0x7dbae0 | tx2/internal/boatdata.load | /repo/src/internal/npcdata/stubs.go:21 |
|  | MATCHED | 0x7e3420 | tx2/internal/guidenpc.ByPlaceID | /repo/src/internal/guidenpc/stubs.go:254 |
|  | MATCHED | 0x7e02e0 | tx2/internal/guidenpc.Catalog | /repo/src/internal/guidenpc/stubs.go:235 |
|  | MATCHED | 0x7e04a0 | tx2/internal/guidenpc.ModelOfTypeNo | /repo/src/internal/guidenpc/stubs.go:334 |
|  | MATCHED | 0x7e3540 | tx2/internal/guidenpc.TeleporterOf | /repo/src/internal/guidenpc/stubs.go:422 |
|  | MATCHED | 0x7e54c0 | tx2/internal/guidenpc.applyOverrideTo | /repo/src/internal/guidenpc/stubs.go:176 |
|  | MATCHED | 0x82ada0 | tx2/internal/itemrepair.ApplySimple | /repo/src/internal/itemrepair/stubs.go:100 |
|  | MATCHED | 0x82ae40 | tx2/internal/itemrepair.CalcRpr | /repo/src/internal/itemrepair/stubs.go:5 |
|  | MATCHED | 0x82a9a0 | tx2/internal/itemrepair.CanRepair | /repo/src/internal/itemrepair/stubs.go:70 |
|  | MATCHED | 0x82aa60 | tx2/internal/itemrepair.CanResume | /repo/src/internal/itemrepair/stubs.go:78 |
|  | MATCHED | 0x82a8a0 | tx2/internal/itemrepair.EndureLabel | /repo/src/internal/itemrepair/stubs.go:21 |
|  | MATCHED | 0x82a800 | tx2/internal/itemrepair.EndurePercent | /repo/src/internal/itemrepair/stubs.go:17 |
|  | MATCHED | 0x82af00 | tx2/internal/itemrepair.Fix | /repo/src/internal/itemrepair/stubs.go:84 |
|  | MATCHED | 0x82a760 | tx2/internal/itemrepair.MaxOf | /repo/src/internal/itemrepair/stubs.go:38 |
|  | MATCHED | 0x82abe0 | tx2/internal/itemrepair.RepairCostGems | /repo/src/internal/itemrepair/stubs.go:58 |
|  | MATCHED | 0x82ab20 | tx2/internal/itemrepair.gemFactor | /repo/src/internal/itemrepair/stubs.go:47 |
|  | MATCHED | 0x578560 | tx2/internal/leveldata.Normalize | /repo/src/internal/leveldata/stubs.go:68 |
|  | MATCHED | 0x578660 | tx2/internal/leveldata.ToLocal | /repo/src/internal/leveldata/stubs.go:84 |
|  | MATCHED | 0x7eb3a0 | tx2/internal/looks.PhysiqueFromCreate | /repo/src/internal/looks/stubs.go:110 |
|  | MATCHED | 0x7ec680 | tx2/internal/monsterdata.ProtoSkills | /repo/src/internal/monsterdata/stubs.go:151 |
|  | MATCHED | 0x7ec620 | tx2/internal/monsterdata.loadDocSkills | /repo/src/internal/monsterdata/stubs.go:63 |
|  | MATCHED | 0x7ec380 | tx2/internal/monsterdata.loadProtoSkills | /repo/src/internal/monsterdata/stubs.go:87 |
|  | MATCHED | 0x8206e0 | tx2/internal/namefilter.Check | /repo/src/internal/namefilter/stubs.go:53 |
|  | MATCHED | 0x7ed3e0 | tx2/internal/npcdata.loadInto | /repo/src/internal/npcdata/stubs.go:64 |
|  | MATCHED | 0x7edc60 | tx2/internal/npcdata.validateEntity | /repo/src/internal/npcdata/stubs.go:110 |
|  | MATCHED | 0x81b5c0 | tx2/internal/questdata.BonusExp | /repo/src/internal/questdata/stubs.go:287 |
|  | MATCHED | 0x81bbc0 | tx2/internal/questdata.BonusItems | /repo/src/internal/questdata/stubs.go:301 |
|  | MATCHED | 0x81b340 | tx2/internal/questdata.BonusMoney | /repo/src/internal/questdata/stubs.go:294 |
|  | MATCHED | 0x81bb80 | tx2/internal/questdata.GainItems | /repo/src/internal/questdata/stubs.go:308 |
|  | MATCHED | 0x81cca0 | tx2/internal/questdata.HenshinFromList | /repo/src/internal/questdata/stubs.go:265 |
|  | MATCHED | 0x81cac0 | tx2/internal/questdata.HenshinOf | /repo/src/internal/questdata/stubs.go:246 |
|  | MATCHED | 0x81cc00 | tx2/internal/questdata.HenshinQuestName | /repo/src/internal/questdata/stubs.go:236 |
|  | MATCHED | 0x81cb60 | tx2/internal/questdata.HenshinTimeLimitOf | /repo/src/internal/questdata/stubs.go:277 |
|  | MATCHED | 0x81bc00 | tx2/internal/questdata.NeedItems | /repo/src/internal/questdata/stubs.go:311 |
|  | MATCHED | 0x81baa0 | tx2/internal/questdata.questItems | /repo/src/internal/questdata/stubs.go:196 |
|  | MATCHED | 0x76c060 | tx2/internal/randprop.Roll | /repo/src/internal/randprop/stubs.go:9 |
|  | MATCHED | 0x81e740 | tx2/internal/skilldata.FormStateIDs | /repo/src/internal/skilldata/stubs.go:277 |
|  | MATCHED | 0x81e360 | tx2/internal/skilldata.FormStateOf | /repo/src/internal/skilldata/stubs.go:290 |
|  | MATCHED | 0x81e6e0 | tx2/internal/skilldata.IsFormState | /repo/src/internal/skilldata/stubs.go:270 |
|  | MATCHED | 0x81dea0 | tx2/internal/skilldata.LevelOf | /repo/src/internal/skilldata/stubs.go:246 |
|  | MATCHED | 0x81d3e0 | tx2/internal/skilldata.MagicFieldFidOf | /repo/src/internal/skilldata/stubs.go:316 |
|  | MATCHED | 0x81fee0 | tx2/internal/skilldata.MagicIDOf | /repo/src/internal/skilldata/stubs.go:303 |
| A3 | MISSING | 0x81e8c0 | tx2/internal/skilldata.PetNOOf | - |
|  | MATCHED | 0x81e680 | tx2/internal/skilldata.loadFormSet | /repo/src/internal/skilldata/stubs.go:105 |
|  | MATCHED | 0x81fe80 | tx2/internal/skilldata.loadMutex | /repo/src/internal/skilldata/stubs.go:35 |
|  | MATCHED | 0x81d7a0 | tx2/internal/skilldata.loadPetBeast | /repo/src/internal/skilldata/stubs.go:194 |
|  | MATCHED | 0x81dd00 | tx2/internal/skilldata.loadSoul | /repo/src/internal/skilldata/stubs.go:163 |
|  | MATCHED | 0x81f520 | tx2/internal/skilldata.loadStates | /repo/src/internal/skilldata/stubs.go:132 |
|  | MATCHED | 0x7663c0 | tx2/internal/textenc.DecodeGBK | /repo/src/internal/textenc/stubs.go:11 |
|  | MATCHED | 0x766620 | tx2/internal/textenc.EncodeGBK | /repo/src/internal/textenc/stubs.go:25 |
|  | MATCHED | 0x766520 | tx2/internal/textenc.decodeWith | /repo/src/internal/textenc/stubs.go:46 |
|  | MATCHED | 0x7668a0 | tx2/internal/textenc.encodeBestEffort | /repo/src/internal/textenc/stubs.go:38 |

## C. 分級結算
- **Tier1 即刻補（本輪已動）**：ccp.go load（A1，bit-form verified＋golden 錨點全過）。
- **Tier2 已補、unverified**：attackRoll_missPermille（A2）、skilldata.ParseMight（A3）。
- **Tier3 命中先驗**：skilldata.PetNOOf（資料欄缺）、其餘 69 條 stub-MATCHED（go_sr 全數存在性核驗 PASS；語義逐條對 corpus 屬 Wave B 量，未動）。
- **並行邊界**：dakBidBook 13 條（A4）只做 schema 校對＋證據歸檔，源碼補完讓位並行 agent；server_npc.go 未碰。

## D. 驗證與殘留
- `go build ./...` EXIT=0；`go test ./internal/protocol ./internal/config` ok（含 ccp golden 框架）。
- 殘留 OPEN：
  1. str≠con 實捕錨（A1 最後一環；vm10022 下一輪 session 開 TW2_LOG_HEX 抓 charlist tail @32..33）。
  2. ParseMight 分隔符 bit-form（decompile 參數隱藏；可 zword 反彙編 0x81ea20 genSplit 呼叫處定案）。
  3. PetNO 資料欄（skills.json 無 pet 欄；需從 client skill o 檔或 ORIG data 補）。
  4. TW2_COMBAT_SLIP 實捕（missPermille forced 分支）。
- 老dial 0 涉；本輪無 1.9.1 路徑、無 BW 源碼引用。

## E. 產物
- `src/internal/protocol/ccp.go`（load=str*20）
- `src/internal/server/server_gameplay.go`（attackRoll_missPermille 真身）
- `src/internal/skilldata/proofing.go`（新檔：ParseMight＋PetNOOf）
- 本報告 `docs/proofing-hot85-20261220.md`
