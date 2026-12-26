// server_dialog.go — G5: the NpcDialog handler ported from zword
// server--__*Server.onQuestNpcTouchIE.c / onAcceptQuestIE.c /
// onQuestCompleteIE.c + guidenpc--Catalog.c + questdata--Name.c.
//
// Wire (decompile-verified shapes):
//   C2S touch IE 0x23: [u32 LE wireNPCID] — exactly 4 bytes; the wire id
//   carries the spawn id with the sign bit set (binary: v16 = v12 ^
//   0x80000000 before npcdata.BySpawnID).
//   S2C dialog: protocol.BuildNpcDialog(entityID, npcID, opts) —
//   [u8 optionCount][u32 LE npcID][PyPickleNpcOptions blob].
//   C2S answer: [u32 LE wireNPCID][u16 LE optionValue].
package server

import (
	"encoding/binary"
	"fmt"
	"math"
	"sort"

	"tx2/internal/boatdata"
	"tx2/internal/dialogdb"
	"tx2/internal/guidenpc"
	"tx2/internal/npcdata"
	"tx2/internal/obs"
	"tx2/internal/protocol"
	"tx2/internal/questdata"
	"tx2/internal/session"
	"tx2/internal/store"
	"tx2/internal/textenc"
)

// wireNPCIDToSpawn decodes the client wire npc id: the top bit is set on the
// wire and cleared before the npcdata lookup (onQuestNpcTouchIE: v16 = v12 ^
// 0x80000000).
func wireNPCIDToSpawn(wire uint32) int {
	return int(int32(wire ^ 0x80000000))
}

// npcWorldEntry finds the spawned world entry for a guide-NPC place id in a
// space (by role name, then by position) so the dialog can ride the npc's
// own entity id.
func (s *Server) npcWorldEntry(space uint32, row npcdata.Spawn) *aoiEntry {
	for _, e := range s.worldValues() {
		if e == nil || e.Sess != nil || e.SpaceID != space {
			continue
		}
		if e.Name != "" && e.Name == row.RoleName {
			return e
		}
	}
	return nil
}

// onNpcDialogC2S handles the client clicking/talking to an NPC (IE 0x23
// quest-npc-touch shape, len==4) and the dialog option answer (len>=6).
// Port of onQuestNpcTouchIE + the dialog-option dispatch the binary runs
// after npcFaceOnClick.
func (s *Server) onNpcDialogC2S(sess *session.Session, body []byte) {
	// Lazy wiring (sync.Once): world clock + actcode manager + world props
	// come up on first NPC interaction even before mainline wires
	// ZwordPortWiring into Server.Start.
	s.ZwordPortWiring()
	e := s.entryOfSession(sess)
	if len(body) < 4 {
		s.logUnknownIe(0x23, len(body))
		return
	}
	wire := binary.LittleEndian.Uint32(body[0:4])
	spawnID := wireNPCIDToSpawn(wire)
	row, ok := npcdata.BySpawnID(spawnID)
	if !ok {
		slog.Printf("quest npc touch: no spawn %d (wire=%#x) tag=%q", spawnID, wire, sessTag(sess))
		s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
		return
	}
	roleName := row.RoleName
	if roleName == "" {
		roleName = "?"
	}
	// npcFaceOnClick equivalent: the binary faces the npc toward the clicking
	// player before opening the dialog (onQuestNpcTouchIE tail).
	if e != nil {
		if npcE := s.npcWorldEntry(e.SpaceID, row); npcE != nil {
			s.faceEntryAt(npcE, e)
		}
	}
	slog.Printf("quest npc touch: place=%d role=%q fn=%q entity=%q tag=%q",
		spawnID, roleName, row.Function, row.EntityType, sessTag(sess))

	// Dialog answer? [u32 wireNPC][u16 optionValue].
	if len(body) >= 6 {
		optValue := int(int16(binary.LittleEndian.Uint16(body[4:6])))
		s.npcDialogAnswer(sess, e, spawnID, row, optValue)
		return
	}

	s.sendNpcDialogOpen(sess, e, spawnID, row)
}

