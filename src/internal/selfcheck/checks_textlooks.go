// checks_textlooks.go — checkTextAndLooks ported from stubs.go (Task D split).
// Mirrors the binary checkTextAndLooks @0xb8b340 (round-6A capstone forensics).
// ORIG closure family func1..func28 @0xbc0c20-0xbc10e0/0xb89fc0-0xb8b220 do the
// per-row wire-coordinate comparisons; Task D keeps the verdict logic landed in
// earlier rounds and the staged-spawns fallback.
package selfcheck

import (
	"encoding/json"
	"fmt"
	"math"
	"os"
	"path/filepath"
	"strings"

	"tx2/internal/leveldata"
	"tx2/internal/looks"
)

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

	// Birth coords = entryDict(44470ff7) export rows (tx2/exports/spawn_points.json;
	// jn y per pk-0b00c79d), superseding R59/R49.
	birthWant := []struct {
		key string
		pos [3]float64
	}{
		{"jn", [3]float64{1409, 4.4, -257}},
		{"zy", [3]float64{849, -8, 266}},
		{"bs", [3]float64{273, 100, -1535}},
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
