// boatdata extensions ported from zword boatdata--*.c (Npcs/ByCity/FrontOf/
// Landing/Reachable/NumSpaces/Traffic/Total + load/load.func1/func2): per-NPC
// route accessors used by server_boat.go to spawn ferry entities and answer
// boat-use dialog options.
package boatdata

import "sort"

// NpcOf returns the ferry NPC row by num.
func NpcOf(num int) (Npc, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	n, ok := npcs[num]
	return n, ok
}

// RouteOf returns the ferry route for an NPC id.
func RouteOf(npcID int) (Route, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	r, ok := routes[npcID]
	if !ok {
		return Route{}, false
	}
	return *r, true
}

// LegsOf returns the sorted destination legs for a ferry NPC.
func LegsOf(npcID int) []Leg {
	load()
	mu.RLock()
	defer mu.RUnlock()
	r, ok := routes[npcID]
	if !ok {
		return nil
	}
	out := append([]Leg(nil), r.Options...)
	sort.Slice(out, func(i, j int) bool { return out[i].CityNo < out[j].CityNo })
	return out
}

// NpcsOfSpace returns ferry NPC rows landing in a server space (by
// ServerCSN, falling back to ClientCSN when ServerCSN is unset).
func NpcsOfSpace(space uint32) []Npc {
	load()
	mu.RLock()
	defer mu.RUnlock()
	var out []Npc
	for _, n := range npcs {
	csn := n.ServerCSN
		if csn == 0 {
			csn = n.ClientCSN
		}
		if csn == space {
			out = append(out, n)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].Num < out[j].Num })
	return out
}

// LandingFor returns the landing point for a route option, preferring the
// NPC's own space mapping (boatdata--Landing.c).
func LandingFor(npcID, opt int) (LandingPoint, bool) {
	load()
	mu.RLock()
	defer mu.RUnlock()
	r, ok := routes[npcID]
	if !ok {
		return LandingPoint{}, false
	}
	n := npcs[npcID]
	for _, l := range r.Options {
		if l.Opt == opt || opt == 0 {
			csn := n.ServerCSN
			if csn == 0 {
				csn = n.ClientCSN
			}
			return LandingPoint{CityNo: l.CityNo, ClientCSN: n.ClientCSN, ServerCSN: csn, Pos: l.Landing}, true
		}
	}
	return LandingPoint{}, false
}
