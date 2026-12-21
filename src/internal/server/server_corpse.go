package server

// G10 corpse loot chain — ported from tw2106serverc zword corpse family:
//   pushCorpsePickable / pushCorpseIsEmpty @0x9b4e20 (BuildEntityProperty 0x1a)
//   pushCorpseProtect @0x9b8cc0 (BuildMonsterProtectID via entity+0x108)
//   onCorpseGetItem @0x9b5e00 (IE 0x82 7B: [corpseEID u32][index u8][page u8][pos u8])
//   corpseLootVerdict @0x9b8980 (protect gate)
// Wire shapes from old dial (dial2, client-verified on real tw2.exe):
//   showItem s2c = varlen 0x80 [eid u32 LE][packed-int pickleLen][cPickle p2 Item-REDUCE list]
//   pickup c2s  = IE 0x82 [corpseEID u32][index u8][page u8][pos u8]  (MSG_C2S_GET_ITEM getItem)
//   ack         = res_insert 0xAE (Role ITEM_INFO page/pos) + monsterRemoveItem 0x69

import (
	"encoding/binary"
	"fmt"

	"tx2/internal/itemdata"
	"tx2/internal/protocol"
	"tx2/internal/randprop"
	"tx2/internal/session"
	"tx2/internal/store"
)

// pickleItemInstances encodes items as the dial2 [L7] Item-instance cPickle
// proto-2 list the real client itemPick GUI requires (isinstance(Item) gate
// in guis/itemPick.o ItemBar.setItem): \x80\x02]( cItem\nItem\n( K id K count t R ... e.
// binint: 0<=v<256 -> 'K'+1byte, else 'J'+i32le (dial2 tx2_loot._binint).
func pickleItemInstances(items []protocol.LootItemRef) []byte {
	out := []byte{0x80, 0x02, 0x5d, 0x28} // PROTO2 EMPTY_LIST MARK
	binint := func(v uint32) []byte {
		if v < 256 {
			return []byte{'K', byte(v)}
		}
		b := make([]byte, 5)
		b[0] = 'J'
		binary.LittleEndian.PutUint32(b[1:], v)
		return b
	}
	for _, it := range items {
		out = append(out, 'c')
		out = append(out, []byte("Item\nItem\n")...) // GLOBAL Item\nItem\n
		out = append(out, '(')                       // MARK
		out = append(out, binint(uint32(it.ID))...)   // Item(id,
		out = append(out, binint(uint32(it.Count))...) // count)
		out = append(out, 't', 'R')                  // TUPLE REDUCE
	}
	out = append(out, 'e', '.') // APPENDS STOP
	return out
}

// bwPackedInt encodes a length the BW writePackedInt way: <255 -> 1 byte,
// else 0xFF + 3 bytes LE (dial2 tx2_loot.pack_int).
func bwPackedInt(n int) []byte {
	if n < 255 {
		return []byte{byte(n)}
	}
	b := make([]byte, 4)
	binary.LittleEndian.PutUint32(b, uint32(n))
	return append([]byte{0xFF}, b[1:]...)
}

// pushCorpseLootShow sends the corpse showItem frame (raw varlen 0x80,
// dial2 build_show_item shape) to the killer and nearby viewers:
// [0x80][len BE16][eid u32 LE][packed-int pickleLen][pickle Item list].
func (s *Server) pushCorpseLootShow(killer *aoiEntry, m *monsterRec) {
	if killer == nil || m == nil || len(m.Loot) == 0 {
		return
	}
	refs := make([]protocol.LootItemRef, 0, len(m.Loot))
	for _, l := range m.Loot {
		if l == nil {
			continue
		}
		name := ""
		if it, ok := itemdata.Get(l.Item); ok {
			name = it.Name
		}
		refs = append(refs, protocol.LootItemRef{
			ID: l.Item, Count: l.Count, Star: l.Star,
			Props: []randprop.Prop{{Name: name}},
		})
	}
	pickle := pickleItemInstances(refs)
	body := make([]byte, 0, 4+len(pickle)+4)
	var e [4]byte
	binary.LittleEndian.PutUint32(e[:], uint32(m.EID))
	body = append(body, e[0], e[1], e[2], e[3])
	body = append(body, bwPackedInt(len(pickle))...)
	body = append(body, pickle...)
	frame := make([]byte, 0, 3+len(body))
	frame = append(frame, 0x80)
	frame = append(frame, byte(len(body)>>8), byte(len(body)))
	frame = append(frame, body...)
	s.rawSend(killer.Sess, frame)
	s.broadcastToViewersOfPlayer(killer, frame)
	slog.Printf("corpse showItem: mon=%d eid=%d items=%d picklen=%d framelen=%d",
		m.EID, uint32(m.EID), len(refs), len(pickle), len(frame))
}

