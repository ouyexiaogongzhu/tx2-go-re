package server

import (
	"tx2/internal/guidenpc"
	"tx2/internal/npcdata"
)

// ensureNPCsSpawned lazily spawns a space's NPCs (data/npc/*.json via the
// npcdata loader) into the world the first time a player enters that space.
// NPC entries carry Sess==nil; aoiEnter's NPC branch delivers their
// createEntity to each entering player.
func (s *Server) ensureNPCsSpawned(space uint32) {
	s.npcSpawnMu.Lock()
	if s.npcSpawned[space] {
		s.npcSpawnMu.Unlock()
		return
	}
	s.npcSpawned[space] = true
	s.npcSpawnMu.Unlock()

	ids := npcdata.Spaces()[space]
	n := 0
	for _, id := range ids {
		row, ok := npcdata.BySpawnID(id)
		if !ok || !row.Spawn {
			continue
		}
		eid := s.avatarIDAlloc()
		e := &aoiEntry{
			Key:           worldKey(eid, space),
			EID:           eid,
			WireEID:      eid,
			Name:          row.RoleName,
			NameHex:       row.NameHex,
			AppearanceHex: row.NameHex,
			SpaceID:       space,
			Pos:           row.Pos,
			Home:          row.Pos,
			Type:          uint16(npcWireTypeOf(row)),
			StormIn:       true, // D10: ledger spawn = ORIG live population
		}
		s.worldSet(e.Key, e)
		// G14: SystemTrader rows spawned from npcdata join the stall shop
		// table so c2s 0x80-0x85 resolve against their wire eid.
		if row.EntityType == "SystemTrader" || row.EntityType == "Stall" {
			s.registerStallShop(uint32(e.WireEID), row.PlaceID, row.RoleName, guidenpc.ShopItemsOf(row.PlaceID))
		}
		// G2: register the NPC into the aoi.Space interest grid at boot so player
		// movement fires enter events for it via dispatch() (event-driven AoI).
		if s.grid != nil {
			s.grid.noteCreated(e)
		}
		n++
	}
	slog.Printf("npc spawn: space=%d spawned=%d/%d", space, n, len(ids))
	// D10: ORIG storm ground truth (223 entities in space 1) — enrich the
	// npcdata rows and spawn the 驛站/神石/船夫/monster-table town entities
	// the npcdata tables don't carry.
	s.applySpaceStatics(space)
}

// npcWireTypeOf: createEntity typeID for an NPC row = its typeNo
// (e.g. 145 = SkillMaster); falls back to 0 for untyped rows.
func npcWireTypeOf(row npcdata.Spawn) int {
	if row.TypeNo > 0 {
		return row.TypeNo
	}
	return 0
}

// spaceSpawnPos returns the spawn anchor for a space: the first NPC row's
// position (the original servers dropped players at the city/respawn point,
// not at the world origin). Returns false when the space has no spawn data.
func spaceSpawnPos(space uint32) ([3]float64, bool) {
	ids := npcdata.Spaces()[space]
	for _, id := range ids {
		if row, ok := npcdata.BySpawnID(id); ok {
			return row.Pos, true
		}
	}
	return [3]float64{}, false
}