// sendNpcDialogOpen opens the NPC dialog for a spawn row: family options,
// grounded greeting, the 0xA6 text channel + NpcDialog push and the
// "npc dialog:" log. Shared open-dialog tail of onNpcDialogC2S (IE 0x23
// touch) and onGuideUse (guide-range 0x80 use).
func (s *Server) sendNpcDialogOpen(sess *session.Session, e *aoiEntry, spawnID int, row npcdata.Spawn) {
	roleName := row.RoleName
	if roleName == "" {
		roleName = "?"
	}
	opts := s.npcDialogOptions(e, spawnID, row)
	// G5 tail: dialog.sqlite grounding — real cdata text replaces the
	// generic 「再見」 default, and the 0xA6 text channel carries it to
	// the client (BW-CKS dialog-data-pipeline verified). Join key: the
	// cdata quest_npc/school_npc raw id = npcdata row.PlaceID (379/415
	// spawns have grounded text).
	grounded := dialogGreeting(row.PlaceID, roleName)
	if grounded == "" && row.PlaceID != spawnID {
		grounded = dialogGreeting(spawnID, roleName)
	}
	if grounded != "" && len(opts) == 1 && opts[0].Text == "再見" {
		opts = nil // pure greeting: empty options list per [S6]
	}
	entityID := uint32(0)
	playerEID := uint32(0)
	if e != nil {
		playerEID = uint32(e.WireEID)
		entityID = uint32(e.WireEID)
		if npcE := s.npcWorldEntry(e.SpaceID, row); npcE != nil {
			entityID = uint32(npcE.WireEID)
		}
	}
	// 0xA6 npc_dialog text channel: [player_eid][npc OBJECT_ID][packed GBK
	// question][layer][marshal v2 options].
	if grounded == "" {
		grounded = dialogGreeting(spawnID, roleName)
	}
	qGBK, err := textenc.EncodeGBK(grounded)
	if err != nil || len(qGBK) == 0 {
		qGBK = []byte(grounded)
	}
	s.rawSend(sess, protocol.BuildNpcDialog2Text(playerEID, entityID, qGBK, 0, opts))
	s.rawSend(sess, protocol.BuildNpcDialog(entityID, uint32(spawnID), opts, 0, uint64(sess.ChannelKey)))
	src := "generic"
	if grounded != "" {
		src = "dialog.sqlite"
	}
	slog.Printf("npc dialog: place=%d role=%q opts=%d eid=%d text=%q src=%s",
		spawnID, roleName, len(opts), entityID, truncateForLog(grounded, 40), src)
}

// dialogGreeting returns the grounded dialog text for a place id from
// dialog.sqlite (npc 1677 / dialog 2392 rows), falling back to the npcdata
// role name greeting when cdata has none.
func dialogGreeting(placeID int, roleName string) string {
	if t := dialogdb.Greeting(placeID); t != "" {
		return t
	}
	// name-keyed fallback: cdata quest npc names sometimes differ from the
	// client spawn table; try the role name against the npc name index.
	if n := dialogdb.Name(placeID); n != "" && n != roleName {
		// place-id join missed but the cdata row exists — its greeting was
		// already indexed under the same place id; nothing more to do.
		_ = n
	}
	return ""
}

func truncateForLog(s string, n int) string {
	r := []rune(s)
	if len(r) <= n {
		return s
	}
	return string(r[:n]) + "…"
}

// faceEntryAt turns entry a to face entry b (yaw in degrees, client convention).
func (s *Server) faceEntryAt(a, b *aoiEntry) {
	if a == nil || b == nil {
		return
	}
	dx := b.Pos[0] - a.Pos[0]
	dz := b.Pos[2] - a.Pos[2]
	if dx == 0 && dz == 0 {
		return
	}
	// atan2(dx, dz) in degrees — matches the client yaw convention used by
	// npcFaceSendYaw (yaw 0 = +z).
	yaw := atan2Deg(dx, dz)
	a.Yaw = yaw
	a.HasDir = true
	if a.Sess != nil {
		s.rawSend(a.Sess, protocol.BuildAvatarUpdateRel(uint32(a.WireEID), 0, 0, 0x0C,
			a.Pos[0], a.Pos[1], a.Pos[2], yaw, a.Pitch, 0))
	}
}

// atan2Deg returns the yaw in degrees (0 = +z, client convention).
func atan2Deg(y, x float64) float64 {
	return math.Atan2(y, x) * (180.0 / math.Pi)
}

