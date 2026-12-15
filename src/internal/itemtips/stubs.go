// itemtips loads client item tooltip overrides (num -> attrib/color/text).
package itemtips

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sync"
)

var (
	mu     sync.RWMutex
	byNum  = map[int]Entry{}
	loaded bool
)

func load() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	cands := []string{
		os.Getenv("TW2_ITEMTIPS"),
		filepath.Join(dataRoot(), "itemtips.json"),
		filepath.Join(dataRoot(), "data", "itemtips.json"),
		"exports/itemtips.json",
	}
	for _, p := range cands {
		if p == "" {
			continue
		}
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var rows []Entry
		if err := json.Unmarshal(b, &rows); err != nil {
			// tolerate {"tips":[...]} envelope
			var doc struct {
				Tips []Entry `json:"tips"`
			}
			if json.Unmarshal(b, &doc) != nil || len(doc.Tips) == 0 {
				continue
			}
			rows = doc.Tips
		}
		for _, e := range rows {
			byNum[e.Num] = e
		}
		if len(byNum) > 0 {
			break
		}
	}
}

func dataRoot() string {
	if r := os.Getenv("TW2_ROOT"); r != "" {
		return r
	}
	return "."
}

// ByNum returns the tooltip entry for item num, if any.
func ByNum(num int) (Entry, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	e, ok := byNum[num]
	return e, ok
}

// ByAttrib returns all entries whose Attrib matches.
func ByAttrib(attrib string) []Entry {
	load()
	mu.RLock()
	defer mu.RUnlock()
	var out []Entry
	for _, e := range byNum {
		if e.Attrib == attrib {
			out = append(out, e)
		}
	}
	return out
}
