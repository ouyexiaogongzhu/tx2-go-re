# S-T1b — Tier 1 三區閉合：REA 試點＋CCP 0007＋login-reply/select 對照筆記（2026-12-20）

> 任務：G2 覆蓋率審計 T1-5/T1-6/T1-7 三區閉合（decompile 對照＋REA 試點）。
> Gate：`CF gate: tier1-supplement-batch count=0 opposing=false`；管道照 pk-e53ff1b6；S1 canonical=orig155 口徑照 pk-967044de。
> Ponytail：純取證＋筆記，零 Go 改碼。TW2-RE-SWEEP: findings=3/8 via=contextforge kinds=behavior/proto/format；OLD-DIAL-REF: ~/c9/dial2/tx2_wire.py:318 build_charlist_msgs_ex。

## 1. REA 試點（管道第③步首次實測）— 結論：退 zword CLI

目標：定位 ORIG tw2gate.exe（tw2106serverc-v1.1/bin，25,521,664B PE，Go binary）loginReply/baseApp 鏈函數。

| 試次 | 路徑 | 結果 |
|---|---|---|
| 1 | Nomad runner-rea → `rea search tw2gate.exe --kind procedures`（預設 env） | **provider_unavailable**：ghidra 未配置（GHIDRA_INSTALL_DIR 缺＋JDK17 不合）、hopper/ida 缺 |
| 2 | 同上＋`JAVA_HOME=~/opt/jdk-21*`＋`GHIDRA_INSTALL_DIR=~/opt/ghidra_12.1.4_PUBLIC` | **provider_timeout**：`search_procedures` 330s op cap 內完成唔到 25MB PE 首次導入分析（12,155 候選函數） |

**REA 可用性結論**：REA（rea-agents 6.4.0）Ghidra provider 配置好之後確實行到深度分析，但 330s 單操作上限吸收唔到 25MB Go PE 嘅首次 snapshot 建立；runner-rea 一次性 dispatch 無 warm store，`--snapshot` 復用本身都要先過一次 >330s 嘅建立步。同類失敗兩次，照管道規則停手，退 zword CLI——**已成功定位**：

`zword functions --store ~/rea-work/tx2-go-re/.zword b83b202e…`（秒級，12,155 named candidates）：

| tw2gate.exe 符號 | 狀態 |
|---|---|
| server.(*Server).onLoginPacket / .func1 / -fm / onLoginPacketLocked | partial（已定位，未 decompile） |
| server.(*Server).onBaseAppLogin | partial |
| server.(*Server).onRequestCharList / onSelectCharacter | partial |
| protocol.BuildLoginReply / BuildLoginStatus / ParseLoginRequest | partial |
| main.migrateSession / .func1 | partial |

**D3 行動**：tw2gate 鏈函數照 S4 模式用 `zword decompile --store … <binary> <symbol>` 逐件補（store 已有全 exe 索引，免重掃）；REA 唔使再試，除非日後換細 exe 或 REA 放寬 op cap。

## 2. CCP 0007 builders 閉合（T1-5）：ccp.go:42-397 八函數 vs corpus

對照件：`protocol--BuildCellPlayerAttrStream.c@0x7fba20`（220 行）、`protocol--BuildCellPlayerAttrValues.c@0x7eff60`（64 行）、`protocol--AttrStreamBaseLen.c@0x7fc040`（46 行，另證 `config--AttrBaseForLevel.c@0x51eb20`、`config--DerivedOfAttr.c@0x51f980`）。

