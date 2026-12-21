# SHARED-TYPES 裁決表 — 15 組 COLLISION（fix/shared-types 2026-12-21）

依據：pk-0151854f（W2 REVIEW COLLISION 實錄）；ORIG＝extract/decompiled/ 頂層 pseudocode（pk-3eea4693）。
產出：re/shared/internal/cluster/cluster-types.go＋re/shared/internal/config/config-shared.go（branch 內新共享檔，獨立 module 編譯，唔掂 master/src）。

| 組 | 衝突 | 權威裁決（簽名） | ORIG @anchor | 裁決依據 |
|---|---|---|---|---|
| A | envWarn (mu,key,def) 唯一定義 vs ~10× envWarn(msg,…) 呼叫位 | `envWarn(msg string, args ...any)`；envWarn 唯一小寫定義＝共享檔 | config--envWarn.c @0x51cb20（5-reg＝msg 2+args slice 3）；envWarn.func1 @0x51cd20＝defer Unlock 閉包 | 變參形有全部呼叫位（convTstring boxing）佐證；(mu,key,def) 稿自創主體與 pseudocode 事實矛盾 |
| B | dakInWindow 4-arg(table,id,slot,now) vs 3-arg 呼叫×2 | `DakInWindow(id uint64, slot int, ref, now time.Time) bool`（大寫，4 參 8-reg） | config--DakInWindow.c @0x523860 | 8-reg：p1=fast64 mapaccess key＋==6 特例、p2=slot（<=6＋<<4 索引）、p3/p4=Time（elapsed=now.Sub(p3) 秒）；review md「(table,id,slot,now)」修訂：表係 global g_c586a0 非參數 |
| C | DakRoundAnchorDaysAgo 2-arg vs 5-arg | `DakRoundAnchorDaysAgo(idx uint64, now time.Time, daysAgo int) time.Time`（3 參 5-reg） | config--DakRoundAnchorDaysAgo.c @0x5236a0；呼叫位 DakRunAt @0x523d80 | 5-reg＝idx 1+Time 3+days 1；DakRunAt 呼叫 (v14, t 三 reg, v16) 5 實參；review md「2-arg (t,daysAgo) 為準」為誤判，修訂 |
| D | writeTeamPeer 5-arg vs 2-arg | `writeTeamPeer(b *[]byte, p *TeamPeer)`；`TeamPeer{Payload []byte; Stamp uint64; Counters [10]uint32; IDs [3]uint64}`；`writeTeamSnapshot(b *[]byte, teamID uint32, name, leaderAddr []byte, leaderID uint32, peers []TeamPeer)` | cluster--writeTeamPeer.c @0x4daa00；writeTeamSnapshot @0x4dbc80 | snapshot 偽代碼 loop 以 (bufptr,peer) 呼叫 writeTeamPeer；append 序 u16be len(0xffff clamp)+payload+u64be+10×u32+3×u64 逐項 |
| D2 | DakBidSettled 5-arg vs 2-arg 呼叫（未定讞） | 定讞：`DakBidSettled(idx int, base, now time.Time) bool`（3 參 7-reg）；`DakLastSettledAnchorOf(idx uint64, now time.Time) time.Time`（2 參 4-reg） | config--DakBidSettled.c @0x523b40；DakLastSettledAnchorOf @0x5242c0 | 7-reg＝idx 1（>6→false）+Time 3+Time 3；mapaccess key 常數 1；settledAt=entry 第 2 欄 <=now.Sub(base) 秒；LastSettled: anchor:=RoundAnchorOf(idx,now)，未 settled→AddDate(0,0,-1) |
| E/F | TestEnvInt×3、envInt 重定義×2 | `EnvInt(key string, def int) int` 唯一；TestEnvInt 只留 EnvInt 稿一份 _test；未導出 envInt 稿全廢 | config--EnvInt.c @0x51c5c0 | Getenv→TrimSpace→空→def；Atoi err→def；ORIG 本體無 v<0 檢查 |
| G | EnvInt 2-arg vs glob..func27 3-arg | EnvInt 2-arg 權威；glob..func27 呼叫形 `EnvInt(key, 30000)` | config--EnvInt.c @0x51c5c0；glob..func27 @0x524900 | func27 ORIG 呼叫 EnvInt(&g_cf8131,0x1e,0x7530)：0x1e＝key 長度 30（誤讀為第二 default）、0x7530＝唯一 default |
| H/I | DerivedStatsForAttr uint32 vs Attr；DerivedOfAttr arity×2 | `type Attr = uint32`（alias 統一參數型，零破壞）；DerivedOfAttr 唯一定義權＝1-arg 有回傳稿；3-arg (AttrCounts,legacy,out) 稿作廢；共享檔唔定義 DerivedOfAttr 本體 | config--DerivedStatsForAttr.c @0x51fdc0（呼叫 DerivedOfAttr(v8) 1-arg 有回傳）；DerivedOfAttr @0x51f980 | 偽代碼 attr 底型寬度不可讀→alias 折衷；回傳型未還原，唔發明 |
| J | AttrBaseFinal 2-arg vs 3-arg | `AttrBaseFinal(lv int, id uint64) [6]uint16`（2-reg 權威）；`AttrBaseForLevel(lv int, id uint64) ([6]uint16, [6]int)` 一併收編共享檔（原本缺件） | config--AttrBaseFinal.c @0x51f060；AttrBaseForLevel @0x51eb20 | (rax,rbx) 2-reg；先 AttrBaseForLevel 再 +add、clamp [0,0x64]；AttributeBufFinal 稿 2-arg 呼叫形已驗一致；adds 來源 partial 標注 |
| K | envSet 同名重定義（applyAoiRadius 內） | `envSet(name string) bool` 唯一定義＝共享檔；applyAoiRadius 內副本刪 | config--envSet.c @0x528860 | 2-reg 1 string→Getenv→TrimSpace→(v, len!=0) 返 bool；master src envSet(key,val) setter 同名異形，merge 期改名 |
| L | EnvOr vs envOr 大細寫 | `envOr(key, def string) string` 唯一小寫定義＝共享檔；ParseByteList 不收（master src config_impl.go:531 已有） | config--envOr.c @0x524880；glob..func32 @0x525440（呼叫 envOr＋ParseByteList） | func32 ORIG 呼叫 tx2_internal_config_envOr（小寫） |
| M | EnvWarn exported vs envWarn | envWarn 小寫唯一定義（併入 A 組）；exported EnvWarn 稿作廢 | 同 A（@0x51cb20） | ORIG 符號名 tx2/internal/config.envWarn 小寫 |
| N | DakDayStart vs dakDayStart 大細寫 | `DakDayStart(t time.Time) time.Time` 大寫唯一定義 | config--DakDayStart.c @0x523440 | ORIG 符號名大寫；3-reg in＝1 Time；「回傳三值」實為 Time 3 word（review 誤讀已修） |
| O | AttrPointCost 三公式稿矛盾 | 三符號並存、公式統一：`AttrPointCost(n int) int`、`AttrPointCostFor(base, count int) int`、`AttrAddCost(counts [6]uint16, adds [6]int) int`；核心公式 (hi4/5(m)+m)>>6−s+(m+hi16/25(m))>>3−s+1 | AttrPointCost @0x51ed00、AttrPointCostFor @0x51ed80、AttrAddCost @0x51ee20（三者 status=complete） | 兩稿（m/10+m/100+1、hi5%8 發明）公式作廢；實測 n=9→3、n=10→3 與 review 驗算一致 |
| P | AoiRadiusSummary vs AoiMaxPlayersSummary 呼叫形互不一致 | `AoiMaxPlayersSummary() string`、`AoiRadiusSummary() string`、`AoiRadiusXMLPath() string` 均 0-arg（讀 package globals）；共享檔唔定義（兩稿 REJECT，merge 期重寫）；Sprintf 參數序 ORIG＝(summary, radiusXML, zone) | AoiMaxPlayersSummary @0x51b780；AoiRadiusSummary @0x51a920 | 兩 def 0 參（讀 g_1974410/g_1981860 等 global）；AoiRadiusXMLPath no-arg 呼叫形兩處一致 |

## 修訂記錄（對 review md 建議嘅三處更正）
1. B 組：ORIG DakInWindow 表係 global g_c586a0，非 (table,…) 參數；權威 4 參＝(id, slot, ref, now)。
2. C 組：review md「2-arg (t,daysAgo) 為準」有誤——5-reg（idx+Time+daysAgo）＋DakRunAt 呼叫位佐證，權威 3 參。
3. N 組：DakDayStart「回傳三值」實為 time.Time 3 word，唔係三個 int。

## 未定讞標注（共享檔內已帶註）
- DakRoundAnchorOf @0x523520：elapsed 被減數來源 partial（Sub 未現於頂層），共享檔取 entry.from<=unixSec(now) 讀法，merge 期 re-decompile 確認。
- DakRunAt @0x523d80：DakInWindow(3, s, anchor, now) 內 s/slot 角色對映（inferred-call operand 序不可靠）。
- AttrBaseFinal adds 項來源（AttrBaseForLevel 回傳區 +0x48，6×int64）partial——共享檔 adds 恆零＋帳本 upgrade 鉤。
- dakWindowTable/dakRunIDs/attrBaseTable 內容：ORIG init 鏈未還原，空表啟動（缺件，merge 前補）。
