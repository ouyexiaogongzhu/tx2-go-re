package server

// C2-r3 wave2 — corpse deliver/hang/protect family + boat travel/checkBoats,
// ported from ORIG pseudo (extract/decompiled/server--__*Server.*.c,
// address-verified): pushCorpseIsEmpty 0x9b4e20, pushCorpseProtect 0x9b8cc0,
// corpseLootVerdict 0x9b8980, corpseLootOwner 0x9b82c0, corpseHangLoot
// 0x9b4760, corpseDeliverLeftover 0x9b7100, broadcastCorpsePickable 0x9b9160,
// scheduleSpawnedCorpseRemove 0xb2f020, boatTravelApplySameMap 0x98f680,
// checkBoats 0x98ade0.
//
// Elisions (pseudo cannot recover the value; wired as tunables so a later
// round can pin them):
//   - g_19d6bb2/g_19d6bb3 corpse push/protect gates → corpsePushEmptyGate /
//     corpseProtectGate vars (default true keeps the client-verified G10/dial2
//     0x1a + protect-ID wire alive).
//   - g_197f650 deliver-cmd global → TW2_CORPSE_DELIVER_CMD env; ORIG only
//     delivers when the trimmed-lower value equals "delivered".
//   - spawnedCorpseSec duration, g_100fc50 landing-distance threshold,
//     g_19d8ac8/b00/b08 boat travel constants → env vars (0 = check elided /
//     no schedule), matching ORIG's "constant absent → feature off" shape.
//   - corpseLootOwner team mode 2 / random-member selection (g_1964468 fn ptr)
//     and the boatTravelApplySameMap smooth-tick closure 0x98fe00 are not in
//     the decompile corpus → logged and elided, not invented.

import (
	"fmt"
	"strings"
	"time"

	"tx2/internal/boatdata"
	"tx2/internal/config"
	"tx2/internal/itemdata"
	"tx2/internal/protocol"
	"tx2/internal/store"
)

// corpsePushEmptyGate mirrors ORIG g_19d6bb2 (pushCorpseIsEmpty send gate).
var corpsePushEmptyGate = true

// corpseProtectGate mirrors ORIG g_19d6bb3 (protect/ownership gate: also
// guards corpseLootOwner and corpseLootVerdict's team branch).
var corpseProtectGate = true

// ---------------------------------------------------------------------------
// pushCorpseIsEmpty @0x9b4e20 — EntityProperty 0x1a [flag] to one viewer.
// ORIG guards: viewer/Sess nil, eid 0, g_19d6bb2 gate; chanWrap + rawSend with
// a name-tagged log.
// ---------------------------------------------------------------------------

func (s *Server) pushCorpseIsEmpty(e *aoiEntry, eid uint32, flag byte, name string) {
	if e == nil || e.Sess == nil || eid == 0 || !corpsePushEmptyGate {
		return
	}
	s.rawSend(e.Sess, protocol.BuildEntityProperty(eid, 0x1a, []byte{flag}, sessKeyOf(e.Sess), 1, 0))
	slog.Printf("corpse isEmpty eid=%d flag=%d (%s)", eid, flag, name)
}

// ---------------------------------------------------------------------------
// pushCorpseProtect @0x9b8cc0 — BuildMonsterProtectID (m.ProtectID @0x108)
// then BuildMonsterProtectTeam (m.ProtectTeam @0x110), both to one viewer.
// ORIG guards: viewer/Sess nil, eid 0, corpse rec nil, g_19d6bb3 gate.
// ---------------------------------------------------------------------------

func (s *Server) pushCorpseProtect(e *aoiEntry, eid uint32, m *monsterRec, name string) {
	if e == nil || e.Sess == nil || eid == 0 || m == nil || !corpseProtectGate {
		return
	}
	s.rawSend(e.Sess, protocol.BuildMonsterProtectID(eid, uint32(m.ProtectID), 0, 0))
	s.rawSend(e.Sess, protocol.BuildMonsterProtectTeam(eid, m.ProtectTeam, 0, 0))
	slog.Printf("corpse protect eid=%d protect=%d team=%d (%s)", eid, m.ProtectID, m.ProtectTeam, name)
}

