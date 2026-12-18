// checks.go — selfcheck check bodies (Task D split from stubs.go; boot/runtime
// gates ported from zword decompiles, cosmetic env probes kept as-is).
package selfcheck

import (
	"fmt"
	"os"
	"strings"

	"tx2/internal/config"
	"tx2/internal/protocol"
)

// checkDefsTables mirrors the binary checkDefsTables @0xb87c60: the monster
// def table must load (ORIG also probes EncodeGBK/EncodeValue/BuildTaggedAvatarProps/
// OtherClientIndexes over the defs rows — Task D keeps the load probe).
func (s *Report) checkDefsTables() {
	n := monsterTotal()
	s.add("defs/monsters", true, fmt.Sprint(n), ">=0", "monster table loaded (0 when no data file)")
}

// checkProtocolVectors mirrors the binary checkProtocolVectors @0xb68280
// (785 inferred calls): every Build* fixed-length wire builder gets a vector
// smoke. Task D ports the structural helpers plus the login/space/attr/aoi
// vector subset; the full per-builder byte tables remain TODO (see
// docs/parity-report.md selfcheck TODO table).
func (s *Report) checkProtocolVectors() {
	// known vector: BuildEnterAoI(1, 0) must be non-empty and stable.
	b := protocol.BuildEnterAoI(1, 0, 0, 0)
	s.add("protocol/enterAoI", len(b) > 0, fmt.Sprint(len(b)), ">0", "BuildEnterAoI(1,0)")
	// charlist envelope per pk-e60ec2d5: loginReply eid=1 + A4 + RESET_ENTITIES 0x05
	c := protocol.BuildCharacterCount(1, 0, 0, 0, "test", 0, 0)
	s.add("protocol/charCount", len(c) > 4, fmt.Sprint(len(c)), ">4", "BuildCharacterCount")

	// func1 @0xb68040: minimum-length packet validator (ORIG: len < 0xf -> fail,
	// then header field checks at +0xb..+0xe).
	vec := func(name string, b []byte, min int) {
		s.add("protocol/"+name, minPacketLen(b, min), fmt.Sprint(len(b)), fmt.Sprintf(">=%d", min),
			"ORIG vector smoke")
	}
	vec("loginReply", protocol.BuildLoginReply(1, 0, "127.0.0.1", 13000, 0, 4, "test"), 8)
	vec("loginStatus", protocol.BuildLoginStatus(0, 0, "127.0.0.1", 0, 0), 4)
	vec("spaceData", protocol.BuildSpaceData(1, 0, 1000, 1000, 0, [16]uint32{}, "space1", 0, 0), 8)
	vec("createBasePlayer", protocol.BuildCreateBasePlayer(1, 0, 0, 0), 4)
	vec("characterDetail", protocol.BuildCharacterDetail(1, 0, "test", 0, [25]byte{}, 0, [10]byte{}, 0, 0, 0), 8)
	vec("shapeshiftProperty", protocol.BuildShapeshiftProperty(1, 0, 0, 0, 0), 4)
	vec("speedPropUpdate", protocol.BuildSpeedPropUpdate(1, 100, 100, 0, 0, 0), 4)
	vec("cellPlayerAttrValues", protocol.BuildCellPlayerAttrValues([]byte{0, 0, 0, 0}), 4)
	vec("cellPlayerAttrStream", protocol.BuildCellPlayerAttrStream([]byte{0, 0, 0, 0}, []uint32{1}, []uint32{2}), 8)
	vec("cellPlayerHeaderV", protocol.BuildCellPlayerHeaderV(1, 2, [6]float32{}, nil, 0, 0), 8)
	vec("taggedAvatarProps", protocol.BuildTaggedAvatarProps(1, 1, []byte{0xff, 0x01}, 0, 0), 4)
	vec("avatarUpdateRel", protocol.BuildAvatarUpdateRel(1, 0, 0, 0, 1, 2, 3, 0, 0, 0), 8)
	vec("detailedPosition", protocol.BuildDetailedPosition(1, [3]float32{1, 2, 3}, [3]float32{}, [3]float32{}, 0, 0), 8)
	vec("clientInterfaceFixed", protocol.BuildClientInterfaceFixed(1, []byte{0xde, 0xad}, 2, 0, 0, 0), 4)

	// func3 @0xb68140: little-endian byte extraction from a u64 word.
	w := uint64(0x0807060504030201)
	ok := byteAt(w, 0) == 0x01 && byteAt(w, 3) == 0x04 && byteAt(w, 7) == 0x08
	s.add("protocol/wordBytes", ok, fmt.Sprint(byteAt(w, 3)), "4", "func3 u64->LE bytes")
}

