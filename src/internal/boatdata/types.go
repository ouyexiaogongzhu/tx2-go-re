// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package boatdata
type LandingPoint struct {
    CityNo     int `json:"cityNo"`
    ClientCSN  uint32 `json:"clientSpaceNo"`
    ServerCSN  uint32 `json:"serverSpaceNo"`
    Pos        [3]float64 `json:"pos"`
}

type Leg struct {
    Opt        int `json:"opt"`
    CityNo     int `json:"cityNo"`
    Money      int `json:"money"`
    Landing    [3]float64 `json:"landing"`
}

type Npc struct {
    Num        int `json:"num"`
    CityNo     int `json:"cityNo"`
    ClientCSN  uint32 `json:"clientSpaceNo"`
    ServerCSN  uint32 `json:"serverSpaceNo"`
    Map        string `json:"map"`
    Place      string `json:"place"`
    Name       string `json:"name"`
    NameHex    string `json:"nameHex"`
    TypeNo     int `json:"typeNo"`
    Model      int `json:"model"`
    Pos        [3]float64 `json:"pos"`
}

type Route struct {
    NpcID      int `json:"npcId"`
    CityNo     int `json:"cityNo"`
    Options    []Leg `json:"options"`
}

// --- placeholders (defs lost in reconstruction) ---
type CityNo int // placeholder: boatdata.CityNo def missing (empty reconstruction)
type ClientCSN int // placeholder: boatdata.ClientCSN def missing (empty reconstruction)
type Landing int // placeholder: boatdata.Landing def missing (empty reconstruction)
type Map int // placeholder: boatdata.Map def missing (empty reconstruction)
type Model int // placeholder: boatdata.Model def missing (empty reconstruction)
type Money int // placeholder: boatdata.Money def missing (empty reconstruction)
type Name int // placeholder: boatdata.Name def missing (empty reconstruction)
type NameHex int // placeholder: boatdata.NameHex def missing (empty reconstruction)
type NpcID int // placeholder: boatdata.NpcID def missing (empty reconstruction)
type Num int // placeholder: boatdata.Num def missing (empty reconstruction)
type Opt int // placeholder: boatdata.Opt def missing (empty reconstruction)
type Options int // placeholder: boatdata.Options def missing (empty reconstruction)
type Place int // placeholder: boatdata.Place def missing (empty reconstruction)
type Pos int // placeholder: boatdata.Pos def missing (empty reconstruction)
type ServerCSN int // placeholder: boatdata.ServerCSN def missing (empty reconstruction)
type TypeNo int // placeholder: boatdata.TypeNo def missing (empty reconstruction)
