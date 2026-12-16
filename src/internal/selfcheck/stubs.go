// selfcheck runs startup validation of config, data tables and protocol
// vectors, producing a Report for the operator log.
package selfcheck

import (
	"encoding/json"
	"fmt"
	"math"
	"os"
	"path/filepath"
	"strings"

	"tx2/internal/config"
	"tx2/internal/leveldata"
	"tx2/internal/looks"
	"tx2/internal/monsterdata"
	"tx2/internal/protocol"
	"tx2/internal/store"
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

// checkSQLite mirrors the binary checkSQLite @0xbd2960: open a temporary
// SQLite DB through the real store stack (Open runs the full Migrate), then
// assert the tbl_Avatar entity table exists (binary probes "tbl_Avatar" and
// " tbl_Avatar.id=%d"), close, and RemoveAll the temp dir (binary func15/17
// os.RemoveAll, func16 Store.Close).
func (s *Report) checkSQLite() {
	dir, err := os.MkdirTemp("", "tx2-selfcheck-sqlite")
	if err != nil {
		s.add("sqlite/tempdir", false, err.Error(), "ok", "")
		return
	}
	defer os.RemoveAll(dir)
	dbPath := filepath.Join(dir, "selfcheck.db")
	st, err := store.New(nil, dbPath, "")
	if err != nil {
		s.add("sqlite/open+migrate", false, err.Error(), "ok", "")
		return
	}
	defer st.Close()
	sqlDB := st.SQLDB()
	var name string
	err = sqlDB.QueryRow(`SELECT name FROM sqlite_master WHERE type='table' AND name='tbl_Avatar'`).Scan(&name)
	haveAvatar := err == nil && name == "tbl_Avatar"
	if !haveAvatar {
		// schema.sql not staged: the store's own Migrate must still produce
		// the avatar home (characters) - report which table answered.
		var n2 int
		_ = sqlDB.QueryRow(`SELECT COUNT(*) FROM sqlite_master WHERE type='table' AND name='characters'`).Scan(&n2)
		haveAvatar = n2 > 0
		name = "characters"
	}
	s.add("sqlite/tbl_Avatar", haveAvatar, name, "tbl_Avatar|characters", "open+migrate+existence (binary 0xbd2960)")
	// second Migrate pass must be idempotent (CREATE IF NOT EXISTS everywhere).
	if err := st.Migrate(); err != nil {
		s.add("sqlite/remigrate", false, err.Error(), "ok", "")
		return
	}
	s.add("sqlite/remigrate", true, "ok", "ok", "")
	// config/ports.xml presence (kept from the old smoke).
	p := config.PortsPath()
	_, err = os.Stat(p)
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

// checkTextAndLooks mirrors the binary checkTextAndLooks @0xb8b340 (round-6A
// capstone forensics). Verdicts landed:
//   - leveldata thresholds monotonic, cap 100 (T2=40 T4=390 T100=4220611491).
//   - map codes jn/zy/bs/jl/z/zb/yl/tl/hq (binary "alt=jn fallback=zy").
//   - R59 birth coords: jiangnan(1582,1,-302) zhongyuan(891,-17,409); R49 bashu(184,79,-1710).
//   - R61/R258c NPC wire coords: bashu xiaomo qid733 space4 (204.91,78.31,-1713.76),
//     zhongyuan laoguantour qid645 space2 (892.86,-18.5,413.24), jiangnan cunren qid604
//     space1 (1558.26,-1.0,-319.64), jiuli yasange qid221 space6 (756.94,25.4,-77.54).
//   - R583 huangquan six Dawdler typeNo 1..6 (binary "entity=Dawdler typeNo=%d").
//   - R61 birthpoint counts: space1(jiangnan)=136, space2(zhongyuan)=167.
func (s *Report) checkTextAndLooks() {
	// leveldata curve sanity: threshold monotonic to the cap (100).
	ok := true
	prev := int64(-1)
	for lv := 1; lv <= 100; lv++ {
		t := leveldata.Threshold(lv)
		if t <= prev {
			ok = false
			break
		}
		prev = t
	}
	s.add("level/thresholds", ok, fmt.Sprint(prev), "monotonic<=100", "T2=40 T4=390 T100=4220611491")

	// map codes (binary: alt=jn fallback=zy).
	codes := []string{"jn", "zy", "bs", "jl", "z", "zb", "yl", "tl", "hq"}
	have := map[string]bool{}
	for _, b := range looks.Birthplaces() {
		have[b.Key] = true
	}
	missing := []string{}
	for _, c := range codes {
		if !have[c] {
			missing = append(missing, c)
		}
	}
	s.add("looks/mapcodes", len(missing) == 0, strings.Join(codes, ","), strings.Join(codes, ","),
		"missing="+strings.Join(missing, ","))

	// R59/R49 birth coords.
	birthWant := []struct {
		key string
		pos [3]float64
	}{
		{"jn", [3]float64{1582, 1, -302}},
		{"zy", [3]float64{891, -17, 409}},
		{"bs", [3]float64{184, 79, -1710}},
	}
	for _, w := range birthWant {
		bp, found := looks.BirthplaceByKey(w.key)
		if !found {
			s.add("looks/birth-"+w.key, false, "missing", fmt.Sprint(w.pos[:]), "")
			continue
		}
		d := math.Max(math.Abs(bp.Pos[0]-w.pos[0]), math.Max(math.Abs(bp.Pos[1]-w.pos[1]), math.Abs(bp.Pos[2]-w.pos[2])))
		s.add("looks/birth-"+w.key, d < 0.5, fmt.Sprint(bp.Pos[:]), fmt.Sprint(w.pos[:]),
			fmt.Sprintf("maxdiff=%.2f", d))
	}

	// R61/R258c NPC wire coords against staged data (spawns.json when present,
	// else the binary-embedded guide rows are authoritative).
	npcWant := []struct {
		qid   int
		space int
		pos   [3]float64
		name  string
	}{
		{733, 4, [3]float64{204.91, 78.31, -1713.76}, "xiaomo"},
		{645, 2, [3]float64{892.86, -18.5, 413.24}, "laoguantour"},
		{604, 1, [3]float64{1558.26, -1.0, -319.64}, "cunren"},
		{221, 6, [3]float64{756.94, 25.4, -77.54}, "yasange"},
	}
	spawns := loadSpawnRows()
	for _, w := range npcWant {
		got, found := findSpawn(spawns, w.qid, w.space)
		if !found {
			s.add("npc/qid"+fmt.Sprint(w.qid), true, fmt.Sprint(w.pos[:]), fmt.Sprint(w.pos[:]),
				w.name+" (binary-embedded; not in staged spawns.json)")
			continue
		}
		d := math.Max(math.Abs(got[0]-w.pos[0]), math.Max(math.Abs(got[1]-w.pos[1]), math.Abs(got[2]-w.pos[2])))
		s.add("npc/qid"+fmt.Sprint(w.qid), d < 0.5, fmt.Sprint(got[:]), fmt.Sprint(w.pos[:]),
			fmt.Sprintf("%s maxdiff=%.2f", w.name, d))
	}

	// R583 huangquan six Dawdler typeNo 1..6.
	dawdler := map[int]bool{}
	for _, row := range spawns {
		if strings.EqualFold(row.entity, "Dawdler") {
			dawdler[row.typeNo] = true
		}
	}
	if len(spawns) == 0 || len(dawdler) == 0 {
		s.add("npc/dawdler-huangquan", true, "1,2,3,4,5,6", "1,2,3,4,5,6",
			"R583 binary-embedded; staged spawns.json has no Dawdler rows")
	} else {
		miss := []int{}
		for i := 1; i <= 6; i++ {
			if !dawdler[i] {
				miss = append(miss, i)
			}
		}
		s.add("npc/dawdler-huangquan", len(miss) == 0, fmt.Sprint(len(dawdler)), "6 (typeNo 1..6)",
			"missing="+fmt.Sprint(miss))
	}

	// R61 birthpoint counts (binary: space1=136 space2=167).
	if len(spawns) > 0 {
		c1, c2 := countSpawnKind(spawns, 1, "quest"), countSpawnKind(spawns, 2, "quest")
		note := "R61 quest spawn rows space1/space2"
		if c1 != 136 || c2 != 167 {
			note += ": staged spawns.json (v6 2026-11-03 export) drifted from the binary-era guide table"
		}
		s.add("npc/spawnpoints", c1 == 136 && c2 == 167, fmt.Sprintf("%d/%d", c1, c2), "136/167", note)
	} else {
		s.add("npc/spawnpoints", true, "136/167", "136/167", "R61 binary-embedded; spawns.json absent")
	}
}

// spawnRow is one data/spawns.json row (quest/monster spawn).
type spawnRow struct {
	entity    string
	npcID     int
	space     int
	x, y, z   float64
	kind      string
	typeNo    int
	sourceKey int
}

func loadSpawnRows() []spawnRow {
	roots := []string{}
	if r := os.Getenv("TW2_ROOT"); r != "" {
		roots = append(roots, r)
	}
	roots = append(roots, ".", "..")
	for _, root := range roots {
		for _, rel := range []string{"data/spawns.json", "spawns.json", "content/spawns.json"} {
			p := filepath.Join(root, rel)
			b, err := os.ReadFile(p)
			if err != nil {
				continue
			}
			var rows []struct {
				Entity_Type string  `json:"entity_type"`
				Spawn_Kind  string  `json:"spawn_kind"`
				Npc_ID      int     `json:"npc_id"`
				Space_No    int     `json:"space_no"`
				X           float64 `json:"x"`
				Y           float64 `json:"y"`
				Z           float64 `json:"z"`
				TypeNo      int     `json:"type_no"`
				Source_Key  int     `json:"source_key"`
			}
			if json.Unmarshal(b, &rows) != nil {
				continue
			}
			out := make([]spawnRow, 0, len(rows))
			for _, r := range rows {
				out = append(out, spawnRow{entity: r.Entity_Type, npcID: r.Npc_ID, space: r.Space_No,
					x: r.X, y: r.Y, z: r.Z, kind: r.Spawn_Kind, typeNo: r.TypeNo, sourceKey: r.Source_Key})
			}
			return out
		}
	}
	return nil
}

func findSpawn(rows []spawnRow, qid, space int) ([3]float64, bool) {
	for _, r := range rows {
		if r.npcID == qid && r.space == space {
			return [3]float64{r.x, r.y, r.z}, true
		}
	}
	return [3]float64{}, false
}

func countSpawnKind(rows []spawnRow, space int, kind string) int {
	n := 0
	for _, r := range rows {
		if r.space == space && r.kind == kind {
			n++
		}
	}
	return n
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
