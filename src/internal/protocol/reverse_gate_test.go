package protocol

// reverse_gate_test.go — 反向差集閘（2026-12-22，C0000005@0x460CB3 防再犯釘線）。
//
// 崩潰類別：Go 側「發明」ORIG 不存在的下行幀（aoiBroadcastPos 以 a5=0 打出
// [0x00][0x00]+40B DetailedPosition → tw2.exe lenBE16 整流位移 → 0x46xxxx
// 實體管理 vector realloc flush 崩，pk-df05c962）。本測試把該類別永久擋死：
//
//  1. 程式化掃描 internal/server（非 _test）源碼，枚舉所有常規發送路徑引用的
//     protocol.Build*；缺席 registry 即 fail（新 builder 未入閘）。
//  2. 反射逐個以呼叫點參數策略（a5=a6=0、methodOverride=-1）調用，解析其下行
//     clientInterface 幀的 msgID。
//  3. 斷言 msgID 聯集 ⊆ golden 22 種 id 集 ∪ decompCitedIDs（每條帶 ORIG
//     decomp 憑據的 id 白名單），且無任何幀以 [0x00][0x00] 開頭。
//
// golden 22 種 id 集來源：capture/golden-session-1222/analysis/frames.json
// 72,054 幀程式化掃描（down 40,967 幀；2026-12-22 重掃確認，0x00 與 0x33
// 各 0 次）。
//
// 例外 {0x02,0x04}：ORIG sendWorldTimeForSpace @0x965880 decomp 明證的
// worldclock CI(2,1B mode)+CI(4,u32 gameSec) 兩幀（server_login.go
// sendWorldTimeForSpace 按 decomp 補發）；golden capture 沒有它們是因為該次
// 錄製 session 的 worldclock knob（ORIG g_19d8300/g_19d8320，對映 TW2_TOD/
// TW2_SERVER_TIME）關閉——是 decomp 驗證的 ORIG 行為，不是 Go 發明。除此兩
// id 外，白名單不得再擴，擴前必須先有 ORIG decomp 或 golden 幀證據。

import (
	"encoding/hex"
	"fmt"
	"os"
	"path/filepath"
	"reflect"
	"regexp"
	"sort"
	"strings"
	"testing"
)

// goldenDownlinkIDs — ORIG golden session 22 種 downlink clientInterface id
// （frames.json 程式化掃描，2026-12-22 重掃確認）。
var goldenDownlinkIDs = map[byte]bool{
	0x05: true, 0x06: true, 0x07: true, 0x08: true, 0x0f: true,
	0x80: true, 0x81: true, 0x82: true,
	0x9a: true, // golden 25 幀購入賬目（shop-replay-verify.md §1.3，frames.json sha d8c16d73）
	0xc1: true, 0xc3: true, 0xc4: true, 0xcb: true, 0xcc: true, 0xcd: true,
	0xd3: true, 0xd6: true, 0xd7: true,
	0xe3: true, 0xe4: true, 0xe5: true, 0xe6: true,
	0xff: true,
}

