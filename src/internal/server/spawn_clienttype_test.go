package server

import (
	"testing"

	"tx2/internal/protocol"
)

// Crash 0x43e12f regression: monster world entries must carry the client
// entity-type index (Monster=87) into BuildCreateEntity — the data-layer
// monsterNo (e.g. 10021=蜜蜂) makes the client EntityType::find abort.
func TestMonsterWorldEntryUsesClientType(t *testing.T) {
	if got := protocol.MonsterClientType(); got != 87 {
		t.Fatalf("MonsterClientType=%d, want 87 (entity_types.json Monster row)", got)
	}
	s := gmStubServer()
	sp := s.gmSpawnMonsterEx(10021, 1, 7, 4, 0, 5, true, false, false, "gm")
	if !sp.OK {
		t.Fatalf("spawn failed: %+v", sp)
	}
	we := s.worldGet(worldKey(int(sp.EID), sp.Space))
	if we == nil {
		t.Fatalf("world entry missing for eid=%d space=%d", sp.EID, sp.Space)
	}
	if we.Type != 87 {
		t.Fatalf("world entry Type=%d, want client Monster type 87; monsterNo must not leak to wire", we.Type)
	}
}
