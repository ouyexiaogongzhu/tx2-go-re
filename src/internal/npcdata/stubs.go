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
	loaded  bool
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