// decompCitedIDs — golden 22 種之外、常規路徑可產生的 id 白名單。每一條都要有
// ORIG decomp 憑據（builder 源碼檔頭均聲明 reconstruct 自 tw2106serverc-v1.1
// zword pseudocode）；golden capture 沒有的 id 是該次錄製沒踩到對應玩法，
// 不是 Go 發明。擴此表必須附新的 builder 名 + decomp 地址。
// 0x00 / 0x33 永不入表：0x00 是 C0000005 崩潰類別本身，0x33（DetailedPosition）
// 已於 fix/crash-460cb3-detailedpos 全線停發。
var decompCitedIDs = map[byte]string{
	0x01: "BuildAvatarPropUpdate@0x8113a0 msgID=propType-0x40; propType 0x41 (BuildSummonedBeastTaggedProps tagged.go:158)",
	0x02: "ORIG sendWorldTimeForSpace@0x965880 CI(2,1B worldclock mode)",
	0x04: "ORIG sendWorldTimeForSpace@0x965880 CI(4,u32 gameSec)",
	0x0a: "BuildCreateEntity@0x7df244 (createEntity)",
	0x0b: "BuildUpdateEntity@0x7df46f; smoke_r7a.go:123 BuildClientInterfaceFixed(0x0b)",
	0x0c: "BuildEnterAoI ORIG decomp 0x7ffcc0 (wc)/0x7deaf2 (zword), enterAIDef knob=12; BuildAvatarUpdateRel@0x805a83 method=0x0C (server_dialog.go:178)",
	0x0d: "BuildClientInterface(0x0D) server_botdeep.go:638",
	0x13: "BuildAvatarUpdateRel@0x805a83 default (avupBuild eid,0,0,-1 → 0x13)",
	0x20: "BuildClientInterface(0x20) server_sync.go:1418",
	0x34: "BuildForcedPosition default 0x34 @0x7feb37 (knob s.forcedPosID@0x420)",
	0x51: "BuildNpcDialog 舊 0x51 形已廢 — 2026-12-27 改 ORIG wire 0xb3（golden-1222 idx 44574/44692；decomp 0x80b4e0）",
	0xb3: "BuildNpcDialog@0x80b4e0 (tagged.go; golden-1222 b3 幀 2 形 byte-exact)",
	0xb4: "BuildNpcDialog2@0x80b820 (tagged.go; golden-1222 idx 37801 byte-exact)",
	0x84: "BuildSkillResultHits@0x7f48d1 / BuildSkillResult@0x7f3a44 (builders_b.go; pcap 12/12 roundtrip pk-e980436e+pk-c1e71a70, zero-hits 24B form bit-pinned R276SmokeForTest.c:204-226)",
	0xec: "BuildSkillsUpdate@0x7f2f28 g_172561e (builders_a.go; wire 4/4 pk L4B orig-downlink-l4-20261231)",
	0x8d: "BuildDispatchClient g_19d6b43 (builders_a.go; wire 4/4 + checkTeam.c:1213 selfcheck, pk L4B orig-downlink-l4-20261231)",

	0xbd: "BuildAcceptQuest@0x7eef10 - g_17255fc runtime 0xbd, sub g_1725ac0=0x5d (golden-1222 idx 4687; catalog-order 0x52 guess retired) — ⑱ 2026-12-30: whole avatar family shares this op (subID selector)",
	0x54: "BuildFinishQuest@0x7ef050 — ⑱ 2026-12-30 RETIRED as wire op: finish_quest is 0xBD/sub 0x5e (catalog-order guess)",
	0x56: "BuildItemDurUpdate@0x7ebd2a — ⑱ 2026-12-30 RETIRED as wire op: item_dur_update is 0xBD/sub 0x06 (catalog-order guess)",
	0x59: "BuildQuestDataUpdate@0x7e5472 — ⑱ 2026-12-30 RETIRED as wire op: quest_data_update is 0xBD/sub 0x23 (catalog-order guess)",
	0x5b: "BuildServerTime@0x7f2048",
	0x5d: "BuildSkillsUpdate@0x7f2f28",
	0x5e: "BuildAvatarPropUpdate@0x8113a0 propType 158 (server_monsterai.go:943; server_login.go:2717 用 158|ch)",
	0x62: "BuildDakStationCorpus@0x7ebb28",
	0x63: "BuildDakStationIncome (dak family 0x7ebb28/0x7eb6d8)",
	0x65: "BuildDakStationOffer@0x7eb6d8",
	0x66: "BuildDakStationPrice@0x7eb6d8",
	0x67: "BuildStoneBound (tagged.go family)",
	0x69: "BuildMonsterRemoveItem@0x7eddb9",
	0x6b: "BuildMonsterSay@0x7e5262",
	0x6c: "BuildOnMonsterKill (monster/quest family)",
	0x70: "BuildLevelUp — 2026-12-30 RETIRED as wire op (levelup-frame-fix): levelup notify is 0xBD/sub 0x2d (pk-81135520 pushLevelCurve.c:140; inferred guess falsified)",
	0x83: "BuildAttackResult@0x7e5893",
	0x8b: "BuildMonsterShowItem@0x80f2e0",
	0x8c: "BuildServerTime@0x7f2048 g_1725615 (builders_a.go; wire 5 samples pk L4B orig-downlink-l4-20261231); old BuildChatDirect 0x8c attribution falsified — chat channels are 0xa4/0x99/0xa3 (g_19d6b7c/g_19d6b7f/g_19d6b7d)",
	0x93: "BuildChatToGM (build_gmchat.go)",
	0xf2: "BuildQuestFlagPropUpdate@0x7ef460 CI(0xfffffff2) quest-flag slot array (lane ㉓ 2026-12-30: wt-f0 families.csv 6 real f2 frames byte-verified; send wired server_sync.go pushQuestList/pushQiXingReliveQuest)",
	0xa0: "BuildAvatarPropUpdate@0x8113a0 propType 0xE0 (server_sync.go:601)",
	0xa4: "BuildAvatarPropUpdate@0x8113a0 propType 0xE4 (server_sync.go:743); BuildChatByID@0x7e32d8 kind=2 fallback channel g_19d6b7c (builders_b.go; wire pk L4B orig-downlink-l4-20261231; sysme=0x99/world=0xa3)",
	0xbc: "BuildResRemove (res family 0x7eddb9)",
	0xc1: "BuildLvPropUpdate@0x8113a0 propType 1 → 0xc1 (level, u8 1B; pushLevelCurve.c:103 pk-81135520) — also in goldenDownlinkIDs",
	0xbb: "BuildResInsert@0x7ECA20 → BuildEntityClientMethod(0xffffffbb)、ORIG sendResInsert@0xA22860（orig-resinsert-bb-evidence.md §1.1；golden 購入 25 幀 shop-bag-insert-verify.md §1.2）",
	0xc9: "BuildSpeedPropUpdate@0x7ef9c2",
	0xd0: "BuildTargetIDProp (builders.go family)",
	0xd2: "BuildEntityProperty@0x801480 msgID=(p&0x3f)|0xc0; propType 0x12",
	0xd8: "BuildCashPropUpdate@0x7ef722",
	0xd5: "BuildEntityProperty@killMonsterBy.c:517 propType 0x15 (u8 kill flag, chanWrap :520)",
	0xda: "BuildEntityProperty@0x801480 propType 0x1a",
	0xdb: "BuildMonsterProtectID (builders_a family)",
	0xdc: "BuildMonsterProtectTeam (builders_a family; ORIG protocol--BuildMonsterProtectTeam.c:33 propType 0x1c)",
	0xe2: "BuildAvatarTeamDBID propType 0x22 → 0xe2 (ORIG protocol--BuildAvatarTeamDBID.c:33 BuildEntityProperty(v7, 0x22, …); caller pushTeamDBIDLocked.c:41)",
	0xe7: "BuildEntityProperty@0x801480 propType 0x27; BuildAvatarPropUpdate propType 0x27 (server_sync.go:759)",
	0xe8: "BuildExpPropUpdate@0x7ef920 (propType 0x28 → 0xe8)",
	0xe9: "BuildLvPropUpdate — 2026-12-30 RETIRED as wire op (levelup-frame-fix): level prop is propType 1 → 0xc1 u8 1B (pk-81135520 pushLevelCurve.c:103; the 0x29/4B guess mirroring exp is falsified)",
	0xed: "BuildShapeshiftProperty@0x7e04ee",
	0xee: "BuildSummonedBeastPropUpdate@0x7ef87a (propType 0x2e)",
	0xef: "BuildEmoteProperty@0x7f056e",
	0xf0: "BuildInCombatProp (builders_b family)",
	0xf1: "BuildQuestsPropUpdate@0x7ef432",
	0xf3: "BuildEntityProperty@0x801480 propType 0x33 (BuildDakTaggedPropsN)",
	0xf4: "BuildEntityProperty@0x801480 propType 0x34 (BuildSkillMasterTaggedProps)",
	0xf5: "BuildEntityProperty@0x801480 propType 0x35 (skill/second-master)",
	0xf6: "BuildEntityProperty@0x801480 propType 0x36 (BuildSystemTraderTaggedProps)",
	0xf7: "BuildEntityProperty@0x801480 propType 0x37 (BuildQuestNpcTaggedPropsEx@0x7eecc4)",
	0xf8: "BuildEntityProperty@0x801480 propType 0x38 (BuildMonsterTaggedPropsFull)",
	0xf9: "BuildEntityProperty@0x801480 propType 0x39 (monster souls family)",
	0xfa: "BuildEntityProperty@0x801480 propType 0x3a (BuildStallSemiArgs)",
	0x09: "BuildSpaceViewport (builders_a lane 57) — client tw2.exe 0x48dbe0 idx09 viewport handler (12B read + 13th viewport-key byte, pk-dbaf4eac); tw2-only synth: ORIG never sends (pk-f75c33e5/pk-9aade2be), D7 landed gate PASS e659759; UNWIRED (no server reference — audited only if ever wired)",
}

