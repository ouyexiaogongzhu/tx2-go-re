// stonedata loads the equipment-inscription stone table.
package stonedata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sort"
	"sync"
)

var (
	mu     sync.RWMutex
	stones map[int]Stone
	loaded bool
)

func load() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	stones = map[int]Stone{}
	for _, p := range candidates() {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var rows []Stone
		if json.Unmarshal(b, &rows) != nil {
			var doc struct {
				Stones []Stone `json:"stones"`
			}
			if json.Unmarshal(b, &doc) != nil {
				continue
			}
			rows = doc.Stones
		}
		for _, s := range rows {
			stones[s.Num] = s
		}
		if len(stones) > 0 {
			break
		}
	}
}

func candidates() []string {
	root := os.Getenv("TW2_ROOT")
	if root == "" {
		root = "."
	}
	return []string{
		os.Getenv("TW2_STONES"),
		filepath.Join(root, "stones.json"),
		filepath.Join(root, "data", "stones.json"),
		"exports/stones.json",
	}
}

// ByNum returns the stone row for num.
func ByNum(num int) (Stone, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	s, ok := stones[num]
	return s, ok
}

// AllNums returns every loaded stone number, sorted.
func AllNums() []int {
	load()
	mu.RLock()
	defer mu.RUnlock()
	out := make([]int, 0, len(stones))
	for n := range stones {
		out = append(out, n)
	}
	sort.Ints(out)
	return out
}

// Spaces returns the distinct client space numbers covered by the stone table.
func Spaces() []uint32 {
	load()
	mu.RLock()
	defer mu.RUnlock()
	seen := map[uint32]bool{}
	var out []uint32
	for _, s := range stones {
		csn := uint32(int(s.Pos[0]) & 0xffff) // behavior-inferred: space packed in pos
		if !seen[csn] {
			seen[csn] = true
			out = append(out, csn)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i] < out[j] })
	return out
}