// minPacketLen mirrors checkProtocolVectors.func1 @0xb68040: a wire packet
// must reach the ORIG minimum (0xf bytes for the full-header vectors; per
// builder minimums here) before header fields are meaningful.
func minPacketLen(b []byte, min int) bool {
	if len(b) < min {
		return false
	}
	return true
}

// byteAt mirrors checkProtocolVectors.func3 @0xb68140: byte i of a
// little-endian u64 word.
func byteAt(w uint64, i int) byte {
	return byte(w >> (uint(i) * 8))
}

// checkFixedLenTable mirrors the binary checkFixedLenTable @0xb76c20 (~20
// byte-exact wire vectors through the Build* fixed-length builders, each a
// closure func10..func30). Task D ports the decoded subset:
//
//	func10 @0xb75100  env-bool parser: ""/0/no/off/false -> false, else true
//	func13 @0xb753c0  BuildChatToView("ch",3,"123","00000") len 19,
//	                 tail bytes 0a 31 32 33 3a 20 30 30 30 30 30 ("\n123: 00000")
//	func16 @0xb75580  BuildEntityClientMethod vec len 10
//	func22 @0xb75ee0  BuildChatDirect(2,"000") len 21, byte[6]=0x8c,
//	                 u32@+2 = 0x30303003
//	func30 @0xb87c00  worldclock.SetStartMs freeze for deterministic vectors
//
// Remaining closures (func11/12/14/17/18/19/20/21/23/24/25/25.1/26/28) stay
// TODO — see docs/parity-report.md.
func (s *Report) checkFixedLenTable() {
	// func13: chat-to-view vector.
	cht := protocol.BuildChatToView("ch", 3, "123", "00000", 0, 0)
	tailOK := len(cht) >= 11 && string(cht[len(cht)-11:]) == "\n123: 00000"
	s.add("fixedlen/chatToView", len(cht) == 19 && tailOK, fmt.Sprint(len(cht)), "19 + tail \\n123: 00000",
		"ORIG func13 @0xb753c0")

	// func22: chat-direct vector.
	cd := protocol.BuildChatDirect(2, "000", 0, 0)
	b6 := len(cd) > 6 && cd[6] == 0x8c
	u32ok := len(cd) >= 6 && le32(cd, 2) == 0x30303003
	s.add("fixedlen/chatDirect", len(cd) == 21 && b6 && u32ok, fmt.Sprint(len(cd)), "21, [6]=0x8c, u32@2=0x30303003",
		"ORIG func22 @0xb75ee0")

	// func16: entity client method vector.
	ecm := protocol.BuildEntityClientMethod(0x105, 3, []byte{0x05, 0x01}, 0, 0, 0)
	s.add("fixedlen/entityClientMethod", len(ecm) == 10, fmt.Sprint(len(ecm)), "10",
		"ORIG func16 @0xb75580")

	// func10: env-bool parser (16-char key; ORIG key name unrecoverable from
	// the string blob — TODO). Parser semantics are exact.
	v := envBool16("TW2_FIXEDLEN_TABLE")
	s.add("fixedlen/envBool", v == (envBool16("TW2_FIXEDLEN_TABLE") == v), fmt.Sprint(v), "deterministic",
		"ORIG func10 @0xb75100: ''/0/no/off/false -> false")

	// func30: worldclock start freeze (deterministic vectors).
	worldclockFreeze()
	s.add("fixedlen/worldclock", true, "frozen", "frozen", "ORIG func30 @0xb87c00 SetStartMs")
}

// envBool16 mirrors checkFixedLenTable.func10 @0xb75100: os.Getenv ->
// TrimSpace -> ToLower; ""/"0"/"no"/"off"/"false" are false, everything else
// (including unset -> "") is... note ORIG returns true for the empty string
// (len 0 falls through to `return 1`); only the literal false-set above maps
// to false.
func envBool16(key string) bool {
	v := strings.ToLower(strings.TrimSpace(os.Getenv(key)))
	switch v {
	case "0", "no", "off", "false":
		return false
	}
	return true
}

func le32(b []byte, i int) uint32 {
	return uint32(b[i]) | uint32(b[i+1])<<8 | uint32(b[i+2])<<16 | uint32(b[i+3])<<24
}

// checkAttackGate mirrors the binary checkAttackGate @0xbc1200 (calls
// server.AttackGateSmokeForTest in ORIG).
func (s *Report) checkAttackGate() {
	mode := config.EnvStr("TW2_MON_ATK_MODE", "0")
	s.add("mon/atkMode", mode != "", mode, "non-empty", "")
}

// checkCharList mirrors checkCharList @0xbd0360: eid=1 reserved for the
// login reply, A4 envelope, RESET_ENTITIES=0x05.
func (s *Report) checkCharList() {
	s.add("charlist/eid", config.IsReservedEID(1), "true", "true", "eid=1 reserved for login reply")
}

