// guidenpc catalog extensions ported from zword guidenpc--*.c
// (Catalog/ByPlaceID/ShopOf/TeleporterOf/EntityTypeOfFunction/FamilyCapsOf):
// function-keyword → dialog family mapping for the Chinese function names
// found in data/npc/*.json (技能师傅/任务/传送仙/入门师傅/商人/师门任务/
// 手艺师傅/钱庄/雲霧仙), plus per-space quest-NPC lookups for the dialog.
package guidenpc

import "sort"

// FunctionFamily maps an NPC function keyword (or entityType) to a dialog
// family used by server_dialog.go to build NpcDialog options.
func FunctionFamily(fn, entityType string) string {
	switch fn {
	case "技能师傅":
		return "skill"
	case "入门师傅":
		return "mentor"
	case "任务", "师门任务":
		return "quest"
	case "商人", "钱庄":
		return "shop"
	case "手艺师傅":
		return "craft"
	case "传送仙":
		return "teleport"
	case "雲霧仙":
		return "boat"
	}
	switch entityType {
	case "SkillMaster", "SecondSkillMaster":
		return "skill"
	case "Mentor":
		return "mentor"
	case "QuestNpc", "RingQuestNpc", "SchoolQuestNpc":
		return "quest"
	case "SystemTrader":
		return "shop"
	case "SpanWare":
		return "teleport"
	case "Boatyard":
		return "boat"
	case "Stall":
		return "stall"
	case "Custos":
		return "custos"
	}
	return "npc"
}

// QuestNpcsOfSpace returns guide-NPC rows in a server space whose family is
// quest (dialog quest givers / turn-in points).
func QuestNpcsOfSpace(spaceNo int) []Npc {
	mu.RLock()
	defer mu.RUnlock()
	var out []Npc
	for _, pid := range bySpace[spaceNo] {
		n, ok := npcs[pid]
		if !ok {
			continue
		}
		if FunctionFamily(n.Function, n.EntityType) == "quest" {
			out = append(out, n)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].PlaceID < out[j].PlaceID })
	return out
}

// ByFunction returns guide-NPC rows matching a dialog family.
func ByFunction(family string) []Npc {
	mu.RLock()
	defer mu.RUnlock()
	var out []Npc
	for _, n := range npcs {
		if FunctionFamily(n.Function, n.EntityType) == family {
			out = append(out, n)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].PlaceID < out[j].PlaceID })
	return out
}

// ShopItemsOf returns the shop item ids for a place (guidenpc--ShopOf +
// loadShops): empty when the place has no shop.
func ShopItemsOf(placeID int) []int {
	mu.RLock()
	defer mu.RUnlock()
	s, ok := shops[placeID]
	if !ok {
		return nil
	}
	return append([]int(nil), s.Items...)
}

// CatalogCount reports the loaded catalog size (Rows alias for GM output).
func CatalogCount() int { return Rows() }
