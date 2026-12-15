// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package guidenpc
type FamilyCaps struct {
    Click      bool
    Confirm    bool
    Note       string
}

type ModelRow struct {
    Table      string `json:"t"`
    EntityType string `json:"e"`
    TypeNo     int `json:"n"`
    Model      int `json:"m"`
    Icon       string `json:"i,omitempty"`
}

type Npc struct {
    PlaceID    int `json:"placeId"`
    Function   string `json:"function"`
    Place      string `json:"place"`
    Map        string `json:"map"`
    SpaceNo    int `json:"spaceNo"`
    RoleName   string `json:"roleName"`
    NameHex    string `json:"nameHex"`
    PetName    string `json:"petName"`
    TypeNo     int `json:"typeNo"`
    Model      int `json:"model"`
    ModelTable string `json:"modelTable"`
    EntityType string `json:"entityType"`
    SsmType    int `json:"ssmType"`
    ClientIndex int `json:"clientIndex"`
    ModelSource string `json:"modelSource"`
    Spawn      bool `json:"spawn"`
    TypeNoGuide int `json:"typeNoGuide"`
    FaceAssigned bool `json:"faceAssigned"`
    Note       string `json:"note"`
    Pos        [3]float64 `json:"pos"`
}

type Override struct {
    EntityType string `json:"entityType,omitempty"`
    TypeNo     *int `json:"typeNo,omitempty"`
    Model      *int `json:"model,omitempty"`
    DirDeg     *float64 `json:"dirDeg,omitempty"`
    Pos        *[3]float64 `json:"pos,omitempty"`
}

type Shop struct {
    PlaceID    int `json:"placeId"`
    Name       string `json:"name"`
    NameHex    string `json:"nameHex"`
    Title      string `json:"title"`
    SpaceNo    int `json:"spaceNo"`
    TypeNo     int `json:"typeNo"`
    PageCount  int `json:"pageCount"`
    Items      []int `json:"items"`
}

type mapFile struct {
    Map        string `json:"map"`
    SpaceNo    int `json:"spaceNo"`
    Count      int `json:"count"`
    Npc        []Npc `json:"npc"`
}

type shopDoc struct {
    SlotsPerPage int `json:"slotsPerPage"`
    ShopCount  int `json:"shopCount"`
    ItemCount  int `json:"itemCount"`
    Shops      map[string]Shop `json:"shops"`
}

// --- placeholders (defs lost in reconstruction) ---
type Click int // placeholder: guidenpc.Click def missing (empty reconstruction)
type ClientIndex int // placeholder: guidenpc.ClientIndex def missing (empty reconstruction)
type Confirm int // placeholder: guidenpc.Confirm def missing (empty reconstruction)
type Count int // placeholder: guidenpc.Count def missing (empty reconstruction)
type DirDeg int // placeholder: guidenpc.DirDeg def missing (empty reconstruction)
type EntityType int // placeholder: guidenpc.EntityType def missing (empty reconstruction)
type FaceAssigned int // placeholder: guidenpc.FaceAssigned def missing (empty reconstruction)
type Function int // placeholder: guidenpc.Function def missing (empty reconstruction)
type Icon int // placeholder: guidenpc.Icon def missing (empty reconstruction)
type ItemCount int // placeholder: guidenpc.ItemCount def missing (empty reconstruction)
type Items int // placeholder: guidenpc.Items def missing (empty reconstruction)
type Map int // placeholder: guidenpc.Map def missing (empty reconstruction)
type Model int // placeholder: guidenpc.Model def missing (empty reconstruction)
type ModelSource int // placeholder: guidenpc.ModelSource def missing (empty reconstruction)
type ModelTable int // placeholder: guidenpc.ModelTable def missing (empty reconstruction)
type Name int // placeholder: guidenpc.Name def missing (empty reconstruction)
type NameHex int // placeholder: guidenpc.NameHex def missing (empty reconstruction)
type Note int // placeholder: guidenpc.Note def missing (empty reconstruction)
type PageCount int // placeholder: guidenpc.PageCount def missing (empty reconstruction)
type PetName int // placeholder: guidenpc.PetName def missing (empty reconstruction)
type Place int // placeholder: guidenpc.Place def missing (empty reconstruction)
type PlaceID int // placeholder: guidenpc.PlaceID def missing (empty reconstruction)
type Pos int // placeholder: guidenpc.Pos def missing (empty reconstruction)
type RoleName int // placeholder: guidenpc.RoleName def missing (empty reconstruction)
type ShopCount int // placeholder: guidenpc.ShopCount def missing (empty reconstruction)
type Shops int // placeholder: guidenpc.Shops def missing (empty reconstruction)
type SlotsPerPage int // placeholder: guidenpc.SlotsPerPage def missing (empty reconstruction)
type SpaceNo int // placeholder: guidenpc.SpaceNo def missing (empty reconstruction)
type Spawn int // placeholder: guidenpc.Spawn def missing (empty reconstruction)
type SsmType int // placeholder: guidenpc.SsmType def missing (empty reconstruction)
type Table int // placeholder: guidenpc.Table def missing (empty reconstruction)
type Title int // placeholder: guidenpc.Title def missing (empty reconstruction)
type TypeNo int // placeholder: guidenpc.TypeNo def missing (empty reconstruction)
type TypeNoGuide int // placeholder: guidenpc.TypeNoGuide def missing (empty reconstruction)
