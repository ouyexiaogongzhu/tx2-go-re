package server

// init wires package-level registries.
func init() {
	if monsters == nil {
		monsters = map[int32]*monsterRec{}
	}
}