// ---------------------------------------------------------------------------
// corpseLootVerdict @0x9b8980 — loot permission for viewer v on corpse m.
// ORIG: nil pair → allow; no protect fields → allow; ProtectID set and
// viewer EID mismatch → deny (logged); ProtectTeam set and viewer team
// mismatch → deny (logged); else allow. teamOf returns 0 when the viewer has
// no team, and 0 never matches a non-zero ProtectTeam.
// ---------------------------------------------------------------------------

func (s *Server) corpseLootVerdict(v *aoiEntry, m *monsterRec) bool {
	if m == nil || v == nil {
		return true
	}
	if m.ProtectID == 0 && m.ProtectTeam == 0 {
		return true
	}
	if m.ProtectID != 0 && uint32(v.WireEID) != uint32(m.ProtectID) {
		slog.Printf("corpse verdict reject eid=%d protect=%d want=%d", m.EID, m.ProtectID, v.WireEID)
		return false
	}
	if m.ProtectTeam != 0 {
		myTeam := uint32(0)
		if !corpseProtectGate {
			return false // ORIG g_19d6bb3==0 falls through the team branch unresolved; deny safe
		}
		if snap := s.teamOf(v); snap != nil {
			myTeam = snap.ID
		}
		if uint64(myTeam) != m.ProtectTeam {
			slog.Printf("corpse verdict team reject eid=%d protectTeam=%d want=%d", m.EID, m.ProtectTeam, myTeam)
			return false
		}
	}
	slog.Printf("corpse verdict allow eid=%d protect=%d team=%d viewer=%d", m.EID, m.ProtectID, m.ProtectTeam, v.WireEID)
	return true
}

// ---------------------------------------------------------------------------
// corpseLootOwner @0x9b82c0 — who owns the corpse loot. ORIG: default owner =
// m.KillerEID (@0x118), overridden by the viewer EID when a viewer is given;
// g_19d6bb3 gate off → 0; solo (teamOf empty/≤1 member) → owner; team mode 1
// → the roster member matching the owner name, fallback owner; mode 2 → log
// + 0; else random member (g_1964468 fn ptr unresolved → elided).
// ---------------------------------------------------------------------------

func (s *Server) corpseLootOwner(v *aoiEntry, m *monsterRec) uint32 {
	owner := uint32(0)
	if m != nil {
		owner = uint32(m.KillerEID)
	}
	if v != nil {
		owner = uint32(v.WireEID)
	}
	if !corpseProtectGate {
		return 0
	}
	snap := s.teamOf(v)
	if snap == nil || len(snap.Members) <= 1 {
		slog.Printf("corpse loot owner: solo owner=%d", owner)
		return owner
	}
	switch snap.Assign {
	case 1:
		want := ""
		if m != nil {
			want = m.LootOwner
		}
		for _, p := range snap.Members {
			if p.Name == want && p.EID != 0 {
				slog.Printf("corpse loot owner: team member eid=%d name=%q", p.EID, p.Name)
				return uint32(p.EID)
			}
		}
		slog.Printf("corpse loot owner: %q not in team, owner=%d", want, owner)
		return owner
	case 2:
		slog.Printf("corpse loot owner: leader=%d members=%d (mode2 → 0)", snap.ID, len(snap.Members))
		return 0
	default:
		// ORIG picks a random roster member; the RNG fn ptr (g_1964468) is not
		// in the corpus — elided rather than invented (⑩).
		slog.Printf("corpse loot owner: leader=%d members=%d (random member elided: g_1964468 unresolved)", snap.ID, len(snap.Members))
		return 0
	}
}

// ---------------------------------------------------------------------------
// corpseHangLoot @0x9b4760 — build the corpse loot list from the monster's
// drop table and arm the protect fields. ORIG: creditTag → m.LootOwner,
// creditEntry → m.KillerEID, corpseLootOwner → m.ProtectID + teamOf →
// m.ProtectTeam, then per drop entry: itemdata lookup (unknown → Error log +
// skip), default count 1, append; non-nil count Info-logged.
// ---------------------------------------------------------------------------

