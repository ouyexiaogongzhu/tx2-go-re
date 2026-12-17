// server_boat.go — G7: boats / dak / stalls / traders spawn + travel logic
// ported from zword boatdata--*.c (AllCities/ByCity/FrontOf/Landing/Npcs/
// NumSpaces/Reachable/Total), server--__*Server.boat*.c (boatPush/boatTick/
// boatTravelApplySameMap decompile-verified in server_entity.go), and the
// tagged builders BuildBoatTaggedPropsN/BuildDakTaggedPropsN/
// BuildStallSemi/BuildSpanWare/BuildSystemTraderTaggedProps/
// BuildQuestNpcTaggedProps/BuildSkillMasterTaggedProps (protocol/tagged.go).
//
// The go-re tree had the builders and boatTick but NO spawn logic: ferry
// NPCs, dak stations, market stalls and system traders never entered the
// world. ensureWorldPropsSpawned(space) now injects them as aoiEntry rows
// (Sess==nil) so aoiEnter delivers their createEntity frames like NPCs.
// aoiEntry is owned by the mainline types.go, so per-entry prop metadata
// (boat npc id / dak num / stall kind) rides a side table keyed by worldKey
// and the tagged props blob rides AppearanceHex (taggedBodyOf packs it as
// the createEntity tag1 payload).
package server

import (
	"encoding/hex"
	"fmt"
	"sync"

	"tx2/internal/boatdata"
	"tx2/internal/dakdata"
	"tx2/internal/guidenpc"
	"tx2/internal/npcdata"
	"tx2/internal/protocol"
	"tx2/internal/questdata"
	"tx2/internal/session"
)

type worldPropMeta struct {
	BoatNpcID int
	DakNum    int
	StallKind string // shop/stall/craft/quest/skill
	PlaceID   int
	TypeNo    int
}

var (
	worldPropsMu     sync.Mutex
	worldPropsSpawned = map[uint32]bool{}
	worldPropMetaTab  = map[string]worldPropMeta{}
)

func setPropMeta(key string, m worldPropMeta) {
	worldPropsMu.Lock()
	worldPropMetaTab[key] = m
	worldPropsMu.Unlock()
}

func propMetaOf(key string) worldPropMeta {
	worldPropsMu.Lock()
	m := worldPropMetaTab[key]
	worldPropsMu.Unlock()
	return m
}

// ensureWorldPropsSpawned injects the static world props (ferries, dak
// stations, stalls, system traders, quest/skill NPCs not covered by the
// npcdata spawn table) into a space exactly once. Hook: called from
// ensureNPCsSpawned's caller path (server_login.go selectCharacter) —
// noted in the report for mainline wiring.
func (s *Server) ensureWorldPropsSpawned(space uint32) {
	worldPropsMu.Lock()
	if worldPropsSpawned[space] {
		worldPropsMu.Unlock()
		return
	}
	worldPropsSpawned[space] = true
	worldPropsMu.Unlock()

	boats := s.spawnBoats(space)
	daks := s.spawnDaks(space)
	stalls := s.spawnStallsAndTraders(space)
	slog.Printf("world props: space=%d boats=%d dak=%d stalls/traders=%d", space, boats, daks, stalls)
}

// spawnBoats creates one world entry per ferry NPC landing in the space
// (boatdata--Npcs.c filtered by ServerCSN/ClientCSN).
func (s *Server) spawnBoats(space uint32) int {
	n := 0
	for _, f := range boatdata.NpcsOfSpace(space) {
		eid := int(s.nextGeoEntry())
		typ := uint16(f.TypeNo)
		if typ == 0 {
			typ = 0x2A // Boatyard family fallback
		}
		key := worldKey(eid, space)
		e := &aoiEntry{
			Key:     key,
			EID:     eid,
			WireEID: eid,
			Name:    f.Name,
			NameHex: f.NameHex,
			SpaceID: space,
			Pos:     f.Pos,
			Home:    f.Pos,
			Type:    typ,
		}
		e.AppearanceHex = hex.EncodeToString(s.boatPropsFor(f, typ))
		s.worldSet(key, e)
		setPropMeta(key, worldPropMeta{BoatNpcID: f.Num, TypeNo: f.TypeNo})
		n++
	}
	return n
}

func (s *Server) boatPropsFor(f boatdata.Npc, typ uint16) []byte {
	legs := len(boatdata.LegsOf(f.Num))
	return protocol.BuildBoatTaggedPropsN(legs, typ&0xff, f.NameHex, f.Name)
}

// spawnDaks creates one world entry per dak station in the space
// (dakdata--ByNum; tagged props BuildDakTaggedPropsN).
func (s *Server) spawnDaks(space uint32) int {
	n := 0
	for _, num := range dakdata.AllNums() {
		site, ok := dakdata.ByNum(num)
		if !ok {
			continue
		}
		// dakdata carries the space in TypeNo when small (stub convention).
		if uint32(site.TypeNo) != space {
			continue
		}
		eid := int(s.nextGeoEntry())
		key := worldKey(eid, space)
		e := &aoiEntry{
			Key:     key,
			EID:     eid,
			WireEID: eid,
			Name:    site.Name,
			NameHex: site.NameHex,
			SpaceID: space,
			Pos:     site.Pos,
			Home:    site.Pos,
			Type:    uint16(site.Model),
		}
		e.AppearanceHex = hex.EncodeToString(protocol.BuildDakTaggedPropsN(uint32(eid), 1, uint16(dakdata.Price(num)), 0, nil, 1, 0, 0))
		s.worldSet(key, e)
		setPropMeta(key, worldPropMeta{DakNum: num, TypeNo: site.TypeNo})
		n++
	}
	return n
}

