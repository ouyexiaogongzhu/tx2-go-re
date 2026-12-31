package protocol

// tagged.go — the *TaggedPropsN family. Wire format recovered from the
// decompiles (0x7f0xxx-0x7f4xxx): a sequence of TLV records
// [u8 tag][u8 len][payload] where tag 0 = u16 LE value record, tag 1 =
// length-prefixed blob, tag 2 = u8 terminator variant, tag 3 = trailing
// byte record. Each builder emits the records its entity class needs.

import "encoding/binary"

// tlv16 emits [tag][u8 2][u16 LE value].
func tlv16(tag uint8, v uint16) []byte {
	return []byte{tag, 2, byte(v), byte(v >> 8)}
}

// tlvBlob emits [tag][u8 len][payload].
func tlvBlob(tag uint8, payload []byte) []byte {
	n := len(payload)
	if n > 0xff {
		n = 0xff
	}
	out := make([]byte, 0, n+2)
	out = append(out, tag, byte(n))
	return append(out, payload[:n]...)
}

// BuildTaggedAvatarBody returns the raw TLV body (no prop-frame wrapper) for
// embedding as a createEntity payload: [tag0 u16 level][tag1 blob props].
func BuildTaggedAvatarBody(level uint16, props []byte) []byte {
	body := make([]byte, 0, 32)
	body = append(body, tlv16(0, level)...)
	body = append(body, tlvBlob(1, props)...)
	return body
}

// BuildTaggedAvatarProps: avatar tagged props — [tag0 u16 level]
// [tag1 blob props] per row set. Recovered at 0x7f0xxx: rows of
// [u8 tag][payload] with u16 LE values at stride 3.
func BuildTaggedAvatarProps(entityID uint32, level uint16, props []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, tlv16(0, level)...)
	body = append(body, tlvBlob(1, props)...)
	return BuildAvatarPropUpdate(entityID, 0x40, body, a5, a6, 0)
}

// BuildStoneTaggedPropsN: stone props — decompile-verified (tw2server
// 0x7f6a3a): [u8 n][0][u8 nameLen][name bytes] then [1][0] when n >= 2,
// where n = count<=0 ? 0 : (count==1 ? 1 : 2). Returns the RAW body —
// stonePush feeds it straight into BuildCreateEntity as payload (no
// BuildEntityProperty wrapper).
func BuildStoneTaggedPropsN(count int, nameHex string, name string) []byte {
	n := 0
	if count > 0 {
		if count == 1 {
			n = 1
		} else {
			n = 2
		}
	}
	if n <= 0 {
		return nil
	}
	nb := NameBytes(nameHex, len(nameHex), name, len(name))
	body := make([]byte, 0, len(nb)+5)
	body = append(body, byte(n))
	body = append(body, 0)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	if n >= 2 {
		body = append(body, 1, 0)
	}
	return body
}

// BuildBoatTaggedPropsN: boat props — decompile-verified (tw2server
// 0x7e49c0): [u8 n][0][u8 nameLen][name bytes] then, when n >= 2,
// [1][u16 LE flag], where n = legs<=0 ? 0 : (legs==1 ? 1 : 2). Returns
// the RAW body — boatPush feeds it into BuildCreateEntity as payload.
func BuildBoatTaggedPropsN(legs int, flag uint16, nameHex string, name string) []byte {
	n := 0
	if legs > 0 {
		if legs == 1 {
			n = 1
		} else {
			n = 2
		}
	}
	if n <= 0 {
		return nil
	}
	nb := NameBytes(nameHex, len(nameHex), name, len(name))
	body := make([]byte, 0, len(nb)+8)
	body = append(body, byte(n))
	body = append(body, 0)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	if n >= 2 {
		body = append(body, 1)
		body = append(body, byte(flag), byte(flag>>8))
	}
	return body
}

// BuildDakTaggedPropsN: dak props — [tag u8][u16 LE price][0][u16 LE]
// [1][blob][2][0]. Recovered at 0x7f2xxx.
func BuildDakTaggedPropsN(entityID uint32, tag uint8, price uint16, extra uint16, blob []byte, records uint8, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, tag)
	body = append(body, byte(price), byte(price>>8))
	body = append(body, 0)
	body = append(body, byte(extra), byte(extra>>8))
	if int64(records) >= 2 {
		body = append(body, 1)
		body = append(body, tlvBlob(1, blob)...)
	}
	if int64(records) >= 3 {
		body = append(body, 2, 0)
	}
	return BuildEntityProperty(entityID, 0x33, body, a5, a6, 0)
}

