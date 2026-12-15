// guidenpc loads the guide-NPC catalog (data/npc/*.json) plus shops and
// runtime overrides (bin/conf/npc_override.json).
package guidenpc

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sort"
	"sync"
)

var (
	mu        sync.RWMutex
	npcs      = map[int]Npc{}   // placeID -> npc
	bySpace   = map[int][]int{} // spaceNo -> placeIDs
	shops     = map[int]Shop{}  // placeID -> shop
	modelRows []ModelRow
	overrides = map[int]Override{} // placeID -> override
	ovPath    string
	loaded    bool
)

func dataRoot() string {
	if r := os.Getenv("TW2_ROOT"); r != "" {
		return r
	}
	return "."
}

func init() { load() }

func load() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	root := dataRoot()
	dirs := []string{
		filepath.Join(root, "npc"),
		filepath.Join(root, "data", "npc"),
		filepath.Join(root, "bin", "conf"),
		"data/npc",
		"../data/npc",
	}
	for _, dir := range dirs {
		ents, err := os.ReadDir(dir)
		if err != nil {
			continue
		}
		for _, e := range ents {
			if e.IsDir() || filepath.Ext(e.Name()) != ".json" {
				continue
			}
			name := e.Name()
			if name == "_index.json" || name == "balance_warnings.json" ||
				name == "quest_chain_graph.json" || name == "loot.json" ||
				name == "spawns.json" || name == "stats.json" || name == "npc_override.json" {
				continue
			}
			b, err := os.ReadFile(filepath.Join(dir, name))
			if err != nil {
				continue
			}
			var doc mapFile
			if json.Unmarshal(b, &doc) != nil || len(doc.Npc) == 0 {
				continue
			}
			for _, n := range doc.Npc {
				if n.PlaceID == 0 {
					continue
				}
				npcs[n.PlaceID] = n
				bySpace[doc.SpaceNo] = append(bySpace[doc.SpaceNo], n.PlaceID)
			}
		}
		if len(npcs) > 0 {
			break
		}
	}
	loadShops()
	loadOverridesLocked()
}

func loadShops() {
	root := dataRoot()
	for _, p := range []string{
		filepath.Join(root, "shops.json"),
		filepath.Join(root, "data", "shops.json"),
		filepath.Join(root, "npc", "shops.json"),
		"data/npc/shops.json",
		"exports/shops.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc shopDoc
		if json.Unmarshal(b, &doc) != nil {
			continue
		}
		for k, s := range doc.Shops {
			var id int
			for _, c := range k {
				if c < '0' || c > '9' {
					id = -1
					break
				}
				id = id*10 + int(c-'0')
			}
			if id >= 0 {
				s.PlaceID = id
				shops[id] = s
			}
		}
		if len(shops) > 0 {
			break
		}
	}
}

// LoadOverrides reads the runtime override file (env TW2_NPC_OVERRIDE).
func LoadOverrides() {
	mu.Lock()
	defer mu.Unlock()
	loadOverridesLocked()
}

// loadOverridesLocked is LoadOverrides without the lock (callers holding mu).
func loadOverridesLocked() {
	ovPath = os.Getenv("TW2_NPC_OVERRIDE")
	if ovPath == "" {
		root := dataRoot()
		for _, p := range []string{
			filepath.Join(root, "bin", "conf", "npc_override.json"),
			filepath.Join(root, "conf", "npc_override.json"),
			"bin/conf/npc_override.json",
			filepath.Join(root, "npc_override.json"),
		} {
			if _, err := os.Stat(p); err == nil {
				ovPath = p
				break
			}
		}
	}
	if ovPath == "" {
		return
	}
	b, err := os.ReadFile(ovPath)
	if err != nil {
		return
	}
	var doc struct {
		Overrides map[string]Override `json:"overrides"`
	}
	if json.Unmarshal(b, &doc) != nil {
		return
	}
	for k, o := range doc.Overrides {
		var id int
		for _, c := range k {
			if c < '0' || c > '9' {
				continue
			}
			id = id*10 + int(c-'0')
		}
		if id > 0 {
			overrides[id] = o
			applyOverrideTo(id, o)
		}
	}
}

func applyOverrideTo(id int, o Override) {
	n, ok := npcs[id]
	if !ok {
		return
	}
	if o.EntityType != "" {
		n.EntityType = o.EntityType
	}
	if o.TypeNo != nil {
		n.TypeNo = *o.TypeNo
	}
	if o.Model != nil {
		n.Model = *o.Model
	}
	if o.Pos != nil {
		n.Pos = *o.Pos
	}
	npcs[id] = n
}

func ovSaveLocked() {
	if ovPath == "" {
		return
	}
	doc := map[string]interface{}{"overrides": map[string]Override{}}
	out := doc["overrides"].(map[string]Override)
	for id, o := range overrides {
		out[itoa(id)] = o
	}
	b, err := json.MarshalIndent(doc, "", "  ")
	if err != nil {
		return
	}
	_ = os.WriteFile(ovPath, b, 0o644)
}

func itoa(n int) string {
	if n == 0 {
		return "0"
	}
	neg := n < 0
	if neg {
		n = -n
	}
	var b [20]byte
	i := len(b)
	for n > 0 {
		i--
		b[i] = byte('0' + n%10)
		n /= 10
	}
	if neg {
		i--
		b[i] = '-'
	}
	return string(b[i:])
}

