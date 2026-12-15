// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package questdata
type FixedSpawn struct {
    Monster    int `json:"monster"`
    Count      int `json:"count"`
    Space      uint32 `json:"space"`
    X          float64 `json:"x"`
    Y          float64 `json:"y"`
    Z          float64 `json:"z"`
    LifeSec    int `json:"life_sec"`
    Where      string `json:"where"`
}

type ItemPair struct {
    ID         int
    Count      int
}

type QuestHenshin struct {
    Henshin    int `json:"h"`
    TimeLimit  int `json:"tl,omitempty"`
    Name       string `json:"name"`
}

type questFixedDoc struct {
    Quests     map[string][]FixedSpawn `json:"quests"`
}

// --- placeholders (defs lost in reconstruction) ---
type Count int // placeholder: questdata.Count def missing (empty reconstruction)
type Henshin int // placeholder: questdata.Henshin def missing (empty reconstruction)
type ID int // placeholder: questdata.ID def missing (empty reconstruction)
type LifeSec int // placeholder: questdata.LifeSec def missing (empty reconstruction)
type Monster int // placeholder: questdata.Monster def missing (empty reconstruction)
type Name int // placeholder: questdata.Name def missing (empty reconstruction)
type Quests int // placeholder: questdata.Quests def missing (empty reconstruction)
type Space int // placeholder: questdata.Space def missing (empty reconstruction)
type TimeLimit int // placeholder: questdata.TimeLimit def missing (empty reconstruction)
type Where int // placeholder: questdata.Where def missing (empty reconstruction)
type X int // placeholder: questdata.X def missing (empty reconstruction)
type Y int // placeholder: questdata.Y def missing (empty reconstruction)
type Z int // placeholder: questdata.Z def missing (empty reconstruction)