// spawnStallsAndTraders creates world entries for market stalls and system
// traders from the guidenpc catalog (function 商人/钱庄/手艺师傅 + Stall/
// SystemTrader entity types) that the npcdata spawn table missed.
func (s *Server) spawnStallsAndTraders(space uint32) int {
	n := 0
	for _, pid := range guidenpc.OfSpace(int(space)) {
		row, hasRow := npcdata.BySpawnID(pid)
		if hasRow && row.Spawn {
			continue // already spawned by ensureNPCsSpawned
		}
		npc, ok := guidenpc.ByPlaceID(pid)
		if !ok {
			continue
		}
		fam := guidenpc.FunctionFamily(npc.Function, npc.EntityType)
		if fam != "shop" && fam != "stall" && fam != "craft" {
			continue
		}
		eid := int(s.nextGeoEntry())
		key := worldKey(eid, space)
		typ := uint16(npc.TypeNo)
		if typ == 0 {
			switch fam {
			case "shop":
				typ = 0x2C // SystemTrader family fallback
			case "stall":
				typ = 0x2D // Stall family fallback
			default:
				typ = 0x2E // craft/custos fallback
			}
		}
		e := &aoiEntry{
			Key:     key,
			EID:     eid,
			WireEID: eid,
			Name:    npc.RoleName,
			NameHex: npc.NameHex,
			SpaceID: space,
			Pos:     npc.Pos,
			Home:    npc.Pos,
			Type:    typ,
		}
		e.AppearanceHex = hex.EncodeToString(s.stallPropsFor(eid, fam, pid))
		s.worldSet(key, e)
		setPropMeta(key, worldPropMeta{StallKind: fam, PlaceID: pid, TypeNo: npc.TypeNo})
		// G14: register the shop so c2s use()/turnPage()/detail()/buy()/
		// sell()/retrieve() (0x80-0x85) resolve against this wire eid.
		if fam == "shop" || fam == "stall" {
			s.registerStallShop(uint32(eid), pid, npc.RoleName, guidenpc.ShopItemsOf(pid))
		}
		n++
	}
	return n
}

func (s *Server) stallPropsFor(eid int, fam string, placeID int) []byte {
	switch fam {
	case "shop":
		return protocol.BuildSystemTraderTaggedProps(uint32(eid), 0, shopBlobFor(placeID), 0, 0)
	case "stall":
		return protocol.BuildStallSemiArgs(uint32(eid), 1, 0, nil, 0, 0)
	default:
		rows := questNpcRowsFor(placeID)
		if len(rows) > 0 {
			return protocol.BuildQuestNpcTaggedPropsEx(uint32(eid), rows, 0, 0)
		}
		return protocol.BuildSkillMasterTaggedProps(uint32(eid), uint16(placeID), nil, 0, 0, 0)
	}
}

func shopBlobFor(placeID int) []byte {
	items := guidenpc.ShopItemsOf(placeID)
	b := make([]byte, 0, len(items)*2)
	for _, it := range items {
		b = append(b, byte(it), byte(it>>8))
	}
	return b
}

func questNpcRowsFor(placeID int) [][]byte {
	var rows [][]byte
	for _, q := range questdata.AllChainIDs() {
		rows = append(rows, []byte{byte(q), byte(q >> 8)})
		if len(rows) >= 8 {
			break
		}
	}
	_ = placeID
	return rows
}

// boatTravelOpt handles a ferry dialog option (flag 5): move the player to
// the leg's landing point, cross-space when the landing belongs to another
// server space (boatdata--Landing/FrontOf; boatTravelApplySameMap in the
// binary splits same-map vs space-crossing travel).
func (s *Server) boatTravelOpt(sess *session.Session, e *aoiEntry, npcID, opt int) {
	leg, ok := legForOpt(npcID, opt)
	if !ok {
		s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
		return
	}
	land, ok := boatdata.LandingFor(npcID, opt)
	if !ok {
		land = boatdata.LandingPoint{CityNo: leg.CityNo, Pos: leg.Landing, ServerCSN: e.SpaceID}
	}
	// Fare.
	if leg.Money > 0 && e.Cash >= leg.Money {
		e.Cash -= leg.Money
	}
	dest := land.ServerCSN
	if dest == 0 {
		dest = e.SpaceID
	}
	if dest == e.SpaceID {
		// same-map travel (boatTravelApplySameMap): slide to the landing point.
		e.Pos = land.Pos
		s.aoiBroadcastPos(e)
	} else {
		oldKey := e.Key
		e.SpaceID = dest
		e.Pos = land.Pos
		e.Key = fmt.Sprintf("%d/%d", dest, e.EID)
		s.worldDelete(oldKey)
		s.worldSet(e.Key, e)
		s.aoiBroadcastPos(e)
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
	slog.Printf("boat travel: char=%q npc=%d opt=%d -> city=%d space=%d money=-%d",
		e.Name, npcID, opt, leg.CityNo, dest, leg.Money)
}

func legForOpt(npcID, opt int) (boatdata.Leg, bool) {
	for _, l := range boatdata.LegsOf(npcID) {
		if l.Opt == opt || opt == 0 {
			return l, true
		}
	}
	return boatdata.Leg{}, false
}

// propMetaForEntry exposes the side-table meta for GM/diagnostics.
func propMetaForEntry(e *aoiEntry) worldPropMeta { return propMetaOf(e.Key) }
