// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package dropdata
type DropTier int;

type MiscItem struct {
    Item       int `json:"item"`
    Rate       int `json:"rate"`
}

type Monster struct {
    Soul       int `json:"soul,omitempty"`
    Misc       []MiscItem `json:"misc,omitempty"`
    Quest      []QuestItem `json:"quest,omitempty"`
}

type QuestItem struct {
    Item       int `json:"item"`
    Rate       int `json:"rate"`
    Quest      int `json:"quest"`
    Src        string `json:"src,omitempty"`
}

type RateModel struct {
    Unit       string `json:"unit"`
    SoulByStar map[string]int `json:"soul_by_star"`
    MiscNormal int `json:"misc_normal"`
    MiscElite  int `json:"misc_elite"`
    MiscBoss   int `json:"misc_boss"`
    EquipNorm  int `json:"equip_normal"`
    EquipElite int `json:"equip_elite"`
    EquipBoss  int `json:"equip_boss"`
}

// --- placeholders (defs lost in reconstruction) ---
type EquipBoss int // placeholder: dropdata.EquipBoss def missing (empty reconstruction)
type EquipElite int // placeholder: dropdata.EquipElite def missing (empty reconstruction)
type EquipNorm int // placeholder: dropdata.EquipNorm def missing (empty reconstruction)
type Item int // placeholder: dropdata.Item def missing (empty reconstruction)
type Misc int // placeholder: dropdata.Misc def missing (empty reconstruction)
type MiscBoss int // placeholder: dropdata.MiscBoss def missing (empty reconstruction)
type MiscElite int // placeholder: dropdata.MiscElite def missing (empty reconstruction)
type MiscNormal int // placeholder: dropdata.MiscNormal def missing (empty reconstruction)
type Quest int // placeholder: dropdata.Quest def missing (empty reconstruction)
type Rate int // placeholder: dropdata.Rate def missing (empty reconstruction)
type Soul int // placeholder: dropdata.Soul def missing (empty reconstruction)
type SoulByStar int // placeholder: dropdata.SoulByStar def missing (empty reconstruction)
type Src int // placeholder: dropdata.Src def missing (empty reconstruction)
type Unit int // placeholder: dropdata.Unit def missing (empty reconstruction)