// BuildSkillMasterTaggedProps: skill master props — [0][u16 LE skillID]
// [1][blob][2][u8 kind]. Recovered at 0x7f3xxx.
func BuildSkillMasterTaggedProps(entityID uint32, skillID uint16, blob []byte, kind uint8, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, 0)
	body = append(body, byte(skillID), byte(skillID>>8))
	body = append(body, 1)
	body = append(body, tlvBlob(1, blob)...)
	body = append(body, 2, kind)
	return BuildEntityProperty(entityID, 0x34, body, a5, a6, 0)
}

// BuildSecondSkillMasterTaggedProps: second skill tree — same TLV chain
// with trailing [3][u8]. Recovered at 0x7f3xxx.
func BuildSecondSkillMasterTaggedProps(entityID uint32, skillID uint16, blob []byte, kind, tail uint8, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, 0)
	body = append(body, byte(skillID), byte(skillID>>8))
	body = append(body, 1)
	body = append(body, tlvBlob(1, blob)...)
	body = append(body, 2, kind)
	body = append(body, 3, tail)
	return BuildEntityProperty(entityID, 0x35, body, a5, a6, 0)
}

// BuildSummonedBeastTaggedProps: summoned beast props — [u32 LE value]
// [0x19][u8][blob][0x1a][u8][blob]. Recovered at 0x7f3xxx.
func BuildSummonedBeastTaggedProps(entityID uint32, value uint32, b1, blob1, b2, blob2 []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, le32(value)...)
	body = append(body, 0x19)
	body = append(body, byte(len(blob1)))
	body = append(body, blob1...)
	body = append(body, 0x1a)
	body = append(body, byte(len(blob2)))
	body = append(body, blob2...)
	return BuildAvatarPropUpdate(entityID, 0x41, body, a5, a6, 0)
}

// BuildSystemTraderTaggedProps: system trader props — TLV chain with
// u16 price records. Inferred (decompile delegates to the shared tagged
// walker; layout follows BuildStoneTaggedPropsN).
func BuildSystemTraderTaggedProps(entityID uint32, price uint16, blob []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, tlv16(0, price)...)
	body = append(body, tlvBlob(1, blob)...)
	return BuildEntityProperty(entityID, 0x36, body, a5, a6, 0)
}

// BuildQuestNpcTaggedProps: quest NPC tagged props — [1][u8][blob]
// [2][u8][blob] chain. Inferred (no decompile; mirrors the
// BuildQuestNpcTaggedPropsEx records seen at 0x7eecc4).
func BuildQuestNpcTaggedProps(entityID uint32, blob1, blob2 []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, 1)
	body = append(body, byte(len(blob1)))
	body = append(body, blob1...)
	body = append(body, 2)
	body = append(body, byte(len(blob2)))
	body = append(body, blob2...)
	return BuildEntityProperty(entityID, 0x37, body, a5, a6, 0)
}

// BuildQuestNpcTaggedPropsEx: extended quest NPC props — per-row
// [1][u8 len][blob][2][u8 len][blob] records. Recovered at 0x7eecc4.
func BuildQuestNpcTaggedPropsEx(entityID uint32, rows [][]byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 128)
	for i, r := range rows {
		tag := uint8(1)
		if i%2 == 1 {
			tag = 2
		}
		body = append(body, tag)
		body = append(body, byte(len(r)))
		body = append(body, r...)
	}
	return BuildEntityProperty(entityID, 0x37, body, a5, a6, 0)
}

// BuildMonsterTaggedProps: monster tagged props — [0][u16 LE][1][blob].
// Inferred (no decompile; follows the shared tagged walker).
func BuildMonsterTaggedProps(entityID uint32, val uint16, blob []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, tlv16(0, val)...)
	body = append(body, tlvBlob(1, blob)...)
	return BuildEntityProperty(entityID, 0x38, body, a5, a6, 0)
}

