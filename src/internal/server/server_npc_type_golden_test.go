package server

import (
	"testing"

	"tx2/internal/npcdata"
	"tx2/internal/protocol"
)

// ORIG wire ground truth: pk-8bd95898 (loopcap2.pcap, 846 createEntity
// samples) + pk-c022ef39 (1.0.106 binary cross-check).
func TestNpcWireTypeOfClientIndex(t *testing.T) {
	cases := []struct {
		name        string
		clientIndex int
		typeNo      int
		entityType  string
		want        int
	}{
		{"SystemTrader Luo San", 122, 2, "SystemTrader", 122}, // was 119, ORIG frame #8158 eid 0x210088
		{"SkillMaster", 111, 145, "SkillMaster", 111},
		{"clientIndex hole falls back to typeNo", 0, 145, "SkillMaster", 145},
		{"untyped", 0, 0, "Whatever", 0},
	}
	for _, c := range cases {
		row := npcdata.Spawn{ClientIndex: c.clientIndex, TypeNo: c.typeNo, EntityType: c.entityType}
		if got := npcWireTypeOf(row); got != c.want {
			t.Errorf("%s: got %d want %d", c.name, got, c.want)
		}
	}
}

func TestMonsterClientTypeGolden(t *testing.T) {
	// ORIG monster eid 49 family frames: type 0x5a=90 (was 87).
	if got := protocol.MonsterClientType(); got != 90 {
		t.Errorf("MonsterClientType: got %d want 90", got)
	}
}