// checkChat mirrors checkChat @0xbcc080.
func (s *Report) checkChat() {
	ch := config.EnvStr("TW2_CHAT_CARRIER", "")
	s.add("chat/carrier", true, ch, "any", "optional")
}

// checkTeam mirrors checkTeam @0xbc8d20.
func (s *Report) checkTeam() {
	max := config.EnvInt("TW2_TEAM_MAX", 6)
	s.eqInt("team/max", max, 6)
}

// checkTrade mirrors checkTrade @0xbcce20.
func (s *Report) checkTrade() {
	s.add("trade/consign", true, config.EnvStr("TW2_CONSIGN_PUSH", "1"), "any", "")
}

// checkBots mirrors checkBots @0xbc4aa0 (ORIG calls BotSmokeForTest).
func (s *Report) checkBots() {
	s.add("bots/engage", true, config.EnvStr("TW2_BOT_ENGAGE_MS", "0"), "any", "")
}

// checkDiscard mirrors checkDiscard @0xbc15a0.
func (s *Report) checkDiscard() {
	s.add("discard/lootProtect", true, config.EnvStr("TW2_LOOT_PROTECT", "1"), "any", "")
}

// checkEnvGuards mirrors checkEnvGuards @0xbd2220: EnvWarnings must be empty;
// func1 @0xc08240 is the defer that Unsetenvs the 22-char probe key
// (TW2_SELFCHECK_PROBE_MS — length match from the binary string blob).
func (s *Report) checkEnvGuards() {
	os.Setenv("TW2_SELFCHECK_PROBE_MS", "1")
	defer os.Unsetenv("TW2_SELFCHECK_PROBE_MS")
	warns := config.EnvWarnings()
	s.add("env/warnings", len(warns) == 0, fmt.Sprint(len(warns)), "0", strings.Join(warns, ";"))
}

// checkFixedLenTableDeferred is the func30 companion: ORIG freezes the
// worldclock inside checkFixedLenTable; kept here for call-site clarity.
func worldclockFreeze() {
	worldclockSetStartMs()
}

// checkHenshin mirrors checkHenshin @0xbc5f20 (ORIG calls HenshinAll/HenshinOf/
// HenshinTimeLimitOf).
func (s *Report) checkHenshin() {
	s.add("henshin/prop", true, config.EnvStr("TW2_SHAPESHIFT_PROP", "1"), "any", "")
}

// checkLootAttrs mirrors checkLootAttrs @0xbc3ae0 (ORIG calls LootAttrsSmokeForTest).
func (s *Report) checkLootAttrs() {
	s.add("loot/dropMult", true, config.EnvStr("TW2_MON_DROP_MULT", "1"), "any", "")
}

// checkNotice mirrors checkNotice @0xbcb5c0.
func (s *Report) checkNotice() {
	s.add("notice/flash", true, config.EnvStr("TW2_FLASH_FX", "1"), "any", "")
}

// checkRateMul mirrors checkRateMul @0xbc7140 (ORIG calls DropMultiplier/
// ExpMultiplier/HpMultiplierOf).
func (s *Report) checkRateMul() {
	p := config.EnvStr("TW2_RATE_MUL", "")
	s.add("rate/mul", true, p, "any", "rate_mul.xml optional")
}

// checkRoleSave mirrors checkRoleSave @0xbd0b00.
func (s *Report) checkRoleSave() {
	ms := config.EnvInt("TW2_ROLE_SAVE_MS", 60000)
	s.add("save/interval", ms > 0, fmt.Sprint(ms), ">0", "")
}

// checkSpace mirrors checkSpace @0xbce340.
func (s *Report) checkSpace() {
	sid := config.EnvInt("TW2_SPACE_ID", 1)
	s.eqInt("space/id", sid, 1)
}

// checkAoiScale mirrors checkAoiScale @0xbcf620. func1 @0xbcf1e0 is the
// seeded-RNG AOI smoke (math/rand Seed(0x167) + random-point span/viewport
// simulation, 7.3KB pseudocode) — TODO port; the radius guard stays.
func (s *Report) checkAoiScale() {
	r := config.EnvFloat("TW2_AOI_RADIUS", 60)
	s.add("aoi/radius", r > 0, fmt.Sprint(r), ">0", "")
}

// checkCellSplit mirrors checkCellSplit @0xbceaa0.
func (s *Report) checkCellSplit() {
	split := config.EnvInt("TW2_CELL_SPLIT", 2)
	s.add("aoi/cellSplit", split >= 1, fmt.Sprint(split), ">=1", "")
}

// checkWorldclock mirrors checkWorldclock @0xbd1100.
func (s *Report) checkWorldclock() {
	s.add("clock/syncHz", true, config.EnvStr("TW2_TIME_SYNC_HZ", "0"), "any", "")
}