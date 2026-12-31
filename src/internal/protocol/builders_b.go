package protocol

// builders_b.go — chat / character / cell-player / space-data builders.
// Reconstructed from zword pseudocode (tw2gate.exe).

import (
	"encoding/binary"
	"math"
)

// BuildCellPlayerHeaderV: [u32 LE field1][u32 LE field2][6 x f32 LE]
// [payload] (0x20 header + payload, NO length prefix) via
// BuildClientInterface(msgID 7). Recovered at 0x7dfb73; round-2
// re-decompile (tw2server 0x800e53) confirms: makeslice(0x20+paylen),
// f1@0, f2@4, 6xf32@8..0x20, memmove payload@0x20 — no u32 extraLen.
func BuildCellPlayerHeaderV(f1, f2 uint32, vals [6]float32, payload []byte, a5, a6 uint64) []byte {
	body := make([]byte, 0, 0x20+len(payload))
	body = append(body, le32(f1)...)
	body = append(body, le32(f2)...)
	for i := 0; i < 6; i++ {
		body = append(body, f32bits(vals[i])...)
	}
	body = append(body, payload...)
	return BuildClientInterface(7, body, len(body), len(body), a5, a6)
}

// BuildCharacterCount: [u32 LE count][u8 sex][u8 race][u8 classIdx]
// [GBK name] via BuildClientInterface(0xffffff81). Recovered at 0x7dfe92.
func BuildCharacterCount(count uint32, sex, race, classIdx uint8, name string, a5, a6 uint64) []byte {
	nb := NameBytes("", 0, name, len(name))
	body := make([]byte, 0, len(nb)+7)
	body = append(body, le32(count)...)
	body = append(body, sex)
	body = append(body, race)
	body = append(body, classIdx)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	return BuildClientInterface(0xffffff81, body, len(body), len(body), a5, a6)
}

// BuildCharacterDetail: [u32 LE charID][u8 sex][GBK name(0x19 cap)]
// [u8 face][25 bytes look blob][u16 LE x][10 bytes extra][u8 flag]
// via BuildClientInterface(0xffffff82). Recovered at 0x7e0174.
func BuildCharacterDetail(charID uint32, sex uint8, name string, face uint8, look [25]byte, x uint16, extra [10]byte, flag uint8, a5, a6 uint64) []byte {
	nb := NameBytes("", 0, name, len(name))
	if len(nb) > 0x19 {
		nb = nb[:0x19]
	}
	body := make([]byte, 0, 0x1f+len(nb)+16)
	body = append(body, le32(charID)...)
	body = append(body, sex)
	body = append(body, nb...)
	body = append(body, face)
	body = append(body, look[:]...)
	body = append(body, le16(x)...)
	body = append(body, extra[:]...)
	body = append(body, flag)
	return BuildClientInterface(0xffffff82, body, len(body), len(body), a5, a6)
}

// BuildCreateBasePlayer: [u32 LE playerID][u16 LE race] (6 bytes) via
// BuildClientInterface(6). Recovered at 0x7dda88.
func BuildCreateBasePlayer(playerID uint32, race uint16, a5, a6 uint64) []byte {
	body := append(le32(playerID), le16(race)...)
	return BuildClientInterface(6, body, len(body), len(body), a5, a6)
}

// BuildChatDirect: [u32 LE targetID][u8 textLen][text] via
// BuildClientInterface(0xffffff8c). Recovered at 0x7e26e5.
func BuildChatDirect(targetID uint32, text string, a5, a6 uint64) []byte {
	tb := []byte(text)
	if int64(len(tb)) > 0xff {
		tb = tb[:0xff]
	}
	body := make([]byte, 0, len(tb)+5)
	body = append(body, le32(targetID)...)
	body = append(body, byte(len(tb)))
	body = append(body, tb...)
	return BuildClientInterface(0xffffff8c, body, len(body), len(body), a5, a6)
}

