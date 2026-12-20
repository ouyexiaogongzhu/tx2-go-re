# S4 補編索引（SUPPLEMENT-INDEX，2026-12-20）

Track S4（go-parity-plan v5.0:103）｜零 Go 代碼，純 zword 分析。
Gate: `CF gate: s4-supplement count=0 opposing=false`
二進制：`bin/tw2gate`（live cluster 32200/32201，build 2026-12-20 15:18）、
`bin/tw2server`（master build 2026-12-19）、`tw2.exe` md5 c81f260b（pk-c60098ad 同一 binary）。
每檔 JSON 內附 `_s4_provenance`（binary_path／symbol_or_address／function_address／binary_id）。

## A. S2 嫌疑補體（需求單 A1-A6）

| fn | file (extract/decompiled/supplement/) | offset | 結論一行 |
|---|---|---|---|
| playerGrid.dispatch | server--playerGrid.dispatch.c | 0x9401c0 (tw2gate) | 編譯體證實兩個 BuildCreateEntity 發送點（:239/:269）：第一發送只被 `tgt.Sess!=nil` 條件包住（L_940671），`sess+0x139`（PreEntryDone）守門字節只在 :276-278 的單向 fallthrough 出現——鏡像分支（第二發送 `if obs.Sess!=nil` 直送）無守門，D1 洞的機器級證據。 |
| Server.aoiEnter | server--aoiEnter.c | 0x9597c0 (tw2gate) | AoI 進入同步調用 `playerGrid.dispatch`（1 處）——first-entry burst 洩漏幀的灌入入口，本身無寬度/時序守門。 |
| protocol.BuildCreateEntity | protocol--BuildCreateEntity.c | 0x7e68e0 (tw2gate) | b801 0x06 包裝器本體：`eid u32 + type u16 + pos 12B + body`（len=len+0x15 緩衝，growslice 到 4/6B 頭），幀形與洩漏幀 hex 一致；本體無錯，錯在調用時序（S2 判斷成立）。 |
| taggedBodyOf | server--taggedBodyOf.c | 0x94bc60 (tw2gate) | 由 aoiEntry 生成 tagged avatar body（struct 返回 0x58=88B 上界緩衝，實發 58B 段），type=4 無 base entity 支撐時由 dispatch 直調——洩漏幀 58B payload 的生產者。 |
| BuildTaggedAvatarProps | protocol--BuildTaggedAvatarProps.c | 0x583900 (tw2server 2026-12-19) | tagged 屬性 N 條打包器；live tw2gate 已無此名（renamed/inlined），舊 build 語料與本檔互為參照。 |
| Server.autoEnterAfterCreate | server--autoEnterAfterCreate.c | 0x948f20 (tw2gate) | create 後自動進世界路徑（926 行），僅見 `0x6000600`（0006/0007 組包）——未見 0082/0081 補發，D2（create-resp 窗缺 0082 charDetail＋0081 count）成立。 |
| sendCharDetailRows | server--sendCharDetailRows.c | 0x945ec0 (tw2gate) | 逐行造 `0x8200`（0082）＋len u16 幀 rawSend；函數存在且正確，問題只在 autoEnter/select 路徑未調用（D2 修法：在 create-resp 窗補調用）。 |
| tw2.exe handler 0x06 (b801 createEntity) | tw2exe--handler_0x06_createEntity_0x48e680.c | 0x48e680 (tw2.exe) | 客戶端 0x06 handler（分派表 0x9EC790 idx6，fn=0x48e680）：讀 eid u32 存 `[this+0xdc]`（=0x09 幀比對 self eid 的同一欄）、type u16，之後落入 sub_48d920（0x07 createCellPlayer 同路）→ 0x493630 → 0x499B40。 |
| tw2.exe onCellPlayerCreate | tw2exe--onCellPlayerCreate_0x493630.c | 0x493630 (tw2.exe) | EntityManager::slot_1；壓 0xffff（typeID 0xffff，pk-f5d3a932 的第二次 createCellPlayer 實測值）入棧後走 vtable+0x14 → createEntity_common——type 斷言鏈的中段。 |
| tw2.exe createEntity_common | tw2exe--createEntity_common_0x499B40.c | 0x499B40 (tw2.exe) | EntityManager::slot_5：既有實體 typeID 比對 `*(u16*)(ent+0x30 鏈+2) != 訊息 type → *(u8*)0=0` 斷言（即 0x499C66；另 0xa8<=0、+0x80!=0 兩處同族斷言）——b801 0x06 在 base entity 未建好（0006 未先行、type 與註冊不符）時必踩雷，直接支援 D1（first-entry 只走 9c01 storm）。 |
| tw2.exe 0x49B86A 崩點 | tw2exe--crashsite_0x49B86A.c | 0x49B86A (tw2.exe) | 崩點形態：條件旗標＋間接跳 `jmp [eax*4+0x49ba30]`（switch 跳表），位於 0x49xxxx entity-create 區內——與 0x499C66 同族 createEntity 解析雷區，非家族 C（無串流位移）。 |

