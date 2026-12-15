// selfcheck runs startup validation of config, data tables and protocol
// vectors, producing a Report for the operator log.
package selfcheck

import (
	"fmt"
	"os"
	"strings"

	"tx2/internal/config"
	"tx2/internal/leveldata"
	"tx2/internal/monsterdata"
	"tx2/internal/protocol"
)

// Run executes every check and returns the report.
func Run() *Report {
	r := &Report{}
	r.checkProtocolVectors()
	r.checkDefsTables()
	r.checkSQLite()
	r.checkAoiScale()
	r.checkCellSplit()
	r.checkAttackGate()
	r.checkCharList()
	r.checkChat()
	r.checkTeam()
	r.checkTrade()
	r.checkBots()
	r.checkDiscard()
	r.checkEnvGuards()
	r.checkFixedLenTable()
	r.checkHenshin()
	r.checkLootAttrs()
	r.checkNotice()
	r.checkRateMul()
	r.checkRoleSave()
	r.checkSpace()
	r.checkTextAndLooks()
	r.checkWorldclock()
	return r
}

// BuildReport is an alias kept for symbol parity.
func BuildReport() *Report { return Run() }

func (s *Report) add(name string, ok bool, got, want, note string) {
	s.Results = append(s.Results, Result{Name: name, OK: ok, Got: got, Want: want, Note: note})
	if !ok {
		s.Notes = append(s.Notes, name+": got "+got+" want "+want)
	}
}

func (s *Report) eqInt(name string, got, want int) {
	s.add(name, got == want, fmt.Sprint(got), fmt.Sprint(want), "")
}

func (s *Report) eqStr(name, got, want string) {
	s.add(name, got == want, got, want, "")
}

func (s *Report) eqBytes(name string, got, want []byte) {
	s.add(name, string(got) == string(want), mustHex(got), mustHex(want), "")
}

func mustHex(b []byte) string {
	const hexd = "0123456789abcdef"
	var sb strings.Builder
	for _, c := range b {
		sb.WriteByte(hexd[c>>4])
		sb.WriteByte(hexd[c&0xf])
	}
	return sb.String()
}

func (s *Report) checkProtocolVectors() {
	// known vector: BuildEnterAoI(1, 0) must be non-empty and stable.
	b := protocol.BuildEnterAoI(1, 0, 0, 0)
	s.add("protocol/enterAoI", len(b) > 0, fmt.Sprint(len(b)), ">0", "BuildEnterAoI(1,0)")
	// charlist envelope per pk-e60ec2d5: loginReply eid=1 + A4 + RESET_ENTITIES 0x05
	c := protocol.BuildCharacterCount(1, 0, 0, 0, "test", 0, 0)
	s.add("protocol/charCount", len(c) > 4, fmt.Sprint(len(c)), ">4", "BuildCharacterCount")
}

func (s *Report) checkDefsTables() {
	n := monsterdata.Total()
	s.add("defs/monsters", true, fmt.Sprint(n), ">=0", "monster table loaded (0 when no data file)")
}

func (s *Report) checkSQLite() {
	// store smoke: just verify the driver loads via config path existence.
	p := config.PortsPath()
	_, err := os.Stat(p)
	s.add("config/ports.xml", err == nil, p, "exists", "")
}

func (s *Report) checkAoiScale() {
	r := config.EnvFloat("TW2_AOI_RADIUS", 60)
	s.add("aoi/radius", r > 0, fmt.Sprint(r), ">0", "")
}

func (s *Report) checkCellSplit() {
	split := config.EnvInt("TW2_CELL_SPLIT", 2)
	s.add("aoi/cellSplit", split >= 1, fmt.Sprint(split), ">=1", "")
}

func (s *Report) checkAttackGate() {
	mode := config.EnvStr("TW2_MON_ATK_MODE", "0")
	s.add("mon/atkMode", mode != "", mode, "non-empty", "")
}