// BuildChatByID: channel-routed chat. kind==1: [u8 textLen][text]
// [u8 nameLen][name]; else [u8 textLen][text][u8 nameLen][name][u8 chanLen][chan].
// Via entity client method. Recovered at 0x7e32d8.
func BuildChatByID(kind uint8, targetID uint32, text, name, chanName string, a5, a6 uint64) []byte {
	tb := []byte(text)
	if int64(len(tb)) > 0xff {
		tb = tb[:0xff]
	}
	// Char names are UTF-8 in-process since the GBK-decode fix; the client
	// wants GBK wire bytes (old dial tx2_wire.keyname: s.encode("gbk")).
	nb := encodeGBK(name)
	if int64(len(nb)) > 0xff {
		nb = nb[:0xff]
	}
	var body []byte
	if kind == 1 {
		body = make([]byte, 0, len(tb)+len(nb)+2)
		body = append(body, byte(len(tb)))
		body = append(body, tb...)
		body = append(body, byte(len(nb)))
		body = append(body, nb...)
	} else {
		cb := []byte(chanName)
		if int64(len(cb)) > 0xff {
			cb = cb[:0xff]
		}
		body = make([]byte, 0, len(tb)+len(nb)+len(cb)+3)
		body = append(body, byte(len(tb)))
		body = append(body, tb...)
		body = append(body, byte(len(nb)))
		body = append(body, nb...)
		body = append(body, byte(len(cb)))
		body = append(body, cb...)
	}
	return BuildEntityClientMethod(chatChannelMsgID(chanName), targetID, body, a5, a6, 0)
}

// chatChannelMsgID: per-channel msgID globals (pk L4B
// orig-downlink-l4-20261231 §0xA4): g_19d6b7c=0xA4 kind=2 fallback
// channel (checkFixedLenTable.c:4434), sysme=0x99, world=0xA3. The old
// hardcoded 0x8c collided with server time push.
func chatChannelMsgID(chanName string) uint32 {
	switch chanName {
	case "world":
		return 0xa3
	case "sysme":
		return 0x99
	default:
		return 0xa4
	}
}

// BuildChatToView: broadcast chat with channel-type byte derived from the
// channel name ("gm"->1, "spec"/"system"->2, "space"->3, "world"->4,
// else 0). Body: [u8 type][u32 LE targetID][u8 textLen][text]
// [u8 nameLen][name]. Recovered at 0x7e2fa8.
func BuildChatToView(channel string, targetID uint32, text, name string, a5, a6 uint64) []byte {
	var typeByte uint8
	switch channel {
	case "gm":
		typeByte = 1
	case "spec":
		typeByte = 3
	case "system":
		typeByte = 2
	case "space":
		typeByte = 4
	case "world":
		typeByte = 5
	default:
		typeByte = 0
	}
	tb := []byte(text)
	if int64(len(tb)) > 0xff {
		tb = tb[:0xff]
	}
	nb := encodeGBK(name) // UTF-8 in-process -> GBK wire (see BuildChatByID)
	if int64(len(nb)) > 0xff {
		nb = nb[:0xff]
	}
	body := make([]byte, 0, len(tb)+len(nb)+6)
	body = append(body, typeByte)
	body = append(body, le32(targetID)...)
	body = append(body, byte(len(tb)))
	body = append(body, tb...)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	return BuildEntityClientMethod(chatChannelMsgID(channel), targetID, body, a5, a6, 0)
}

// BuildSpaceData: [u32 LE spaceID][u32 LE flags][u16 LE w][u16 LE h]
// [u16 LE tod][16 x u32 LE entries][name blob]. Via
// BuildClientInterface(8). Recovered at 0x7df82a.
func BuildSpaceData(spaceID uint32, flags uint32, w, h, tod uint16, entries [16]uint32, name string, a5, a6 uint64) []byte {
	nb := []byte(name)
	body := make([]byte, 0, 0x4e+len(nb))
	body = append(body, le32(spaceID)...)
	body = append(body, le32(flags)...)
	body = append(body, le16(w)...)
	body = append(body, le16(h)...)
	body = append(body, le16(tod)...)
	for i := 0; i < 16; i++ {
		body = append(body, le32(entries[i])...)
	}
	body = append(body, nb...)
	return BuildClientInterface(8, body, len(body), len(body), a5, a6)
}

// BuildSpaceDataTod: [u32 LE spaceID][u32 LE flags][u16 LE x][u16 LE y]
// [u16 LE 0][f32 LE tod1][f32 LE tod2] (0x16=22 bytes) via
// BuildClientInterface(8). Recovered at 0x7df980.
func BuildSpaceDataTod(spaceID, flags uint32, x, y uint16, tod1, tod2 float32, a5, a6 uint64) []byte {
	body := make([]byte, 0, 0x16)
	body = append(body, le32(spaceID)...)
	body = append(body, le32(flags)...)
	body = append(body, le16(x)...)
	body = append(body, le16(y)...)
	body = append(body, le16(0)...)
	body = append(body, f32bits(tod1)...)
	body = append(body, f32bits(tod2)...)
	return BuildClientInterface(8, body, len(body), len(body), a5, a6)
}

