// Package config — 共享 helper＋型別＋命名統一表（fix/shared-types 2026-12-21）。
//
// 來源：W2 REVIEW COLLISION A/B/C/D2/E/F/G/H/I/J/K/L/M/N/O 組裁決
// （pk-0151854f；ORIG 頂層 pseudocode 為準，逐符號 @anchor 見下）。
// branch 內新共享檔，唔掂 master/src；合併時搬入 src/internal/config/
// （master 版 envWarn(key,msg)/envSet(key,val) 同名異形，按命名表收編）。
//
// 命名統一表（config）：
//
//	envWarn(msg string, args ...any)             唯一小寫定義＝本檔（A/M 組；EnvWarn exported 稿作廢）
//	envSet(name string) bool                     唯一定義＝本檔（K 組；applyAoiRadius 內副本刪）
//	envOr(key, def string) string                唯一小寫定義＝本檔（L 組；config.EnvOr 稿作廢）
//	EnvInt(key string, def int) int              唯一定義＝本檔（E/F/G 組；3-arg 稿＝key len 誤讀）
//	TestEnvInt                                   只留 EnvInt 稿一份 _test（E/F 組）
//	DakInWindow(id, slot, ref, now) bool         4 參 8-reg 權威（B 組；3-arg 呼叫稿改）
//	DakRoundAnchorOf(idx uint64, now) time.Time  2 參 4-reg 權威
//	DakRoundAnchorDaysAgo(idx, now, daysAgo)     3 參 5-reg 權威（C 組；「2-arg 為準」裁決修訂）
//	DakBidSettled(idx int, base, now) bool       3 參 7-reg 權威（D2 組定讞）
//	DakLastSettledAnchorOf(idx uint64, now)      2 參 4-reg 權威（D2 組）
//	DakDayStart(t time.Time) time.Time           大寫唯一定義（N 組）
//	DakRunAt(now time.Time) int64                1 參 3-reg 權威
//	AttrPointCost(n) / AttrPointCostFor(base,cnt) / AttrAddCost(counts,adds)
//	                                             三符號並存，公式統一本檔（O 組；偽代碼 status=complete）
//	AttrBaseForLevel(lv, id) / AttrBaseFinal(lv, id)  2-arg 權威（J 組；3-arg 稿作廢）
//	Attr                                         type Attr = uint32 alias（H/I 統一參數型，零破壞）
//	DerivedOfAttr / DerivedStatsForAttr          本檔唔定義；唯一定義權＝1-arg 有回傳稿（H/I 組）
//	AoiMaxPlayersSummary()/AoiRadiusSummary()/AoiRadiusXMLPath()
//	                                             0-arg 權威（P 組），本檔唔定義（REJECT 稿 merge 期重寫）
//	ParseByteList                                本檔唔定義；master src config_impl.go:531 已有（L 組）
//	EnvIntMin(key string, def, min int)          唯一定義權＝EnvIntMin 稿（無 COLLISION，不收）
//
// 仍缺件（merge 前要補，review 系統性發現段）：EnvString、DakRecord/dakBidSlot、
// clampLevel、attrBaseTable／dakWindowTable／dakRunIDs 內容（ORIG init 鏈未還原）。
package config

import (
	"fmt"
	"math/bits"
	"os"
	"strconv"
	"strings"
	"sync"
	"time"
)

// ---------- env cluster ----------

// envWarn — ORIG @0x51cb20：5-reg（msg 2 + args slice 3）＝format+args 變參（A 組權威）。
// envWarn.func1 @0x51cd20 ＝ defer Unlock 閉包（mutex 在 ORIG 本體內）；
// (mu,key,def) 稿無偽代碼依據，作廢（pk-3eea4693：頂層 pseudocode 為準）。
// 本體 mutex＋collector 結構照 ORIG；具體收集目的地（master EnvWarnings()）merge 期接 envWarnSink。
var (
	envWarnMu   sync.Mutex
	envWarnLog  []string
	envWarnSink func(msg string) // 可選外部 sink；merge 期接 master src EnvWarnings 收集鏈
)

func envWarn(msg string, args ...any) {
	if len(args) > 0 {
		msg = fmt.Sprintf(msg, args...)
	}
	envWarnMu.Lock()
	defer envWarnMu.Unlock()
	envWarnLog = append(envWarnLog, msg)
	if envWarnSink != nil {
		envWarnSink(msg)
	}
}

