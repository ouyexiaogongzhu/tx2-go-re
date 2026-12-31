# fix-log 2026-12-31：wire type 修正＋0x9a/0x83/0xbd carrier 落地

## 邏輯（根因/修法）

### 1. 6cdab843 — wire type ids 修正（修復①）
- 根因：怪物 client type 用 87，ORIG wire 實證 90（npcdata clientIndex 首位；
  pk-8bd95898 846 createEntity 樣本＋pk-c022ef39 1.0.106 二進制交叉核）。
  SystemTrader 119→122（pk-93061e89 CORRECTION）、boat fallback 44→42。
- 修法：npcWireTypeOf 改 clientIndex 真值表；golden 測試期望值按 ORIG 實測改寫。

### 2. 974fa8b6 — 0x9a funnel＋0x83 builders（修復③首段）
- 根因：戰鬥通知/攻擊結果用舊 chat op／錯 mercury 封套。ORIG 實證：
  系統文字全走 0x9a kind=1（142/142 幀 len≡5+textLen）；AttackResult 係
  varlen [op][BE16][27B]（80/80 幀），非 mercury。
- 修法：pushCombatNoticeText 改 BuildStallLedger funnel；新建 BuildAttackResult83/
  BuildMonsterShowItem83（golden 3 條原樣 hex）；landHitMonster/killMonsterBy 接線；
  擊殺幀 dmg=100 常量＋kill-byte=1（killMonsterBy.func3 偽代碼）。

### 3. e0de2ae5 — R2 seq-only 早退（修復④首段）
- 根因：up 0xb8 四字節空束 [b8 01][key][seq] 落入 IE switch，seq 低字節
  （0x8D/0xF9/0xFA 偽影，29,750 幀實證）可能被誤讀為 IE id（:989 bug 類）。
- 修法：switch 前 len(inner)==4 早退，無條件 ack 回顯（ORIG 15B 1-3ms）；
  首幀 account entity 推送保留（golden b801_10B_poll_path_unchanged 綠）。

### 4. 91c82b1b — 0xbd 家族 builders（修復③二段）
- 依據：orig-spec-0xbd-20261231（pk-d07bad48 鏈）三條 golden 原樣 hex。
- 修法：BuildAvatarIE1D（57B pickle-pair，語義 UNKNOWN 唔接線）、
  BuildKillNotify20（27B，killMonsterBy 接線：殺怪後推 0x20 notify 畀擊殺者）、
  BuildEntityDetail0B（150B detail 流 caller 供應，禁猜欄位）。
- PVP/寵物 AttackResult 接線唔做（無 pcap 實樣，等 Q-PVP lane 裁決）。

## 數據（證據）

| commit | 測試 | 退出碼 |
|---|---|---|
| 6cdab843 | go test ./internal/server ok 125.091s | 0 |
| 974fa8b6 | server ok 125.329s / protocol ok 9.463s | 0 |
| e0de2ae5 | server ok 132.225s / protocol ok 14.656s | 0 |
| 91c82b1b | server ok 129.739s / protocol ok 10.985s | 0 |

- L1 規格：reports/orig-spec-0x9a-20261231/report.md（142/142）
- L2 規格：reports/orig-spec-0x83-20261231/report.md（116 幀）
- L3 規格：reports/orig-spec-0xbd-20261231/report.md（77B×3＋57B＋150B＋27B）
- L5 規格：reports/orig-spec-uplink-ack-20261231/report.md（R1-R3）
- 證據原件：captures/orig-play-20261230/loopcap2.pcap（83,344 包）

## 回滾
git revert <sha> 逐條可逆；golden 測試隨 revert 一併回退。

## 886d8fde monsterAttackPlayer 0x83 接線（fix3 part 3）

### 邏輯
根因：monsterAttackPlayer hit/miss 分支均未推 0x83 AttackResult——玩家只見 pushCombatDodged 文本／扣血，無攻擊幀。
依據：Q-PVP（pk-39be35c0）——pcap 0x83 plen=27 共 80 幀，怪→玩家 28 幀（18 命中 dmg 1..16＋10 落空 flag=0 dmg=0）；ORIG monsterAttackPlayer.func1(@0xa3e3a0)/func2(@0xa3e300) 與全部 caller 同參序 (atk,def,flag,pad,dmg,kill)，27B 同形。
修法：dodge 分支補 miss 幀（flag=0,dmg=0）、hit 分支扣血前補 hit 幀；目標玩家 rawSend。PVP/寵物方向零實樣不接（NOT_RUN）。

### 數據
- go build ./... ok；go test ./internal/server -count=1 ok 130.119s
- 規格：reports/orig-combat-pvp-pet-20261231/report.md

