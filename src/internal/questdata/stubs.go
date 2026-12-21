// questdata loads quest definitions: spawns, henshin (form change), bonuses.
package questdata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sort"
	"strconv"
	"strings"
	"sync"
)

var (
	mu       sync.RWMutex
	names    = map[int]string{}
	spawns   = map[int][]FixedSpawn{}
	henshin  = map[int]QuestHenshin{}
	bonusExp = map[int]int64{}
	bonusMon = map[int]int64{}
	bonusItm = map[int][]ItemPair{}
	needItm  = map[int][]ItemPair{}
	gainItm  = map[int][]ItemPair{}
	loaded   bool
)

func dataRoot() string {
	if r := os.Getenv("TW2_ROOT"); r != "" {
		return r
	}
	return "."
}

func readFirst(paths []string, dst interface{}) bool {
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

func init() { load() }

// Reload re-reads the quest tables from the current TW2_ROOT (test support:
// in-process env changes land after init, so tests reload explicitly).
func Reload() {
	mu.Lock()
	loaded = false
	mu.Unlock()
	load()
}

func load() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	root := dataRoot()
	ex := filepath.Join(root, "exports")
	loadSpawn(root, ex)
	loadHenshin(root, ex)
	loadBonus(root, ex)
	loadBonusExp(root, ex)
	loadItems(root, ex)
	loadFixed(root, ex)
}

func loadSpawn(root, ex string) {
	_ = root
	// exports/content/spawns.json: quest spawn rows
	var rows []struct {
		NpcID   int     `json:"npc_id"`
		SpaceNo int     `json:"space_no"`
		X       float64 `json:"x"`
		Y       float64 `json:"y"`
		Z       float64 `json:"z"`
		Kind    string  `json:"spawn_kind"`
	}
	if readFirst([]string{filepath.Join(ex, "content", "spawns.json"), filepath.Join(root, "spawns.json")}, &rows) {
		for _, r := range rows {
			if r.Kind != "quest" {
				continue
			}
			spawns[r.NpcID] = append(spawns[r.NpcID], FixedSpawn{
				Monster: r.NpcID, Count: 1, Space: uint32(r.SpaceNo),
				X: r.X, Y: r.Y, Z: r.Z, Where: "exports",
			})
		}
	}
	loadFixedInto(spawns)
}

func loadFixed(root, ex string) {
	loadFixedInto(spawns)
}

func loadFixedInto(dst map[int][]FixedSpawn) {
	root := dataRoot()
	var doc questFixedDoc
	if readFirst([]string{
		filepath.Join(root, "quest_fixed.json"),
		filepath.Join(root, "data", "quest_fixed.json"),
		filepath.Join(root, "data", "quest_fixed.json"),
		"exports/quest_fixed.json",
	}, &doc) {
		for k, rows := range doc.Quests {
			id, err := strconv.Atoi(strings.TrimLeft(k, "qQ"))
			if err != nil {
				continue
			}
			dst[id] = append(dst[id], rows...)
		}
	}
}

func loadHenshin(root, ex string) {
	var doc map[string]QuestHenshin
	if readFirst([]string{
		filepath.Join(root, "quest_henshin.json"),
		filepath.Join(root, "data", "quest_henshin.json"),
		filepath.Join(ex, "quest_henshin.json"),
		"exports/quest_henshin.json",
	}, &doc) {
		for k, v := range doc {
			id, err := strconv.Atoi(strings.TrimLeft(k, "qQ"))
			if err != nil {
				continue
			}
			henshin[id] = v
		}
	}
}

func loadBonus(root, ex string) {
	var doc map[string]struct {
		Money int64 `json:"money"`
	}
	if readFirst([]string{
		filepath.Join(root, "quest_bonus.json"),
		filepath.Join(root, "data", "quest_bonus.json"),
		filepath.Join(ex, "quest_bonus.json"),
		"exports/quest_bonus.json",
	}, &doc) {
		for k, v := range doc {
			id, err := strconv.Atoi(strings.TrimLeft(k, "qQ"))
			if err != nil {
				continue
			}
			bonusMon[id] = v.Money
		}
	}
}

func loadBonusExp(root, ex string) {
	var doc map[string]int64
	if readFirst([]string{
		filepath.Join(root, "quest_bonus_exp.json"),
		filepath.Join(root, "data", "quest_bonus_exp.json"),
		filepath.Join(ex, "quest_bonus_exp.json"),
		"exports/quest_bonus_exp.json",
	}, &doc) {
		for k, v := range doc {
			id, err := strconv.Atoi(strings.TrimLeft(k, "qQ"))
			if err != nil {
				continue
			}
			bonusExp[id] = v
		}
	}
}

func loadItems(root, ex string) {
	var doc map[string]struct {
		Need []ItemPair `json:"need"`
		Gain []ItemPair `json:"gain"`
	}
	if readFirst([]string{
		filepath.Join(root, "quest_items.json"),
		filepath.Join(root, "data", "quest_items.json"),
		filepath.Join(ex, "quest_items.json"),
		"exports/quest_items.json",
	}, &doc) {
		for k, v := range doc {
			id, err := strconv.Atoi(strings.TrimLeft(k, "qQ"))
			if err != nil {
				continue
			}
			needItm[id] = append(needItm[id], v.Need...)
			gainItm[id] = append(gainItm[id], v.Gain...)
		}
	}
	questItems() // warm derived index
}

