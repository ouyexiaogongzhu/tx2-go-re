// server_statics.go — D10 (2026-12-20): ORIG space-1 AoI content ground truth.
//
// Source: capture/orig-live-20261218/orig_shop_world_entry.log (ORIG live
// world-entry capture, space 1), extracted by tools/gen_statics_d10.py into
// data/statics/space1.json. ORIG streamed 223 entities space-wide at world
// entry:
//
//	 65  fam 0x21 NPC           (= npcdata rows, matched by GBK nameHex)
//	 12  fam 0x20 驛站 stones    (永宁镇/冰心堂/... teleport points, u6=0x77)
//	  9  fam 0x30 界石 stones    (云轩/木渎/... ridge stones, u6=0x13, rid 4002+)
//	  1  fam 0x40 boatyard       (云雾仙, npcdata spawn=false row)
//	136  fam 0x11 monster-table town entities (汤贵/河神碑/蒙学馆/..., u6=0x61)
//
// The npcdata ledger alone gave storm=116 (m0v33) vs ORIG 223. This loader
// spawns the missing entities into the world and attaches the ORIG 0x0a run
// region bytes (real GBK name/title/look blobs) to matched NPC rows so the
// entry storm replays ORIG content byte-exact instead of stormBlob d3
// padding (m0v33 0x0a blob garbage).
package server

import (
	"encoding/binary"
	"encoding/json"
	"os"
	"path/filepath"
	"sort"
	"sync"
)

// stormNPC — entry-storm candidate (hoisted from autoEnterAfterCreate so
// docStormSkip/capStormMonsters can take it; entity-visibility-aoi
// 2026-12-30). fam = wire eid family byte<<16.
type stormNPC struct {
	o   *aoiEntry
	fam uint32
	u6  uint16
	d2  float64 // dist2(player, entry) — nearest-N cap for monsters
}

// stormMonsterCap caps fam-0x11 monsters in one entry storm at the nearest
// 128 rows (ORIG storm census 223 total / 136 monster-table town entities;
// m0v24-26 loader-freeze guard under the dense spawn ledger —
// tw2cluster-20261230 live=3253).
const stormMonsterCap = 128

// docStormEids — weids already carried by the entryReplay doc's storm pairs
// (0x0c attr rows / 0x0a avatarUpdates / 0x33 movers). D frame layout (ch=1,
// tail seq/echo/01 stripped by the capture): [ieId][payload…]. 0x0a: [00][b1]
// then eid u32 LE at bytes 3-6; 0x0c/0x33: eid u32 LE at bytes 1-4. The live
// storm skips these so a replayOnly entry never double-sends an entity pair.
func docStormEids(frames []entryReplayFrame) map[uint32]bool {
	out := map[uint32]bool{}
	for _, rf := range frames {
		if rf.Ch != 1 || len(rf.D) < 10 {
			continue
		}
		switch rf.D[:2] {
		case "0a":
			if len(rf.D) >= 14 {
				if b, err := hexBytes(rf.D[6:14]); err == nil && len(b) == 4 {
					out[binary.LittleEndian.Uint32(b)] = true
				}
			}
		case "0c", "33":
			if b, err := hexBytes(rf.D[2:10]); err == nil && len(b) == 4 {
				out[binary.LittleEndian.Uint32(b)] = true
			}
		}
	}
	return out
}

// capStormMonsters trims fam-0x11 monsters to the nearest stormMonsterCap
// rows (by d2), leaving non-monster candidates untouched.
func capStormMonsters(npcs []stormNPC) []stormNPC {
	idx := make([]int, 0, 8)
	for i, np := range npcs {
		if np.fam == 0x11 {
			idx = append(idx, i)
		}
	}
	if len(idx) <= stormMonsterCap {
		return npcs
	}
	sort.Slice(idx, func(a, b int) bool { return npcs[idx[a]].d2 < npcs[idx[b]].d2 })
	drop := map[int]bool{}
	for _, i := range idx[stormMonsterCap:] {
		drop[i] = true
	}
	kept := make([]stormNPC, 0, len(npcs)-len(drop))
	for i, np := range npcs {
		if !drop[i] {
			kept = append(kept, np)
		}
	}
	return kept
}

type staticsDoc struct {
	Space    uint32         `json:"space"`
	Count    int            `json:"count"`
	Entities []staticsEntry `json:"entities"`
}

type staticsEntry struct {
	Kind     string    `json:"kind"` // npc | static | monster
	Fam      uint32    `json:"fam"`
	U6       uint16    `json:"u6"`
	U20      uint32    `json:"u20"`
	Pos      []float64 `json:"pos"`
	Runs     string    `json:"runs"` // ORIG 0x0a run region, hex
	Rid      uint16    `json:"rid"`
	NameHex  string    `json:"nameHex"`
	RoleName string    `json:"roleName"`
}

var (
	staticsMu       sync.Mutex
	staticsDocs     = map[uint32]*staticsDoc{}
	staticsLoaded   bool
	staticsApplied  = map[uint32]bool{}
	staticsEnriched int
	staticsSpawnedN int
)

