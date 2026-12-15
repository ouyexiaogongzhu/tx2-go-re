// monsterdata loads the monster table + prototype/doc skill rows.
package monsterdata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sync"
)

var (
	mu        sync.RWMutex
	monsters  = map[int]*Monster{}
	docSkills = map[int]DocSkillRow{}
	protoSk   = map[int]ProtoSkillRow{}
	loaded    bool
)

func init() { load() }

func load() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	root := os.Getenv("TX2_ROOT")
	if root == "" {
		root = "."
	}
	readJSON := func(paths []string, dst interface{}) bool {
		for _, p := range paths {
			if p == "" {
				continue
			}
			b, err := os.ReadFile(p)
			if err != nil {
				continue
			}
			if json.Unmarshal(b, dst) == nil {
				return true
			}
		}
		return false
	}
	// monster table
	var rows []Monster
	readJSON([]string{
		filepath.Join(root, "monsters.json"),
		filepath.Join(root, "data", "monsters.json"),
		"data/monsters.json",
		"exports/monsters.json",
	}, &rows)
	for i := range rows {
		m := rows[i]
		monsters[m.ID] = &m
	}
	loadDocSkills()
	loadProtoSkills()
}

func loadDocSkills() {
	root := dataRoot()
	var doc map[string]DocSkillRow
	if readJSONFile([]string{
		filepath.Join(root, "monster_skills.json"),
		filepath.Join(root, "data", "monster_skills.json"),
		"exports/monster_skills.json",
	}, &doc) {
		for k, v := range doc {
			var id int
			for _, c := range k {
				if c < '0' || c > '9' {
					id = -1
					break
				}
				id = id*10 + int(c-'0')
			}
			if id >= 0 {
				docSkills[id] = v
			}
		}
	}
}

func loadProtoSkills() {
	root := dataRoot()
	var doc map[string]ProtoSkillRow
	if readJSONFile([]string{
		filepath.Join(root, "monster_protos.json"),
		filepath.Join(root, "data", "monster_protos.json"),
		"exports/monster_protos.json",
	}, &doc) {
		for k, v := range doc {
			var id int
			for _, c := range k {
				if c < '0' || c > '9' {
					id = -1
					break
				}
				id = id*10 + int(c-'0')
			}
			if id >= 0 {
				protoSk[id] = v
			}
		}
	}
}

func readJSONFile(paths []string, dst interface{}) bool {
	for _, p := range paths {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		if json.Unmarshal(b, dst) == nil {
			return true
		}
	}
	return false
}

func dataRoot() string {
	if r := os.Getenv("TX2_ROOT"); r != "" {
		return r
	}
	return "."
}

// All returns every loaded monster (may be empty when no data file exists).
func All() []*Monster {
	mu.RLock()
	defer mu.RUnlock()
	out := make([]*Monster, 0, len(monsters))
	for _, m := range monsters {
		out = append(out, m)
	}
	return out
}

// Get returns the monster row for id.
func Get(id int) (*Monster, bool) {
	mu.RLock()
	defer mu.RUnlock()
	m, ok := monsters[id]
	return m, ok
}

// ProtoSkills returns the prototype skill row for a monster id.
func ProtoSkills(id int) (ProtoSkillRow, bool) {
	mu.RLock()
	defer mu.RUnlock()
	r, ok := protoSk[id]
	return r, ok
}

// Total returns the number of loaded monsters.
func Total() int {
	mu.RLock()
	defer mu.RUnlock()
	return len(monsters)
}

// EffStar returns the effective star rating (star + strong mark bonus).
// behavior-inferred: strong_mark adds 1 star for elite variants.
func (s *Monster) EffStar() int {
	st := s.Star
	if s.StrongMark > 0 {
		st++
	}
	if st < 0 {
		st = 0
	}
	return st
}