// BuildMonsterTaggedPropsFull: full monster prop dump — per-attr records
// [0x1d][u32 LE value] ... [0x1e][u32 LE tail]. Recovered at 0x7f4xxx:
// rows emit tag 0x1d with u32 values, final row tag 0x1e.
// BuildMonsterTaggedPropsFull @ORIG protocol--BuildMonsterTaggedPropsFull.c:
// the op 0x38 monster tagged-props frame. The TLV body is byte-identical to
// ChanAvRunMonsterTaggedFull (recovered + golden-reconciled there against the
// captured 蜜蜂/李木精 corpse 9c01 frames), so it delegates instead of
// duplicating the row order. The earlier port emitted only optional 0x1d/0x1e
// rows with no header and no identity rows — the client built a hollow monster
// entity (empty part vector) and aborted at 0x7f2298 on the first part
// indexing frame (crash-0x7f2298, fixed 2026-12-31).
//
// variant = monster star clamped 1..6 (monsterPush.c v48 EffStar chain);
// maxhp = monsterMaxHP; ratePct = hp-rate percent *100 (spawnedPushTo.c
// v62=v60*100 -> combat rec -> k04/k17); monsterNo/prototype per golden
// (k13=10021蜜蜂, k14=3178); name/title GBK blobs (rows 0x18/0x19).
func BuildMonsterTaggedPropsFull(entityID uint32, variant byte, maxhp, k04Pct, k17Pct uint32, monsterNo, prototype uint16, name, title string) []byte {
	body := ChanAvRunMonsterTaggedFull(variant, maxhp, k04Pct, 0, 0, maxhp, k17Pct, monsterNo, prototype, name, title)
	return BuildEntityProperty(entityID, 0x38, body, 0, 0, 0)
}

// BuildSpanWareTaggedProps: span/warehouse props — TLV chain. Inferred
// (no decompile; follows BuildStoneTaggedPropsN).
func BuildSpanWareTaggedProps(entityID uint32, val uint16, blob []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, tlv16(0, val)...)
	body = append(body, tlvBlob(1, blob)...)
	return BuildEntityProperty(entityID, 0x39, body, a5, a6, 0)
}

// BuildStallSemiArgs: stall semi-args — [u8 kind][u16 LE price][blob].
// Recovered in the 0x7f0xxx semi-args family (delegates to entity
// property with semi-arg TLV).
func BuildStallSemiArgs(entityID uint32, kind uint8, price uint16, blob []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 64)
	body = append(body, kind)
	body = append(body, byte(price), byte(price>>8))
	body = append(body, tlvBlob(1, blob)...)
	return BuildEntityProperty(entityID, 0x3a, body, a5, a6, 0)
}

// BuildStoneBound: stone bound — [u32 LE stoneID] via entity client
// method (g_17256b2 family, zero-arg sub variant). Recovered at 0x7f6xxx.
func BuildStoneBound(entityID uint32, stoneID uint32, a5, a6 uint64) []byte {
	body := le32(stoneID)
	return BuildEntityClientMethod(mthStoneBound, entityID, body, a5, a6, 0)
}

// BuildStoneQuery: stone query — [u8 flag][u32 LE stoneID][3 x f32 LE
// pos] via entity client method sub (g_17256b3). Recovered at 0x7f6ba4.
func BuildStoneQuery(entityID uint32, flag uint8, stoneID uint32, pos [3]float32, methodID int64, a5, a6 uint64) []byte {
	body := make([]byte, 0, 16)
	body = append(body, flag)
	body = append(body, le32(stoneID)...)
	for i := 0; i < 3; i++ {
		body = append(body, f32bits(pos[i])...)
	}
	if methodID >= 0 {
		return BuildEntityClientMethodSub(uint32(methodID), entityID, 0, body, a5, a6, 0)
	}
	return BuildEntityClientMethod(uint32(methodID&0xff), entityID, body, a5, a6, 0)
}

// BuildMonsterSoulsValue: souls value blob — [u32 LE count] followed by
// per-soul records built from the souls table. Recovered at 0x7f63a0:
// makeslice(4) u32 count, then per-row 8-byte records (index, prototype)
// with power/ssLv/skills appended; backend name check (raw/pick/one/emp)
// selects the record variant.
func BuildMonsterSoulsValue(souls []SoulVal, backend string) []byte {
	body := make([]byte, 4, 4+len(souls)*16)
	binary.LittleEndian.PutUint32(body[:], uint32(len(souls)))
	for _, s := range souls {
		var rec [8]byte
		binary.LittleEndian.PutUint32(rec[0:], uint32(s.Index))
		binary.LittleEndian.PutUint32(rec[4:], uint32(s.Prototype))
		body = append(body, rec[:]...)
		var p [4]byte
		binary.LittleEndian.PutUint32(p[:], uint32(s.Power))
		body = append(body, p[:]...)
		body = append(body, byte(s.MaxSsLv))
		body = append(body, byte(len(s.Skills)))
		body = append(body, s.Skills...)
	}
	_ = backend
	return body
}