// envSet — ORIG @0x528860：2-reg（1 string）→ Getenv→TrimSpace→(v, len!=0)，
// 返回 bool（len!=0 ⇔ v!=""）。K 組唯一定義。
// 注意：master src config_impl.go:50 envSet(key,val) 係 setter（同名異形，merge 期收編改名）。
func envSet(name string) bool {
	v := strings.TrimSpace(os.Getenv(name))
	return len(v) != 0
}

// envOr — ORIG @0x524880：4-reg（2 string）→ Getenv→TrimSpace→空→def。L 組唯一小寫定義。
func envOr(key, def string) string {
	v := strings.TrimSpace(os.Getenv(key))
	if v == "" {
		return def
	}
	return v
}

// EnvInt — ORIG @0x51c5c0：3-reg（key 2 + def 1）＝2 參。
// Getenv→TrimSpace→空→def；Atoi err→def else 值。ORIG 本體無 v<0 檢查（draft 正確）。
// glob..func27 @0x524900 呼叫 EnvInt(&g_cf8131,0x1e,0x7530) 中 0x1e＝key 長度 30、
// 0x7530＝唯一 default——3-arg 稿屬誤讀（G 組作廢）。
func EnvInt(key string, def int) int {
	v := strings.TrimSpace(os.Getenv(key))
	if v == "" {
		return def
	}
	n, err := strconv.Atoi(v)
	if err != nil {
		return def
	}
	return n
}

// ---------- dak cluster ----------
//
// g_c586a0 佈局（DakInWindow @0x523860 / DakBidSettled @0x523b40 memmove 0x70 反推）：
// map[uint64][7]dakWindow（fast64 key＝id 列；值 112B＝7 slot × 16B，slot<<4 索引）。

type dakWindow struct {
	from int64
	to   int64
}

// dakWindowTable — g_c586a0 收編位；內容由 env/config init 鏈載入（ORIG init 未還原，空表啟動）。
var dakWindowTable = map[uint64][7]dakWindow{}

// dakRunIDs — g_13e36f0 runs 表：3 項 uint64（DakRunAt @0x523d80 v12<3 硬編碼）；
// 內容 init 未還原；s 角色（slot idx／列 idx）對映未定讞，見 DakRunAt 標注。
var dakRunIDs [3]uint64

// dakSec — ORIG magic 0x44b82fa09b5a52cc>>28 ＋ sign 修正 ＝ signed ÷1e9（ns→秒）。
// 已數值驗證（review DakRoundAnchorOf 稿註）；此處直接用等價整除。
func dakSec(d time.Duration) int64 { return int64(d) / int64(time.Second) }

// DakDayStart — ORIG @0x523440：3-reg（1 time.Time）→ t.Date() → time.Date(y,m,d,0,0,0,0,loc)。
// 回傳 time.Time（3-reg 回傳＝review 所見「三值」實為 Time 三 word）。N 組大寫唯一定義。
func DakDayStart(t time.Time) time.Time {
	y, m, d := t.Date()
	return time.Date(y, m, d, 0, 0, 0, 0, t.Location())
}

// DakInWindow — ORIG @0x523860：8-reg＝4 參（B 組權威）。
// p1=id（fast64 mapaccess key；==6 特例）、p2=slot（<=6 bound＋<<4 索引）、
// p3/p4=time.Time；elapsed=now.Sub(p3) 秒。
// 主鏈：slot>6→false、map miss→false、entry 全零→false、elapsed<0→false、
// id==6→from<=elapsed、否則 from<=elapsed<to。
// slot<0 guard 為 Go 安全補（ORIG 無此檢查，有標注）。
func DakInWindow(id uint64, slot int, ref, now time.Time) bool {
	if slot < 0 || slot > 6 {
		return false
	}
	row, ok := dakWindowTable[id]
	if !ok {
		return false
	}
	e := row[slot]
	if e.from == 0 && e.to == 0 {
		return false
	}
	elapsed := dakSec(now.Sub(ref))
	if elapsed < 0 {
		return false
	}
	if id == 6 {
		return e.from <= elapsed
	}
	if e.from > elapsed {
		return false
	}
	return elapsed < e.to
}

