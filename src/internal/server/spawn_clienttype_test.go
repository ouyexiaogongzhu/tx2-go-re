package server

import (
	"testing"

	"tx2/internal/protocol"
)

// Crash 0x43e12f regression: monster world entries must carry the client
// entity-type index (Monster=87) into BuildCreateEntity if they are ever
// delivered — the data-layer monsterNo (e.g. 10021) makes the client
// EntityType::find abort.
func TestMonsterClientTypeValue(t *testing.T) {
	if got := protocol.MonsterClientType(); got != 87 {
		t.Fatalf("MonsterClientType=%d, want 87 (entity_types.json Monster row)", got)
	}
}

// Crash 0x7f2298 regression: monster entities are withheld from clients —
// hollow entities (no tagged props) abort the client on part indexing.
// Golden session 1222 carries zero monster entities; server-side state
// (registerMonster/combat) must still exist for spawned monsters.
func TestMonsterWorldEntryWithheld(t *testing.T) {
	s := gmStubServer()
	sp := s.gmSpawnMonsterEx(10021, 1, 7, 4, 0, 5, true, false, false, "gm")
	if !sp.OK {
		t.Fatalf("spawn failed: %+v", sp)
	}
	if we := s.worldGet(worldKey(int(sp.EID), sp.Space)); we != nil {
		t.Fatalf("monster world entry leaked to clients: %+v", we)
	}
	if s.monsterGet(int32(sp.EID)) == nil {
		t.Fatalf("server-side monster state missing for eid=%d", sp.EID)
	}
}