// BuildSpaceDataRemoveEntry: [u32 LE spaceID][u32 LE entryID][u16 0xffff]
// (14 bytes) via BuildClientInterface(8). Recovered at 0x7df8c6.
func BuildSpaceDataRemoveEntry(spaceID, entryID uint32, a5, a6 uint64) []byte {
	body := make([]byte, 0, 14)
	body = append(body, le32(spaceID)...)
	body = append(body, le32(entryID)...)
	body = append(body, 0xff, 0xff)
	return BuildClientInterface(8, body, len(body), len(body), a5, a6)
}

// BuildCreateEntity: [u32 LE entityID][u16 LE typeID][3 x f32 LE pos]
// [3 angle bytes via AngleToInt8][payload]. Via BuildClientInterface with
// ciID-resolved method (default 0x0a createEntity). Recovered at 0x7df244.
func BuildCreateEntity(entityID uint32, typeID uint16, pos [3]float32, angles [3]float64, payload []byte, methodOverride int64, a5, a6 uint64) []byte {
	body := make([]byte, 0, 0x15+len(payload))
	body = append(body, le32(entityID)...)
	body = append(body, le16(typeID)...)
	for i := 0; i < 3; i++ {
		body = append(body, f32bits(pos[i])...)
	}
	for i := 0; i < 3; i++ {
		body = append(body, byte(AngleToInt8(math.Float64bits(angles[i]))))
	}
	body = append(body, payload...)
	methodID := uint8(0x0a)
	if methodOverride >= 0 {
		methodID = uint8(methodOverride)
	} else {
		methodID = uint8(ciID("create_entity", 0x0a))
	}
	return BuildClientInterface(uint32(methodID), body, len(body), len(body), a5, a6)
}

// BuildUpdateEntity: [u8 subID?][u32 LE entityID][payload] via
// BuildClientInterface with ciID-resolved method (default 0x0b
// updateEntity). Recovered at 0x7df46f.
func BuildUpdateEntity(entityID uint32, payload []byte, subID uint8, methodOverride int64, a5, a6 uint64) []byte {
	body := make([]byte, 0, len(payload)+5)
	body = append(body, subID)
	body = append(body, le32(entityID)...)
	body = append(body, payload...)
	methodID := uint8(0x0b)
	if methodOverride >= 0 {
		methodID = uint8(methodOverride)
	} else {
		methodID = uint8(ciID("update_entity", 0x0b))
	}
	return BuildClientInterface(uint32(methodID), body, len(body), len(body), a5, a6)
}

// BuildAttackResult: [u32 LE attackerID][u8 result][u16 LE skillID]
// [u32 LE targetID][u8 flags][packedShort blob][u8 tail]. Via entity
// client method 0xffffff83. Recovered at 0x7e5893.
func BuildAttackResult(attackerID, targetID uint32, result uint8, skillID uint16, victimID uint32, flags uint8, blob []byte, tail uint8, a5, a6 uint64) []byte {
	_ = victimID
	seg := packedShort(blob)
	if seg == nil {
		seg = []byte{0}
	}
	body := make([]byte, 0, len(seg)+12)
	body = append(body, le32(attackerID)...)
	body = append(body, result)
	body = append(body, le16(skillID)...)
	body = append(body, le32(targetID)...)
	body = append(body, flags)
	body = append(body, seg...)
	body = append(body, tail)
	return BuildEntityClientMethod(0xffffff83, attackerID, body, a5, a6, 0)
}