## 6a0662bb shops ORIG 內嵌 shopDoc＋0x82 cwrap=1（fix3 part 4）

### 邏輯
根因（G1）：Go 商店貨表只有測試殘料，實機商店空貨——真源是 ORIG binary 內嵌 shopDoc（0x10838a0），259 商店／2724 物，8/8 pcap 商店逐條吻合。
根因（G2）：stallPageRows 把 mwrap 填進 0x82 semi 行 cwrap 欄——pcap 8/8 商店（含 mwrap=30 物）cwrap 恆 1，與 0x83 detail 同規則；舊「疊放規則只屬 0x82」讀法被證偽。
修法：G1＝提取 JSON 原樣落 data/shops.json（零轉換，loadShops() 探測路徑 2 命中）；G2＝cwrap 恆 1＋註解寫明證偽依據。

### 數據
- go test ./internal/{guidenpc,server,protocol} -count=1 全綠（0.019s／129.6s／11.8s）
- probe：259 商店載入、罗三(136)=[2233,2236]、方玄(170) 18 物
- 規格：reports/orig-shop-goods-20261231/report.md＋orig-embedded-shops-tw2server-v1.0.json；CF pk-ff8b9b47（lane 寫）＋主線覆核收口

## fix3 part 7｜0x84 怪物技能 skillResult 接線（qmonskill）

### 邏輯
- monsterCastSkill settlement 後接 0x84 hits 幀：怪鏈形 wire 驗證 7/7（pk-c1e71a70）——headID=被擊玩家 wire eid、tail=1（monsterCastSkill.func1:72 呼叫端常量）、flag1=目標死亡旗標（HP<=0）、單 pair（target, [dealt], 0, die, 0, [], false）。
- list2/DOT 槽建構時清零（skillResolveDamage.c:517-518）、flag2 路徑 12 幀未覆蓋→固定 false，均依 pcap 實樣。
- broadcastSkillResult84 走 spawnedBroadcastRaw（同 broadcastMonsterSp 廣播面）。
- reverse gate 白名單擴 0x84：BuildSkillResultHits@0x7f48d1／BuildSkillResult@0x7f3a44＋pcap 12/12 roundtrip（pk-e980436e＋pk-c1e71a70）＋24B 無 hits 形位元級（R276SmokeForTest.c:204-226）。

### 數據
- 源碼引註：internal/server/server_monsterai.go（monsterCastSkill/broadcastSkillResult84）、internal/protocol/builders_b.go（b21622ba＋67192eb8）。
- 測試：go build ./... 零錯、go vet 乾淨、protocol 11.6s／server 126.6s 全綠 -count=1。
- NOT_RUN：實機上怪技能畫面驗收（Vincent 上機）；flag2 非空路徑；0x84 與 0x83 同窗幀序（settle→0x84→HP 廣播，標 inferred）。
- 回滾：git revert 本 commit。

## fix3 part 8｜L4 四條 msgID 修正＋0x8C/0xEC wire 形重寫（Q-L4B）

### 邏輯
- pk L4B（orig-downlink-l4-20261231，7/8 條實證＋0x0E NOT_RUN）：
  ① mthSkillsUpdate 0x5d→**0xEC**（g_172561e，wire 4/4），body 重寫為 41B 形 [u32 count][01][01][u16 3002][pct][0000][ps p1][ps p2][f32 ts][1e][2c][01]——wire 無 subID 字節，bypass Sub wrapper；3002/pct/ts 語義推論（樣本釘值）。PyPickleIntList 補 BINPUT 00（wire p1=71 00 28…65 2e）。
  ② mthServerTime 0x5b→**0x8C**（g_1725615），參數語義改 (baseSec=g_19d7730, nowUnix)——舊 sec/frac 讀法證偽；wire spec json 同步（orig_sample 改 pkt81944，provenance tx2-runtime）。
  ③ mthDispatchClient 0x53→**0x8D**（g_19d6b43，checkTeam.c:1213），空 payload 整段省略 packedShort。
  ④ Chat msgID 去硬編 0x8c→頻道全域：world=0xa3／sysme=0x99／fallback=0xa4（g_19d6b7c）——BuildChatByID 與 BuildChatToView 同改（msgID=1 hack 移除）。
- 0xDB/0xDC（prop 0x1b/0x1c 帶規則）與 0x8B（config 值）Go 現形相容✓；0x0E 已係 0xBD/sub 0x0e 零改碼。
- reverse gate 白名單擴 0xec/0x8c/0x8d/0xa4（0x8c 舊 BuildChatDirect 歸屬證偽改 BuildServerTime；0xa4 併 AvatarPropUpdate propType 0xE4）。

