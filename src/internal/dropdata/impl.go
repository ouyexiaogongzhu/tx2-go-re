// dropdata loads monster drop tables (soul/misc/quest/equip rates).
package dropdata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sync"
)

var (
	mu       sync.RWMutex
	drops    = map[int]*Monster{}
	model    RateModel
	questReq = map[int][]QuestItem{}
	loadErrs []string
	loaded   bool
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
	// loot.json: {"<monsterID>": [{monster_id,item_id,prob,count,source}]}
	var loot map[string][]struct {
		MonsterID int    `json:"monster_id"`
		ItemID    int    `json:"item_id"`
		Prob      int    `json:"prob"`
		Count     int    `json:"count"`
		Source    string `json:"source"`
	}
	ok := false
	for _, p := range []string{
		filepath.Join(root, "loot.json"),
		filepath.Join(root, "content", "loot.json"),
		filepath.Join(root, "data", "loot.json"),
		"exports/content/loot.json",
		"data/loot.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		if json.Unmarshal(b, &loot) == nil {
			ok = true
			break
		}
		loadErrs = append(loadErrs, "loot: "+p)
	}
	if ok {
		for mid, rows := range loot {
			var id int
			for _, c := range mid {
				if c < '0' || c > '9' {
					id = -1
					break
				}
				id = id*10 + int(c-'0')
			}
			if id < 0 {
				continue
			}
			m := &Monster{}
			for _, r := range rows {
				switch r.Source {
				case "soul":
					m.Soul += r.Prob
				case "quest":
					m.Quest = append(m.Quest, QuestItem{Item: r.ItemID, Rate: r.Prob, Quest: r.Count, Src: r.Source})
				default:
					m.Misc = append(m.Misc, MiscItem{Item: r.ItemID, Rate: r.Prob})
				}
			}
			drops[id] = m
		}
	}
	// rate_mul.xml is XML; we only consume the JSON rate model when present.
	var rm RateModel
	for _, p := range []string{
		filepath.Join(root, "rate_model.json"),
		filepath.Join(root, "data", "rate_model.json"),
		"exports/rate_model.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		if json.Unmarshal(b, &rm) == nil {
			// data/rate_model.json export wraps the table: {"rate_model": {...}}.
			// A flat unmarshal of the wrapped shape silently yields all-zero
			// fields (no error) -> every drop rate 0. Unwrap when empty.
			if rm.SoulByStar == nil && rm.MiscNormal == 0 && rm.EquipNorm == 0 {
				var wrapped struct {
					RateModel RateModel `json:"rate_model"`
				}
				if json.Unmarshal(b, &wrapped) == nil &&
					(wrapped.RateModel.MiscNormal > 0 || wrapped.RateModel.SoulByStar != nil) {
					rm = wrapped.RateModel
				}
			}
			model = rm
			break
		}
	}
	loadQuestNeed()
}

func loadQuestNeed() {
	root := os.Getenv("TW2_ROOT")
	if root == "" {
		root = "."
	}
	var doc struct {
		Quests map[string][]QuestItem `json:"quests"`
	}
	for _, p := range []string{
		filepath.Join(root, "quest_need.json"),
		filepath.Join(root, "data", "quest_need.json"),
		"exports/quest_need.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		if json.Unmarshal(b, &doc) == nil {
			break
		}
	}
	mergeQuestNeed(doc.Quests)
}

func mergeQuestNeed(q map[string][]QuestItem) {
	for k, items := range q {
		var id int
		for _, c := range k {
			if c < '0' || c > '9' {
				id = -1
				break
			}
			id = id*10 + int(c-'0')
		}
		if id < 0 {
			continue
		}
		questReq[id] = append(questReq[id], items...)
	}
}

// Get returns the drop table for a monster id.
func Get(id int) (*Monster, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	m, ok := drops[id]
	return m, ok
}

// Model returns the global rate model.
func Model() RateModel {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return model
}

// LoadErrors returns non-fatal load diagnostics.
func LoadErrors() []string {
	mu.RLock()
	defer mu.RUnlock()
	return append([]string(nil), loadErrs...)
}

// Total returns the number of loaded drop tables.
func Total() int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return len(drops)
}

// QuestPool returns quest-gated drop items for a monster.
func QuestPool(id int) []QuestItem {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return append([]QuestItem(nil), questReq[id]...)
}

// EquipRateBps returns the equip drop rate in basis points for a monster star.
// decompile-verified: dropdata--EquipRateBps.c — star>=6 -> equip_boss, star<4 -> equip_normal, else equip_elite.
func EquipRateBps(star int) int {
	m := Model()
	switch {
	case star >= 6:
		return m.EquipBoss
	case star < 4:
		return m.EquipNorm
	default:
		return m.EquipElite
	}
}

// MiscRateBps returns the misc drop rate in basis points for a monster star.
// decompile-verified: dropdata--MiscRateBps.c — same star classification, misc_normal/misc_elite/misc_boss.
func MiscRateBps(star int) int {
	m := Model()
	switch {
	case star >= 6:
		return m.MiscBoss
	case star < 4:
		return m.MiscNormal
	default:
		return m.MiscElite
	}
}

// SoulRateBps returns the soul-drop rate in basis points for a star rating.
func SoulRateBps(star int) int {
	m := Model()
	if m.SoulByStar == nil {
		return 0
	}
	key := itoa(star)
	return m.SoulByStar[key]
}

func itoa(n int) string {
	if n == 0 {
		return "0"
	}
	var b [8]byte
	i := len(b)
	for n > 0 {
		i--
		b[i] = byte('0' + n%10)
		n /= 10
	}
	return string(b[i:])
}

// String renders the drop tier.
func (s DropTier) String() string {
	switch s {
	case 0:
		return "normal"
	case 1:
		return "elite"
	case 2:
		return "boss"
	}
	return "unknown"
}

// DropTier_String is the value-receiver form recovered from symbols.
func DropTier_String(t DropTier) string { return t.String() }
