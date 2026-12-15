// boatdata loads ferry routes between cities (NPC + legs + landing points).
package boatdata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sort"
	"sync"
)

var (
	mu      sync.RWMutex
	npcs    = map[int]Npc{}
	routes  = map[int]*Route{} // npcID -> route
	loaded  bool
	spacesN int
)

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
	for _, p := range []string{
		os.Getenv("TX2_BOATS"),
		filepath.Join(root, "boats.json"),
		filepath.Join(root, "data", "boats.json"),
		"data/boats.json",
		"exports/boats.json",
	} {
		if p == "" {
			continue
		}
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc struct {
			Npcs   []Npc   `json:"npcs"`
			Routes []Route `json:"routes"`
		}
		if json.Unmarshal(b, &doc) != nil {
			continue
		}
		for _, n := range doc.Npcs {
			npcs[n.Num] = n
			if int(n.ServerCSN) > spacesN {
				spacesN = int(n.ServerCSN)
			}
		}
		for _, r := range doc.Routes {
			rr := r
			routes[r.NpcID] = &rr
		}
		if len(npcs) > 0 {
			break
		}
	}
}

// Npcs returns all ferry NPC rows.
func Npcs() []Npc {
	load()
	mu.RLock()
	defer mu.RUnlock()
	out := make([]Npc, 0, len(npcs))
	for _, n := range npcs {
		out = append(out, n)
	}
	sort.Slice(out, func(i, j int) bool { return out[i].Num < out[j].Num })
	return out
}

// AllCities returns the distinct city numbers served.
func AllCities() []int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	seen := map[int]bool{}
	var out []int
	for _, n := range npcs {
		if !seen[n.CityNo] {
			seen[n.CityNo] = true
			out = append(out, n.CityNo)
		}
	}
	sort.Ints(out)
	return out
}

// ByCity returns routes originating from a city.
func ByCity(city int) []Route {
	load()
	mu.RLock()
	defer mu.RUnlock()
	var out []Route
	for _, r := range routes {
		if r.CityNo == city {
			out = append(out, *r)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].NpcID < out[j].NpcID })
	return out
}

// FrontOf returns the landing point in front of a ferry NPC (first option).
func FrontOf(npcID int) (LandingPoint, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	r, ok := routes[npcID]
	if !ok || len(r.Options) == 0 {
		return LandingPoint{}, false
	}
	n := npcs[npcID]
	return LandingPoint{
		CityNo:    r.Options[0].CityNo,
		ClientCSN: n.ClientCSN,
		ServerCSN: n.ServerCSN,
		Pos:       r.Options[0].Landing,
	}, true
}

// LandingStub returns the landing point (symbol boatdata.Landing) for a specific route option.
func LandingStub(npcID, opt int) (LandingPoint, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	r, ok := routes[npcID]
	if !ok {
		return LandingPoint{}, false
	}
	for _, l := range r.Options {
		if l.Opt == opt {
			n := npcs[npcID]
			return LandingPoint{CityNo: l.CityNo, ClientCSN: n.ClientCSN, ServerCSN: n.ServerCSN, Pos: l.Landing}, true
		}
	}
	return LandingPoint{}, false
}

// Reachable reports whether a direct route exists between two cities.
func Reachable(from, to int) bool {
	for _, r := range ByCity(from) {
		for _, l := range r.Options {
			if l.CityNo == to {
				return true
			}
		}
	}
	return false
}

// Traffic returns the number of active ferry routes.
func Traffic() int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return len(routes)
}

// NumSpaces returns the distinct server spaces covered by ferry NPCs.
func NumSpaces() int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return spacesN
}

// Total returns the number of loaded ferry NPCs.
func Total() int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	return len(npcs)
}
