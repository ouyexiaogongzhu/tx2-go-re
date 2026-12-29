package protocol

// methodids.go — entity client-method ids. In the binary these are
// g_17255fX..g_172567d globals resolved at init from config/ciID env
// overrides (TW2_<NAME>_ID). Defaults below follow the message catalog
// ordering; env overrides happen in init().

import (
	"os"
	"strconv"
)

var (
	mthNpcDialog2          = uint32(0xb4) // g_17255fe; golden-1222 幀 A wire 實測
	mthNpcDialog           = uint32(0xb3) // g_17255ff; golden-1222 幀 B/C wire 實測
	mthAcceptQuest         = uint32(0xbd) // g_17255fc - runtime value 0xbd, not the catalog-order 0x52 guess: golden-1222 idx 4687 wire [6]=bd (accept-quest 55B)
	mthDispatchClient      = uint32(0x53) // g_1725603
	mthFinishQuest         = uint32(0x54) // g_1725604
	mthAvatarItemCoolDown  = uint32(0x55) // g_1725605
	mthItemDurUpdate       = uint32(0x56) // g_1725606
	mthAvatarKoboldSummon  = uint32(0x57) // g_1725607
	mthAvatarMammonSummon  = uint32(0x58) // g_1725609
	mthQuestDataUpdate     = uint32(0x59) // g_1725610
	mthReliveQuest         = uint32(0x5a) // g_1725611
	mthServerTime          = uint32(0x5b) // g_1725615
	mthSightAlterPos       = uint32(0x5c) // g_1725619 (g_1725619 read direct)
	mthSkillsUpdate        = uint32(0x5d) // g_172561e
	mthAvatarStateAdd      = uint32(0x5e) // g_172561f
	mthAvatarStoneBind     = uint32(0x5f) // g_1725620
	mthAvatarStoneWhere    = uint32(0x60) // g_1725621
	mthBoatStationMap      = uint32(0x61) // g_1725623
	mthDakStationCorpus    = uint32(0x62) // g_1725648
	mthDakStationIncome    = uint32(0x63) // g_1725649
	mthDakStationMap       = uint32(0x64) // g_172564a
	mthDakStationOffer     = uint32(0x65) // g_172564b
	mthDakStationPrice     = uint32(0x66) // g_172564c
	mthStoneBound          = uint32(0x67) // g_17256b2
	mthStoneQuery          = uint32(0x68) // g_17256b3
	mthMonsterRemoveItem   = uint32(0x69) // g_1725674
	mthMonsterShowItem     = uint32(0x6a) // g_1725675
	mthMonsterSay          = uint32(0x6b) // g_172567d
	mthOnMonsterKill       = uint32(0x6c) // g_1725b28-backed method
	mthAvatarOrderCoolDown = uint32(0x6d) // g_172560c
	mthAvatarOrderWarmUp   = uint32(0x6e) // g_172560d
	mthProgressBegin       = uint32(0x6f) // g_172560e
	mthLevelUp             = uint32(0x70) // inferred
)

// glob holds the init-resolved configuration tables (attr variant maps,
// method-id overrides). Recovered from init() at 0x7f864f: glob__func1..5
// populate g_1726118 (enter AoI default 0xc), g_1726128 (0xf), g_1726120
// (0x34), plus two parsed id lists and two small maps.
var glob = struct {
	enterAoIDef   uint64 // g_1726118, env TW2_* (16 chars), default 0xc
	leaveAoIDef   uint64 // g_1726128, default 0xf
	forcedPosDef  uint64 // g_1726120, default 0x34
	idList1       []int64
	idList2       []int64
	widthMap      map[uint64]uint8
	kindMap       map[uint64]uint8
}{
	enterAoIDef:  0xc,
	leaveAoIDef:  0xf,
	forcedPosDef: 0x34,
}