// pushCorpsePickable announces a lootable corpse to the killer:
// entity property 0x1a flag=0 (not empty) + protect ID when set.
// Port of pushCorpsePickable -> pushCorpseIsEmpty(0) + pushCorpseProtect.
func (s *Server) pushCorpsePickable(killer *aoiEntry, m *monsterRec) {
	if killer == nil || m == nil {
		return
	}
	s.rawSend(killer.Sess, protocol.BuildEntityProperty(uint32(m.EID), 0x1a, []byte{0}, 1, 0, 0))
	if m.ProtectID != 0 {
		s.rawSend(killer.Sess, protocol.BuildMonsterProtectID(uint32(m.EID), uint32(m.ProtectID), 0, 0))
	}
}

// monsterByWireEID finds a monsterRec by its wire entity id (EID).
func (s *Server) monsterByWireEID(wire uint32) *monsterRec {
	monstersMu.RLock()
	defer monstersMu.RUnlock()
	for _, m := range monsters {
		if int32(wire) == m.EID {
			return m
		}
	}
	return nil
}

// onCorpseGetItem handles IE 0x82 with a 7-byte corpse pickup body:
// [corpseEID u32 LE][index u8][page u8][pos u8]. Port of onCorpseGetItem
// @0x9b5e00: index into the corpse loot list, protect verdict, InvAlloc
// (stack-merge or new slot), res_insert 0xAE ack, monsterRemoveItem 0x69,
// corpse-empty property 0x1a flag=1 when the last item is taken.
func (s *Server) onCorpseGetItem(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	if len(body) < 7 {
		slog.Printf("onCorpseGetItem: short body len=%d tag=%q", len(body), sessTag(sess))
		return
	}
	corpseEID := binary.LittleEndian.Uint32(body[0:4])
	index := int(int8(body[4]))
	page := int(body[5])
	pos := int(body[6])
	if e == nil {
		slog.Printf("onCorpseGetItem: no entry tag=%q corpse=%d", sessTag(sess), corpseEID)
		return
	}
	m := s.monsterByWireEID(corpseEID)
	if m == nil {
		slog.Printf("onCorpseGetItem: corpse %d not found", corpseEID)
		return
	}
	if !m.Dead {
		slog.Printf("onCorpseGetItem: monster %d not a corpse (dead=%v)", m.EID, m.Dead)
		return
	}
	if index < 0 || index >= len(m.Loot) {
		slog.Printf("onCorpseGetItem: index %d out of range (loot=%d) mon=%d", index, len(m.Loot), m.EID)
		return
	}
	loot := m.Loot[index]
	if loot == nil {
		slog.Printf("onCorpseGetItem: loot[%d] nil mon=%d", index, m.EID)
		return
	}
	// corpseLootVerdict @0x9b8980: protect ID gate — a protected corpse is
	// only lootable by its protector.
	if m.ProtectID != 0 && m.ProtectID != int32(e.WireEID) {
		slog.Printf("onCorpseGetItem: verdict reject mon=%d protect=%d want=%d", m.EID, m.ProtectID, e.WireEID)
		return
	}
	// InvAlloc: stack-merge into an existing slot when capacity allows,
	// else allocate a new slot at the client-requested (page,pos).
	count := loot.Count
	if count <= 0 {
		count = 1
	}
	slot := stallFindSlot(e, loot.Item, count)
	newPage, newPos := page, pos
	if slot >= 0 {
		e.Inventory[slot].Count += count
		newPage, newPos = e.Inventory[slot].Page, e.Inventory[slot].Pos
	} else {
		if page == 0 && pos == 0 {
			newPos = len(e.Inventory) & 0xff
		}
		e.Inventory = append(e.Inventory, store.InvSlot{Page: page, Pos: newPos, ID: loot.Item, Count: count})
	}
	// res_insert 0xAE ack (Role ITEM_INFO), mirrors the stall buy path.
	s.pushStallResInsert(sess, uint32(e.WireEID), loot.Item, count, newPage, newPos)
	// signature glue for the 0x9acd80 port (who/item added; loot item display
	// name falls back to the numeric id when itemdata misses)
	lootName := fmt.Sprintf("#%d", loot.Item)
	if it, ok := itemdata.Get(loot.Item); ok && it.Name != "" {
		lootName = it.Name
	}
	s.pushCombatItemGain(e, e.Name, lootName)
	// remove the taken slot from the corpse.
	m.Loot = append(m.Loot[:index], m.Loot[index+1:]...)
	s.rawSend(sess, protocol.BuildMonsterRemoveItem(uint32(m.EID), int64(index), 0, 0))
	if len(m.Loot) == 0 {
		// pushCorpseIsEmpty(eid, 1): corpse now empty.
		s.rawSend(sess, protocol.BuildEntityProperty(uint32(m.EID), 0x1a, []byte{1}, 1, 0, 0))
	}
	s.persistRoleData(e)
	if s.Store != nil {
		if err := s.Store.SaveCharacterInventory(roleToCharacter(e)); err != nil {
			slog.Printf("corpse pickup: save inventory %q: %v", e.Name, err)
		}
	}
	slog.Printf("corpse pickup: char=%q mon=%d item=%d x%d -> page=%d pos=%d inv=%d lootLeft=%d",
		sessTag(sess), m.EID, loot.Item, count, newPage, newPos, len(e.Inventory), len(m.Loot))
}
