// builders_c.go — corpus 0x019c-channel clientInterface varlen builders
// (lane #14 corpus-op-builders, 2026-12-30). Fields from the 91b decode
// (tx2-go-re-wt-obs2/data/draft/9c01_inner_spec.json; golden-session-1222
// frames). Every corpus data op >0x3d is varlen wire
// [9c01][key][op][BE16 bodyLen][body][seq][echo][01]; the b8 frames these
// builders emit are wrapped to that keyed form by chanWrapB801
// (server_core.go:481, = ORIG chanWrap@0x978500) — same path as
// BuildQuestsPropUpdate (0xf1). Body = [eid u32 LE][payload] throughout.
//
// Status per golden-1222 sample count: ops with >=10 frames in a single
// length class are verified (byte-exact parity tests in
// builders_corpus_golden_test.go); ops with 3-10 frames are inferred
// (field semantics thin). Not built here (NOT_ENOUGH_EVIDENCE): 0x0b/0x8c/
// 0xbd (multiple length classes, no per-class field split), 0x0e/0x8d/
// 0xdb/0xdc/0xf0 (<3 frames), 0x36/0x37/0x38/0x3b (objdump only, no data
// sample) — 0xd6 resolved by lane #59 (8B class built; its 19B class =
// 7×u16+u8 has no ORIG field split, kept unbuilt). NOTE: the 0x36-0x3b
// entries here are client stub-table varlen ids 0x00-0x3d, unrelated to the
// down-0xc0-0xff EntityProperty band.
// Already built elsewhere (do not rewrite): 0x0a/0x0c/0x0f/0x33/
// 0xed/0xf1/0xf2, stall family 0x80-0x84 (build_stall.go), 0x9a/0xbb/0xbc/
// 0xd8 (build_stall.go), 0xb3/0xb4 (tagged.go).
package protocol

// chanOwnBody packs [eid u32 LE][payload] into a channel clientInterface
// varlen frame (op = msgID low byte; a5 = channel key slot, a6 tail slot —
// both consumed/replaced by chanWrapB801).
func chanOwnBody(op byte, entityID uint32, payload []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 4+len(payload))
	body = append(body, le32(entityID)...)
	body = append(body, payload...)
	return BuildClientInterface(uint32(op), body, len(body), len(body), a5, a6)
}

// chanEidU16s packs [u32 count][u16 LE x count].
func chanEidU16s(op byte, entityID uint32, vals []uint16, a5, a6 uint64) []byte {
	p := make([]byte, 0, 4+2*len(vals))
	p = append(p, le32(uint32(len(vals)))...)
	for _, v := range vals {
		p = append(p, le16(v)...)
	}
	return chanOwnBody(op, entityID, p, a5, a6)
}

// Lane #59 ORIG naming evidence (2026-12-30): the whole down 0xc0-0xff data
// op band is ORIG BuildEntityProperty — msgID = (propID & 0x3f) | 0xc0, body
// [eid u32][prop data] (extract/pseudo-text/protocol/BuildEntityProperty.c:68,
// recovered at 0x801480; Go twin BuildEntityProperty uses the same formula).
// Per-op ORIG callers: 0xc0=prop 0x00 combat/death flag (BuildInCombatProp,
// playerDie.func1, monsterSendCombat.func1, clearCombatForHell.func1);
// 0xc4=prop 0x04 speed u32 (broadcastMonsterSp.func1, petRegenTick);
// 0xcb=prop 0x0b / 0xcc=prop 0x0c avatar attribute rows
// (sendAvatarAttributes); 0xd6=prop 0x16 damage/heal u32 (landHit.func2,
// petAttack.func1, skillDamageMonster.func1, monsterIdleHealTick.func1);
// 0xda=prop 0x1a corpse-empty flag (pushCorpseIsEmpty); 0xe4=prop 0x24
// attribute rows u16x13 (sendAvatarAttributes.func3); 0xe5=prop 0x25 HP u32
// (sendAvatarAttributes; lane87 session1 e5/e6 HP pair). No ORIG caller in
// the decompiled subset (corpus-only builders, shape verified):
// 0xc7=prop 0x07, 0xd4=prop 0x14, 0xd9=prop 0x19 (pushMonsterMaxHp passes a
// variable prop id), 0xe6=prop 0x26, 0xe7=prop 0x27, 0xe9=prop 0x29.
//
// BuildChan99GbkNotice — 0x99 GBK text notice [eid][u8 len][GBK text]
// (38 frames, lens 43/45/61).
func BuildChan99GbkNotice(entityID uint32, gbk []byte, a5, a6 uint64) []byte {
	p := make([]byte, 0, 1+len(gbk))
	p = append(p, byte(len(gbk)))
	p = append(p, gbk...)
	return chanOwnBody(0x99, entityID, p, a5, a6)
}

// BuildChanC0EidU8 — 0xc0 [eid][u8] (inferred: 8 frames).
func BuildChanC0EidU8(entityID uint32, v uint8, a5, a6 uint64) []byte {
	return chanOwnBody(0xc0, entityID, []byte{v}, a5, a6)
}

// BuildChanC1EidU8 — 0xc1 [eid][u8] (50 frames).
func BuildChanC1EidU8(entityID uint32, v uint8, a5, a6 uint64) []byte {
	return chanOwnBody(0xc1, entityID, []byte{v}, a5, a6)
}

// BuildChanC3EidU32 — 0xc3 [eid][u32] (38 frames).
func BuildChanC3EidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xc3, entityID, le32(v), a5, a6)
}

// BuildChanC4EidU32 — 0xc4 [eid][u32] (40 frames).
func BuildChanC4EidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xc4, entityID, le32(v), a5, a6)
}