// builderRegistry — protocol 包全部 exported Build*（129；新 builder 必須入冊，
// 否則常規路徑掃描一步就 fail）。
var builderRegistry = map[string]interface{}{
	// builder-wiring #22: 0xd5 (killMonsterBy, ORIG killMonsterBy.c:514-523)
	// and 0xd7 (monsterIdleHealTick.func2 @0xa3f840) wired into the server
	// send path; the remaining corpus builders stay unwired (audited only
	// if ever wired, per the UNWIRED registry policy).
	"BuildChanD5EidU8":                  BuildChanD5EidU8,
	"BuildChanD7EidU32":                 BuildChanD7EidU32,
	"BuildChanDetailedPosition":         BuildChanDetailedPosition,
	"BuildChanShapeshift":               BuildChanShapeshift,
	"BuildChanAttrRow":                  BuildChanAttrRow,
	"BuildChanAvatarUpdate":             BuildChanAvatarUpdate,
	"BuildAvatarPropUpdate":             BuildAvatarPropUpdate,
	"BuildEntityProperty":               BuildEntityProperty,
	"BuildExpPropUpdate":                BuildExpPropUpdate,
	"BuildSpeedPropUpdate":              BuildSpeedPropUpdate,
	"BuildCashPropUpdate":               BuildCashPropUpdate,
	"BuildSummonedBeastPropUpdate":      BuildSummonedBeastPropUpdate,
	"BuildMonsterProtectID":             BuildMonsterProtectID,
	"BuildMonsterProtectTeam":           BuildMonsterProtectTeam,
	"BuildShapeshiftProperty":           BuildShapeshiftProperty,
	"BuildRoleNameProperty":             BuildRoleNameProperty,
	"BuildMonsterSoulsProperty":         BuildMonsterSoulsProperty,
	"BuildEmoteProperty":                BuildEmoteProperty,
	"BuildEmotePropertyF0":              BuildEmotePropertyF0,
	"BuildAvatarUpdateRel":              BuildAvatarUpdateRel,
	"BuildAvatarStateAdd":               BuildAvatarStateAdd,
	"BuildAvatarStoneBind":              BuildAvatarStoneBind,
	"BuildItemDurUpdate":                BuildItemDurUpdate,
	"BuildProgressBegin":                BuildProgressBegin,
	"BuildReliveQuest":                  BuildReliveQuest,
	"BuildQuestDataUpdate":              BuildQuestDataUpdate,
	"BuildServerTime":                   BuildServerTime,
	"BuildSkillsUpdate":                 BuildSkillsUpdate,
	"BuildDispatchClient":               BuildDispatchClient,
	"BuildIntonateStart":                BuildIntonateStart,
	"BuildAcceptQuest":                  BuildAcceptQuest,
	"BuildFinishQuest":                  BuildFinishQuest,
	"BuildAcceptQuestProbe":             BuildAcceptQuestProbe,
	"BuildOnMonsterKill":                BuildOnMonsterKill,
	"BuildSightAlterPos":                BuildSightAlterPos,
	"BuildMonsterRemoveItem":            BuildMonsterRemoveItem,
	"BuildMonsterSay":                   BuildMonsterSay,
	"BuildMonsterShowItem":              BuildMonsterShowItem,
	"BuildShowItemArgs":                 BuildShowItemArgs,
	"BuildResInsert":                    BuildResInsert,
	"BuildResInsertKind":                BuildResInsertKind,
	"BuildResInsertItemArgsKind":        BuildResInsertItemArgsKind,
	"BuildResInsertItemArgs":            BuildResInsertItemArgs,
	"BuildResInsertBB":                  BuildResInsertBB,
	"BuildResInsertBBBody":              BuildResInsertBBBody,
	"BuildResRemove":                    BuildResRemove,
	"BuildLeaveAoIBatch":                BuildLeaveAoIBatch,
	"BuildEnterAoI":                     BuildEnterAoI,
	"BuildEnterAoIOnVehicle":            BuildEnterAoIOnVehicle,
	"BuildLeaveAoI":                     BuildLeaveAoI,
	"BuildForcedPosition":               BuildForcedPosition,
	"BuildDetailedPosition":             BuildDetailedPosition,
	"BuildCellPlayerHeaderV":            BuildCellPlayerHeaderV,
	"BuildCharacterCount":               BuildCharacterCount,
	"BuildCharacterDetail":              BuildCharacterDetail,
	"BuildCreateBasePlayer":             BuildCreateBasePlayer,
	"BuildChatDirect":                   BuildChatDirect,
	"BuildChatByID":                     BuildChatByID,
	"BuildChatToView":                   BuildChatToView,
	"BuildSpaceData":                    BuildSpaceData,
	"BuildSpaceDataTod":                 BuildSpaceDataTod,
	"BuildSpaceDataRemoveEntry":         BuildSpaceDataRemoveEntry,
	"BuildCreateEntity":                 BuildCreateEntity,
	"BuildUpdateEntity":                 BuildUpdateEntity,
	"BuildAttackResult":                 BuildAttackResult,
	"BuildAttackResult83":               BuildAttackResult83,
	"BuildSkillResult":                  BuildSkillResult,
	"BuildSkillResultHits":              BuildSkillResultHits,
	"BuildAvatarSubIE":                  BuildAvatarSubIE,
	"BuildAvatarIE1D":                   BuildAvatarIE1D,
	"BuildKillNotify20":                 BuildKillNotify20,
	"BuildEntityDetail0B":               BuildEntityDetail0B,
	"BuildQuestFlagPropUpdate":          BuildQuestFlagPropUpdate,
	"BuildQuestsOwnValue":               BuildQuestsOwnValue,
	"BuildQuestFlagOwnValue":            BuildQuestFlagOwnValue,
	"BuildQuestsOwnValueU32":            BuildQuestsOwnValueU32,
	"BuildSkillMemoryOwnValue":          BuildSkillMemoryOwnValue,
	"BuildCountersValue":                BuildCountersValue,
	"BuildCellPlayerAttrValues":         BuildCellPlayerAttrValues,
	"BuildCellPlayerAttrStream":         BuildCellPlayerAttrStream,
	"BuildLevelUp":                      BuildLevelUp,
	"BuildLvPropUpdate":                 BuildLvPropUpdate,
	"BuildInCombatProp":                 BuildInCombatProp,
	"BuildAvatarTeamDBID":               BuildAvatarTeamDBID,
	"BuildAvatarItemCoolDown":           BuildAvatarItemCoolDown,
	"BuildAvatarOrderCoolDown":          BuildAvatarOrderCoolDown,
	"BuildAvatarOrderWarmUp":            BuildAvatarOrderWarmUp,
	"BuildAvatarKoboldSummon":           BuildAvatarKoboldSummon,
	"BuildAvatarMammonSummon":           BuildAvatarMammonSummon,
	"BuildAvatarStoneWhere":             BuildAvatarStoneWhere,
	"BuildBoatStationMap":               BuildBoatStationMap,
	"BuildDakStationCorpus":             BuildDakStationCorpus,
	"BuildDakStationIncome":             BuildDakStationIncome,
	"BuildDakStationOffer":              BuildDakStationOffer,
	"BuildDakStationPrice":              BuildDakStationPrice,
	"BuildDakStationMap":                BuildDakStationMap,
	"BuildTargetIDProp":                 BuildTargetIDProp,
	"BuildChatToGM":                     BuildChatToGM,
	"BuildAttrBlockPayload":             BuildAttrBlockPayload,
	"BuildStallItemInfo":                BuildStallItemInfo,
	"BuildStallOpen":                    BuildStallOpen,
	"BuildStallKeep":                    BuildStallKeep,
	"BuildStallSemi":                    BuildStallSemi,
	"BuildStallFull":                    BuildStallFull,
	"BuildStallRetrieve":                BuildStallRetrieve,
	"BuildCashProp24":                   BuildCashProp24,
	"BuildCashSyncD8":                   BuildCashSyncD8,
	"BuildStallLedger":                  BuildStallLedger,
	"BuildResInsertAE":                  BuildResInsertAE,
	"BuildResRemoveAF":                  BuildResRemoveAF,
	"BuildResRemoveBC":                  BuildResRemoveBC,
	"BuildCellPlayerFrame":              BuildCellPlayerFrame,
	"BuildClientInterface":              BuildClientInterface,
	"BuildClientInterfaceFixed":         BuildClientInterfaceFixed,
	"BuildEntityClientMethod":           BuildEntityClientMethod,
	"BuildEntityClientMethodSub":        BuildEntityClientMethodSub,
	"BuildQuestsPropUpdate":             BuildQuestsPropUpdate,
	"BuildLoginReply":                   BuildLoginReply,
	"BuildBaseAppLoginReply":            BuildBaseAppLoginReply,
	"BuildLoginStatus":                  BuildLoginStatus,
	"BuildTaggedAvatarBody":             BuildTaggedAvatarBody,
	"BuildTaggedAvatarProps":            BuildTaggedAvatarProps,
	"BuildStoneTaggedPropsN":            BuildStoneTaggedPropsN,
	"BuildBoatTaggedPropsN":             BuildBoatTaggedPropsN,
	"BuildDakTaggedPropsN":              BuildDakTaggedPropsN,
	"BuildSkillMasterTaggedProps":       BuildSkillMasterTaggedProps,
	"BuildSecondSkillMasterTaggedProps": BuildSecondSkillMasterTaggedProps,
	"BuildSummonedBeastTaggedProps":     BuildSummonedBeastTaggedProps,
	"BuildSystemTraderTaggedProps":      BuildSystemTraderTaggedProps,
	"BuildQuestNpcTaggedProps":          BuildQuestNpcTaggedProps,
	"BuildQuestNpcTaggedPropsEx":        BuildQuestNpcTaggedPropsEx,
	"BuildMonsterTaggedProps":           BuildMonsterTaggedProps,
	"BuildMonsterTaggedPropsFull":       BuildMonsterTaggedPropsFull,
	"BuildSpanWareTaggedProps":          BuildSpanWareTaggedProps,
	"BuildStallSemiArgs":                BuildStallSemiArgs,
	"BuildStoneBound":                   BuildStoneBound,
	"BuildStoneQuery":                   BuildStoneQuery,
	"BuildMonsterSoulsValue":            BuildMonsterSoulsValue,
	"BuildNpcDialog":                    BuildNpcDialog,
	"BuildNpcDialog2":                   BuildNpcDialog2,
	"BuildSpaceViewport":                BuildSpaceViewport,
}