func questItems() map[int][]ItemPair {
	out := map[int][]ItemPair{}
	for id, rows := range needItm {
		out[id] = append(out[id], rows...)
	}
	return out
}

// AllIDs returns every quest id with any loaded definition.
func AllIDs() []int {
	mu.RLock()
	defer mu.RUnlock()
	seen := map[int]bool{}
	for _, m := range []map[int][]FixedSpawn{spawns} {
		for id := range m {
			seen[id] = true
		}
	}
	for id := range henshin {
		seen[id] = true
	}
	for id := range bonusExp {
		seen[id] = true
	}
	out := make([]int, 0, len(seen))
	for id := range seen {
		out = append(out, id)
	}
	sort.Ints(out)
	return out
}

// Name returns the quest display name.
func NameStub(id int) string {
	mu.RLock()
	defer mu.RUnlock()
	return names[id]
}

// HenshinQuestName returns the henshin form name for a quest.
func HenshinQuestName(id int) string {
	mu.RLock()
	defer mu.RUnlock()
	if h, ok := henshin[id]; ok {
		return h.Name
	}
	return ""
}

// HenshinOf returns the henshin definition for a quest.
func HenshinOf(id int) (QuestHenshin, bool) {
	mu.RLock()
	defer mu.RUnlock()
	h, ok := henshin[id]
	return h, ok
}

// HenshinAll returns every henshin quest definition.
func HenshinAll() map[int]QuestHenshin {
	mu.RLock()
	defer mu.RUnlock()
	out := make(map[int]QuestHenshin, len(henshin))
	for k, v := range henshin {
		out[k] = v
	}
	return out
}

// HenshinFromList resolves the first henshin id present in a candidate list.
func HenshinFromList(ids []int) (int, bool) {
	mu.RLock()
	defer mu.RUnlock()
	for _, id := range ids {
		if _, ok := henshin[id]; ok {
			return id, true
		}
	}
	return 0, false
}

// HenshinTimeLimitOf returns the time limit (seconds, 0 = none).
func HenshinTimeLimitOf(id int) int {
	mu.RLock()
	defer mu.RUnlock()
	if h, ok := henshin[id]; ok {
		return h.TimeLimit
	}
	return 0
}

// BonusExp returns the quest exp bonus.
func BonusExp(id int) int64 {
	mu.RLock()
	defer mu.RUnlock()
	return bonusExp[id]
}

// BonusMoney returns the quest money bonus.
func BonusMoney(id int) int64 {
	mu.RLock()
	defer mu.RUnlock()
	return bonusMon[id]
}

// BonusItems returns the quest bonus item grants.
// BonusItems returns the quest bonus-item pairs (ORIG questItems(id, 1):
// per-quest item-table slot 1; slot 0 = GainItems, slot 2 = NeedItems).
func BonusItems(id int) []ItemPair {
	mu.RLock()
	defer mu.RUnlock()
	return append([]ItemPair(nil), bonusItm[id]...)
}

// GainItems returns items granted on quest finish.
// GainItems returns the quest gain-item pairs (ORIG questItems(id, 0):
// per-quest item-table slot 0).
func GainItems(id int) []ItemPair {
	mu.RLock()
	defer mu.RUnlock()
	return append([]ItemPair(nil), gainItm[id]...)
}

// NeedItems returns items required by a quest.
func NeedItems(id int) []ItemPair {
	mu.RLock()
	defer mu.RUnlock()
	return append([]ItemPair(nil), needItm[id]...)
}

// RewardPairs returns (item, count) reward pairs for a quest.
func RewardPairs(id int) []ItemPair {
	mu.RLock()
	defer mu.RUnlock()
	out := append([]ItemPair(nil), gainItm[id]...)
	for _, n := range needItm[id] {
		out = append(out, ItemPair{ID: n.ID, Count: -n.Count})
	}
	return out
}

// FixedSpawns returns the fixed spawn rows for a quest.
func FixedSpawns(id int) []FixedSpawn {
	mu.RLock()
	defer mu.RUnlock()
	return append([]FixedSpawn(nil), spawns[id]...)
}

// SpawnMonsters returns monster ids a quest spawns.
func SpawnMonsters(id int) []int {
	mu.RLock()
	defer mu.RUnlock()
	var out []int
	for _, s := range spawns[id] {
		out = append(out, s.Monster)
	}
	return out
}

// NeedMonsters returns monster kill targets for a quest.
func NeedMonsters(id int) []int {
	mu.RLock()
	defer mu.RUnlock()
	var out []int
	for _, p := range needItm[id] {
		if p.ID >= 3000 && p.ID < 6000 { // behavior-inferred: monster id band
			out = append(out, p.ID)
		}
	}
	return out
}

// Total returns the number of quests with any definition.
func Total() int { return len(AllIDs()) }
