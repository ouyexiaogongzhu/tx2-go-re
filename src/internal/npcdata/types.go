// Package npcdata loads the original NPC spawn tables (data/npc/*.json,
// exported from entities.wdf cdata/guide_data.o by tools/re/export_npc_maps.py).
package npcdata


// Spawn = one row of data/npc/*.json. Field names match the exporter verbatim.
type Spawn struct {
	PlaceID     int        `json:"placeId"`
	RoleName    string     `json:"roleName"`
	NameHex     string     `json:"nameHex"`
	PetName     string     `json:"petName"`
	Function    string     `json:"function"`
	EntityType  string     `json:"entityType"`
	ClientIndex int        `json:"clientIndex"`
	Place       string     `json:"place"`
	Pos         [3]float64 `json:"pos"`
	TypeNo      int        `json:"typeNo"`
	ModelTable  string     `json:"modelTable"`
	Model       *int       `json:"model"`
	ModelSource string     `json:"modelSource"`
	Spawn       bool       `json:"spawn"`

	// ID is the stable map key (clientIndex, or synthesized when absent).
	ID int `json:"-"`
}