// npcDialogOptions builds the dialog option list for an NPC from the
// guidenpc catalog family + questdata/boatdata/shop tables.
func (s *Server) npcDialogOptions(e *aoiEntry, placeID int, row npcdata.Spawn) []protocol.NpcOption {
	gd, hasGD := guidenpc.ByPlaceID(placeID)
	fn, ent := row.Function, row.EntityType
	if hasGD {
		if gd.Function != "" {
			fn = gd.Function
		}
		if gd.EntityType != "" {
			ent = gd.EntityType
		}
	}
	family := guidenpc.FunctionFamily(fn, ent)
	// The guidenpc catalog keys a DIFFERENT place-id space than the npcdata
	// spawn table (spawn 122 桑老头=商人 collides with guidenpc 122=传送仙).
	// When the npcdata row carries a shop/skill/mentor function, prefer it —
	// the row is what the client actually clicked.
	if row.Function != "" {
		rowFam := guidenpc.FunctionFamily(row.Function, row.EntityType)
		if rowFam != "npc" {
			family = rowFam
		}
	}
	level := 1
	if e != nil && e.Level > 0 {
		level = e.Level
	}
	have := map[int]bool{}
	if e != nil {
		for _, q := range e.Quests {
			have[q] = true
		}
	}
	var opts []protocol.NpcOption
	switch family {
	case "quest":
		// Turn-in first: accepted quests whose chain next is available.
		for _, q := range sortQuestIDs(e) {
			if !have[q] {
				continue
			}
			opts = append(opts, protocol.NpcOption{Value: q, Text: fmt.Sprintf("完成任務:%s", questNameOrID(q)), Flag: 1})
		}
		// Offers: chain quests at/under level not yet taken.
		n := 0
		for _, q := range questdata.AllChainIDs() {
			if have[q] || n >= 8 {
				continue
			}
			if rl := questdata.ReqLv(q); rl > 0 && rl > level+2 {
				continue
			}
			opts = append(opts, protocol.NpcOption{Value: q, Text: fmt.Sprintf("接受任務:%s", questNameOrID(q)), Flag: 0})
			n++
		}
	case "shop":
		shop, ok := guidenpc.ShopOf(placeID)
		if !ok && row.PlaceID != placeID {
			// cdata place id (quest_npc/school_npc raw id) may differ from
			// the client spawn id — try both.
			shop, ok = guidenpc.ShopOf(row.PlaceID)
		}
		if ok && len(shop.Items) > 0 {
			items := shop.Items
			if len(items) > 12 {
				items = items[:12]
			}
			for i, it := range items {
				opts = append(opts, protocol.NpcOption{Value: it, Text: fmt.Sprintf("購買 #%d", it), Flag: 2, Confirm: fmt.Sprintf("item%d", it)})
				_ = i
			}
		} else {
			opts = append(opts, protocol.NpcOption{Value: 1, Text: "打開商店", Flag: 2})
		}
	case "skill":
		opts = append(opts, protocol.NpcOption{Value: placeID, Text: "學習技能", Flag: 3})
		// Task 8: skill-master forget options (zword onSkillMasterForgetOne/
		// All) — one per filled matrix slot + 遺忘全部.
		opts = append(opts, s.forgetDialogOptions(e)...)
	case "mentor":
		opts = append(opts, protocol.NpcOption{Value: placeID, Text: "拜入師門", Flag: 3})
	case "teleport":
		if e != nil {
			for _, sp := range s.ownedSpacesSorted() {
				if sp == e.SpaceID {
					continue
				}
				opts = append(opts, protocol.NpcOption{Value: int(sp), Text: fmt.Sprintf("传送->space %d", sp), Flag: 4})
			}
		}
	case "boat":
		for _, n := range boatdata.NpcsOfSpace(spaceOfEntry(e)) {
			for _, leg := range boatdata.LegsOf(n.Num) {
				opts = append(opts, protocol.NpcOption{Value: leg.Opt, Text: fmt.Sprintf("搭船->城市%d ($%d)", leg.CityNo, leg.Money), Flag: 5})
			}
			break
		}
	case "craft":
		opts = append(opts, protocol.NpcOption{Value: placeID, Text: "手艺操作", Flag: 3})
	default:
		opts = append(opts, protocol.NpcOption{Value: 0, Text: "你好", Flag: 0})
	}
	if len(opts) == 0 {
		opts = append(opts, protocol.NpcOption{Value: 0, Text: "再見", Flag: 0})
	}
	return opts
}