// BuildSkillResult: zero-hits skill result. body = [u32 LE headID]
// [u16 LE skillID][u8 f1][u8 f2][packedShort blob][u8 tail], routed via
// entity client method 0xffffff84 to casterEID. blob fixed to ORIG's
// 6B no-pairs constant 80 02 5d 71 00 2e (0x715d0280,0x2e00 LE pair) —
// pcap has no zero-hits 0x84 frame, wire shape is inference (NOT_RUN,
// orig-skillresult-0x84-20261231 SS4). Old [skillID u32][level u16]
// [result][flags] reading is falsified by the 12-frame capture.
func BuildSkillResult(casterEID, targetID uint32, arg3 uint16, arg4, arg5, tail uint8, a5, a6 uint64) []byte {
	// Zero-hits form is a DIFFERENT layout from the hits form, pinned
	// bit-level by ORIG self-test R276SmokeForTest.c:204-226 (residual
	// q84res-20261231): 24B out = [00][84][len BE 0x14][u32 eid][16B body],
	// body = [u32 targetID][u16 arg3][arg4][arg5][06 80 02 5d 71 00 2e
	// (packedShort empty-list pickle)][tail]. No pcap sample (12/12 are
	// hits frames); real caller scheduleQiXieIntonateEnd.func1.2 routes
	// wireTargetIDFor output as targetID. The leading [00] is added at
	// the send layer (assembly point NOT_RUN) — not emitted here.
	blob := []byte{0x80, 0x02, 0x5d, 0x71, 0x00, 0x2e}
	seg := packedShort(blob)
	body := make([]byte, 0, len(seg)+9)
	body = append(body, le32(targetID)...)
	body = append(body, le16(arg3)...)
	body = append(body, arg4, arg5)
	body = append(body, seg...)
	body = append(body, tail)
	return BuildEntityClientMethod(0xffffff84, casterEID, body, a5, a6, 0)
}

// BuildSkillResultHits: body = [u32 LE headID][u16 LE skillID][u8 f1]
// [u8 f2][packedShort PyPickleSkillPairs][u8 tail], routed via entity
// client method 0xffffff84 to casterEID. Column order and routing eid
// wire-verified 12/12 frames (orig-skillresult-0x84-20261231 SS1.2:
// player eid=0x2 headID=0 skill 184/185; monster eid=0x500cb7.. headID=0x2
// skill 1701/1703/1716, tail=1). Old [skillID u32][hitCount u16] reading
// and skillID-as-routing-eid are falsified.
func BuildSkillResultHits(casterEID, headID uint32, skillID uint16, f1, f2 uint8, pairs []SkillHitPair, tail uint8, a5, a6 uint64) []byte {
	blob := PyPickleSkillPairs(pairs)
	seg := packedShort(blob)
	if seg == nil {
		seg = []byte{0}
	}
	body := make([]byte, 0, len(seg)+9)
	body = append(body, le32(headID)...)
	body = append(body, le16(skillID)...)
	body = append(body, f1, f2)
	body = append(body, seg...)
	body = append(body, tail)
	return BuildEntityClientMethod(0xffffff84, casterEID, body, a5, a6, 0)
}

// BuildQuestFlagPropUpdate: [u32 LE entityID][u8 flagCount][00 00 00 pad]
// [u32 LE flags...] via BuildClientInterface(0xfffffff2). Recovered at
// 0x7ef460. CORRECTION 2026-12-30 lane ㉓: ORIG prepends the entity id —
// protocol--BuildQuestFlagPropUpdate.c writes arg1 at the outer buffer
// head, and the families.csv real f2 frames open with [eid u32] before
// [count=41]; the old form dropped the eid. Same body shape as
// BuildQuestsPropUpdate (0xf1).
func BuildQuestFlagPropUpdate(entityID uint32, flags []uint32, a5, a6 uint64) []byte {
	body := make([]byte, 4, len(flags)*4+8)
	binary.LittleEndian.PutUint32(body, entityID)
	body = append(body, byte(len(flags)), 0, 0, 0)
	for _, f := range flags {
		body = append(body, le32(f)...)
	}
	return BuildClientInterface(0xfffffff2, body, len(body), len(body), a5, a6)
}

// BuildQuestsOwnValue: [u8 count][3x00 pad][u64 LE quest IDs...] via
// BuildClientInterface(0xfffffff1). Recovered at 0x7ef432.
//
// Deprecated: wire-incompatible with the 0x00f1 canonical form pinned by
// lane 91b (tx2/reports/decode-019c-inner-20261230/report.md; golden idx
// 4685 30B eid=2 count=1 id=1301): body = [eid u32][u8 count][3x00 pad]
// [u32 LE qid x count]. This shape lacks the eid prefix and carries u64
// ids; it only matches the canonical bodyLen by luck (12B at count=1).
// No production call site (grep 2026-12-30: reverse_gate_test.go sweep
// registry only). Use BuildQuestsPropUpdate (iteminfo.go) instead —
// byte-exact against the golden-1222 wire
// (golden169_test.go TestGolden1222QuestAcceptDownlink).
func BuildQuestsOwnValue(questIDs []uint64, a5, a6 uint64) []byte {
	body := make([]byte, 0, len(questIDs)*8+5)
	body = append(body, byte(len(questIDs)))
	body = append(body, 0, 0, 0)
	for _, q := range questIDs {
		var b [8]byte
		binary.LittleEndian.PutUint64(b[:], q)
		body = append(body, b[:]...)
	}
	return BuildClientInterface(0xfffffff1, body, len(body), len(body), a5, a6)
}