func (s *Server) corpseHangLoot(killer *aoiEntry, m *monsterRec, drops []*corpseLoot) {
	if m == nil {
		return
	}
	m.Loot = nil
	owner := ""
	if killer != nil {
		owner = killer.Name // ORIG creditTag(killer) → m.LootOwner
	}
	m.LootOwner = owner
	if m.Credit != nil && m.Credit.EID != 0 {
		m.KillerEID = m.Credit.EID // ORIG creditEntry → m+0x118
	}
	m.ProtectID = int32(s.corpseLootOwner(killer, m))
	if snap := s.teamOf(killer); snap != nil {
		m.ProtectTeam = uint64(snap.ID)
	}
	n := 0
	for _, d := range drops {
		if d == nil {
			continue
		}
		if _, ok := itemdata.Get(d.Item); !ok {
			slog.Printf("corpse hang loot: unknown drop item %d route=%s", d.Item, d.Route)
			continue
		}
		cnt := d.Count
		if cnt <= 0 {
			cnt = 1 // ORIG count field default 1
		}
		m.Loot = append(m.Loot, &corpseLoot{Item: d.Item, Count: cnt, Star: m.Star, Props: d.Props, Route: d.Route})
		n++
	}
	if n > 0 {
		// ORIG g_d5bb9f 11-arg Info line condensed: the log strings indexed by
		// g_19d6bb4/b5 are not in the corpus.
		slog.Printf("corpse hang loot: mon=%d %s lv=%d owner=%q items=%d", m.EID, m.Name, m.Lv, m.LootOwner, n)
	}
}

// ---------------------------------------------------------------------------
// corpseDeliverLeftover @0x9b7100 — mail the corpse's leftover loot to the
// loot owner before the corpse record goes away. ORIG: snapshot non-nil loot
// + m.LootOwner, clear both; deliver only when the cmd global (g_197f650,
// trimmed+lowered) equals "delivered"; owner must resolve in the world with a
// live session; per item: InvAlloc into the owner inventory (failed → Info +
// skip), res_insert ack, pushCombatItemGain; SaveCharacterInventory when
// anything was delivered; final Info with delivered count.
// InvAlloc 0x… is its own ledger entry (gameplay-owned stub) — allocation
// reuses the onCorpseGetItem shape (stallFindSlot stack-merge else append).
// ORIG sendResInsert(0x12) shape reuses the res_insert 0xAE builder
// (pushStallResInsert), same as the live corpse pickup path.
// ---------------------------------------------------------------------------

func (s *Server) corpseDeliverLeftover(m *monsterRec, tag string) {
	if m == nil {
		return
	}
	var loot []*corpseLoot
	for _, l := range m.Loot {
		if l != nil {
			loot = append(loot, l)
		}
	}
	if len(loot) == 0 {
		m.Loot = nil
		return
	}
	owner := m.LootOwner
	m.Loot = nil
	m.LootOwner = ""
	cmd := config.EnvStr("TW2_CORPSE_DELIVER_CMD", "") // g_197f650; EnvStr trims+lowers
	if cmd != "delivered" {
		slog.Printf("corpseDeliverLeftover: %s eid=%d %s kept=%d cmd=%q (gate: leftover not delivered)", tag, m.EID, m.Name, len(loot), cmd)
		return
	}
	if owner == "" {
		slog.Printf("corpseDeliverLeftover: %s eid=%d %s kept=%d (no owner)", tag, m.EID, m.Name, len(loot))
		return
	}
	e := s.worldGet(owner)
	if e == nil || e.Sess == nil {
		slog.Printf("corpseDeliverLeftover: %s eid=%d %s kept=%d owner=%s (owner not in world)", tag, m.EID, m.Name, len(loot), owner)
		return
	}
	delivered := 0
	for _, l := range loot {
		count := l.Count
		if count <= 0 {
			count = 1
		}
		page, pos := 0, 0
		slot := stallFindSlot(e, l.Item, count)
		if slot >= 0 {
			e.Inventory[slot].Count += count
			page, pos = e.Inventory[slot].Page, e.Inventory[slot].Pos
		} else {
			pos = len(e.Inventory) & 0xff
			e.Inventory = append(e.Inventory, store.InvSlot{Page: page, Pos: pos, ID: l.Item, Count: count, Star: l.Star, Props: l.Props})
		}
		s.pushStallResInsert(e.Sess, uint32(e.WireEID), l.Item, count, page, pos)
		// signature glue for the 0x9acd80 port (who/item added; display name
		// falls back to the numeric id when itemdata misses, corpse.go style)
		lootName := fmt.Sprintf("#%d", l.Item)
		if it, ok := itemdata.Get(l.Item); ok && it.Name != "" {
			lootName = it.Name
		}
		s.pushCombatItemGain(e, e.Name, lootName)
		delivered++
	}
	if delivered > 0 && s.Store != nil {
		if err := s.Store.SaveCharacterInventory(roleToCharacter(e)); err != nil {
			slog.Printf("corpseDeliverLeftover: save inventory %q: %v", e.Name, err)
		}
	}
	slog.Printf("corpseDeliverLeftover: %s eid=%d %s delivered=%d owner=%s", tag, m.EID, m.Name, delivered, owner)
}

