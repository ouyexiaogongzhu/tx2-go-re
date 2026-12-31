package protocol

// methodids.go — entity client-method ids. In the binary these are
// g_17255fX..g_172567d globals resolved at init from config/ciID env
// overrides (TW2_<NAME>_ID). Env overrides happen in init().
//
// ⑱ CORRECTION-1 (bd-dispatch-model 2026-12-30): the avatar entity-method
// family shares ONE wire op 0xBD whose body is [eid u32][subID u8][args];
// the subID byte is the method selector. The old per-method wire ops
// 0x54/0x55/0x56/0x57/0x58/0x59/0x5a/0x5e/0x5f/0x60/0x6d/0x6e/0x6f were
// message-catalog-order guesses and are RETIRED — ⑱ method_table.csv
// (config.init be8c7450@0x5292e0, 35 pairs + 3 npc ops) cross-locked with
// golden-1222 wire and ⑭ pcap (bd_06/07/21/2a/2d/5a/5b/5d/5e/6c) proves
// the (0xBD, subID) model. AcceptQuest was already right by accident
// (mthAcceptQuest=0xbd, sub 0x5d, golden-1222 idx 4687); npc_dialog
// 0xb3/0xb4 (and 0xb5) really are independent ops. Monster/boat/dak/stone
// families live in other config regions and keep their own ids here.
//
// Avatar 0xBD channel subID table (re/bd-handlers-20261230/method_table.csv,
// 34 bd rows + 3 npc rows; bdSub* consts below carry the rows with builders):
//
//	0x01 res_exchange        (server_sync.go kind1 inline 0xbd/1)
//	0x02 res_move_whole      (server_sync.go kind2 inline 0xbd/2)
//	0x03 res_move_part       (server_sync.go kind3 inline 0xbd/3)
//	0x06 item_dur_update     bdSubItemDurUpdate
//	0x07 item_cool_down      bdSubItemCoolDown  — body 4B [u16le itemID][u16le 0] (CORRECTION-2: pcap bd_07, no slot byte, 5B [slot][ms] retired)
//	0x0a consign_push_mine   (no Go builder)
//	0x0e stone_where         bdSubStoneWhere
//	0x0f stone_bind          bdSubStoneBind
//	0x14 kobold_summon       bdSubKoboldSummon  — zero payload (server_login_g.go inline 0xbd/0x14)
//	0x15 mammon_summon       bdSubMammonSummon  — zero payload
//	0x0b/0x1d/0x2b/0x2d/0x5a/0x5b/0x59/0x6e-0x73 UNKNOWN slots (no builder;
//	                         0x1d structure decoded in ⑱ §4; bd_2d/5a/5b are
//	                         zero-payload per ⑱ CORRECTION-3)
//	0x21 soul_push_sorb      (no Go builder; zero payload per pcap bd_21)
//	0x23 quest_data_update   bdSubQuestDataUpdate
//	0x2a progress_begin      bdSubProgressBegin
//	0x2c state_add           bdSubStateAdd
//	0x2d level_up            bdSubLevelUp       — zero extra payload (pk-81135520: pushLevelCurve.c:140; g_19d7058=0x2d)
//	0x2e order_cool_down     bdSubOrderCoolDown (server_sync.go inline 0xBD/sub46)
//	0x2f order_warm_up       bdSubOrderWarmUp
//	0x30 pushQiXingReliveQuest bdSubQiXingReliveQuest
//	0x5d accept_quest        bdSubAcceptQuest (mthAcceptQuest=0xbd already correct)
//	0x5e finish_quest        bdSubFinishQuest
//	0x6c soul_push_end_time  (no Go builder; [u32le secs] per ⑱ verified)
//	npc_dialog 0xb3 / npc_dialog2 0xb4 / npc_dialog3 0xb5 — independent ops

import (
	"os"
	"strconv"
)