// Catalog returns every guide NPC row.
func Catalog() []Npc {
	mu.RLock()
	defer mu.RUnlock()
	out := make([]Npc, 0, len(npcs))
	for _, n := range npcs {
		out = append(out, n)
	}
	sort.Slice(out, func(i, j int) bool { return out[i].PlaceID < out[j].PlaceID })
	return out
}

// Rows returns the catalog row count.
func Rows() int {
	mu.RLock()
	defer mu.RUnlock()
	return len(npcs)
}

// ByPlaceID returns the NPC at a place id.
func ByPlaceID(placeID int) (Npc, bool) {
	mu.RLock()
	defer mu.RUnlock()
	n, ok := npcs[placeID]
	return n, ok
}

// OfSpace returns NPC place ids in a server space.
func OfSpace(spaceNo int) []int {
	mu.RLock()
	defer mu.RUnlock()
	return append([]int(nil), bySpace[spaceNo]...)
}

// Spaces returns the distinct server spaces with guide NPCs.
func Spaces() []int {
	mu.RLock()
	defer mu.RUnlock()
	out := make([]int, 0, len(bySpace))
	for s := range bySpace {
		out = append(out, s)
	}
	sort.Ints(out)
	return out
}

// ShopOf returns the shop attached to a place id.
func ShopOf(placeID int) (Shop, bool) {
	mu.RLock()
	defer mu.RUnlock()
	s, ok := shops[placeID]
	return s, ok
}

// DirOf returns the NPC facing in degrees (override wins). behavior-inferred:
// dir is carried in the yaw field of the spawn row.
func DirOf(placeID int) float64 {
	mu.RLock()
	defer mu.RUnlock()
	if o, ok := overrides[placeID]; ok && o.DirDeg != nil {
		return *o.DirDeg
	}
	n, ok := npcs[placeID]
	if !ok {
		return 0
	}
	return n.Pos[1] // behavior-inferred: yaw packed in pos slot for guide rows
}

// EntityTypeOfFunction maps an NPC function keyword to its client entity type.
func EntityTypeOfFunction(fn string) string {
	switch fn {
	case "shop", "store":
		return "SystemTrader"
	case "quest":
		return "QuestNpc"
	case "boat", "ferry":
		return "Boat"
	case "stall":
		return "Stall"
	case "teleport", "portal":
		return "SpanWare"
	default:
		return "Npc"
	}
}

// FamilyCaps returns the client interaction caps for an NPC family.
func FamilyCapsOf(entityType string) FamilyCaps {
	switch entityType {
	case "SystemTrader", "QuestNpc":
		return FamilyCaps{Click: true, Confirm: true, Note: entityType}
	case "Boat":
		return FamilyCaps{Click: true, Note: "boat"}
	default:
		return FamilyCaps{Click: true, Note: "npc"}
	}
}

// ModelOfTypeNo resolves the client model for an entity type number.
func ModelOfTypeNo(entityType string, typeNo int) (int, bool) {
	mu.RLock()
	defer mu.RUnlock()
	for _, r := range modelRows {
		if r.EntityType == entityType && r.TypeNo == typeNo {
			return r.Model, true
		}
	}
	return 0, false
}

// ModelCandidates returns candidate model rows for an entity type.
func ModelCandidates(entityType string) []ModelRow {
	mu.RLock()
	defer mu.RUnlock()
	var out []ModelRow
	for _, r := range modelRows {
		if r.EntityType == entityType {
			out = append(out, r)
		}
	}
	return out
}

// ModelOfShot picks the model row for a shot/spawn reference. behavior-inferred:
// falls back to the first candidate of the entity type.
func ModelOfShot(entityType string, typeNo int) int {
	if m, ok := ModelOfTypeNo(entityType, typeNo); ok {
		return m
	}
	cands := ModelCandidates(entityType)
	if len(cands) > 0 {
		return cands[0].Model
	}
	return 0
}

// OverrideOf returns the runtime override for a place id.
func OverrideOf(placeID int) (Override, bool) {
	mu.RLock()
	defer mu.RUnlock()
	o, ok := overrides[placeID]
	return o, ok
}

// Overrides returns all overrides.
func Overrides() map[int]Override {
	mu.RLock()
	defer mu.RUnlock()
	out := make(map[int]Override, len(overrides))
	for k, v := range overrides {
		out[k] = v
	}
	return out
}

// InertOverrides returns overrides whose target NPC is not loaded.
func InertOverrides() []int {
	mu.RLock()
	defer mu.RUnlock()
	var out []int
	for id := range overrides {
		if _, ok := npcs[id]; !ok {
			out = append(out, id)
		}
	}
	sort.Ints(out)
	return out
}

// ApplyOverride installs/updates an override at runtime and persists it.
func ApplyOverride(placeID int, o Override) {
	mu.Lock()
	overrides[placeID] = o
	applyOverrideTo(placeID, o)
	ovSaveLocked()
	mu.Unlock()
}

// ClearOverride removes an override.
func ClearOverride(placeID int) {
	mu.Lock()
	delete(overrides, placeID)
	ovSaveLocked()
	mu.Unlock()
}

// TeleporterOf returns the shop row used as a teleporter for a place.
func TeleporterOf(placeID int) (Shop, bool) {
	mu.RLock()
	defer mu.RUnlock()
	s, ok := shops[placeID]
	return s, ok && s.Title != ""
}