// ---------------------------------------------------------------------------
// broadcastCorpsePickable @0x9b9160 — for every live viewer in the world,
// if the spawned-seen book binds this corpse for that viewer, announce the
// corpse as pickable (pushCorpsePickable, G10 port in server_corpse.go).
// ORIG spawnedSeenLook returns the bound seen id; Go book key = viewer key,
// inner key = alias eid. Returns the number of viewers notified.
// ---------------------------------------------------------------------------

func (s *Server) broadcastCorpsePickable(m *monsterRec) int {
	if m == nil {
		return 0
	}
	n := 0
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil {
			continue
		}
		snap := spawnedSeenBookSnapshotOf(e.Key)
		if bound, ok := snap[int32(m.EID)]; ok && bound != 0 {
			s.pushCorpsePickable(e, m)
			n++
		}
	}
	return n
}

// ---------------------------------------------------------------------------
// scheduleSpawnedCorpseRemove @0xb2f020 — AfterFunc(spawnedCorpseSec(m) × 1e9,
// closure{func1}): func1 checks s.stopped() then runs spawnedCorpseRemoveNow.
// ORIG duration comes from spawnedCorpseSec (per-record float); not in corpus
// → env default, matching the wave1 schedule-family convention.
// ---------------------------------------------------------------------------

func (s *Server) scheduleSpawnedCorpseRemove(m *monsterRec, why string) {
	if m == nil {
		return
	}
	d := time.Duration(config.EnvInt("TW2_SPAWNED_CORPSE_REMOVE_MS", 10000)) * time.Millisecond
	time.AfterFunc(d, func() {
		if s.stopped() {
			return
		}
		s.spawnedCorpseRemoveNow(m)
		slog.Printf("scheduleSpawnedCorpseRemove fired eid=%d why=%s", m.EID, why)
	})
}

// ---------------------------------------------------------------------------
// boatTravelApplySameMap @0x98f680 — same-map ferry travel for passenger e.
// ORIG: snapshot old pos, write landing pos, set travel flags (0x5a8/0x5ab,
// no Go fields — elided), portalCheck, optional rest marker (g_19d8b08 > 0:
// rest pos + until timestamp, e+0x639/0x640/0x650 — no Go fields, env-gated
// log), big Info line, then — when the smooth flag g_19d8af9 is set —
// schedule g_19d8b00 afterFuncs 0.4s apart (0x17d78400 ns) re-broadcasting
// the position (closure func1 0x98fe00 not in corpus; slide = pos broadcast,
// same shape server_boat.go uses for the live travel path).
// ---------------------------------------------------------------------------

func (s *Server) boatTravelApplySameMap(e *aoiEntry, pos [3]float64, note string) {
	if e == nil {
		return
	}
	old := e.Pos
	e.Pos = pos
	s.portalCheck(e)
	restSec := config.EnvInt("TW2_BOAT_TRAVEL_REST_S", 0) // g_19d8b08
	if restSec > 0 {
		// ORIG writes a rest marker (flag + pos + time.Now().Add(rest)) onto
		// the entry; the Go aoiEntry has no rest fields yet — recorded as a log
		// until the fields land in a round that owns types.go layout.
		slog.Printf("boat travel rest: %s eid=%d rest=%ds (marker fields elided)", e.Name, e.EID, restSec)
	}
	ticks := config.EnvInt("TW2_BOAT_TRAVEL_TICKS", 0) // g_19d8b00
	slog.Printf("boat travel same-map: %s eid=%d %s -> %s %s (pos %s -> %s) ticks=%d rest=%d",
		e.Name, e.EID, note, posStr(old), posStr(pos), posStr(old), posStr(pos), ticks, restSec)
	if !config.EnvBool("TW2_BOAT_TRAVEL_SMOOTH", false) { // g_19d8af9
		return
	}
	for i := 0; i < ticks; i++ {
		time.AfterFunc(time.Duration(i)*400*time.Millisecond, func() { s.aoiBroadcastPos(e) })
	}
}