// BuildQuestFlagOwnValue: [u8 count][u32 LE flag IDs]. Inferred
// (no decompile; mirrors BuildQuestFlagPropUpdate with own-value semantics).
func BuildQuestFlagOwnValue(flagIDs []uint32, a5, a6 uint64) []byte {
	body := make([]byte, 0, len(flagIDs)*4+4)
	body = append(body, byte(len(flagIDs)))
	body = append(body, 0, 0, 0)
	for _, f := range flagIDs {
		body = append(body, le32(f)...)
	}
	return BuildClientInterface(0xfffffff2, body, len(body), len(body), a5, a6)
}

// BuildQuestsOwnValueU32 variant used by cell dispatch: [u8 count][u32 LE ids].
// Inferred (no decompile).
func BuildQuestsOwnValueU32(ids []uint32, a5, a6 uint64) []byte {
	body := make([]byte, 0, len(ids)*4+4)
	body = append(body, byte(len(ids)))
	body = append(body, 0, 0, 0)
	for _, id := range ids {
		body = append(body, le32(id)...)
	}
	return BuildClientInterface(0xfffffff1, body, len(body), len(body), a5, a6)
}

// BuildSkillMemoryOwnValue: [u32 LE rowCount][skillMemRows blobs...].
// Recovered at 0x7cf5a6: makeslice(4), u32 count, then concatenated
// per-row packed blobs.
func BuildSkillMemoryOwnValue(rows []SkillMemRow) []byte {
	body := make([]byte, 4, 4+len(rows)*8)
	binary.LittleEndian.PutUint32(body[:], uint32(len(rows)))
	for _, r := range rows {
		var b [8]byte
		binary.LittleEndian.PutUint64(b[:], uint64(r.DataLen)<<32|uint64(r.ID))
		body = append(body, b[:]...)
	}
	return body
}

// SkillMemRow mirrors the binary's 0x18-byte row struct.
type SkillMemRow struct {
	ID      uint32
	DataLen uint32
	Data    []byte
}

// BuildCountersValue: [u32 LE 4][4 x u16 LE counter pairs]. Recovered at
// 0x7dbbe0: builds a 4-element slice of 2-byte counters prefixed with u32
// count 4.
func BuildCountersValue(c0, c1, c2, c3 uint16) []byte {
	body := make([]byte, 0, 12)
	body = append(body, le32(4)...)
	body = append(body, le16(c0)...)
	body = append(body, le16(2)...)
	body = append(body, le16(c1)...)
	body = append(body, le16(2)...)
	body = append(body, le16(c2)...)
	body = append(body, le16(2)...)
	body = append(body, le16(c3)...)
	body = append(body, le16(2)...)
	return body
}

// BuildCellPlayerAttrValues: concatenates all buildAttrItems row blobs.
// Recovered at 0x7cf76b.
func BuildCellPlayerAttrValues(attrCfg []byte) []byte {
	items, err := buildAttrItems(attrCfg)
	if err != nil || len(items) == 0 {
		return nil
	}
	var out []byte
	for _, it := range items {
		out = append(out, it.Data...)
	}
	return out
}

