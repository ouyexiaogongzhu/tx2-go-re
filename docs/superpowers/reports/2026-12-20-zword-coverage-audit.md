# G2 — zword corpus 覆蓋率審計＋盲區分級清單（2026-12-20）

> 任務：全庫盤點「有 Go 實現但無 ORIG decompile 依據」嘅盲區，按 client 關鍵路徑分級。
> 純讀審計，零 Go/工具改動。審計器：`/tmp/zword_audit.py`（235，唯讀掃描 `src/internal` + `extract/decompiled` + capture/golden/probe 證據文本）。
> Gate：`CF gate: zword-coverage-audit count=0 opposing=false`（無前例，屬新問題）。
> 關聯：pk-0f5d8b3f（login/charlist 盲區實錘）・pk-95805232（Task A dispatch）・D2/D3 tickets（1e4b775）・PROBLEMS G1/#308。

## 1. 總量與方法

- **corpus**：`extract/decompiled/` 2,849 個 `.c`（51 個 prefix family；zword 0.2.2 對 ORIG tw2106serverc v1.1 各 exe）。
- **Go 實現**：`src/internal/` 39 模組、3,396 個非-test `func`（`grep '^func'` 逐個 file:line）。
- **三級判定**（逐函數）：
  - **A = 有 decompile 依據**：Go 函數名／ORIG 限定名（sig-inferred 註解所引 `tx2/internal/...` 名）能在 corpus family 對上（`family+recv.name` 雙 key 正規化）。
  - **B = 無 decompile 但有 ORIG 實捕依據**：函數名在 capture/*.log、golden `*_test.go`、probe/golden `.py` 證據文本出現 ≥2 次（word-boundary；停用詞表排除 `get/set/new/init…`）。機械規則偏保守——區級已驗證但函數名未入證據文本嘅（例：b8/9c01 鏈、shop wire）另見 §5 註。
  - **C = 兩樣都冇（盲區）**。
- **sig-inferred 交叉核對**：源碼 1,207 個 `// sig-inferred:` 標記逐個對 corpus——**606 個 corpus 其實有 decompile**（A＋「impl 需重訪」旗），**595 個 corpus 冇**＝實錘盲區，全部落入 C。
- 圖譜 cross-check：master 1e4b775 parity refresh＝matched 2,508 / renamed 30 / stubbed 263 / hot_missing 56，metric 0.8723（zword→Go 方向；本審計係 Go→corpus 方向，兩者互補）。

### 總結果

| 級 | 函數數 | 佔比 |
|---|---|---|
| A 有 decompile 依據 | 1,979 | **58.3%** |
| B 有 ORIG 實捕依據 | 109 | 3.2% |
| **C 盲區** | **1,308** | **38.5%** |

（A+B＝61.5%。盲區中 595 個係 porter 明確標咗 sig-inferred 無 corpus 嘅；其餘 713 係名稱對不上 corpus 嘅實現，內含相當比例嘅 trivial helper（u32le/min2/itoa 類），§5 已按「非 trivial」標注重點。）

## 2. corpus 件數按 prefix family（完整重掃）

| family | 件數 | family | 件數 | family | 件數 |
|---|---|---|---|---|---|
| server | 1044 | itemdata | 47 | tw2map | 17 |
| store | 201 | tw2actcode | 40 | tw2mini | 16 |
| config | 198 | guidenpc | 33 | console | 15 |
| tw2native | 183 | aoi | 31 | logg | 14 |
| protocol | 181 | skilldata | 28 | monsterdata | 12 |
| cluster | 111 | questdata | 25 | dropdata | 12 |
| selfcheck | 93 | tw2ctl | 24 | boatdata | 12 |
| remotedb | 83 | proxy | 24 | tw2gate | **11** |
| team | 56 | actcode | 19 | itemrepair | 10 |
| tw2cluster | 54 | worldclock | 17 | tw2team | 9 |
| tw2gm | 53 | miniclient | 48 | dakdata | 9 |
| tw2actcodeq | 53 | npcdata | 8 | tw2chat | 7 |
| | | textenc | 5 | tw2game | 6 |
| | | tw2server | 4 | tw2dbmgr | 5 |

（miniclient 48 實際排第 13 位；上表為排版三欄對齊，非嚴格排序。）
小 family：stonedata/navgrid/leveldata/cellmap 各 4、session/randprop/namefilter/looks 各 3、mercury/itemtips 各 2、supplement 1。
**關鍵不對稱**：ORIG tw2gate.exe（client 第一跳、login→charlist relay 所在）**只有 11 件**（`main`＋`main.func1-6`＋`migrateSession`＋closure），而 server.exe 有 1,044 件——正係 D3「login→charlist 零角色」盲區嘅 corpus 側根因。

## 3. Go 模組 × corpus 對映（A/B/C 總表）

| module | Go funcs | A | B | C | A% | 主要缺口性質 |
|---|---|---|---|---|---|---|
| server | 2012 | 881 | 92 | **1039** | 43.8 | sig-inferred 595＋trivial helpers；login/space/sync/entity 家族 |
| protocol | 275 | 181 | 11 | **83** | 65.8 | stall/quest/levelup builders、pickle 變體、CCP helper |
| store | 211 | 191 | 0 | 20 | 90.5 | store_impl 深處 helper |
| config | 163 | 140 | 2 | 21 | 85.9 | attr 公式殘留（G1 開放項） |
| cluster | 132 | 111 | 1 | 20 | 84.1 | reader/put 編解碼 helper、AsHello/AsQueryAck |
| remotedb | 82 | 65 | 1 | 16 | 79.3 | 冷路（internal DB 協議） |
| navgrid | 21 | 8 | 0 | **13** | 38.1 | terrain/navg parse 家族（stubs.go） |
| questdata | 37 | 26 | 0 | 11 | 70.3 | load* 家族 |
| selfcheck | 49 | 38 | 0 | 11 | 77.6 | 工具面，低優 |
| miniclient | 48 | 38 | 0 | 10 | 79.2 | 測試客戶端，低優 |
| guidenpc | 32 | 24 | 0 | 8 | 75.0 | override 家族 |
| itemdata | 43 | 35 | 0 | 8 | 81.4 | parse/build 殘留 |
| boatdata | 15 | 9 | 0 | 6 | 60.0 | **PARKED（G7）** |
| **ccpattr** | 8 | 2 | 1 | **5** | **25.0** | 0007 attr stream 驗證器（三格式並存，G1） |
| dialogdb | 8 | 3 | 0 | 5 | 37.5 | Greeting/Quests/loadTables |
| worldclock/actcode/proxy/aoi/logg/looks/skilldata | — | — | — | 3–5 | 50–87 | 零星 |
| cellmap/console/dakdata/leveldata/mercury/namefilter/npcdata/randprop/session/team | — | — | — | 0 | 100 | 滿覆蓋 |

## 4. 盲區分級（client 關鍵路徑）

### Tier 1 — login→charlist→create→select→world 必經（正喺度爆嘅區）

| # | 盲區 | Go 函數（file:line） | 缺口描述 | 建議補法 |
|---|---|---|---|---|
| T1-1 | **tw2gate relay 邏輯（D3 根因區）** | （corpus 側）tw2gate--main.func4/5/6 | ORIG gate 第一跳 login→charlist relay 只有 11 件 decompile，零角色區 opaque | **Ghidra 定點補** tw2gate.exe `main.func4/5/6`＋`migrateSession`（勿全量重編） |
| T1-2 | **charlist detail rows（D2 ticket 實證：0082/0081 only-in-ORIG）** | server/server_login.go:1243 sendCharDetailRows、:1269 charlistDetailRow、:1392 sendCharCountRow、:2229 parseNameLen | 逐行 wire 無 1:1 decompile 對照；真 client 曾渲染空名（G13） | Ghidra 定點（corpus 已有 `server--__*Server.onRequestCharList.c`／`selectCharacter.c` 作對照）＋ORIG 實捕 zero-char/多角 frame 對拍 |
| T1-3 | **charlist aspect 15B（PROBLEMS #308）** | server/server_gameplay.go:2293/2297/2301 AspectFromEquip(With/Hex) sig-inferred | 現係抄全零 stored appearance；ORIG `AspectFromEquipWith@0x946a92` 由 Equipment 導出 | Ghidra 定點補 0x946a92 一函數即閉 |
| T1-4 | **create role blob** | server_login.go:2277 onCreateRoleWrapped、:2377 buildCharCreateBlob、:2413 clampCreateScale、:2425 isBlankWireName | create→charlist 回包鏈零角色區（:2344 一帶）無 decompile 對照 | ORIG 實捕（fresh acct create）＋corpus `server--__*Server.autoEnterAfterCreate.c` 對照 |
| T1-5 | **CCP 0007 builders（G1 三格式並存）** | protocol/ccp.go:183 buildCCPOrig155、:375 buildCCPZword739、:93-173 ccpHeader/ccpRun/ccpStrCon/ccpStarterSkills、:42 CCPModeFromEnv、:397 CCPField2 | 739B 格式真 client 未驗收；RUN3/load/starter-skill 矩陣只得 2 錨點 | corpus 已有 `protocol--BuildCellPlayerAttrStream@0x7fba20`／`AttrValues@0x7eff60`／`AttrStreamBaseLen@0x7db7a2`——**行級對照**即可，唔使新 decompile；另補 lv40 s7 實捕 |
| T1-6 | **login reply / baseApp 鏈** | server_login.go:260 mercLoginStatus、:2218 loginReplyFrame、:2261 onBaseLoginWrapped、:467 onB8Channel、:595 dispatchIE、:724-1025 IE body-len/route 家族 | 區級已 ORIG live 對拍驗證（1191 幀鏈綠，pk-95805232）但逐函數無 decompile 對照 | 已有實捕；只需將 corpus `server--__*Server.onLoginPacketLocked.c`／`onBaseAppLogin.c` 行級 diff 一次，標 B 升 A |
| T1-7 | **select/world entry** | server_login.go:2435 onSelectCharWrapped、:1973 viewportPkt13（13B spaceViewport）、:1965 ew2ccpProps、:2174 posPayload、server_dialog.go:41 npcWorldEntry、server_monsterai.go:596 monsterWorldEntry、server_zone.go:292 ZoneForLoginPort | world-entry bundle 無 1:1 decompile；入世界 C0000005 風險區 | ORIG 實捕 worldGet MISS entry burst 對拍＋corpus `selectCharacter.c` 對照 |
| T1-8 | server_core UDP 面板 | server_core.go:160 startUDP、:263 readLoopShared、:311 handleDatagram、:422 sendClientInterface(Fixed) | 傳輸層 helper 無 decompile；行為已由 live 鏈隱性驗證 | 標記為 B（實捕已覆蓋），唔使補 |

**Tier 1 小計**：約 60 個非-trivial 函數；建議補編 6 項（T1-1/2/3/4/5/7），估時 **3–4 天**。

### Tier 2 — 入世界後高頻（chat/move/AoI push/attr/itembar）

| # | 盲區 | Go 函數（代表） | 缺口描述 | 建議補法 |
|---|---|---|---|---|
| T2-1 | **server_sync.go push/flush 家族** | :41 sendInvMoveAck、:197-310 flush*、:454 attrBlockOf、:475 buildAvatarPropUpdate0E0、:486-585 push*（Level/Speed/State/Shortcut/Equip…）、:902 repushTagged(Ex) | ~75 個 sig-inferred；推屬性/道具欄/狀態 wire 全由行為推斷 | 按 frmcmp divergence tickets（d168e37 管線）逐族 ORIG 實捕對拍；corpus `server--__*Server.saveSkills.c` 等已可對照 |
| T2-2 | **server_space.go chat/move/portal** | :467 onWorldChatIE、:801 relayWorldChat、:656-762 portal*、:202 findEntryByName、:277 aoiTaggedSkip | sig-inferred；chat/移動/傳送高頻 | ORIG 實捕（chat 一句＋portal 一跳）＋corpus `broadcastWorldChatLocal.c` 對照 |
| T2-3 | **server_entity.go npc/pet/trap push** | :549 npcPush、:819 petPushOwnProps、:866 petSyncAoI、:1152 trapRemove 等 | sig-inferred 密集（135 處檔） | 實捕 spawn/repush storm 對拍；唔使新 decompile |
| T2-4 | **server_grid.go terrain/nav** | :554-609 terrainFold*/hash、:858-870 navBlock*/navFindStandable | 地形 hash 無依據（巡逻無視地形已知 caveat，G3） | 低優；爆先補 |
| T2-5 | **protocol stall/quest/levelup builders** | build_stall.go:62-271（MarshalPyV2*/BuildStall*）、builders_b.go:317-497（BuildQuestsOwnValue/BuildLevelUp） | stall 已 golden 10/10（G14，機械計 B 不足但實捕在）→ 只剩 quest/levelup | ORIG 實捕 quest accept/levelup frame 對拍 |
| T2-6 | **protocol AoI storm/pickle** | aoi_storm.go:136-156 ChanAvRunA/B/C、pickle.go:217 PyPickleItemAttrs | 9c01 storm 編碼 helper | corpus `aoi--*` 對照＋實捕 |
| T2-7 | cluster 編解碼 helper | impl.go:296-360 reader.*、:643-668 put*、:412 AsHello、:632 AsQueryAck、:732/:900 Encode | 20 個編解碼 helper 無 decompile | corpus `cluster--*.Encode.c` 對照（cluster family 111 件在） |
| T2-8 | config attr 公式殘留（G1 開放項） | config_impl.go:1210 AttrBaseForLevelSchool、:1274 AttrBaseFinalSchool、:1123 AttrRepushMS | RUN3/load/starter matrix 未闭合 | corpus `config--AttrBaseForLevel.c@0x51eb20` 已在——行級閉公式 |
| T2-9 | aoi | space.go:11 NewSpace、:25 cellKeyOf、:29 cellRadius | grid 參數無 decompile | corpus `aoi--__*Space.*`（31 件）行級對照 |