// ---------------------------------------------------------------------------
// checkBoats @0x98ade0 — boot-time ferry-data validation + route summary.
// ORIG: boatdata.Npcs empty → error; per npc: id in [1,65535], no duplicate
// id (npc→name map), legs lookup must exist; per city route: landing must
// exist, city numbers must match, landing-to-npc distance ≤ threshold
// (g_100fc50, override g_19d8ac8) else error; per-city npc presence table
// (7 slots) cross-checked; errors concatenated → Error log + return; then a
// summary Info (npcs/cities/routes/legs + constants) and the first three
// route cities' nearest-npc report. Constants not in the corpus are env
// tunables; the 0x1401900 string-table lookups (g_19d8ac1/b2) are elided.
// ---------------------------------------------------------------------------

func (s *Server) checkBoats() error {
	npcs := boatdata.Npcs()
	if len(npcs) == 0 {
		return fmt.Errorf("checkBoats: no ferry npcs in boatdata")
	}
	var errs []string
	seen := map[int]string{}
	for _, n := range npcs {
		if n.Num <= 0 || n.Num > 0xffff {
			errs = append(errs, fmt.Sprintf("npc id %d outside [1,65535]", n.Num))
			continue
		}
		if prev, dup := seen[n.Num]; dup {
			errs = append(errs, fmt.Sprintf("npc id %d duplicated (%s / %s)", n.Num, prev, n.Name))
			continue
		}
		seen[n.Num] = n.Name
		if len(boatdata.LegsOf(n.Num)) == 0 {
			errs = append(errs, fmt.Sprintf("npc %d (%s) has no legs", n.Num, n.Name))
		}
	}
	distLimit := config.EnvFloat("TW2_BOAT_CHECK_DIST", 0) // g_100fc50 / g_19d8ac8; 0 = skip
	legs := 0
	for _, n := range npcs {
		for _, leg := range boatdata.LegsOf(n.Num) {
			legs++
			land, ok := boatdata.LandingFor(n.Num, leg.Opt)
			if !ok {
				errs = append(errs, fmt.Sprintf("npc %d opt %d has no landing", n.Num, leg.Opt))
				continue
			}
			if land.CityNo != leg.CityNo {
				errs = append(errs, fmt.Sprintf("npc %d opt %d city mismatch landing=%d leg=%d", n.Num, leg.Opt, land.CityNo, leg.CityNo))
			}
			if distLimit > 0 {
				dx, dz := land.Pos[0]-n.Pos[0], land.Pos[2]-n.Pos[2]
				d := dx*dx + dz*dz
				if d > distLimit*distLimit {
					errs = append(errs, fmt.Sprintf("npc %d opt %d landing too far: %.1f > %.1f", n.Num, leg.Opt, d, distLimit))
				}
			}
		}
	}
	cities := boatdata.AllCities()
	for _, c := range cities {
		nInCity := 0
		for _, n := range npcs {
			if n.CityNo == c {
				nInCity++
			}
		}
		if nInCity == 0 && len(boatdata.ByCity(c)) > 0 {
			// ORIG city table cross-check (7 slots): traffic routes referencing
			// a city with no ferry npc.
			errs = append(errs, fmt.Sprintf("city %d has routes but no ferry npc", c))
		}
	}
	if len(errs) > 0 {
		slog.Printf("checkBoats: %d ferry data problem(s): %s", len(errs), strings.Join(errs, "; "))
		return fmt.Errorf("checkBoats: %d ferry data problems", len(errs))
	}
	slog.Printf("checkBoats: npcs=%d cities=%d routes=%d legs=%d spaces=%d OK",
		len(npcs), len(cities), boatdata.Traffic(), legs, boatdata.NumSpaces())
	// ORIG reports the nearest ferry npc for the first three route cities.
	reported := 0
	for _, c := range cities {
		if reported >= 3 {
			break
		}
		best := ""
		bestD := -1.0
		for _, n := range npcs {
			if n.CityNo != c {
				continue
			}
			d := n.Pos[0]*n.Pos[0] + n.Pos[2]*n.Pos[2]
			if bestD < 0 || d < bestD {
				bestD, best = d, n.Name
			}
		}
		if best != "" {
			slog.Printf("checkBoats route city=%d nearest=%s", c, best)
			reported++
		}
	}
	return nil
}
