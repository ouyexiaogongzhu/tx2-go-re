// skilldata loads the skill table (exports/skills.json) plus form/state/soul
// side tables.
package skilldata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sort"
	"sync"

	"tx2/internal/textenc"
)

var (
	mu        sync.RWMutex
	skills    = map[int]*Skill{}
	petBeasts = map[int]PetBeast{}
	formSet   = map[int]bool{}  // skill ids that are form (henshin) states
	stateTab  = map[int][]int{} // state id -> skill ids
	soulTab   = map[int]int{}   // soul value -> skill id
	loaded    bool
	loadMu    sync.Mutex
)

func dataRoot() string {
	if r := os.Getenv("TW2_ROOT"); r != "" {
		return r
	}
	return "."
}

func init() { load() }

func loadMutex() *sync.Mutex { return &loadMu }

func load() {
	loadMu.Lock()
	defer loadMu.Unlock()
	if loaded {
		return
	}
	loaded = true
	root := dataRoot()
	for _, p := range []string{
		filepath.Join(root, "skills.json"),
		filepath.Join(root, "exports", "skills.json"),
		filepath.Join(root, "data", "skills.json"),
		"exports/skills.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		parseSkills(b)
		if len(skills) > 0 {
			break
		}
	}
	loadFormSet()
	loadStates()
	loadSoul()
	loadPetBeast()
}

func parseSkills(b []byte) {
	// skills.json shape: {"skills": [...]} or {"meta":..., "skills":[...]} or bare array
	var doc struct {
		Skills []Skill `json:"skills"`
	}
	if json.Unmarshal(b, &doc) == nil && len(doc.Skills) > 0 {
		for i := range doc.Skills {
			s := doc.Skills[i]
			skills[s.ID] = &s
		}
		return
	}
	var rows []Skill
	if json.Unmarshal(b, &rows) == nil {
		for i := range rows {
			s := rows[i]
			skills[s.ID] = &s
		}
		return
	}
	// map keyed by id string
	var doc2 map[string]Skill
	if json.Unmarshal(b, &doc2) == nil {
		for k, s := range doc2 {
			var id int
			for _, c := range k {
				if c < '0' || c > '9' {
					id = -1
					break
				}
				id = id*10 + int(c-'0')
			}
			if id >= 0 {
				skills[id] = &s
			}
		}
	}
}

func loadFormSet() {
	root := dataRoot()
	for _, p := range []string{
		filepath.Join(root, "skill_forms.json"),
		filepath.Join(root, "exports", "skill_forms.json"),
		"exports/skill_forms.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var ids []int
		if json.Unmarshal(b, &ids) == nil {
			for _, id := range ids {
				formSet[id] = true
			}
			return
		}
	}
	// behavior-inferred fallback: create_type != 0 marks a form skill.
	for id, s := range skills {
		if len(s.Levels) > 0 && s.Levels[0].CreateType != 0 {
			formSet[id] = true
		}
	}
}

func loadStates() {
	root := dataRoot()
	for _, p := range []string{
		filepath.Join(root, "skill_states.json"),
		filepath.Join(root, "exports", "skill_states.json"),
		"exports/skill_states.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc map[string][]int
		if json.Unmarshal(b, &doc) == nil {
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
					stateTab[id] = v
				}
			}
			return
		}
	}
}

func loadSoul() {
	root := dataRoot()
	for _, p := range []string{
		filepath.Join(root, "skill_souls.json"),
		filepath.Join(root, "exports", "skill_souls.json"),
		"exports/skill_souls.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc map[string]int
		if json.Unmarshal(b, &doc) == nil {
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
					soulTab[id] = v
				}
			}
			return
		}
	}
}

func loadPetBeast() {
	root := dataRoot()
	for _, p := range []string{
		filepath.Join(root, "pet_beasts.json"),
		filepath.Join(root, "exports", "pet_beasts.json"),
		"exports/pet_beasts.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc map[string]PetBeast
		if json.Unmarshal(b, &doc) == nil {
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
					petBeasts[id] = v
				}
			}
			return
		}
	}
}

// Get returns the skill row.
func Get(id int) (*Skill, bool) {
	mu.RLock()
	defer mu.RUnlock()
	s, ok := skills[id]
	return s, ok
}

// All returns all skills sorted by id.
func All() []*Skill {
	mu.RLock()
	defer mu.RUnlock()
	out := make([]*Skill, 0, len(skills))
	for _, s := range skills {
		out = append(out, s)
	}
	sort.Slice(out, func(i, j int) bool { return out[i].ID < out[j].ID })
	return out
}

// LevelOf returns the level row of a skill. ORIG (LevelOf.c:45-64) treats
// level as a direct 0-based index bounded by [0, len) — out-of-range returns
// !ok, no clamping; R276SmokeForTest enumerates level 0..N-1 as rows.
func LevelOf(id, level int) (SkillLevel, bool) {
	s, ok := Get(id)
	if !ok || len(s.Levels) == 0 {
		return SkillLevel{}, false
	}
	if level < 0 || level >= len(s.Levels) {
		return SkillLevel{}, false
	}
	return s.Levels[level], true
}

// Apper returns the appearance ids attached to a skill.
func ApperStub(id int) []int {
	s, ok := Get(id)
	if !ok {
		return nil
	}
	return append([]int(nil), s.Apper...)
}

// IsFormState reports whether a skill id is a henshin form state.
func IsFormState(id int) bool {
	mu.RLock()
	defer mu.RUnlock()
	return formSet[id]
}

// FormStateIDs returns all form-state skill ids sorted.
func FormStateIDs() []int {
	mu.RLock()
	defer mu.RUnlock()
	var out []int
	for id := range formSet {
		out = append(out, id)
	}
	sort.Ints(out)
	return out
}

// FormStateOf returns the form state id a skill transforms into
// (behavior-inferred: create_id of the form skill).
func FormStateOf(id int) (int, bool) {
	s, ok := Get(id)
	if !ok || len(s.Levels) == 0 {
		return 0, false
	}
	if s.Levels[0].CreateID == 0 {
		return 0, false
	}
	return s.Levels[0].CreateID, true
}

// MagicIDOf maps a client magic field id to a skill id. behavior-inferred:
// identity mapping when no side table exists.
func MagicIDOf(magicFieldID int) (int, bool) {
	mu.RLock()
	defer mu.RUnlock()
	if v, ok := soulTab[magicFieldID]; ok {
		return v, true
	}
	if _, ok := skills[magicFieldID]; ok {
		return magicFieldID, true
	}
	return 0, false
}

// MagicFieldFidOf maps a skill id to its client magic field id.
func MagicFieldFidOf(skillID int) (int, bool) {
	mu.RLock()
	defer mu.RUnlock()
	if _, ok := skills[skillID]; ok {
		return skillID, true
	}
	return 0, false
}

// NameBytes returns the GBK wire name bytes of a skill.
func NameBytes(id int) []byte {
	s, ok := Get(id)
	if !ok {
		return nil
	}
	b, err := textenc.EncodeGBK(s.Name)
	if err != nil {
		return []byte(s.Name)
	}
	return b
}

// errStateTableT.Error implements the error interface for state table misses.
func (s *errStateTableT) Error() string { return "skilldata: state table error" }

// errStateTableT_Error is the free-function form recovered from symbols.
func errStateTableT_Error(e errStateTableT) string { return e.Error() }