**客戶端對 b801 0x06 的期待順序（A6 總結，供 D1 驗收）**：
0006 createBasePlayer（eid=1/2，type=4 先註冊）→ 之後的 b801 0x06 createEntity 才可接受，
且 type u16 必須與 map2 既有實體一致，否則 0x499C66／0x49B86A 同族斷言；
first-entry burst 內、0006 之前的 b801 0x06（洩漏幀 eid=0x333 type=4 tagged 58B）
在客戶端無 base entity 支撐 → C0000005。ORIG 同時刻只走 9c01 0x33 storm（pk-cca99fa1）。

## B. R.2 attrstream 缺源 12 行補體（需求單 B1-B12）

| fn | file | offset | 結論一行 |
|---|---|---|---|
| protocol.attrWidthFor | protocol--attrWidthFor.c | 0x7e1c20 (tw2gate) | 編譯體寬度表＝名前綴比對（hp/mp/sp→4、exp/level/gems→4、hit/str/vit/def/eng/agi/…→2、其餘→1）。對 12 個缺源名（effect/aspect/cityOwnerDBID/clan/teamDBID/attrib/pk_flag/monster_souls/swim/sitz/signal/formulas）**全部無命中 → 回落 width=1**——port 現狀把 12 行全按 1B 打包，R.2 缺口被機器級證實。 |
| protocol.buildAttrItems | protocol--buildAttrItems.c | 0x7e24a0 (tw2gate) | makeslice 0x4e（78）行、逐行調 attrWidthFor（舊語料地址 0x7cf780 同形）——78 行表的唯一寬度來源就是 attrWidthFor，缺源 12 行在 binary 內無其他寬度供給。 |
| protocol.pyEffectStatesList | protocol--pyEffectStatesList.c | 0x7f0440 (tw2gate) | B17 effect（EFFECT_INFO）的內容生產者（74 行），list 形 ⇒ wire 寬度 variable，非 1B。 |
| server.pushAspectForce | server--pushAspectForce.c | 0x95ff20 (tw2gate) | B22 aspect（APPEARANCE_INFO）推送路徑，struct 內容 ⇒ variable 寬度，非 1B。 |
| server.pushSitz | server--pushSitz.c | 0x960b80 (tw2gate) | B74 sitz 推送路徑（31 行），單值寫入 ⇒ 與 width=1 可容，但仍需 ORIG 對拍定寬。 |
| server.syncSignal | server--syncSignal.c | 0x961600 (tw2gate) | B76 signal（DWORD）同步路徑，DWORD 語義 ⇒ 應為 4B，非 1B（port 現狀錯）。 |
| protocol.BuildMonsterSoulsValue | protocol--BuildMonsterSoulsValue.c | 0x5850e0 (tw2server) | B44 monster_souls（MONSTER_SOUL_INFO）值打包器（104 行），struct ⇒ variable 寬度，非 1B。 |

**B 段結案狀態**：12 行中 5 行（17/22/44/76/74）取得 binary 語料證明非 1B 寬度；
7 行（29 cityOwnerDBID／32 clan／36 attrib／42 pk_flag／73 swim／78 formulas＋signal 的最終寬度）
在 port binary 內無專屬 builder（AttrStreamBaseLen／BuildMonsterSoulsProperty／
BuildAvatarTeamDBID／pushAttribState 在 tw2gate 2026-12-20 與 tw2server 2026-12-19 均
not_found——已 renamed/inlined），結案需 S1 ORIG 實捕逐字節對拍（v5.0 Track S1 已列）。
無 ORIG 實捕前不得把 attrWidthFor 的 width=1 當 canonical（attrstream_table.json
mapping_hypothesis 同此警示）。