### 數據
- 源碼引註：internal/protocol/methodids.go、builders_a.go（BuildSkillsUpdate/BuildServerTime/BuildDispatchClient）、builders_b.go（chatChannelMsgID）、pickle.go（PyPickleIntList）、reverse_gate_test.go、data/wire/build_server_time.json。
- 測試：protocol 12.3s／server 127.7s 全綠 -count=1；golden 新釘 pkt37432（0xEC 41B 逐 byte）、pkt81944（0x8C）、DispatchClient 空載形、chat 頻道 msgID 三值。
- NOT_RUN：0x0E bdSubStoneWhere 幀（0 樣本）；0x8C ilen=5 異形（[eid][u8 0]）未解；0xEC 樣本 3002/pct/ts 語義。
- 回滾：git revert 本 commit。

## fix3 part 9｜0x34 forcedPosition 覆核（106 proximity gate 移除，零改碼）

### 邏輯
- client-106 handler 全掃（client-106-handler-full-20261231）唯一行為變更條目：1.0.106 客戶端 0x34 handler（0x4917c0，69 指令）移除 1.0.103 版的 FPU proximity gate（fld/fmul/fcomp vs 10000.0）＋效果/通知呼叫鏈；保留 eid 查找自我過濾、旗標 set/check、核心 vtable+0x24 呼叫（參序 [esi+0x00/04/08/0c/18/1c/20]+0 逐位一致）、fallback 直呼與 NULL-write 斷言。
- 對 Go 服務端的影響：packet 欄位消費不變（[esi+0x00..0x20]）、size 36→36 不變——BuildForcedPosition（builders_a.go:577）body 36B＝[eid u32][x u32][y u32][7×f32] 與 106 消費面逐欄吻合，server 送包路徑零改碼。
- 結論：零改碼。106 移除的只是 client 端距離閘與本地效果觸發（表現為遠處強制位置也生效），服務端 builder 無需變動。

### 數據
- CF gate: forced-position-106 count=0 opposing=false（無前例，屬新問題；183 cfgate 2026-12-31）
- 引據：reports/client-106-handler-full-20261231/report.md（fn 61/62 exact、0x34 行為變更條目）；internal/protocol/builders_a.go:577-592；呼叫點 server_core.go:1781、server_gm3.go:766。
- 驗證：欄序逐位對照（文件核對）；無測試新增（零改碼無回歸面）；NOT_RUN：實機 0x34 遠距離場景目視驗收。
- 回滾：無（零改碼）。

## fix3 part 10｜GM 通道閘 405/400＋func14 rest 續鏈（Q-GM3 規格落地）

### 邏輯
- Q-GM3（gm-33-slice3，pk-79e8150e）第三次復核確認：ORIG gmMux func14-19 六條全部強制 POST（405 g_cdc200）＋JSON 壞→400＋gmNoteWrite 審計；Go @74aad00f 經 gmOverlayBody 收斂通道但三項閘缺（Go :129-131 註解自證 residual）。
- 新增 gmGateBody（server_gm.go）：405「只接受 POST」＋400 bad json（json.Valid 閘）＋body 緩衝回填，接線 spawn/spawned-delete/persist/patrol/rest/route 六 handler；console cmd/tw2gm 全走 handlePost（main.go:153-159），嚴格閘不破自家工具。gmSetCharacter 前例 405 語義沿用。
- func14 rest 續鏈補上：restWindowCheck 前置 400（rest=1 需 from/to>0，精確視窗語義仍 inferred）→ spawn 成功後對新 eid 寫 RestWindow/RestFrom/RestTo＋persist＋slog 審計 note（ORIG gmNoteWrite≈slog 慣例）。
- 五個 spawned handler 成功路徑補 slog 審計 note（res.Msg）。
- 測試同步：直接打 handler 的 GET spawn 測試改 POST（server_gm_stubs_test.go 6 處、server_gm_createdat_test.go 2 處）——ORIG 嚴格 POST 為 ground truth，console 代理本身已 POST（proxy_routes_test.go:25）。
- 範圍註記：400 閘為 valid-JSON 層（ORIG 逐欄 struct 型別錯誤仍會落 query 階梯＝inferred residual）；func20-25 通道殘留（Q-GM4）同法待後續批次。

### 數據
- 引據：reports/gm-33-slice3-20261231/report.md（md5 6cc9cebe）＋pk-79e8150e；internal/server/server_gm.go（gmGateBody＋7 handler）。
- 驗證：go build ./... exit 0；go vet ./... exit 0；go test ./... -count=1 全 ok（server 126.9s、protocol 12.3s）。
- NOT_RUN：live GM API 405/400 實打驗收（歸上機批次）；ORIG g_cdc200 405 msg 14 字未逐字解（沿用「只接受 POST」語義）。
- 回滾：revert 本 commit（無 data/遷移）。
