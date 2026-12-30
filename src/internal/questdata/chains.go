// questdata chain/name loader ported from zword questdata--load.c +
// questdata--Name.c: the binary loads a quest document, parses each string
// key as an int quest id, and stores {name, payload} rows; Name(id) is a
// mapaccess on that table. Go side: data/quest_chain_graph.json (nodes with
// quest_id "quest:N"/"ring:N"/"school:N", name, req_lv, next_local,
// premises_local) is the recovered equivalent of cq_quest_data.
package questdata

import (
	"encoding/json"
	"os"
	"path/filepath"
	"sort"
	"strconv"
	"strings"
)

type chainNode struct {
	QuestID      string `json:"quest_id"`
	LocalID      int    `json:"local_id"`
	SourceTable  string `json:"source_table"`
	Prefix       string `json:"prefix"`
	Name         string `json:"name"`
	ReqLv        int    `json:"req_lv"`
	NextLocal    *int   `json:"next_local"`
	PremisesLocal []int `json:"premises_local"`
}

type chainGraphDoc struct {
	Nodes []chainNode `json:"nodes"`
}

var (
	chainNames  = map[int]string{}
	chainReqLv  = map[int]int{}
	chainNext   = map[int]int{}
	chainPrem   = map[int][]int{}
	chainPrefix = map[int]string{}
	chainLoaded bool
)

func loadChainsLocked() {
	if chainLoaded {
		return
	}
	root := dataRoot()
	var doc chainGraphDoc
	found := false
	for _, p := range []string{
		filepath.Join(root, "quest_chain_graph.json"),
		filepath.Join(root, "data", "quest_chain_graph.json"),
		"quest_chain_graph.json",
		filepath.Join(root, "exports", "quest_chain_graph.json"),
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		if json.Unmarshal(b, &doc) == nil && len(doc.Nodes) > 0 {
			found = true
			break
		}
	}
	if !found {
		return
	}
	// Mark loaded only after a successful read: an early miss (e.g. before
	// TW2_ROOT is set in tests) must stay retryable.
	chainLoaded = true
	// quest:* rows own the shared local_id namespace: ring:/school: rows
	// with the same local_id (school:1301 req_lv=10 shadowed quest:1301
	// req_lv=1) used to overwrite them, gating lv-1 quest accepts. Load
	// quest rows first; other prefixes only fill ids no quest row claims.
	claimed := map[int]bool{}
	for pass := 0; pass < 2; pass++ {
		for _, n := range doc.Nodes {
			if (n.Prefix == "quest") != (pass == 0) {
				continue
			}
			id := n.LocalID
			if id == 0 {
				// quest_id "prefix:N" -> N
				if i := strings.LastIndexByte(n.QuestID, ':'); i >= 0 {
					id, _ = strconv.Atoi(n.QuestID[i+1:])
				}
			}
			if id == 0 || (pass == 1 && claimed[id]) {
				continue
			}
			if pass == 0 {
				claimed[id] = true
			}
			chainNames[id] = n.Name
			chainReqLv[id] = n.ReqLv
			chainPrefix[id] = n.Prefix
			if n.NextLocal != nil {
				chainNext[id] = *n.NextLocal
			}
			chainPrem[id] = append([]int(nil), n.PremisesLocal...)
			mu.Lock()
			if _, ok := names[id]; !ok && n.Name != "" {
				names[id] = n.Name
			}
			mu.Unlock()
		}
	}
}

// Name returns the quest display name (questdata--Name.c: mapaccess on the
// loaded table; "" when unknown).
func Name(id int) string {
	loadChainsLocked()
	mu.RLock()
	defer mu.RUnlock()
	if s, ok := names[id]; ok && s != "" {
		return s
	}
	return chainNames[id]
}

// ReqLv returns the level requirement for a quest (0 when unknown).
func ReqLv(id int) int {
	loadChainsLocked()
	if v, ok := chainReqLv[id]; ok {
		return v
	}
	return 0
}

// NextInChain returns the following quest id in the chain (0 when terminal).
func NextInChain(id int) int {
	loadChainsLocked()
	return chainNext[id]
}

// PremisesInChain returns the prerequisite quest ids for a quest.
func PremisesInChain(id int) []int {
	loadChainsLocked()
	return append([]int(nil), chainPrem[id]...)
}

// ChainPrefix returns the source table prefix ("quest"/"ring"/"school").
func ChainPrefix(id int) string {
	loadChainsLocked()
	return chainPrefix[id]
}

// AllChainIDs returns every quest id present in the chain graph.
func AllChainIDs() []int {
	loadChainsLocked()
	seen := map[int]bool{}
	for id := range chainNames {
		seen[id] = true
	}
	for id := range chainReqLv {
		seen[id] = true
	}
	out := make([]int, 0, len(seen))
	for id := range seen {
		out = append(out, id)
	}
	sort.Ints(out)
	return out
}

// ChainCount reports the number of chain-graph quests loaded.
func ChainCount() int {
	loadChainsLocked()
	return len(chainNames)
}