## 產物清單（18 檔）

server--playerGrid.dispatch.c｜server--aoiEnter.c｜protocol--BuildCreateEntity.c｜
server--taggedBodyOf.c｜protocol--BuildTaggedAvatarProps.c｜server--autoEnterAfterCreate.c｜
server--sendCharDetailRows.c｜tw2exe--handler_0x06_createEntity_0x48e680.c｜
tw2exe--onCellPlayerCreate_0x493630.c｜tw2exe--createEntity_common_0x499B40.c｜
tw2exe--crashsite_0x49B86A.c｜protocol--attrWidthFor.c｜protocol--buildAttrItems.c｜
protocol--pyEffectStatesList.c｜server--pushAspectForce.c｜server--pushSitz.c｜
server--syncSignal.c｜protocol--BuildMonsterSoulsValue.c

需求單：REQUEST-2026-12-20.md（18 項＝A1-A6＋B1-B12）
TW2-RE-SWEEP: findings=8/8 via=contextforge kinds=behavior/proto/address/layout/format/struct/key/deadend
OLD-DIAL-REF: 參照 pk-2b80d2e9／pk-c60098ad／pk-f5d3a932 位元形（0x9EC790 分派表、0x06/0x07 handler、0x499B40 斷言鏈），只取位元形與欄位序，無控制流搬移。
CF: record pk-c0a8ff00-c94d-4207-b729-fc044d9d330b (idempotency_key=s4-supplement-20261220) S4 熱路徑 zword 補編

## C. Wave3 refresh（2026-12-20，aoi-channel-spec 任務）

S4 A/B 段 offsets 是在 tw2gate 15:18 build（binary_id 704706ff）上取的；該 build 已被
D1/D2 fix 後的 15:39 rebuild（sha256 1fa924ea，現行 live cluster）取代——**server 包函數
全部位移 −0x40，protocol 包地址不變**。現行 build 重 pin＋Ghidra headless
（MkFuncDecompile.java，-noanalysis 導入）重編：

| fn | S4 offset | 現行 offset (tw2gate 1fa924ea / tw2server 46f79f94) | 語義複核 |
|---|---|---|---|
| attrWidthFor | 0x7e1c20 | 0x7e1c20（不變；tw2server 0x572660） | 12 缺源名仍全無命中 ⇒ port 回落 1B（非 canonical） |
| buildAttrItems | 0x7e24a0 | 0x7e24a0（不變） | makeslice 0x4e + 逐行 attrWidthFor，同形 |
| pyEffectStatesList | 0x7f0440 | 0x7f0440（不變） | list 生產者（B17 effect ⇒ variable） |
| pushAspectForce | 0x95ff20 | **0x95fee0（−0x40）** | buildAvatarPropUpdate0E0＋attrBlockOf（B22 aspect ⇒ variable） |
| pushSitz | 0x960b80 | **0x960b40（−0x40）** | bare BuildUpdateEntity 0x12 無 payload（B74 sitz ⇒ 1B provisional） |
| syncSignal | 0x961600 | **0x9615c0（−0x40）** | log-only，無寬度寫點（B76 signal 4B 憑 DWORD identity） |
| BuildMonsterSoulsValue | 0x5850e0 (tw2server) | 0x5850e0（不變） | buffer=n*0x10+4 ⇒ 4B count＋16B/item（B44 ⇒ variable） |

pseudo-C 導出：`aoi-refresh/tw2gate-refresh-20261220-decompiles.txt`、
`aoi-refresh/tw2server-refresh-20261220-decompiles.txt`。
attrstream_table.json 已據此補 6 行（17/22/32/44/74/76，complete 66→72），
其中 5 行（17/22/44/74/76）provenance=tx2-decompile＋現行 binary offset；
29/34/36/42/73 仍缺（port 無 builder，符號表掃描陰性）——結案仍需 S1 ORIG 實捕。