// BuildCellPlayerAttrStream — ported from protocol--BuildCellPlayerAttrStream
// @0x7fba20. The function RETURNS the attrValues blob itself (the 78-row
// concatenation produced by BuildCellPlayerAttrValues); the packed runs are
// embedded inside those rows by buildAttrItems reading the input struct.
//
// Run wire shape (decompile-verified @0x7fba20 + attrStreamWidths @0x7fca03):
//
//	run = [u8 count][00 00 00][u32 LE value × count]   // 4 + 4n bytes
//
// Runs in order: vals1 (3×u32), vals2 (8×u32), es (effect states),
// pyEs (python effect states), skillMem (0x18/row), souls.
//
// Length invariant enforced by the original (error 0xd0760b on mismatch):
//
//	len(attrValues) == AttrStreamBaseLen + len(vals1run) + len(vals2run)
//	                 + len(esrun) + len(pyEsWithCount) + len(skillMemRun)
//	                 - len(skillMemRun2) + len(soulsRun) - 0x14
//
// AttrStreamBaseLen = 4 + 0x186 (390, no skill rows) or 4 + 0x19b (411,
// with skill rows; g_19d6b3b variant).
//
// vals1 = {lv, hp, sp}; vals2 = {str, con, dex, iq, vit, pow, loadCur,
// loadMax} — the 3+8 shape matches the selectCharacter input struct
// (3-elem slice at input+0x168, 8-elem at input+0x180) and the 21-arg
// attribute log at 0xd60557 (lv / 六维 / 血 / 技 / 派生).
func BuildCellPlayerAttrStream(attrCfg []byte, vals1 []uint32, vals2 []uint32) []byte {
	attrValues := BuildCellPlayerAttrValues(attrCfg)
	if len(attrValues) == 0 {
		attrValues = make([]byte, 0, 0x200)
	}
	skillRows := skillMemRows(attrCfg)
	baseLen := 4 + 0x186
	if len(skillRows) > 0 {
		baseLen = 4 + 0x19b
	}
	run := func(vals []uint32) []byte {
		b := make([]byte, 0, 4+len(vals)*4)
		b = append(b, byte(len(vals)), 0, 0, 0)
		for _, v := range vals {
			b = append(b, le32(v)...)
		}
		return b
	}
	r1 := run(vals1)
	r2 := run(vals2)
	esRun := effectStatesBytes(nil)
	pyEsRun := pyEffectStatesList(nil)
	soulRun := BuildMonsterSoulsValue(nil, "")
	skillRun := make([]byte, 0, 4)
	skillRun = append(skillRun, byte(len(skillRows)), 0, 0, 0)
	for _, r := range skillRows {
		skillRun = append(skillRun, r.Data...)
	}
	// Target total per the invariant.
	target := baseLen + len(r1) + len(r2) + len(esRun) + len(pyEsRun) +
		len(skillRun) + len(soulRun) - 0x14
	if len(attrValues) < target {
		pad := make([]byte, target-len(attrValues))
		attrValues = append(attrValues, pad...)
	} else if len(attrValues) > target {
		attrValues = attrValues[:target]
	}
	// G1: embed the packed runs into the attrValues blob (zword
	// BuildCellPlayerAttrStream @0x7fba20 builds r1/r2/es/pyEs/skill/soul
	// runs and the length invariant counts them; the 78-row base from
	// BuildCellPlayerAttrValues carries no run bytes of its own, so the
	// runs ride after the row table). Order per the decompile:
	// vals1run, vals2run, esRun, pyEsRun, skillRun, soulRun.
	attrValues = append(attrValues, r1...)
	attrValues = append(attrValues, r2...)
	attrValues = append(attrValues, esRun...)
	attrValues = append(attrValues, pyEsRun...)
	attrValues = append(attrValues, skillRun...)
	attrValues = append(attrValues, soulRun...)
	return attrValues
}

// BuildLevelUp: level-up notify frame — avatar channel op 0xBD with sub 0x2D,
// body [u32 LE entityID][u8 0x2d], zero extra payload. ORIG evidence
// (tw2106serverc-v1.1, pk-81135520 lane 73): pushLevelCurve.c:140
// (fn @0x9a0320) sends BuildEntityClientMethodSub(g_19d6b48, …, g_19d7058,
// 0,0,0) with g_19d6b48=0xbd, g_19d7058=0x2d (config--init.c); the level
// value is NOT carried — the client reads it from the 0xC1 prop flow.
// R240SmokeForTest (@0xa9e780) byte-asserts the same sub form.
// CORRECTION 2026-12-30: the earlier "msg 0x70 + [u32 eid][u32 lv]" form was
// inferred without decompile and is falsified by the pseudocode above.
// newLevel is kept in the signature for call-site stability but is not
// encoded (ORIG passes a zero payload).
func BuildLevelUp(entityID, newLevel uint32, a5, a6 uint64) []byte {
	_ = newLevel // ORIG 0xBD/sub 0x2D carries no level value
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubLevelUp, nil, a5, a6, 0)
}

// BuildLvPropUpdate: level property push — avatar prop propType 1 → msg 0xC1,
// value 1 byte u8. ORIG evidence (pk-81135520 lane 73): pushLevelCurve.c:103
// calls BuildAvatarPropUpdate(eid, 1, &lvByte, 1, 1, 0, 0) (fn @0x8113a0,
// msg = avatar family base + propType; u8 truncation explicit in the
// pseudocode). Corroborated by BuildLvPropUpdate@0x8115a0 body=[u8 lv].
// CORRECTION 2026-12-30: the earlier propType 0x29 → 0xE9 with a 4-byte value
// was a guess mirroring BuildExpPropUpdate and is falsified by the decompile
// (exp keeps propType 0x28 → 0xE8 / 4B; level is propType 1 → 0xC1 / 1B).
func BuildLvPropUpdate(entityID uint32, level uint32, a5, a6 uint64) []byte {
	return BuildAvatarPropUpdate(entityID, 1, []byte{byte(level)}, a5, a6, 0)
}

