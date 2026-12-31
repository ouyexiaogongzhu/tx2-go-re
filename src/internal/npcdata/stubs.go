// npcdata loads the NPC spawn tables (data/npc/*.json mapFile docs).
package npcdata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"strings"
	"sync"
)

var (
	mu      sync.RWMutex
	byID    = map[int]Spawn{}
	spaces  = map[uint32][]int{}
	baseTot int
	hellTot int
	questBySpawn = map[int]QuestSpawn{}
	questTot     int
	loaded       bool
)

func load() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	root := os.Getenv("TW2_ROOT")
	if root == "" {
		root = "."
	}
	dirs := []string{
		filepath.Join(root, "npc"),
		filepath.Join(root, "data", "npc"),
		"data/npc",
		"../data/npc",
	}
	for _, dir := range dirs {
		ents, err := os.ReadDir(dir)
		if err != nil {
			continue
		}
		for _, e := range ents {
			if e.IsDir() || !strings.HasSuffix(e.Name(), ".json") {
				continue
			}
			if e.Name() == "_index.json" || e.Name() == "balance_warnings.json" {
				continue
			}
			b, err := os.ReadFile(filepath.Join(dir, e.Name()))
			if err != nil {
				continue
			}
			loadInto(b, e.Name())
		}
		if len(byID) > 0 {
			break
		}
	}
	// ORIG npcdata--load.c @0x7ed2a0 merges two loadInto sources into one
	// map: the quest-NPC table (quest_npc_data.o + dawdler space14) is a
	// distinct source from the client guide export (q7-a114-fixspec 2.3).
	for _, p := range []string{
		filepath.Join(root, "npc_quest.json"),
		filepath.Join(root, "data", "npc_quest.json"),
		"../data/npc_quest.json",
		"data/npc_quest.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc struct {
			Spaces map[string][]QuestSpawn `json:"spaces"`
		}
		if json.Unmarshal(b, &doc) != nil || len(doc.Spaces) == 0 {
			continue
		}
		for space, rows := range doc.Spaces {
			sn := 0
			for _, c := range space {
				if c >= '0' && c <= '9' {
					sn = sn*10 + int(c-'0')
				}
			}
			for i := range rows {
				q := rows[i]
				if q.ID == 0 {
					continue
				}
				if _, dup := questBySpawn[q.ID]; dup {
					continue
				}
				questBySpawn[q.ID] = q
				questTot++
				spaces[uint32(sn)] = append(spaces[uint32(sn)], q.ID)
			}
		}
		break
	}
}

// QuestName returns the quest-NPC display name for a spawn id (quest table
// first; guide export remains the fallback via BySpawnID).
func QuestName(id int) (string, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	q, ok := questBySpawn[id]
	if !ok {
		return "", false
	}
	return q.Name, true
}

var spawnSeq int

func loadInto(b []byte, name string) {
	var doc struct {
		Map     string  `json:"map"`
		SpaceNo int     `json:"spaceNo"`
		Count   int     `json:"count"`
		Npc     []Spawn `json:"npc"`
	}
	if json.Unmarshal(b, &doc) != nil || len(doc.Npc) == 0 {
		var rows []Spawn
		if json.Unmarshal(b, &rows) != nil {
			return
		}
		doc.Npc = rows
	}
	for i := range doc.Npc {
		s := doc.Npc[i]
		if !validateEntity(s.EntityType) {
			continue
		}
		if s.ID == 0 {
			s.ID = s.ClientIndex
		}
		if s.ID == 0 {
			s.ID = i + 1
		}
		// clientIndex is not unique across a map (dups collapsed 66 rows into
		// 18 buckets): on collision mint a synthetic unique key.
		for {
			if _, dup := byID[s.ID]; !dup {
				break
			}
			spawnSeq++
			s.ID = 1000000 + spawnSeq
		}
		byID[s.ID] = s
		if doc.SpaceNo > 0 {
			spaces[uint32(doc.SpaceNo)] = append(spaces[uint32(doc.SpaceNo)], s.ID)
		}
		if doc.SpaceNo == 17 {
			hellTot++
		} else {
			baseTot++
		}
	}
}

func validateEntity(entity string) bool {
	// behavior-inferred: only entity types the client knows render.
	switch entity {
	case "", "Npc", "npc", "SpanWare", "Boat", "Stall", "QuestNpc", "SystemTrader":
		return true
	}
	return !strings.HasPrefix(entity, "Unknown")
}

// BySpawnID returns the spawn row for id.
func BySpawnID(id int) (Spawn, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	s, ok := byID[id]
	return s, ok
}

// Spaces returns spawn ids grouped per server space number.
func Spaces() map[uint32][]int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	out := map[uint32][]int{}
	for k, v := range spaces {
		out[k] = append([]int(nil), v...)
	}
	return out
}

// BaseTotal returns the number of non-hell NPC spawns loaded.
func BaseTotal() int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return baseTot
}

// HellTotal returns the number of hell-space (17) NPC spawns loaded.
func HellTotal() int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return hellTot
}

// Total returns all loaded NPC spawns.
func Total() int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return len(byID)
}