| # | Go（file:line） | corpus 對照 | 結果 |
|---|---|---|---|
| 1 | CCPModeFromEnv（ccp.go:42） | 無（go-re 模式開關，ORIG 無此概念） | 兩樣都冇——by design；plain32 為 client-verified default（BW-CKS gui claim） |
| 2 | ccpHeader（:93） | BuildCellPlayerHeaderV 族（32B [spaceID][field2][6×f32]） | 有 corpus 對照＋golden #013 實捕；field2=0 已鎖 |
| 3 | ccpRun（:114） | @0x7fba20 run loop：`[u8 cnt][00 00 00][u32 LE ×cnt]`、count 源 arg+0x170/+0x188、3+8 slices @+0x168/+0x180 | **行級 MATCH** ✓ |
| 4 | ccpStrCon（:157）→ config.AttrBaseForLevelSchool（config_impl.go:1210） | config--AttrBaseForLevel.c@0x51eb20：L≤10 ramp `min(3L+3,10)`/`L≤3?6:min(3L−3,10)`；L>10 school map（miss→[10×6]）；`10+((L−10)(b−10)·4/5+x)>>5`；L≥50 cap=b | **行級 MATCH** ✓（Go 注釋與 corpus 偽碼逐式吻合）→ RUN3 輸入路徑升 A |
| 5 | ccpStarterSkills（:173） | corpus 無 starter-skill builder（skilldata/protocol 家族均無） | **兩樣都冇**（只有 2 實捕錨：lv1 s9、lv70 s0）——8 校×等級矩陣維持 OPEN，未錨 combo 落 lv1 s9 fallback |
| 6 | buildCCPOrig155（:183） | 155B compact blob 嘅 ORIG builder 在 corpus 冇對應件（@0x7fba20 係 78-row 表格式，即 zword739 側） | 結構全由實捕（golden #013＋origF frame 020/t10）支撐＝**只有實捕依據**；byte-parity SeedChar 已鎖（S1 canonical） |
| 7 | buildCCPZword739（:375） | @0x7fba20（見下 4 項 delta） | 部分對照；server-side proven、真 client 未驗收 |
| 8 | CCPField2（:397） | 無（probe assert helper） | 兩樣都冇——非 wire 面低風險 |

### @0x7fba20 行級對照：Go BuildCellPlayerAttrStream（builders_b.go:430）四項 delta

1. **error 路徑**：ORIG `BuildCellPlayerAttrValues` 出 err → 即刻 `return 0`（中止）；Go 轉空 blob 繼續＋pad。**delta**。
2. **checkAttrWidths 閘**：ORIG 收尾 `checkAttrWidths(recv)==0 → return attrValues`，否則 0；Go builder 內完全無調用 checkAttrWidths。**delta**。
3. **長度不變式**：ORIG `base + *(arg+0x48) + len(r1)+len(r2)+es+pyEs+sk1−sk2+soul`，其中 sk1/sk2 係兩次獨立 skillMemRows 求和（數值應等、互相抵消），另有 `*(arg+0x48)` 一項 Go 無對應；Go 折成 `base+r1+r2+es+pyEs+skillRun+soul−0x14`。誤差路徑 fmt string `g_d0760b`(0x29=41B, 2×%d) 與 Go 注吻合 ✓。
4. **0x19b variant 觸發**：ORIG 鍵在 global `g_19d6b3b`（兩 branch 都加 skillMem 求和）；Go `BuildCellPlayerAttrStream` 鍵在 `len(skillRows)>0`（而 AttrStreamBaseLen 用 `attrVariantAlt`——內部兩處觸發條件不一致）。**delta**。
5. **返回語義**（已知 G1 divergence，重申）：ORIG 只返回 78-row attrValues blob，packed runs 只入長度不變式、唔入返回體；Go 將 r1/r2/es/pyEs/skill/soul 行嵌入返回體尾。canonical=orig155 口徑下唔阻 S1，但 zword739 模式真 client 驗收前不得當閉。

### RUN3 / load / starter-matrix（G1 開放項）閉合狀態

- **RUN3 打包式**（`lo=330+(str−6)·9/4, hi=45+str/2`）：corpus 冇 compact-blob builder，**閉唔到**，維持 2 實捕錨；輸入 strA/conA 已由 #4 升 A。
- **load 式**（ccp.go:299 `(str+con/2)·40/3`）：**corpus DerivedOfAttr@0x51f980 矛盾**——load 槽 `@−0x58 = (v13+v13*4)<<2 = 20·str`（精確，無 con 項）。Go 式只在 str==con 時同值（兩錨 str==con：6/6→120、10/10→200，純屬巧合重合）。→ **CORRECTION 候選：load = str·20**；照 Ponytail 零改碼，入 D3 行動清單（改 ccp.go:299＋lv≠con 驗證）。
- **starter-matrix**：corpus 冇件，維持 2 錨＋fallback，OPEN。

## 3. login-reply/IE＋select/world entry 對照筆記（T1-6/T1-7）

