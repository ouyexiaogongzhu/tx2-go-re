package server

import (
	"testing"

	"tx2/internal/protocol"
)

// Crash 0x43e12f regression: monster world entries must carry the client
// entity-type index (Monster=90) into BuildCreateEntity if they are ever
// delivered — the data-layer monsterNo (e.g. 10021) makes the client
// EntityType::find abort. 90 is ORIG wire ground truth (pk-8bd95898, 846
// createEntity samples; pk-c022ef39 binary cross-check); exports
// entity_types.json 87 was the alphabetical-guess band, +3 off.
func TestMonsterClientTypeValue(t *testing.T) {
	if got := protocol.MonsterClientType(); got != 90 {
		t.Fatalf("MonsterClientType=%d, want 90 (ORIG loopcap2 wire pk-8bd95898)", got)
	}
}

// Crash 0x7f2298 regression: monster entities must reach clients WITH the
// ORIG tagged-props payload (hollow entities abort the client at 0x7f2298).
// hollow entities (no tagged props) abort the client on part indexing.
// Golden session 1222 carries zero monster entities; server-side state
// (registerMonster/combat) must still exist for spawned monsters.
func TestMonsterWorldEntryWithheld(t *testing.T) {
	s := gmStubServer()
	sp := s.gmSpawnMonsterEx(10021, 1, 7, 4, 0, 5, true, false, false, "gm")
	if !sp.OK {
		t.Fatalf("spawn failed: %+v", sp)
	}
	we := s.worldGet(worldKey(int(sp.EID), sp.Space))
	if we == nil {
		t.Fatal("monster world entry missing: clients would never see the monster")
	}
	if we.Type != protocol.MonsterClientType() {
		t.Fatalf("wire type = %d, want %d (client EntityType::find exact match)", we.Type, protocol.MonsterClientType())
	}
	props := protocol.BuildMonsterTaggedPropsFull(uint32(we.WireEID),
		1, 100, 100, 100, uint16(10021), protocol.MonsterClientType(), "蜜蜂", "")
	// count byte sits after the B801 envelope + eid (observed offset 13)
	if len(props) < 40 || (props[13] != 9 && props[13] != 10) {
		t.Fatalf("props row-count header wrong: len=%d first bytes=% x", len(props), props[:min(16, len(props))])
	}
	if s.monsterGet(int32(sp.EID)) == nil {
		t.Fatalf("server-side monster state missing for eid=%d", sp.EID)
	}
}