## C. T1a Tier1 盲區定點補編（2026-12-20，S-T1a 批次）

Track：G2 覆蓋率審計 Tier1 清單｜管道 pk-e53ff1b6｜zword 0.2.2（Ghidra 底層）｜零 Go 改碼。
二進制：ORIG `tw2gate.exe`（binary_id dc674ec4…，10,627,072B，store tx2-go-re-wa）、
ORIG `tw2server.exe`（binary_id be8c7450…，28,800,000B）。每檔 JSON 附 `_s4_provenance`。

| fn | file (extract/decompiled/supplement/) | offset | 結論一行 |
|---|---|---|---|
| main.main.func4 | tw2gate--main.func4.c | 0x77e7a0 (tw2gate) | main 的 2s ticker closure（time.NewTicker 0x77359400=2s＋selectgo 2 case）：逐 tick WBufStats→cluster Node.ReportStats（僅 logger target 非 nil）、每 15 tick（≈30s）Info 摘要、outbound>0 另報——**無任何 relay/協議邏輯**。G2「func4/5/6＝relay login→charlist opaque」判斷不成立（證偽），D3/G1 卡點要在 ORIG gate 的 tx2/internal/* handler 另找（下一輪「必須補」）。 |
| main.main.func5 | tw2gate--main.func5.c | 0x77f0e0 (tw2gate) | defer closure：tx2/internal/logg Logger.Close——shutdown 清理，無協議面。 |
| main.main.func6 | tw2gate--main.func6.c | 0x77f080 (tw2gate) | defer closure：tx2/internal/store Store.Close——shutdown 清理，無協議面。 |
| server.AspectFromEquipWith | server--AspectFromEquipWith.c | 0x946620 (tw2server；G2 引址 0x946a92＝函數內 morestack resume pc，非起址) | 15B aspect 由 Equipment 導出（PROBLEMS #308 ORIG 對照閉合）：makeslice(0xf) 全零底→equip 複製＋sort.SliceStable(func1 排序)→逐項 itemdata.Get 按 type 欄（field_18/20：1=武器→displayWeaponID(itm, sex, face)；2/4=防飾分槽）→填 part/stars——port「抄全零 stored appearance」的 ORIG 真形是有 equip 就導出。 |
| (*Server).onCreateCharacter | server--__*Server.onCreateCharacter.c | 0x963fc0 (tw2server) | 覆寫舊 partial 檔（381 行 full decompile）。create 鏈機器級形：nil/invalid request 經 func1 closure 早退→namefilter.Check→FindCharacterByNameGlobal＋memequal 同名 dup 檢→makeslice(0xf) 全零 15B look→looks.PhysiqueFromCreate 9B physique→AddCharacter→loginStatus/rawSend——buildCharCreateBlob 的 ORIG 對應體就是 15B 零 look＋PhysiqueFromCreate 9B，零角色區（server_login.go:2344 一帶）對照閉合。 |
| looks.PhysiqueFromCreate | server--looks.PhysiqueFromCreate.c | 0x7eb3a0 (tw2server) | clampCreateScale 對應體：9B=[9(ROOKIE 寫死)][sex][face][scale f32][hair][hairColor]；scale 以 f64 判：NaN→default g_100f128；域外→default；域內僅 [-0.5000000000000001, -0.5]。實測 byte（read-native-bytes）：g_100f128=1.0、g_100f8d8=-0.5、g_100fba0=-0.50000000000000011 → **凡非 -0.5 一律 default 1.0**。與 Go 端 server_login.go 註解「1.0→default 0.0」的實捕記載衝突——binary 證據在此，unverified，Wave 4 逐字節對拍定讞。 |
| namefilter.Check | server--namefilter.Check.c | 0x8206e0 (tw2server) | isBlankWireName 對照面：sync.Once lazy-init 過濾表→strings.TrimSpace→rune 數 <2 即拒（錯誤串含 2..0x14=20 上界數字）——ORIG 名字有效性閘，空白/全零名在 <2 rune 檢即擋；ORIG live 對空名「只回 9c01 靜默」由實捕（orig-zerochar-d3z1）為準。 |

**T1a 結案狀態**：7 函數補齊（3＋1＋3）。func4/5/6 證偽「relay 邏輯在 main closures」；
ORIG gate relay login→charlist 真 handler 仍未定位（表 A「必須補」：tx2/internal/relay|cluster handler 簇）。
AspectFromEquipWith＋create-role 簇（onCreateCharacter／PhysiqueFromCreate／namefilter.Check）對照閉合，
均 unverified（無新實捕），等 Wave 4 對拍。


## G. G1 ORIG login/charlist 區定點補編（2026-12-20）

Gate: `CF gate: orig-login-charlist-ghidra count=23 opposing=true`（override：純取證、零代碼改動；
opposing 屬 dial2 合成軌）。二進制：ORIG `~/code/tx2djserver/tw2106serverc-v1.1/bin/tw2server.exe`
sha256 `be8c745082d1…`（每檔 JSON 自帶 binary_id/address/provenance）。方法是 zword sweep-page
定位地址＋`zword decompile <addr>`（validAccount／packetHasAccountLogin／fallbackAccountFor／
charListSettled／isPrintableAccount／Db.GetAccount／BuildAccountDisconnect／CreateCharacterIE／
SelectCharacterIE／sendCharacterList.func1 無獨立候選＝已 inline 進呼叫者，見下）。

| fn | file (supplement/) | addr | 結論一行 |
|---|---|---|---|
| Server.onCreateCharacter | server--__*Server.onCreateCharacter.c | 0x963fc0 | 0xC2 create 入口：FindCharacterByNameGlobal 全域重名檢查；成功走 func2，任何失敗（nil request／重名）走 func1 |
| onCreateCharacter.func1 | server--__*Server.onCreateCharacter.func1.c | 0x965200 | create 失敗回法：EncodeGBK(18字訊息)→BuildLoginStatus(1, code, msg)→rawSend（a4ff loginStatus fail，非 loginFail 幀） |
| onCreateCharacter.func2 | server--__*Server.onCreateCharacter.func2.c | 0x964b40 | create 成功回包順序：0082 BuildCharacterDetail(新角)→rawSend、0081 BuildCharacterCount→rawSend、a4ff BuildLoginStatus(1,2,"")→rawSend，全部即時同幀序發送 |
| Server.onSelectCharacter | server--__*Server.onSelectCharacter.c | 0x966180 | 0xC3 select 入口＝薄殼，直接 selectCharacter(slot=-1)（按名找角） |
| Server.selectCharacter | server--__*Server.selectCharacter.c | 0x9661e0 | 1985 行主體：FindCharacter 按名；未知／空名→rawSendQuiet 靜默錯誤幀（13B GBK 訊息），不進世界、無 loginFail 風暴 |
| Server.gatePwdAfter | server--__*Server.gatePwdAfter.c | 0x9639c0 | 密碼/act-code 閘未過時 charlist 延後：afterFunc(func1) 掛帳號欄位 |
| gatePwdAfter.func1 | server--__*Server.gatePwdAfter.func1.c | 0x963ae0 | 閘解除後補發 sendCharacterListNow |
| Server.actCodeGate | server--__*Server.actCodeGate.c | 0x93e6e0 | act-code 閘判定（120 行），不擋零角色帳號本身 |
| Server.sendAccountDisconnectLocked | server--__*Server.sendAccountDisconnectLocked.c | 0xa2xxxx | BuildAccountDisconnect 已 inline 於此（protocol--BuildAccountDisconnect.c 無獨立候選） |

inline 註記（無獨立函數，邏輯在呼叫者內、已在語料）：
`charListSettled`＝sendCharacterListNow 開頭 `sess+0x101=1`；`validAccount`／`isPrintableAccount`／
`normalizeAccountName`＝onAccountLogin 的 printable 檢查迴圈（0x20..0x7e、括號引號禁字）＋
store.ResolveAccountKey；`packetHasAccountLogin`＝onLoginPacketLocked 內；`fallbackAccountFor`＝
onAccountLogin；`sendCharacterList.func1`／`onLoginPacket` 本體＝薄殼被 inline。

詳版對照筆記：docs/superpowers/reports/2026-12-20-login-charlist-orig-truth.md
