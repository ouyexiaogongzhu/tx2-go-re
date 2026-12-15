// dakdata loads the  dak (押镖/escort) site + route tables.
package dakdata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sort"
	"sync"
)

var (
	mu     sync.RWMutex
	sites  = map[int]Site{}
	loaded bool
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
		os.Getenv("TX2_DAK"),
		filepath.Join(root, "dak.json"),
		filepath.Join(root, "data", "dak.json"),
		"data/dak.json",
		"exports/dak.json",
	} {
		if p == "" {
			continue
		}
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var rows []Site
		if json.Unmarshal(b, &rows) != nil {
			var doc struct {
				Sites []Site `json:"sites"`
			}
			if json.Unmarshal(b, &doc) != nil {
				continue
			}
			rows = doc.Sites
		}
		for _, s := range rows {
			sites[s.Num] = s
		}
		if len(sites) > 0 {
			break
		}
	}
}

// ByNum returns the dak site row.
func ByNum(num int) (Site, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	s, ok := sites[num]
	return s, ok
}

// AllNums returns all loaded site numbers sorted.
func AllNums() []int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	out := make([]int, 0, len(sites))
	for n := range sites {
		out = append(out, n)
	}
	sort.Ints(out)
	return out
}

// Spaces returns distinct server space numbers covered by the table.
func Spaces() []uint32 {
	load()
	mu.RLock()
	defer mu.RUnlock()
	seen := map[uint32]bool{}
	var out []uint32
	for _, s := range sites {
		csn := uint32(s.TypeNo) // behavior-inferred: space carried in typeNo when small
		if csn == 0 {
			continue
		}
		if !seen[csn] {
			seen[csn] = true
			out = append(out, csn)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i] < out[j] })
	return out
}

// Price returns the escort fee for a site (0 when unknown).
func Price(num int) int {
	s, ok := ByNum(num)
	if !ok {
		return 0
	}
	return s.Tattle // behavior-inferred: tattle field carries the fee in the doc
}

// EdgeSrcs returns site numbers usable as route origins.
func EdgeSrcs() []int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	var out []int
	for n, s := range sites {
		if s.Station != "" {
			out = append(out, n)
		}
	}
	sort.Ints(out)
	return out
}

// PathsDst returns destination site numbers reachable from src.
func PathsDst(src int) []int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	var out []int
	for n, s := range sites {
		if s.Station != "" && n != src {
			out = append(out, n)
		}
	}
	sort.Ints(out)
	return out
}

// PathsFor returns all (src,dst) pairs for a space's escort network.
func PathsFor(space uint32) [][2]int {
	nums := AllNums()
	var out [][2]int
	for _, a := range nums {
		for _, b := range PathsDst(a) {
			out = append(out, [2]int{a, b})
		}
	}
	return out
}

// OwnTattleStats returns (total, withOwnTattle) site counts.
func OwnTattleStats() (int, int) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	total, own := 0, 0
	for _, s := range sites {
		total++
		if s.OwnTattle > 0 {
			own++
		}
	}
	return total, own
}