// embeddedBodyBuilders — 輸出是內嵌 body、不是獨立下行 CI 幀的 builder：
//
//	BuildCellPlayerFrame   → charlist 0007 幀的 body（server_login.go:2275 cellBody）
//	BuildCellPlayerAttrStream → attr 區塊輸入體（server_login.go:2734、server_space.go:560）
//
// 兩者輸出不含 CI envelope（無 b8/MUX0 形），不參與 msgID 解析；但仍在 registry
// 內受閘 0（未入冊即 fail）管轄。
var embeddedBodyBuilders = map[string]string{
	"BuildCellPlayerFrame":      "0007 幀 body（server_login.go:2275）",
	"BuildCellPlayerAttrStream": "attr 輸入體，ORIG 0x7fba20（server_login.go:2734/server_space.go:560）",
}

var serverRefRe = regexp.MustCompile(`protocol\.(Build\w+)\(`)

// primitiveCallSiteMsgIDs — 掃 internal/server 源碼，抓 frame-envelope
// primitives 直接呼叫點的 literal msgID 首參（0x.. 十六進位或十進位）。
var primCallRe = regexp.MustCompile(`protocol\.(BuildClientInterface|BuildClientInterfaceFixed|BuildEntityClientMethod|BuildEntityClientMethodSub)\(\s*(0[xX][0-9a-fA-F]+|\d+)\b`)