// BuildInCombatProp: [u8 inCombat] via entity property. Inferred (no
// decompile; combat-state flag push).
func BuildInCombatProp(entityID uint32, inCombat uint8, a5, a6 uint64) []byte {
	return BuildEntityProperty(entityID, 0x30, []byte{inCombat}, a5, a6, 0)
}

// BuildAvatarTeamDBID: [u64 LE teamDBID] via entity property 0x22 → msgID
// 0xe2. ORIG decomp: protocol--BuildAvatarTeamDBID.c:33 calls
// BuildEntityProperty(entityID, 0x22, dbid 8B LE, 8, 8, a5, a6) — the old
// 0x1c (msgID 0xdc) mirrored BuildMonsterProtectTeam and collided with
// the protect-team wire shape (batch7 #29 形#223 prefix defect; byte[13]
// is teamDBID&0xff per BuildEntityProperty.c:59-64, not a fixed 00).
func BuildAvatarTeamDBID(entityID uint32, teamDBID uint64, a5, a6 uint64) []byte {
	var b [8]byte
	binary.LittleEndian.PutUint64(b[:], teamDBID)
	return BuildEntityProperty(entityID, 0x22, b[:], a5, a6, 0)
}

// BuildAvatarItemCoolDown: ⑱ CORRECTION-2 — the wire body is 4B
// [u16 LE itemID][u16 LE 0] (pcap bd_07 values 4015-4053 = item-id band,
// no slot byte, not milliseconds). The old [u8 slot][u32 ms] 5B form is
// retired. sub 0x07 = item_cool_down (was per-method op 0x55, sub 0).
func BuildAvatarItemCoolDown(entityID uint32, itemID uint16, a5, a6 uint64) []byte {
	body := make([]byte, 0, 4)
	body = append(body, le16(itemID)...)
	body = append(body, 0, 0)
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubItemCoolDown, body, a5, a6, 0)
}

// BuildAvatarOrderCoolDown: [u32 LE orderID][u32 LE cooldownMs]. Recovered
// in the g_172560c family.
func BuildAvatarOrderCoolDown(entityID, orderID, cooldownMs uint32, a5, a6 uint64) []byte {
	body := append(le32(orderID), le32(cooldownMs)...)
	// ⑱: order_cool_down = 0xBD/sub 0x2e (was per-method op 0x6d, sub 0).
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubOrderCoolDown, body, a5, a6, 0)
}

// BuildAvatarOrderWarmUp: [u32 LE orderID][u8 stage][u8 flags] via entity
// client method sub (g_172560d family, 1/1 len args).
func BuildAvatarOrderWarmUp(entityID, orderID uint32, stage, flags uint8, a5, a6 uint64) []byte {
	body := make([]byte, 0, 6)
	body = append(body, le32(orderID)...)
	body = append(body, stage, flags)
	// ⑱: order_warm_up = 0xBD/sub 0x2f (was per-method op 0x6e, sub 0).
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubOrderWarmUp, body, a5, a6, 0)
}

// BuildAvatarKoboldSummon: ⑱ — kobold_summon = 0xBD/sub 0x14 with ZERO
// payload after the subID (config.init g_19d7050; server_login_g.go's
// inline reply is the same 0xbd/0x14 零參 form). The old plain-method
// [u32 summonID] 0x57 form is retired.
func BuildAvatarKoboldSummon(entityID uint32, a5, a6 uint64) []byte {
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubKoboldSummon, nil, a5, a6, 0)
}

// BuildAvatarMammonSummon: same zero-payload 0xBD/sub 0x15 form
// (config.init g_19d7060; old 0x58 form retired).
func BuildAvatarMammonSummon(entityID uint32, a5, a6 uint64) []byte {
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubMammonSummon, nil, a5, a6, 0)
}

// BuildAvatarStoneWhere: stone location payload via entity client method
// (g_1725621 family).
func BuildAvatarStoneWhere(entityID uint32, where []byte, a5, a6 uint64) []byte {
	// ⑱: stone_where = 0xBD/sub 0x0e (was per-method op 0x60, sub 0).
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubStoneWhere, where, a5, a6, 0)
}