// BuildChanC7EidF32 — 0xc7 [eid][f32] (24 frames; golden value 3.0).
func BuildChanC7EidF32(entityID uint32, v float32, a5, a6 uint64) []byte {
	return chanOwnBody(0xc7, entityID, f32bits(v), a5, a6)
}

// BuildChanC9EidU16s — 0xc9 [eid][u32 count][u16 x count] (12 frames).
func BuildChanC9EidU16s(entityID uint32, vals []uint16, a5, a6 uint64) []byte {
	return chanEidU16s(0xc9, entityID, vals, a5, a6)
}

// BuildChanCbEidU16s — 0xcb same shape (30 frames).
func BuildChanCbEidU16s(entityID uint32, vals []uint16, a5, a6 uint64) []byte {
	return chanEidU16s(0xcb, entityID, vals, a5, a6)
}

// BuildChanCcEidU16s — 0xcc same shape (30 frames).
func BuildChanCcEidU16s(entityID uint32, vals []uint16, a5, a6 uint64) []byte {
	return chanEidU16s(0xcc, entityID, vals, a5, a6)
}

// BuildChanD0EidTarget — 0xd0 [eid][target eid u32] (inferred: 4 frames).
func BuildChanD0EidTarget(entityID, target uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xd0, entityID, le32(target), a5, a6)
}

// BuildChanD3EidU16 — 0xd3 [eid][u16] (inferred: 8 frames).
func BuildChanD3EidU16(entityID uint32, v uint16, a5, a6 uint64) []byte {
	return chanOwnBody(0xd3, entityID, le16(v), a5, a6)
}

// BuildChanD4EidU16 — 0xd4 [eid][u16] (inferred: 8 frames).
func BuildChanD4EidU16(entityID uint32, v uint16, a5, a6 uint64) []byte {
	return chanOwnBody(0xd4, entityID, le16(v), a5, a6)
}

// BuildChanD5EidU8 — 0xd5 [eid][u8] (10 frames; golden all zero byte).
func BuildChanD5EidU8(entityID uint32, v uint8, a5, a6 uint64) []byte {
	return chanOwnBody(0xd5, entityID, []byte{v}, a5, a6)
}

// BuildChanD6EidU32 — 0xd6 [eid][u32] (lane #59: 28 frames in the 8B
// class; ORIG prop 0x16 damage/heal value, callers above). The 10-frame 19B
// class (payload 7×u16+u8) has no ORIG field split — not built.
func BuildChanD6EidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xd6, entityID, le32(v), a5, a6)
}

// BuildChanD7EidU32 — 0xd7 [eid][u32] (10 of 12 frames; the other 2 carry
// a 13B body not field-split — see report).
func BuildChanD7EidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xd7, entityID, le32(v), a5, a6)
}

// BuildChanD9EidU16 — 0xd9 [eid][u16] (96 frames).
func BuildChanD9EidU16(entityID uint32, v uint16, a5, a6 uint64) []byte {
	return chanOwnBody(0xd9, entityID, le16(v), a5, a6)
}

// BuildChanDaEidU8 — 0xda [eid][u8] (lane #59: 6 frames; ORIG prop 0x1a
// pushCorpseIsEmpty — bool flag 0/1).
func BuildChanDaEidU8(entityID uint32, v uint8, a5, a6 uint64) []byte {
	return chanOwnBody(0xda, entityID, []byte{v}, a5, a6)
}

// BuildChanDaEidU16 — 0xda [eid][u16] (96 frames; golden values 600/120/200
// match the u32 variant below value-for-value).
func BuildChanDaEidU16(entityID uint32, v uint16, a5, a6 uint64) []byte {
	return chanOwnBody(0xda, entityID, le16(v), a5, a6)
}

// BuildChanDaEidU32 — 0xda [eid][u32] (22 frames, same values as u16 form).
func BuildChanDaEidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xda, entityID, le32(v), a5, a6)
}

// BuildChanE4EidU16s — 0xe4 [eid][u16 x13] (30 frames; NO count prefix,
// unlike 0xc9/0xcb/0xcc).
func BuildChanE4EidU16s(entityID uint32, vals []uint16, a5, a6 uint64) []byte {
	p := make([]byte, 0, 2*len(vals))
	for _, v := range vals {
		p = append(p, le16(v)...)
	}
	return chanOwnBody(0xe4, entityID, p, a5, a6)
}

// BuildChanE5EidU32 — 0xe5 player-own state (HP, lane87 session1 e5/e6
// pair) [eid][u32] (72 frames).
func BuildChanE5EidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xe5, entityID, le32(v), a5, a6)
}

// BuildChanE6EidU32 — 0xe6 HP sibling [eid][u32] (114 frames).
func BuildChanE6EidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xe6, entityID, le32(v), a5, a6)
}

// BuildChanE7EidU16 — 0xe7 [eid][u16] (66 frames).
func BuildChanE7EidU16(entityID uint32, v uint16, a5, a6 uint64) []byte {
	return chanOwnBody(0xe7, entityID, le16(v), a5, a6)
}

// BuildChanE8EidU32 — 0xe8 [eid][u32] (inferred: 6 frames).
func BuildChanE8EidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xe8, entityID, le32(v), a5, a6)
}

// BuildChanE9EidU16 — 0xe9 [eid][u16] (30 frames).
func BuildChanE9EidU16(entityID uint32, v uint16, a5, a6 uint64) []byte {
	return chanOwnBody(0xe9, entityID, le16(v), a5, a6)
}

// BuildChanEeEidU32 — 0xee [eid][u32] (inferred: 6 frames; golden value
// 0x00700001 mirrors the 0xd3/0xd4 eid-argument shape).
func BuildChanEeEidU32(entityID uint32, v uint32, a5, a6 uint64) []byte {
	return chanOwnBody(0xee, entityID, le32(v), a5, a6)
}