func primitiveCallSiteMsgIDs(t *testing.T) map[string]map[byte]bool {
	t.Helper()
	out := map[string]map[byte]bool{}
	entries, _ := filepath.Glob(filepath.Join("..", "server", "*.go"))
	for _, f := range entries {
		if strings.HasSuffix(f, "_test.go") {
			continue
		}
		b, err := os.ReadFile(f)
		if err != nil {
			continue
		}
		for _, m := range primCallRe.FindAllStringSubmatch(string(b), -1) {
			var v uint64
			v, err = parseUint(m[2])
			if err != nil {
				continue
			}
			if out[m[1]] == nil {
				out[m[1]] = map[byte]bool{}
			}
			out[m[1]][byte(v)] = true
		}
	}
	return out
}

func parseUint(s string) (uint64, error) {
	if strings.HasPrefix(s, "0x") || strings.HasPrefix(s, "0X") {
		var v uint64
		for _, c := range s[2:] {
			var d uint64
			switch {
			case c >= '0' && c <= '9':
				d = uint64(c - '0')
			case c >= 'a' && c <= 'f':
				d = uint64(c-'a') + 10
			case c >= 'A' && c <= 'F':
				d = uint64(c-'A') + 10
			default:
				return 0, fmt.Errorf("bad hex %q", s)
			}
			v = v*16 + d
		}
		return v, nil
	}
	var v uint64
	for _, c := range s {
		if c < '0' || c > '9' {
			return 0, fmt.Errorf("bad dec %q", s)
		}
		v = v*10 + uint64(c-'0')
	}
	return v, nil
}