// DakRoundAnchorOf — ORIG @0x523520：4-reg＝2 參（idx 1＋Time 3）。
// mapaccess1（無 ok）key 常數 1；idx>=7 對應 ORIG panicIndex；
// entry 全零→now；entry.from<=秒基準→now；否則 AddDate(now,0,0,-1)。
// 未定讞標注：偽代碼 elapsed 被減數來源 partial（Sub 呼叫未現於頂層），
// 此處取 entry.from<=unixSec(now) 讀法；merge 期 re-decompile 確認。
func DakRoundAnchorOf(idx uint64, now time.Time) time.Time {
	row := dakWindowTable[1]
	e := row[int(idx)] // idx>=7 對應 ORIG panicIndex
	if e.from == 0 && e.to == 0 {
		return now
	}
	if e.from <= int64(dakSec(time.Duration(now.UnixNano()))) {
		return now
	}
	return now.AddDate(0, 0, -1)
}

// DakRoundAnchorDaysAgo — ORIG @0x5236a0：5-reg＝3 參 (idx, now, daysAgo)（C 組權威）。
// 轉發 DakRoundAnchorOf(idx,now)（4-reg）＋AddDate(0,0,-daysAgo)（AddDate 參數符號屬 inferred 標注）。
// review md「2-arg (t,daysAgo) 為準」修訂：5-reg 有 DakRunAt @0x523d80 呼叫位佐證
// （DakRoundAnchorDaysAgo(v14, t 三 reg, v16)）。
func DakRoundAnchorDaysAgo(idx uint64, now time.Time, daysAgo int) time.Time {
	anchor := DakRoundAnchorOf(idx, now)
	return anchor.AddDate(0, 0, -daysAgo)
}

// DakBidSettled — ORIG @0x523b40：7-reg＝3 參 (idx int, base, now time.Time)（D2 組定讞）。
// mapaccess key 常數 1；idx>6→false；entry 兩欄全零→false；
// settledAt＝entry 第 2 欄（+0x68）；settledAt <= now.Sub(base) 秒→true。
func DakBidSettled(idx int, base, now time.Time) bool {
	if idx < 0 || idx > 6 {
		return false
	}
	row, ok := dakWindowTable[1]
	if !ok {
		return false
	}
	e := row[idx]
	if e.from == 0 && e.to == 0 {
		return false
	}
	elapsed := dakSec(now.Sub(base))
	return e.to <= elapsed
}

// DakLastSettledAnchorOf — ORIG @0x5242c0：4-reg＝2 參 (idx, now)（D2 組定讞）。
// anchor := DakRoundAnchorOf(idx,now)；未 settled→anchor.AddDate(0,0,-1)；settled→anchor。
func DakLastSettledAnchorOf(idx uint64, now time.Time) time.Time {
	anchor := DakRoundAnchorOf(idx, now)
	if !DakBidSettled(int(idx), anchor, now) {
		return anchor.AddDate(0, 0, -1)
	}
	return anchor
}

// DakRunAt — ORIG @0x523d80：3-reg＝1 參 time.Time。
// 雙迴圈：dakRunIDs 3 項 × slot 0..2；DakRoundAnchorDaysAgo(s,now,slot)；
// DakInWindow 首參 magic 3（ORIG 常數，有標注）；miss→0；命中→返 s（v15=v14）。
// 未定讞標注：s／slot 在 DakInWindow(3,s,anchor,now) 內嘅角色對映，偽代碼 inferred-call
// operand 序不可靠；簽名以 DakInWindow def 8-reg 為準，呼叫位保留 ORIG 常數形。
func DakRunAt(now time.Time) int64 {
	for _, s := range dakRunIDs {
		for slot := int64(0); slot <= 2; slot++ {
			anchor := DakRoundAnchorDaysAgo(s, now, int(slot))
			if DakInWindow(3, int(s), anchor, now) {
				return int64(s)
			}
		}
	}
	return 0
}

// ---------- attr cluster ----------

// Attr — H/I 統一參數型：alias 底型 uint32（DerivedStatsForAttr 呼叫位零改動語義）。
type Attr = uint32

// attrMulHi — ORIG magic 乘法取 128-bit 積高位（signed 語義，對應 __x86_wide_multiply）：
// 0xA3D70A3D70A3D70B≈16/25、0xCCCCCCCCCCCCCCCD≈4/5。
func attrMulHi(m int64, magic uint64) int64 {
	hi, _ := bits.Mul64(uint64(m), magic)
	return int64(hi)
}

// attrPointCost1 — 單級公式（ORIG 三處核心一致：@0x51ed00/@0x51ed80/@0x51ee20，均 complete）：
// m＝級值（clamp ≥0）後 +1；
// cost = (hi4/5(m) + m)>>6 - sign + (m + hi16/25(m))>>3 - sign + 1。
func attrPointCost1(m int64) int64 {
	if m < 0 {
		m = 0
	}
	m++
	s := m >> 63
	hi25 := attrMulHi(m, 0xA3D70A3D70A3D70B) // 16/25
	hi5 := attrMulHi(m, 0xCCCCCCCCCCCCCCCD)  // 4/5
	return (hi5+m)>>6 - s + ((m+hi25)>>3 - s) + 1
}