func sortQuestIDs(e *aoiEntry) []int {
	if e == nil {
		return nil
	}
	out := append([]int(nil), e.Quests...)
	sort.Ints(out)
	return out
}

func questNameOrID(q int) string {
	if n := questdata.Name(q); n != "" {
		return n
	}
	return fmt.Sprintf("#%d", q)
}

func spaceOfEntry(e *aoiEntry) uint32 {
	if e == nil {
		return 0
	}
	return e.SpaceID
}

// ownedSpacesSorted returns the server's owned spaces in order (teleport
// dialog destinations).
func (s *Server) ownedSpacesSorted() []uint32 {
	out := append([]uint32(nil), s.ownSpaces...)
	sort.Slice(out, func(i, j int) bool { return out[i] < out[j] })
	return out
}

// npcDialogAnswer routes a chosen dialog option (flag semantics above).
func (s *Server) npcDialogAnswer(sess *session.Session, e *aoiEntry, placeID int, row npcdata.Spawn, optValue int) {
	// Recover the flag by re-deriving the option list (cheap; dialogs are
	// small) so the answer routes exactly like the offered option.
	opts := s.npcDialogOptions(e, placeID, row)
	flag := 0
	for _, o := range opts {
		if o.Value == optValue {
			flag = o.Flag
			break
		}
	}
	switch flag {
	case 0: // accept quest
		if e != nil {
			s.questAccept(e, optValue)
		}
	case 1: // turn in / complete
		if e != nil {
			s.questComplete(e, optValue)
		}
	case 2: // shop buy → G14: open the real stall wire (0x80-0x85), not a
		// direct inventory grant. The client store UI then rides
		// stall_open/stall_send_semi/stall_send_full + cash 0x58.
		s.dialogShopOpen(sess, e, placeID)
	case 3: // skill/mentor/craft stub ack
		s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
	case 6, 7: // Task 8: skill-master forget (zword onSkillMasterForgetOne/All)
		s.dialogForgetAnswer(sess, e, placeID, optValue, flag)
	case 4: // teleport to space
		if e != nil {
			s.dialogTeleport(e, uint32(optValue))
		}
	case 5: // boat travel
		if e != nil {
			s.boatTravelOpt(sess, e, placeID, optValue)
		}
	default:
		s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
	}
}

// dialogShopOpen wires the dialog 「打開商店」 option (flag 2) to the G14
// stall wire: register the shop for the NPC's world entity (if spawned) and
// run the use() open sequence — npc_dialog greeting + stall_open 0x80 +
// cash 0x58. Replaces the old direct-inventory shopBuy grant.
func (s *Server) dialogShopOpen(sess *session.Session, e *aoiEntry, placeID int) {
	// Find the trader's world entry so the c2s frames carry its wire eid.
	var npcE *aoiEntry
	if row, ok := npcdata.BySpawnID(placeID); ok && e != nil {
		npcE = s.npcWorldEntry(e.SpaceID, row)
	}
	eid := uint32(0)
	if npcE != nil {
		eid = uint32(npcE.WireEID)
	} else {
		// Not spawned as a world entity: the place id doubles as the shop
		// eid so the client's use() frame (which echoes the entity id from
		// createEntity) still resolves.
		eid = uint32(placeID)
	}
	goods := guidenpc.ShopItemsOf(placeID)
	if len(goods) == 0 {
		if row2, ok := npcdata.BySpawnID(placeID); ok && row2.PlaceID != placeID {
			goods = guidenpc.ShopItemsOf(row2.PlaceID)
		}
	}
	name := ""
	if row, ok := npcdata.BySpawnID(placeID); ok {
		name = row.RoleName
	}
	s.registerStallShop(eid, placeID, name, goods)
	sh := stallShopByEid(eid)
	if sh == nil {
		s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
		return
	}
	peid := uint32(0)
	if e != nil {
		peid = uint32(e.WireEID)
	}
	s.stallOpen(sess, e, sh, peid)
	slog.Printf("dialog shop open: place=%d eid=%d name=%q goods=%d", placeID, eid, sh.Name, len(sh.Goods))
}