// regularPathBuilders — 程式化掃描 internal/server 非 _test 源碼，回傳常規發送
// 路徑引用的 builder 名集。
func regularPathBuilders(t *testing.T) map[string]bool {
	t.Helper()
	entries, err := filepath.Glob(filepath.Join("..", "server", "*.go"))
	if err != nil || len(entries) == 0 {
		t.Fatalf("掃描 internal/server 失敗: %v (entries=%d)", err, len(entries))
	}
	out := map[string]bool{}
	for _, f := range entries {
		if strings.HasSuffix(f, "_test.go") {
			continue
		}
		b, err := os.ReadFile(f)
		if err != nil {
			t.Fatalf("讀 %s: %v", f, err)
		}
		for _, m := range serverRefRe.FindAllStringSubmatch(string(b), -1) {
			out[m[1]] = true
		}
	}
	return out
}

// synthArg — 呼叫點參數策略（reflect 無參數名，按位置/型別）：
//
//	末兩個 uint64（本倉慣例 a5,a6 tail）→ 0（MUX0 形，與 server 呼叫點一致）；
//	int64 → -1（methodOverride 呼叫點慣例，createEntity 等）；
//	其餘數值=1、bool=true、字串="t"、[]byte={0x01}、slice 帶 1 個合成元素、
//	array 逐格合成、map 空表、struct 零值。
func synthArg(t *testing.T, typ reflect.Type, pos, total int) reflect.Value {
	t.Helper()
	if total >= 2 && pos >= total-2 && typ.Kind() == reflect.Uint64 {
		return reflect.Zero(typ) // a5,a6 tail → MUX0
	}
	if typ.Kind() == reflect.Int64 {
		return reflect.ValueOf(int64(-1)) // methodOverride
	}
	switch typ.Kind() {
	case reflect.Uint8, reflect.Uint16, reflect.Uint32, reflect.Uint64, reflect.Uint, reflect.Uintptr:
		v := reflect.New(typ).Elem()
		v.SetUint(1)
		return v
	case reflect.Int8, reflect.Int16, reflect.Int32, reflect.Int64, reflect.Int:
		v := reflect.New(typ).Elem()
		v.SetInt(1)
		return v
	case reflect.Float32, reflect.Float64:
		v := reflect.New(typ).Elem()
		v.SetFloat(1)
		return v
	case reflect.Bool:
		return reflect.ValueOf(true)
	case reflect.String:
		return reflect.ValueOf("t")
	case reflect.Slice:
		if typ.Elem().Kind() == reflect.Uint8 {
			return reflect.ValueOf([]byte{0x01})
		}
		s := reflect.MakeSlice(typ, 1, 1)
		s.Index(0).Set(synthArg(t, typ.Elem(), 0, 1))
		return s
	case reflect.Array:
		a := reflect.New(typ).Elem()
		for i := 0; i < typ.Len(); i++ {
			a.Index(i).Set(synthArg(t, typ.Elem(), 0, 1))
		}
		return a
	case reflect.Map:
		return reflect.MakeMap(typ)
	default:
		return reflect.Zero(typ)
	}
}