corpus 對應件（tw2server.exe）：`server--__*Server.onLoginPacket.c@0xa2cd20`(55L)／`onLoginPacketLocked.c@0xa2cea0`(435L)／`onBaseAppLogin.c@0x95fd60`(187L)／`selectCharacter.c@0x9661e0`(1985L)／`onSelectCharacter.c@0x966180`(23L)／`onRequestCharList.c@0x95fa80`(114L)／`protocol--BuildLoginStatus.c@0x800e80`(78L)／`protocol--BuildLoginReply.c@0x7fdc80`(159L)／`protocol--ParseSelectCharacter.c@0x804b80`(130L)。

| Go（file:line） | corpus 對照 | 實捕依據 | 判級 | 備注 |
|---|---|---|---|---|
| mercLoginStatus（login.go:260） | protocol--BuildLoginStatus@0x800e80：`[status u32][flag u8][1B][可選 string]` 經 BuildClientInterface(0x80) | golden #009(flag2)/#014(flag6)＋2026-12-18 VM | **A＋實捕** | corpus 顯示 body 有第 6 byte＋可選 string 尾；Go 6B 無 string＝golden 形。string 尾何時送 未對（低風險，記入 D3） |
| loginReplyFrame（:2218） | protocol--BuildLoginReply@0x7fdc80：`[eid u32][status][len byte clamp 0xff][msg]` | origF fr012/532＋bot-run 2026-11-21 | **A＋實捕** | ORIG len=單 byte clamp 0xff；Go packedInt 7-bit varint——<128B 等價，≥128B msg 會分歧（現無此 case，記入 D3） |
| b8AckFrame/b8NameAckFrame（:438/:451） | 無 9c01 ack builder 件（gate 側） | 2026-12-18 VM capture（ieId/seq/name-tail 逐幀）＋old dial tx2_handle_b8.py | **只有實捕（B）** | 區級 1191 幀鏈綠（pk-95805232） |
| onB8Channel（:467） SplitIEs/tail-seq/G10 skip | onLoginPacket@0xa2cd20／onLoginPacketLocked@0xa2cea0 為同域 dispatch | 同上＋tx2_translate.py B8RR | **A＋實捕** | T1-6 收尾動作：與 @0xa2cea0 逐段 diff 一次即 B→A 全升（本任務只記帳） |
| dispatchIE（:595）IE 0x01-0x25 表 | 對 ORIG baseapp.go:371-970 dispatch（code 內 ORIG 行號引註；corpus 專件未單獨成件） | b8/9c01 鏈實捕 | **只有實捕＋ORIG 行號引註** | G2 §6 已注：in-world IE handlers 屬 Tier2 高頻 |
| routeIE80/81/82＋is*Dak/Guide/Boat/Stone/Corpse/Quest（:733-942） | 無逐件 corpus（ORIG dak.go/guidenpc.go/boat.go/stone.go/corpseloot.go/npcface.go 行號引註） | eid-range 實捕（2026-12-19 shop live） | **只有實捕** | eid<0 fallback 兩處 JL offset 係 go-re 重構（code 已自標） |
| onBaseLoginWrapped（:2261） | server--__*Server.onBaseAppLogin.c@0x95fd60(187L) | 2026-12-18 VM | **A＋實捕** | idempotent re-ensure；diff 收尾同 T1-6 |
| onSelectCharWrapped（:2435） | onSelectCharacter.c@0x966180＋selectCharacter.c@0x9661e0(1985L) | origF fr688-697（e5/e6/9801 ent==chanseq byte-exact）＋zero-char d3z1 | **A＋實捕** | in-world 輕切換 vs cold select 雙路徑均有實捕 |
| **world-entry bundle**（selectCharacter→0006/0008 spaceData/Tod/0007 CCP/0080 flag6/AoI，:2516-2518→server_gameplay） | selectCharacter.c@0x9661e0 對應件在，但 1985L 未逐段 diff | 2026-12-18/20 entry burst；C0000005 先例已閉（scale clamp 1.0→0.0，@0x849BB3） | **corpus 件在未 diff＋實捕部分** | **C0000005 風險區**：真 client 入世界依賴 coherent bundle 順序（dial2-owns-repacking claim #932 同域）；世界入口 worldGet MISS entry burst 對拍未做——**Wave 4 首項** |
| ew2ccpProps（:1965） | 無 | pk-5567ee94（_ccp_props=[1,45]+02 00…） | **只有實捕（B）** | shapeshift dataID45=(0,0) 防粘 <Default> |
| viewportPkt13（:1973） | corpus 無 13B viewport builder 件（僅 selfcheck--staticWorstViewport…非 wire） | spaceViewport 13B 實捕（規格 ⑯ 覆蓋 kind） | **只有實捕（B）** | [spaceID u32][3×f32] 形已由 live 鏈隱性驗 |
| posPayload（:2174） | 無（BuildDetailedPosition/UpdateEntity 族部分對照） | pose move 實捕 | **只有實捕（B）** | [3×f64][yawB pitchB 00 00] |
| npcWorldEntry（server_dialog.go:47） | 無（go-re aoi 簿記） | 無（非 wire 面內部 lookup） | **兩樣都冇** | 淨 wire 風險低：只揀 entity id，唔產生幀 |
| monsterWorldEntry（server_monsterai.go:596） | 無 | 無 | **兩樣都冇** | 同上——內部索引；G12 SpaceOf fallback space 1 已在 |
| ZoneForLoginPort（server_zone.go:292） | 無（gate/zone 配置路由） | 登入 port 路由由 live 部署隱性驗 | **兩樣都冇** | 屬 login 第一跳配置面；D3 tw2gate 補編時一併對 migrateSession 區 |