func loadStatics() {
	staticsMu.Lock()
	defer staticsMu.Unlock()
	if staticsLoaded {
		return
	}
	staticsLoaded = true
	root := os.Getenv("TW2_ROOT")
	if root == "" {
		root = "."
	}
	paths := []string{
		filepath.Join(root, "statics"),
		filepath.Join(root, "data", "statics"),
		"data/statics",
		"../data/statics",
	}
	for _, dir := range paths {
		ents, err := os.ReadDir(dir)
		if err != nil {
			continue
		}
		for _, fe := range ents {
			if fe.IsDir() || filepath.Ext(fe.Name()) != ".json" {
				continue
			}
			b, err := os.ReadFile(filepath.Join(dir, fe.Name()))
			if err != nil {
				continue
			}
			var doc staticsDoc
			if json.Unmarshal(b, &doc) != nil || doc.Space == 0 || len(doc.Entities) == 0 {
				continue
			}
			staticsDocs[doc.Space] = &doc
		}
		if len(staticsDocs) > 0 {
			break
		}
	}
}

// applySpaceStatics enriches ledger NPC rows with the ORIG storm record and
// spawns the ORIG-only population (stones, boatyard, monster-table town
// entities) once per space. Called after ensureNPCsSpawned has laid down the
// npcdata rows.
func (s *Server) applySpaceStatics(space uint32) {
	loadStatics()
	staticsMu.Lock()
	defer staticsMu.Unlock()
	if staticsApplied[space] {
		return
	}
	staticsApplied[space] = true
	doc := staticsDocs[space]
	if doc == nil {
		return
	}
	// Pass 1: enrich existing ledger NPC rows by GBK nameHex match (the 65
	// npcdata rows = ORIG fam-0x21 population).
	byHex := map[string]*staticsEntry{}
	for i := range doc.Entities {
		ent := &doc.Entities[i]
		if ent.Kind == "npc" && ent.NameHex != "" {
			byHex[ent.NameHex] = ent
		}
	}
	for _, o := range s.worldValues() {
		if o.SpaceID != space || o.Sess != nil {
			continue
		}
		if ent := byHex[o.NameHex]; ent != nil {
			o.StormFam = ent.Fam
			o.StormU6 = ent.U6
			o.StormU20 = ent.U20
			o.StormRid = ent.Rid
			if b, err := hexBytes(ent.Runs); err == nil {
				o.StormRuns = b
			}
			staticsEnriched++
		}
	}
	// Pass 2: spawn the ORIG-only population (stones, boatyard, monster-table
	// town entities) — everything whose nameHex no ledger row carries.
	for i := range doc.Entities {
		ent := &doc.Entities[i]
		if ent.Kind != "static" && ent.Kind != "monster" {
			continue
		}
		if len(ent.Pos) < 3 {
			continue
		}
		eid := s.avatarIDAlloc()
		var pos [3]float64
		for j := 0; j < 3; j++ {
			pos[j] = ent.Pos[j]
		}
		e := &aoiEntry{
			Key:           worldKey(eid, space),
			EID:           eid,
			WireEID:       eid,
			Name:          ent.RoleName,
			NameHex:       ent.NameHex,
			AppearanceHex: ent.NameHex,
			SpaceID:       space,
			Pos:           pos,
			Home:          pos,
			StormFam:      ent.Fam,
			StormU6:       ent.U6,
			StormU20:      ent.U20,
			StormRid:      ent.Rid,
		}
		if b, err := hexBytes(ent.Runs); err == nil {
			e.StormRuns = b
		}
		e.StormIn = true // D10: capture-replay spawn = ORIG live population
		s.worldSet(e.Key, e)
		if s.grid != nil {
			s.grid.noteCreated(e)
		}
		staticsSpawnedN++
	}
	slog.Printf("statics: space=%d enriched=%d spawned=%d (doc count=%d)",
		space, staticsEnriched, staticsSpawnedN, doc.Count)
}

// entryReplayFrames — golden-1222 world-entry segment (byte parity round 2,
// 2026-12-24). data/statics/golden1222-entry.json holds the ORIG capture
// segment verbatim (C2-rel (1390,3863]; atMs = C2rel−72). doc.space=0 keeps
// loadStatics (which scans every .json here) from treating it as a statics
// population. nil when the doc is absent (legacy synthesized storm path).
type entryReplayFrame struct {
	At int    `json:"at"`
	Ch int    `json:"ch"`
	D  string `json:"d"`
}

var (
	entryReplayMu     sync.Mutex
	entryReplayFound  bool
	entryReplayCached []entryReplayFrame
)

// entryReplayFrames retries until the doc exists (a failed probe must not be
// cached — the first world entry can precede the doc landing on disk).
func entryReplayFrames() []entryReplayFrame {
	entryReplayMu.Lock()
	defer entryReplayMu.Unlock()
	if entryReplayFound {
		return entryReplayCached
	}
	root := os.Getenv("TW2_ROOT")
	if root == "" {
		root = "."
	}
	paths := []string{
		filepath.Join(root, "statics", "golden1222-entry.json"),
		filepath.Join(root, "data", "statics", "golden1222-entry.json"),
		"data/statics/golden1222-entry.json",
		"../data/statics/golden1222-entry.json",
	}
	for _, p := range paths {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc struct {
			Space  int                `json:"space"`
			Frames []entryReplayFrame `json:"frames"`
		}
		if json.Unmarshal(b, &doc) != nil || doc.Space != 0 || len(doc.Frames) == 0 {
			continue
		}
		entryReplayCached = doc.Frames
		entryReplayFound = true
		slog.Printf("entryReplay: loaded %d frames from %s", len(entryReplayCached), p)
		break
	}
	if !entryReplayFound {
		slog.Printf("entryReplay: doc not found (root=%s cwd-d=data/statics probe failed)", root)
	}
	return entryReplayCached
}
