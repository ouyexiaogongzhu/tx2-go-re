// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package dakdata
type Site struct {
    Num        int `json:"num"`
    Name       string `json:"name"`
    NameHex    string `json:"nameHex"`
    Station    string `json:"station"`
    TypeNo     int `json:"typeNo"`
    Model      int `json:"model"`
    Pos        [3]float64 `json:"pos"`
    Dir        [3]float64 `json:"dir"`
    NearestNpcDist float64 `json:"nearestNpcDist"`
    Tattle     int `json:"tattle"`
    Tattle2    int `json:"tattle2"`
    OwnTattle  int `json:"ownTattle,omitempty"`
}

// --- placeholders (defs lost in reconstruction) ---
type Dir int // placeholder: dakdata.Dir def missing (empty reconstruction)
type Model int // placeholder: dakdata.Model def missing (empty reconstruction)
type Name int // placeholder: dakdata.Name def missing (empty reconstruction)
type NameHex int // placeholder: dakdata.NameHex def missing (empty reconstruction)
type NearestNpcDist int // placeholder: dakdata.NearestNpcDist def missing (empty reconstruction)
type Num int // placeholder: dakdata.Num def missing (empty reconstruction)
type OwnTattle int // placeholder: dakdata.OwnTattle def missing (empty reconstruction)
type Pos int // placeholder: dakdata.Pos def missing (empty reconstruction)
type Station int // placeholder: dakdata.Station def missing (empty reconstruction)
type Tattle int // placeholder: dakdata.Tattle def missing (empty reconstruction)
type Tattle2 int // placeholder: dakdata.Tattle2 def missing (empty reconstruction)
type TypeNo int // placeholder: dakdata.TypeNo def missing (empty reconstruction)