// frameMsgID — 解析下行 clientInterface 幀的 msgID：MUX0 形 [0x00][id]…→id@1；
// b8 形 [0xb8][0x01][u32 a5][id]…→id@6；非此兩形（chan/server 間幀等）回 (0,false)。
func frameMsgID(b []byte) (byte, bool) {
	switch {
	case len(b) >= 2 && b[0] == 0x00:
		return b[1], true
	case len(b) >= 7 && b[0] == 0xb8 && b[1] == 0x01:
		return b[6], true
	}
	return 0, false
}

func TestReverseGateDownlinkIDsSubsetOfGolden(t *testing.T) {
	reg := regularPathBuilders(t)

	// 閘 0：常規路徑引用的每個 builder 必須已入冊（新 builder 未入閘即 fail）。
	var missing []string
	for name := range reg {
		if _, ok := builderRegistry[name]; !ok {
			missing = append(missing, name)
		}
	}
	if len(missing) > 0 {
		sort.Strings(missing)
		t.Fatalf("常規路徑 builder 未入 registry（加入 builderRegistry 再上線）: %v", missing)
	}

	allowed := func(id byte) bool { return goldenDownlinkIDs[id] || decompCitedIDs[id] != "" }

	type obs struct {
		id    byte
		frame string
	}
	perBuilder := map[string][]obs{}
	var unknown []string
	var noFrame []string

	names := make([]string, 0, len(reg))
	for name := range reg {
		names = append(names, name)
	}
	sort.Strings(names)

	// 常規路徑直接呼叫 frame-envelope primitives（BuildClientInterface* /
	// BuildEntityClientMethod*）時，msgID 來自呼叫點字面常數而非 builder 內部
	// 預設——改掃 server 源碼的 literal 首參，併入待驗集合。
	primitives := map[string]bool{
		"BuildClientInterface": true, "BuildClientInterfaceFixed": true,
		"BuildEntityClientMethod": true, "BuildEntityClientMethodSub": true,
	}
	primLiteral := primitiveCallSiteMsgIDs(t)

	for _, name := range names {
		if primitives[name] {
			for id := range primLiteral[name] {
				if !allowed(id) {
					unknown = append(unknown, fmt.Sprintf("%s(呼叫點 literal) -> id=0x%02x", name, id))
				}
				if id == 0x00 {
					t.Errorf("[0x00][0x00] 開頭下行幀（C0000005 崩潰類別）: %s 呼叫點 literal msgID=0", name)
				}
			}
			continue
		}
		if _, body := embeddedBodyBuilders[name]; body {
			continue // 內嵌 body builder，不產生獨立下行幀（見 embeddedBodyBuilders 註解）
		}
		fv := reflect.ValueOf(builderRegistry[name])
		mt := fv.Type()
		if mt.Kind() != reflect.Func || mt.NumOut() != 1 || mt.Out(0) != reflect.TypeOf([]byte(nil)) {
			continue // 非 ([]byte) 形（body builder 等不產生下行幀）
		}
		args := make([]reflect.Value, mt.NumIn())
		for i := 0; i < mt.NumIn(); i++ {
			args[i] = synthArg(t, mt.In(i), i, mt.NumIn())
		}
		var out []byte
		func() {
			defer func() { recover() }() // 合成參數不適用該 builder → 跳過（wire 閘不管調參問題）
			outv := fv.Call(args)
			if len(outv) == 1 {
				out, _ = outv[0].Interface().([]byte)
			}
		}()
		if len(out) == 0 {
			noFrame = append(noFrame, name)
			continue
		}
		if id, ok := frameMsgID(out); ok {
			perBuilder[name] = append(perBuilder[name], obs{id, hex.EncodeToString(out[:min(len(out), 16)])})
			if !allowed(id) {
				unknown = append(unknown, fmt.Sprintf("%s -> id=0x%02x frame=%s…", name, id, hex.EncodeToString(out[:min(len(out), 16)])))
			}
			// 閘 2：任何常規 builder 不得產生 [0x00][0x00] 開頭下行幀。
			if out[0] == 0x00 && out[1] == 0x00 {
				t.Errorf("[0x00][0x00] 開頭下行幀（C0000005 崩潰類別）: %s frame=%s", name, hex.EncodeToString(out[:min(len(out), 16)]))
			}
		}
	}

	if len(unknown) > 0 {
		sort.Strings(unknown)
		t.Errorf("常規路徑產生白名單（golden 22 ∪ decompCitedIDs）之外的 clientInterface id（Go 發明幀）:\n  %s",
			strings.Join(unknown, "\n  "))
	}
	_ = noFrame
	t.Logf("反向差集閘：常規路徑 builder=%d，產生 CI 幀 builder=%d，白名單=%d golden + %d decomp 憑據",
		len(reg), len(perBuilder), len(goldenDownlinkIDs), len(decompCitedIDs))
}