// mthAvatarChannel is the single wire op for the avatar entity-method
// family; bdSub* are the method selectors carried in body[4].
const mthAvatarChannel = uint32(0xbd)

const (
	bdSubItemDurUpdate     = 0x06
	bdSubItemCoolDown      = 0x07
	bdSubStoneWhere        = 0x0e
	bdSubStoneBind         = 0x0f
	bdSubKoboldSummon      = 0x14
	bdSubMammonSummon      = 0x15
	bdSubQuestDataUpdate   = 0x23
	bdSubProgressBegin     = 0x2a
	bdSubStateAdd          = 0x2c
	bdSubLevelUp           = 0x2d // pushLevelCurve.c:140; g_19d7058 (pk-81135520)
	bdSubOrderCoolDown     = 0x2e
	bdSubOrderWarmUp       = 0x2f
	bdSubQiXingReliveQuest = 0x30
	bdSubAcceptQuest       = 0x5d
)

// bdSubFinishQuest is a var so the ciID env override (TW2_FINISH_QUEST_ID_)
// keeps working; in ORIG config.init the env resolves the sub-slot global.
var bdSubFinishQuest = uint8(0x5e)

var (
	mthNpcDialog2     = uint32(0xb4) // g_17255fe; golden-1222 幀 A wire 實測
	mthNpcDialog      = uint32(0xb3) // g_17255ff; golden-1222 幀 B/C wire 實測
	mthAcceptQuest    = uint32(0xbd) // g_17255fc - runtime value 0xbd, not the catalog-order 0x52 guess: golden-1222 idx 4687 wire [6]=bd (accept-quest 55B)
	mthDispatchClient = uint32(0x8d) // g_19d6b43 (checkTeam.c:1213 selfcheck; wire 4/4, pk L4B orig-downlink-l4-20261231)
	mthServerTime     = uint32(0x8c) // g_1725615 (wire 5 samples, pushServerTime→BuildServerTime@0x7f2048)
	mthSightAlterPos  = uint32(0x5c) // g_1725619 (g_1725619 read direct)
	mthSkillsUpdate   = uint32(0xec) // g_172561e (wire 4/4, pushSkill→BuildSkillsUpdate@0x7f2f28)
	mthBoatStationMap = uint32(0x61) // g_1725623
	mthDakStationCorpus = uint32(0x62) // g_1725648
	mthDakStationIncome = uint32(0x63) // g_1725649
	mthDakStationMap    = uint32(0x64) // g_172564a
	mthDakStationOffer  = uint32(0x65) // g_172564b
	mthDakStationPrice  = uint32(0x66) // g_172564c
	mthStoneBound       = uint32(0x67) // g_17256b2
	mthStoneQuery       = uint32(0x68) // g_17256b3
	mthMonsterRemoveItem = uint32(0x69) // g_1725674
	mthMonsterShowItem   = uint32(0x6a) // g_1725675
	mthMonsterSay        = uint32(0x6b) // g_172567d
	mthOnMonsterKill     = uint32(0x6c) // g_1725b28-backed method (非 ⑱ 0x6c soul_push_end_time slot)
	// mthLevelUp 0x70 — RETIRED 2026-12-30 as wire op (levelup-frame-fix):
	// the levelup notify is avatar channel 0xBD/sub 0x2D (pk-81135520,
	// pushLevelCurve.c:140); the "inferred 0x70" guess is falsified.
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
	if v := ciID("finish_quest", uint64(bdSubFinishQuest)); v != 0 && v <= 0xff {
		bdSubFinishQuest = uint8(v)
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

	// Downlink entry op (lane 57 2026-12-30): 0x09 spaceViewportInfo — tw2.exe
	// dispatcher 0x9EC790 idx09 handler func_48dbe0. NOT in the ORIG server send
	// set (tw2106serverc mercury ids: ff/05/06/07/08/80/81/82); builder
	// BuildSpaceViewport exists UNWIRED (無觸發不發明). ciID knob "space_viewport".
}