**Tier 2 小計**：約 130 個非-trivial 函數；估時 **2–3 天**（多數係「對照已有 corpus/實捕」而非新 decompile）。

### Tier 3 — 功能面（爆先補，唔預先）

- **questdata**（11）：load* 家族——quest accept 已 live 驗（G5）。
- **navgrid**（13）：parseNavg/terrain——G3 caveat 記錄在案。
- **remotedb**（16）：internal DB 協議，冷路。
- **dialogdb**（5）：Greeting/Quests。
- **ccpattr**（5）：validatePlain32/Orig155/Zword739 驗證器（T1-5 附帶閉）。
- **gm/console/miniclient/selfcheck/guidenpc/itemdata/misc**（各 1–10）：GM 面已多路 live 驗（G9/G15/G16）。
- 估時：唔預先投入；每爆點 0.5 天隨爆隨補。

### PARKED（另列唔計，G7）

boatdata（6）、dakdata 相關、server_boat/dak/stall（機械 66 項）——原裝 json 無源，等資產再話。

## 5. 建議補編順序（每項估時）

| 序 | 項目 | 對應 | 補法 | 估時 |
|---|---|---|---|---|
| 1 | tw2gate main.func4/5/6＋migrateSession 定點補 | T1-1（D3 根因） | Ghidra 定點（**反對全量重編，v4.2 已證偽**） | 0.5–1 天 |
| 2 | charlist 0082/0081 detail rows 對照＋zero-char 實捕 | T1-2（D2/D3） | 行級 diff＋ORIG 實捕 | 0.5 天 |
| 3 | AspectFromEquipWith@0x946a92 | T1-3（#308） | Ghidra 單函數 | 0.5 天 |
| 4 | create blob 對照 | T1-4 | corpus 對照＋fresh-acct 實捕 | 0.5 天 |
| 5 | CCP builders 行級閉（G1 開放項 a–f） | T1-5＋T2-8 | corpus 已在，行級對照＋lv40s7 實捕 | 1 天 |
| 6 | world-entry bundle 對拍 | T1-7 | ORIG entry-burst 實捕 | 1 天 |
| 7 | server_sync/space/entity push 家族 | T2-1/2/3 | frmcmp tickets 逐族實捕對拍 | 2–3 天 |

合計 Tier1+Tier2 主動補編 ≈ **6–8 天**，遠細於逐區被動撞爆（每區半日×未知區數）。

## 6. 限制

- 機械 B（109）偏保守：b8/9c01 鏈、shop wire、GM 面等「區級實捕已驗但函數名未入證據文本」嘅函數實際有 B 級依據，已在 §4 逐項注明。
- 名稱正規化可能令少量同名異物誤升 A；sig-inferred 交叉核對（qual 全名對 corpus）已消除最大誤差源。
- Tier 歸檔以檔案＋名稱啟發式分類；server_login_g.go 嘅 in-world IE handlers（sig-inferred 40 個）實際屬 Tier2 高頻，已按此歸檔。