// AttrPointCost — ORIG @0x51ed00（status=complete）：1 參（rax=n，<0 clamp 0），返單級 cost。
// O 組：三稿公式矛盾以偽代碼為準；本符號保留（原符號名）。
func AttrPointCost(n int) int {
	return int(attrPointCost1(int64(n)))
}

// AttrPointCostFor — ORIG @0x51ed80（status=complete）：2 參（rax=base, rbx=count）；
// count<=0→0；逐級 m=base+i（clamp≥0）累加單級公式。
func AttrPointCostFor(base, count int) int {
	if count <= 0 {
		return 0
	}
	total := int64(0)
	for i := 0; i < count; i++ {
		total += attrPointCost1(int64(base) + int64(i))
	}
	return int(total)
}

// AttrAddCost — ORIG @0x51ee20（status=complete）：2-arg 陣列簽名（stack 傳參：
// counts[6]uint16 @+8、adds[6]int64 @+0x18）。外圈 6 slot；slot adds[i]<=0→貢獻 0；
// 內圈 j=0..adds[i]-1，m=counts[i]+j（clamp≥0），累加單級公式。
// O 組權威（review：AttrAddCost status=complete 高信心）。
func AttrAddCost(counts [6]uint16, adds [6]int) int {
	total := int64(0)
	for i := 0; i < 6; i++ {
		if adds[i] <= 0 {
			continue
		}
		for j := 0; j < adds[i]; j++ {
			total += attrPointCost1(int64(counts[i]) + int64(j))
		}
	}
	return int(total)
}

// attrBaseTable — g_c58640/g_197e260 收編位（fast64 key＝id；值 6×uint16）；
// 內容 init 未還原（缺件，merge 前補）。
var attrBaseTable = map[uint64][6]uint16{}

// AttrBaseForLevel — ORIG @0x51eb20：2-reg（rax=lv, rbx=id）。
// lv<1 clamp 1；lv<=10 固定曲線：slot0/1=min(3lv+3,10)、slot2..5=(lv<=3?6:min(3lv-3,10))；
// lv>10 查 attrBaseTable（miss→全 10）；命中：值<=10→10；值>10 且 lv<50→
// 10+(lv-10)*(v-10)*9/160（magic 0xcc..cd>>5 系列）；lv>=50→原值。
// adds（6×int64）恆零：ORIG AttrBaseFinal +add 項讀回傳區 +0x48，來源 partial 未還原（標注）。
func AttrBaseForLevel(lv int, id uint64) ([6]uint16, [6]int) {
	if lv < 1 {
		lv = 1
	}
	var out [6]uint16
	if lv <= 10 {
		t := lv * 3
		hi := uint16(t + 3)
		if hi > 10 {
			hi = 10
		}
		lo := uint16(6)
		if lv > 3 {
			lo = uint16(t - 3)
			if lo > 10 {
				lo = 10
			}
		}
		out[0], out[1] = hi, hi
		out[2], out[3], out[4], out[5] = lo, lo, lo, lo
		return out, [6]int{}
	}
	v, ok := attrBaseTable[id]
	if !ok {
		return [6]uint16{10, 10, 10, 10, 10, 10}, [6]int{}
	}
	for i := 0; i < 6; i++ {
		x := int(v[i])
		switch {
		case x <= 10:
			out[i] = 10
		case lv < 50:
			out[i] = uint16(10 + (lv-10)*(x-10)*9/160)
		default:
			out[i] = uint16(x)
		}
	}
	return out, [6]int{}
}

// AttrBaseFinal — ORIG @0x51f060：2-reg（rax,rbx）（J 組權威；3-arg 稿作廢）。
// base,adds := AttrBaseForLevel(rax,rbx)；逐 slot clamp [0,0x64]。
// （ORIG 內部先呼叫 AttrBaseForLevel 再 +add、clamp [0,0x64]——review 已驗。）
func AttrBaseFinal(lv int, id uint64) [6]uint16 {
	base, adds := AttrBaseForLevel(lv, id)
	var out [6]uint16
	for i := 0; i < 6; i++ {
		v := int(base[i]) + adds[i]
		if v < 0 {
			v = 0
		}
		if v > 100 {
			v = 100
		}
		out[i] = uint16(v)
	}
	return out
}