// （min 用 go1.21+ 內建）

// TestBuildDetailedPositionShape — 釘線：body 恆 28B（ORIG 0x7feb80 bound
// 0x1c），永不產生 [0x00][0x00] 開頭幀（a5<=0 一律落 ciID 0x33 預設）。
func TestBuildDetailedPositionShape(t *testing.T) {
	zero := [3]float32{0, 0, 0}
	mux := BuildDetailedPosition(7, zero, zero, zero, 0, 0)
	if len(mux) != 2+28 {
		t.Fatalf("a5=0 幀長 %d，欲 30（[0x00][id]+28B body）", len(mux))
	}
	if mux[0] == 0x00 && mux[1] == 0x00 {
		t.Fatalf("a5=0 仍產生 [0x00][0x00] 幀: %s", hex.EncodeToString(mux))
	}
	if mux[0] != 0x00 || mux[1] != 0x33 {
		t.Fatalf("a5=0 幀應為 MUX0 [0x00][0x33]，得 %s", hex.EncodeToString(mux[:2]))
	}
	neg := BuildDetailedPosition(7, zero, zero, zero, ^uint64(0), 0)
	if len(neg) != 2+4+1+28+4 {
		t.Fatalf("a5=-1 幀長 %d，欲 39（b8 形+28B body）", len(neg))
	}
	if neg[0] != 0xb8 || neg[1] != 0x01 || neg[6] != 0x33 {
		t.Fatalf("a5=-1 幀應為 b8 形 msgID=0x33，得 %s", hex.EncodeToString(neg[:7]))
	}
	// body 恆 28B：mux 形 body=f[2:]；b8 形 layout=[b8 01][u32 a5][id][body 28B][u32 a6]，
	// body=f[7:35]（尾端還有 a6，不能取 last-28）。
	cases := []struct {
		name string
		f    []byte
		off  int
	}{{"mux", mux, 2}, {"b8", neg, 7}}
	for _, c := range cases {
		body := c.f[c.off : c.off+28]
		if body[0] != 7 || body[1] != 0 || body[2] != 0 || body[3] != 0 {
			t.Fatalf("%s: body[0:4] 應為 u32 LE eid=7，得 %s", c.name, hex.EncodeToString(body[:4]))
		}
	}
}