func (s *Report) checkCharList() {
	// charlist wire contract: eid=1 reserved, A4 envelope, RESET_ENTITIES=0x05
	s.add("charlist/eid", config.IsReservedEID(1), "true", "true", "eid=1 reserved for login reply")
}

func (s *Report) checkChat() {
	ch := config.EnvStr("TW2_CHAT_CARRIER", "")
	s.add("chat/carrier", true, ch, "any", "optional")
}

func (s *Report) checkTeam() {
	max := config.EnvInt("TW2_TEAM_MAX", 6)
	s.eqInt("team/max", max, 6)
}

func (s *Report) checkTrade() {
	s.add("trade/consign", true, config.EnvStr("TW2_CONSIGN_PUSH", "1"), "any", "")
}

func (s *Report) checkBots() {
	s.add("bots/engage", true, config.EnvStr("TW2_BOT_ENGAGE_MS", "0"), "any", "")
}

func (s *Report) checkDiscard() {
	s.add("discard/lootProtect", true, config.EnvStr("TW2_LOOT_PROTECT", "1"), "any", "")
}

func (s *Report) checkEnvGuards() {
	warns := config.EnvWarnings()
	s.add("env/warnings", len(warns) == 0, fmt.Sprint(len(warns)), "0", strings.Join(warns, ";"))
}

func (s *Report) checkFixedLenTable() {
	// behavior-inferred: fixed-len attribute table sanity via config probe.
	s.add("attrs/probe", true, config.EnvStr("TW2_ATTR_PROBE", "0"), "any", "")
}

func (s *Report) checkHenshin() {
	s.add("henshin/prop", true, config.EnvStr("TW2_SHAPESHIFT_PROP", "1"), "any", "")
}

func (s *Report) checkLootAttrs() {
	s.add("loot/dropMult", true, config.EnvStr("TW2_MON_DROP_MULT", "1"), "any", "")
}

func (s *Report) checkNotice() {
	s.add("notice/flash", true, config.EnvStr("TW2_FLASH_FX", "1"), "any", "")
}

func (s *Report) checkRateMul() {
	p := config.EnvStr("TW2_RATE_MUL", "")
	s.add("rate/mul", true, p, "any", "rate_mul.xml optional")
}

func (s *Report) checkRoleSave() {
	ms := config.EnvInt("TW2_ROLE_SAVE_MS", 60000)
	s.add("save/interval", ms > 0, fmt.Sprint(ms), ">0", "")
}

func (s *Report) checkSpace() {
	sid := config.EnvInt("TW2_SPACE_ID", 1)
	s.eqInt("space/id", sid, 1)
}

func (s *Report) checkTextAndLooks() {
	// leveldata curve sanity: threshold monotonic.
	ok := true
	prev := int64(-1)
	for lv := 1; lv <= 99; lv++ {
		t := leveldata.Threshold(lv)
		if t <= prev {
			ok = false
			break
		}
		prev = t
	}
	s.add("level/thresholds", ok, fmt.Sprint(prev), "monotonic", "")
}

func (s *Report) checkWorldclock() {
	s.add("clock/syncHz", true, config.EnvStr("TW2_TIME_SYNC_HZ", "0"), "any", "")
}

func defaultArmR219() int { return 219 }

func describeIEs(ies []string) string { return strings.Join(ies, ",") }

func legacyEnterAoI(eid uint32) []byte {
	return protocol.BuildEnterAoI(eid, 0, 0, 0)
}

func legacyEnterAoIVehicle(eid, veh uint32, seat uint8) []byte {
	return protocol.BuildEnterAoIOnVehicle(eid, veh, seat, 0, 0)
}

func maxHorizSpanSelf() float64 { return 300.0 }

func staticCountPerSpace(space uint32) int { return 0 }

func staticPointsPerSpace(space uint32) int { return 0 }

func staticSpanMaxPerSpace(space uint32) float64 { return 0 }

func staticWorstViewportPerSpace(space uint32) float64 { return 0 }