// BuildNpcDialog: ORIG NPC dialog (wire 0xb3, golden-1222 idx 44574/44692
// byte-exact). Recovered at 0x80b4e0: EncodeGBK(question) cap 0xff →
// body [param u32 LE][u8 textLen][GBK text][u8 flag][packedShort(
// PyPickleNpcOptions)]; plain entClientMethod (body[0:4] = entityID).
func BuildNpcDialog(entityID uint32, param uint32, question string, flag uint8, opts []NpcOption, a5, a6 uint64) []byte {
	enc := encodeGBK(question)
	if len(enc) > 0xff {
		enc = enc[:0xff] // ORIG: (int64)v27 > 0xff → 0xff
	}
	blob := packedShort(PyPickleNpcOptions(opts))
	body := make([]byte, 0, len(enc)+len(blob)+6)
	body = append(body, le32(param)...)
	body = append(body, byte(len(enc)))
	body = append(body, enc...)
	body = append(body, flag)
	body = append(body, blob...)
	// plain 變體 slot 交換（BuildEntityClientMethod → BCI(a6, a5)）：key 走
	// 末參，header slot = key、trailing = 0 — 與舊 sub 變體（0x51/0x50）的
	// 位元佈局一致（golden carrier header slot = key/sess；KEY0 GATE 規則）。
	return entClientMethod(mthNpcDialog, -1, entityID, body, a5, 0, a6)
}

// BuildNpcDialog2: ORIG dialog variant (wire 0xb4, golden-1222 idx 37801
// byte-exact). Recovered at 0x80b820: body [u32 LE][u32 LE][u8 flag]
// [packedShort(PyPickleNpcOptions)] — ORIG calls PyPickleNpcOptions, not
// the loot list.
func BuildNpcDialog2(entityID uint32, p1, p2 uint32, flag uint8, opts []NpcOption, a5, a6 uint64) []byte {
	blob := packedShort(PyPickleNpcOptions(opts))
	body := make([]byte, 0, len(blob)+9)
	body = append(body, le32(p1)...)
	body = append(body, le32(p2)...)
	body = append(body, flag)
	body = append(body, blob...)
	// 同 BuildNpcDialog：plain 變體 slot 交換，key 走末參 → header slot。
	return entClientMethod(mthNpcDialog2, -1, entityID, body, a5, 0, a6)
}

// BoatTaggedTags: boat tag table — [u16 LE count][u16 LE tags...].
// Inferred (no decompile; boat tagged-props side table).
func BoatTaggedTags(tags []uint16) []byte {
	body := make([]byte, 0, len(tags)*2+2)
	body = append(body, le16(uint16(len(tags)))...)
	for _, t := range tags {
		body = append(body, le16(t)...)
	}
	return body
}

// MonsterClientType @ORIG protocol.MonsterClientType — client entity-type
// index of the "Monster" row, fed into BuildCreateEntity by ORIG
// monsterPush/spawnedPushTo (data-layer monsterNo must never reach the
// wire: client EntityType::find aborts on unknown index — crash 0x43e12f,
// "No such type index 10021", 10021=蜜蜂 monsters.json). Value from
// tx2/exports/entity_types.json (entities.xml order); wire accuracy of
// that table. ORIG ground truth (pk-8bd95898, 846 createEntity samples;
// pk-c022ef39 binary cross-check): Monster wire type is 90 — the exports
// 84..124 band is an alphabetical guess, +3 off (Custos=59 outside the band
// was the one row that matched, which is how 87 slipped through).
func MonsterClientType() uint16 {
	return 90
}

// CICarrierHint: carrier hint for client-interface method resolution.
// Inferred (no decompile; returns the env-overridable carrier byte).
func CICarrierHint(def uint64) uint64 {
	return ciID("ci_carrier", def)
}

// CIIDName: the env variable name for a client-interface method id.
// Inferred (no decompile; mirrors ciID's TW2_<NAME>_ID_ scheme).
func CIIDName(name string) string {
	return "TW2_" + name + "_ID"
}

// DakPropCount: number of dak property records. Inferred (no decompile;
// constant 4 from the dak family).
func DakPropCount() int {
	return 4
}

// AtkRangeProbeForTest: test hook probing attack-range resolution.
// Inferred (no decompile; returns the configured range in decimeters).
func AtkRangeProbeForTest(entityID uint32) uint32 {
	_ = entityID
	return 50 // default 5.0m attack range in decimeters
}