// BuildBoatStationMap: [u8 flag][packedShort station blob] via entity
// client method sub when method id >= 0. Recovered at 0x7e51cb.
func BuildBoatStationMap(entityID uint32, flag uint8, stations []byte, methodID int64, a5, a6 uint64) []byte {
	seg := packedShort(stations)
	if seg == nil {
		seg = []byte{0}
	}
	body := make([]byte, 0, len(seg)+1)
	body = append(body, flag)
	body = append(body, seg...)
	if methodID >= 0 {
		return BuildEntityClientMethodSub(uint32(methodID), entityID, 0, body, a5, a6, 0)
	}
	return BuildEntityClientMethod(uint32(methodID&0xff), entityID, body, a5, a6, 0)
}

// BuildDakStationCorpus: [u8 a][u8 b][PyPickleIntMap blob] via
// entClientMethod. Recovered at 0x7ebb28.
func BuildDakStationCorpus(stationID uint32, a, b uint8, m map[uint64]int64, a5, a6 uint64) []byte {
	blob := PyPickleIntMap(m)
	seg := packedShort(blob)
	if seg == nil {
		seg = []byte{0}
	}
	body := make([]byte, 0, len(seg)+2)
	body = append(body, a, b)
	body = append(body, seg...)
	return entClientMethod(mthDakStationCorpus, int64(stationID), 0, body, a5, a6, 0)
}

// BuildDakStationIncome: [f32 LE income][PyPickleDakIncomeInfo blob] via
// entClientMethod. Recovered at 0x7ebxxx (g_1725649).
func BuildDakStationIncome(stationID uint32, income float32, info *DakIncomeEntry, a5, a6 uint64) []byte {
	var blob []byte
	if info != nil {
		blob = PyPickleDakIncomeInfo(info)
	} else {
		blob = []byte{0x75, 0x2e}
	}
	seg := packedShort(blob)
	if seg == nil {
		seg = []byte{0}
	}
	body := make([]byte, 0, len(seg)+4)
	body = append(body, f32bits(income)...)
	body = append(body, seg...)
	return entClientMethod(mthDakStationIncome, int64(stationID), 0, body, a5, a6, 0)
}

// BuildDakStationOffer: same shape as Income with DakBidInfo blob.
// Recovered at 0x7ebxxx (g_172564b).
func BuildDakStationOffer(stationID uint32, income float32, bid *DakBidRow, a5, a6 uint64) []byte {
	var blob []byte
	if bid != nil {
		blob = PyPickleDakBidInfo(bid)
	} else {
		blob = []byte{0x75, 0x2e}
	}
	seg := packedShort(blob)
	if seg == nil {
		seg = []byte{0}
	}
	body := make([]byte, 0, len(seg)+4)
	body = append(body, f32bits(income)...)
	body = append(body, seg...)
	return entClientMethod(mthDakStationOffer, int64(stationID), 0, body, a5, a6, 0)
}

// BuildDakStationPrice: [f32 LE price][u8 a][u8 b][PyPickleIntMap blob]
// via entClientMethod. Recovered at 0x7eb6d8.
func BuildDakStationPrice(stationID uint32, price float32, a, b uint8, m map[uint64]int64, a5, a6 uint64) []byte {
	blob := PyPickleIntMap(m)
	seg := packedShort(blob)
	if seg == nil {
		seg = []byte{0}
	}
	body := make([]byte, 0, len(seg)+6)
	body = append(body, f32bits(price)...)
	body = append(body, a, b)
	body = append(body, seg...)
	return entClientMethod(mthDakStationPrice, int64(stationID), 0, body, a5, a6, 0)
}

// BuildDakStationMap: station map blob via entity client method sub
// (g_172564a family).
func BuildDakStationMap(entityID uint32, mapData []byte, methodID int64, a5, a6 uint64) []byte {
	seg := packedShort(mapData)
	if seg == nil {
		seg = []byte{0}
	}
	body := make([]byte, 0, len(seg)+1)
	body = append(body, seg...)
	if methodID >= 0 {
		return BuildEntityClientMethodSub(uint32(methodID), entityID, 0, body, a5, a6, 0)
	}
	return BuildEntityClientMethod(uint32(methodID&0xff), entityID, body, a5, a6, 0)
}

// math_Float32bits is math.Float32bits aliased to keep builders_a.go import
// list small.
func math_Float32bits(f float32) uint32 { return math.Float32bits(f) }