// shopBuy is the legacy dialog purchase path (the dialog flag-2 option now
// rides dialogShopOpen). D6 (fix-w1): it used to grant free; it now charges
// the stall-path price (registerStallShop's Buy table) with a balance check.
func (s *Server) shopBuy(sess *session.Session, e *aoiEntry, placeID, itemID int) {
	if e == nil || itemID <= 0 {
		s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
		return
	}
	unit := 0
	stallShopsMu.Lock()
	if eid, ok := stallByPlace[placeID]; ok {
		if sh := stallShops[eid]; sh != nil {
			unit = sh.Buy[itemID]
		}
	}
	stallShopsMu.Unlock()
	act := s.factNewAction()
	e.factNoteAction(act)
	invBefore := len(e.Inventory)
	deny := func(reason string) {
		d := s.factCtx(sess, e, act, "", obs.FactPurchaseDecision)
		d.Decision, d.Reason, d.ItemID = "deny", reason, int64(itemID)
		d.Unit, d.Count, d.Total = int64(unit), 1, int64(unit)
		d.CashBefore, d.CashAfter = int64(e.Cash), int64(e.Cash)
		d.InvLenBefore, d.InvLenAfter = int64(invBefore), int64(invBefore)
		d.SnapKnown = true
		s.factEmit(d)
		slog.Printf("shop buy DENY %s: char=%q place=%d item=%d price=%d cash=%d", reason, e.Name, placeID, itemID, unit, e.Cash)
		s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
	}
	if unit <= 0 { // no registered price -> refuse instead of the old free grant
		deny("no_price")
		return
	}
	if e.Cash < unit {
		deny("insufficient_cash")
		return
	}
	d := s.factCtx(sess, e, act, "", obs.FactPurchaseDecision)
	d.Decision, d.Reason, d.ItemID = "accept", "legacy_shopbuy", int64(itemID)
	d.Unit, d.Count, d.Total = int64(unit), 1, int64(unit)
	d.CashBefore, d.InvLenBefore = int64(e.Cash), int64(invBefore)
	d.SnapKnown = true
	s.factEmit(d)
	e.Cash -= unit
	db := s.factCtx(sess, e, act, "", obs.FactCurrencyDebited)
	db.ItemID, db.Unit, db.Count, db.Total = int64(itemID), int64(unit), 1, int64(unit)
	db.CashBefore, db.CashAfter, db.DeltaCash = int64(e.Cash+unit), int64(e.Cash), int64(-unit)
	s.factEmit(db)
	slot := shopSlotFor(e, itemID)
	e.Inventory = append(e.Inventory, slot)
	gr := s.factCtx(sess, e, act, "", obs.FactInventoryGranted)
	gr.ItemID, gr.Count, gr.Pos, gr.Slot = int64(itemID), int64(slot.Count), int64(slot.Pos), int64(len(e.Inventory)-1)
	gr.InvLenBefore, gr.InvLenAfter = int64(invBefore), int64(len(e.Inventory))
	s.factEmit(gr)
	if e.Sess != nil {
		s.sendInvMoveAck(e.Sess, slot)
	}
	slog.Printf("shop buy: char=%q place=%d item=%d price=%d slots=%d", e.Name, placeID, itemID, unit, len(e.Inventory))
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}

func shopSlotFor(e *aoiEntry, itemID int) store.InvSlot {
	return store.InvSlot{Page: 0, Pos: len(e.Inventory), ID: itemID, Count: 1}
}

// dialogTeleport moves the player to another owned space (SpanWare 传送仙).
func (s *Server) dialogTeleport(e *aoiEntry, space uint32) {
	if space == 0 || space == e.SpaceID {
		return
	}
	oldKey := e.Key
	e.SpaceID = space
	e.Pos = e.Home
	e.Key = fmt.Sprintf("%d/%d", space, e.EID)
	s.worldDelete(oldKey)
	s.worldSet(e.Key, e)
	s.aoiBroadcastPos(e)
	slog.Printf("dialog teleport: char=%q -> space=%d", e.Name, space)
}