// glob__func1..5 mirror the init closures. glob__func1: env (16 chars,
// TW2_ENTER_AOI_ID style) parseByteLoose, default 0xc. func2 default
// 0xf. func3 default 0x34. func4/func5: comma/space-separated id lists
// from env, default lists {0x38,...} and {0xf,0x13,0xd,0xe}.
func globFunc1() uint64 {
	v := parseByteLoose(envTrim("TW2_ENTER_AOI_ID"))
	if v == 0 {
		return 0xc
	}
	return v
}

func globFunc2() uint64 {
	v := parseByteLoose(envTrim("TW2_LEAVE_AOI_ID"))
	if v == 0 {
		return 0xf
	}
	return v
}

func globFunc3() uint64 {
	v := parseByteLoose(envTrim("TW2_FORCED_POS_ID"))
	if v == 0 {
		return 0x34
	}
	return v
}

func globFunc4() []int64 {
	return parseIDListEnv("TW2_ATTR_WIDTH_IDS", []int64{0x38, 0x39, 0x3a, 0x3b})
}

func globFunc5() []int64 {
	return parseIDListEnv("TW2_ATTR_KIND_IDS", []int64{0xf, 0x13, 0xd, 0xe})
}

func envTrim(name string) string {
	return trimSpaceEnv(name)
}

func trimSpaceEnv(name string) string {
	return osGetenvTrimmed(name)
}

func osGetenvTrimmed(name string) string {
	v := os.Getenv(name)
	return trimBoth(v)
}

func trimBoth(s string) string {
	i, j := 0, len(s)
	for i < j && isSpaceByte(s[i]) {
		i++
	}
	for j > i && isSpaceByte(s[j-1]) {
		j--
	}
	return s[i:j]
}

func isSpaceByte(c byte) bool {
	return c == ' ' || c == '	' || c == '\n' || c == '\r' || c == '\v' || c == '\f'
}

func splitFields(s string) []string {
	var out []string
	start := -1
	for i := 0; i < len(s); i++ {
		if s[i] == ',' || s[i] == ' ' || s[i] == ';' {
			if start >= 0 {
				out = append(out, s[start:i])
				start = -1
			}
		} else if start < 0 {
			start = i
		}
	}
	if start >= 0 {
		out = append(out, s[start:])
	}
	return out
}

func trimSpace(s string) string { return trimBoth(s) }

func parseIntLoose(s string) (int64, error) {
	return strconv.ParseInt(s, 10, 64)
}

func parseIDListEnv(name string, def []int64) []int64 {
	v := trimSpaceEnv(name)
	if v == "" {
		return def
	}
	parts := splitFields(v)
	var out []int64
	for _, p := range parts {
		p = trimSpace(p)
		if p == "" {
			continue
		}
		n, err := parseIntLoose(p)
		if err != nil || n-1 > 0xff {
			continue
		}
		out = append(out, n)
	}
	if len(out) == 0 {
		return def
	}
	return out
}

// init resolves the glob config tables and the env-overridable method
// ids. Mirrors the binary init at 0x7f864f.
func init() {
	glob.enterAoIDef = globFunc1()
	glob.leaveAoIDef = globFunc2()
	glob.forcedPosDef = globFunc3()
	glob.idList1 = globFunc4()
	glob.idList2 = globFunc5()
	glob.widthMap = map[uint64]uint8{}
	glob.kindMap = map[uint64]uint8{2: 0x14, 3: 0x1c, 5: 0x1c, 6: 8, 8: 8, 9: 8}
	enterAIDef = glob.enterAoIDef
	// Env method-id overrides (ciID scheme).
	if v := ciID("accept_quest", uint64(mthAcceptQuest)); v != 0 {
		mthAcceptQuest = uint32(v)
	}
	if v := ciID("finish_quest", uint64(mthFinishQuest)); v != 0 {
		mthFinishQuest = uint32(v)
	}
	if v := ciID("server_time", uint64(mthServerTime)); v != 0 {
		mthServerTime = uint32(v)
	}
	if v := ciID("npc_dialog", uint64(mthNpcDialog)); v != 0 {
		mthNpcDialog = uint32(v)
	}
	if v := ciID("monster_say", uint64(mthMonsterSay)); v != 0 {
		mthMonsterSay = uint32(v)
	}
}