**世界入口 C0000005 風險區逐項**：①0007 CCP physique scale（已閉：clampCreateScale 1.0→0.0，C0000005 @0x849BB3 根因）；②spaceData/Tod 22B（sendWorldTimeForSpace 引 0x965880/0x800bc0，有 corpus 族 BuildSpaceDataTod）；③entry burst 順序（0006→0082→0081→0080→0005→0006→0008→0007→0080→AoI，T10 origF fr010-021 實捕）；④worldGet MISS entry burst（未實捕——唯一剩餘風險項，Wave 4）。

## 4. D3 / Wave 4 行動清單

1. **D3-tw2gate**：zword `decompile` 逐件補 tw2gate.exe 鏈（onLoginPacketLocked/onBaseAppLogin/onRequestCharList/BuildLoginReply/BuildLoginStatus/ParseLoginRequest/migrateSession，S4 模式＋SUPPLEMENT-INDEX）；REA 唔再試（§1）。
2. **D3-load CORRECTION**：ccp.go:299 `load=(str+con/2)*40/3` → corpus 實式 `load=str*20`（DerivedOfAttr@0x51f980 @−0x58）；改後用 lv str≠con ORIG 實捕驗證。
3. **D3-login diff**：onLoginPacketLocked@0xa2cea0(435L)/onBaseAppLogin@0x95fd60(187L)/BuildLoginStatus@0x800e80 string 尾/loginReply len-byte clamp——四個小 diff 一次閉，T1-6 全區 B→A。
4. **Wave 4-world entry**：ORIG 實捕 worldGet MISS entry burst 對拍 selectCharacter.c@0x9661e0 逐段 diff（唯一剩餘 C0000005 風險項）＋lv40 s7 實捕（G1 §5 項 5）。
5. **OPEN 保持**：RUN3 打包式、starter 8 校矩陣（corpus 無件，爆先補）。

## 5. 證據索引

- corpus：`extract/decompiled/protocol--{BuildCellPlayerAttrStream,BuildCellPlayerAttrValues,AttrStreamBaseLen,BuildLoginStatus,BuildLoginReply,ParseSelectCharacter}.c`、`config--{AttrBaseForLevel,DerivedOfAttr}.c`、`server--__*Server.{onLoginPacket,onLoginPacketLocked,onBaseAppLogin,selectCharacter,onSelectCharacter,onRequestCharList}.c`
- 實捕：`capture/orig-live-20261218/`、`capture/t10/t10_origF.txt`、`capture/orig-zerochar-d3z1-20261220.log`、golden #009/#012/#013/#014（frames.hex）
- 知識：pk-e53ff1b6（管道）、pk-967044de（S1 canonical=orig155）、pk-0a51c41a（G13）、pk-5567ee94（_ccp_props）、pk-0f5d8b3f（M0）、pk-b0629fbb（REPLY_KEY_ERROR）、#932 dial2-owns-bw-packet-repacking-20261122
- REA 派工收據：runner-rea/dispatch-1797761705（unavail）、dispatch-1797761876（timeout 330s）；zword 定位 store `~/rea-work/tx2-go-re/.zword` binary `b83b202e…`
