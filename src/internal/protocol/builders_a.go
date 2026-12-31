package protocol

import "math"

// builders_a.go — entity-property & avatar builders, batch 1.
// All reconstructed from zword pseudocode (tw2gate.exe tx2106serverc-v1.1).

import (
	"encoding/binary"

	"tx2/internal/config"
)

func le32(v uint32) []byte {
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], v)
	return b[:]
}

func le16(v uint16) []byte {
	var b [2]byte
	binary.LittleEndian.PutUint16(b[:], v)
	return b[:]
}

// BuildExpPropUpdate: [u32 LE exp] via BuildAvatarPropUpdate(propType 0x28).
// Recovered at 0x7ef920.
func BuildExpPropUpdate(entityID uint32, exp uint32, a5, a6 uint64) []byte {
	return BuildAvatarPropUpdate(entityID, 0x28, le32(exp), a5, a6, 0)
}

// BuildSpeedPropUpdate: [u8 3][u16 LE speed][u16 LE maxSpeed][u16 LE regen]
// (10 bytes) via BuildAvatarPropUpdate(propType 9). Recovered at 0x7ef9c2.
func BuildSpeedPropUpdate(entityID uint32, speed, maxSpeed, regen uint16, a5, a6 uint64) []byte {
	body := []byte{3}
	body = append(body, le16(speed)...)
	body = append(body, le16(maxSpeed)...)
	body = append(body, le16(regen)...)
	return BuildAvatarPropUpdate(entityID, 9, body, a5, a6, 0)
}

// BuildCashPropUpdate: [u32 LE amount][u32 LE currencyID] (8 bytes),
// BuildClientInterface(msgID 0xffffffd8). Recovered at 0x7ef722.
func BuildCashPropUpdate(amount, currencyID uint32, a5, a6 uint64) []byte {
	body := append(le32(amount), le32(currencyID)...)
	return BuildClientInterface(0xffffffd8, body, len(body), len(body), a5, a6)
}

// BuildSummonedBeastPropUpdate: [u32 LE value] via
// BuildAvatarPropUpdate(propType 0x2e). Recovered near 0x7ef87a family.
func BuildSummonedBeastPropUpdate(entityID uint32, value uint32, a5, a6 uint64) []byte {
	return BuildAvatarPropUpdate(entityID, 0x2e, le32(value), a5, a6, 0)
}

// BuildMonsterProtectID: [u32 LE protectID] via BuildEntityProperty(0x1b).
// Recovered in the 0x7f6xxx family.
func BuildMonsterProtectID(entityID uint32, protectID uint32, a5, a6 uint64) []byte {
	return BuildEntityProperty(entityID, 0x1b, le32(protectID), a5, a6, 0)
}

// BuildMonsterProtectTeam: [u64 LE teamDBID] (8 bytes) via
// BuildEntityProperty(0x1c).
func BuildMonsterProtectTeam(entityID uint32, teamDBID uint64, a5, a6 uint64) []byte {
	var b [8]byte
	binary.LittleEndian.PutUint64(b[:], teamDBID)
	return BuildEntityProperty(entityID, 0x1c, b[:], a5, a6, 0)
}

// BuildShapeshiftProperty: [u8 2][u16 LE formID][u16 LE flags] (8 bytes)
// via BuildEntityProperty(0x2d). Recovered at 0x7e04ee.
func BuildShapeshiftProperty(entityID uint32, formID, flags uint16, a5, a6 uint64) []byte {
	body := []byte{2}
	body = append(body, le16(formID)...)
	body = append(body, le16(flags)...)
	return BuildEntityProperty(entityID, 0x2d, body, a5, a6, 0)
}

// BuildRoleNameProperty: [u8 len][GBK name bytes] via
// BuildEntityProperty(0x13). Name length must be < 0xff. Recovered at
// 0x7e044c.
func BuildRoleNameProperty(entityID uint32, name string, a5, a6 uint64) []byte {
	nb := NameBytes("", 0, name, len(name))
	if len(nb) >= 0xff {
		return nil
	}
	body := make([]byte, 0, len(nb)+1)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	return BuildEntityProperty(entityID, 0x13, body, a5, a6, 0)
}

// BuildMonsterSoulsProperty: souls value blob via BuildEntityProperty(0x2c).
// Recovered at 0x7f64a0.
func BuildMonsterSoulsProperty(entityID uint32, souls []byte, a5, a6 uint64) []byte {
	return BuildEntityProperty(entityID, 0x2c, souls, a5, a6, 0)
}

// BuildEmoteProperty: [u32 LE emoteID packed][u32 LE param] — two
// PyPickleInt/packedShort segments concatenated (4-byte prefix + payload).
// Recovered at 0x7f056e.
func BuildEmoteProperty(entityID uint32, emoteID uint32, param uint32, a5, a6 uint64) []byte {
	seg1 := packedShort(pickleIntBytes(emoteID))
	seg2 := packedShort(pickleIntBytes(param))
	body := make([]byte, 0, len(seg1)+len(seg2)+4)
	body = append(body, le32(uint32(len(seg1)))...)
	body = append(body, seg1...)
	body = append(body, le32(uint32(len(seg2)))...)
	body = append(body, seg2...)
	return BuildEntityProperty(entityID, 0x2f, body, a5, a6, 0)
}

// pickleIntBytes encodes one u32 as Python-2 pickle int ops:
// <=0xff: [0x4b][u8]; <=0xffff: [0x4d][u16 LE]; else [0x4a][u32 LE].
// Recovered from PyPickleInt at 0x7f034b.
func pickleIntBytes(v uint32) []byte {
	switch {
	case v > 0xffff:
		return append([]byte{0x4a}, le32(v)...)
	case v > 0xff:
		return append([]byte{0x4d}, le16(uint16(v))...)
	default:
		return []byte{0x4b, byte(v)}
	}
}

// BuildEmotePropertyF0: ORIG 0xF0 proper-form emote builder
// (protocol--BuildEmoteProperty.c @ 0x7f0360). Body
// [u32 2][seg1][seg2], each seg = packedShort(PROTO2 + PyPickleInt op +
// STOP) — the full proto-2 pickle wrapper. Framed via
// BuildEntityProperty(0x30) → wire msgID 0xF0. Real-frame verified
// (families.csv movecap f0: [eid 04][02 00 00 00][05 80 02 4b 6f 2e]
// [05 80 02 4b 00 2e]). The existing BuildEmoteProperty (propType 0x2f →
// 0xEF, bare op without the pickle wrapper) is untouched — pushEmote
// (server_sync.go) still depends on it.
func BuildEmotePropertyF0(entityID uint32, emoteID uint32, param uint32, a5, a6 uint64) []byte {
	seg := func(v uint32) []byte {
		p := append([]byte{0x80, 0x02}, pickleIntBytes(v)...)
		return packedShort(append(p, 0x2e))
	}
	body := make([]byte, 4, 4+len(seg(emoteID))+len(seg(param)))
	binary.LittleEndian.PutUint32(body, 2)
	body = append(body, seg(emoteID)...)
	body = append(body, seg(param)...)
	return BuildEntityProperty(entityID, 0x30, body, a5, a6, 0)
}

// BuildAvatarUpdateRel: relative avatar update — 12B body (0xc):
// [u32 LE entityID]
// [u32 packed: axisX(11b) | axisXsign<<11 | axisY(11b)<<12 | axisYsign<<23
//  | uint8(encY)<<24]
// [u8 encY>>8][u8 truncate(avupRound(encY>>8))][u8 encPR(pitch)][u8 encPR(roll)]
// then BuildClientInterfaceFixed(method = a5>=0 ? u8(a5) : 0x13, body, 0xc).
// Recovered at 0x805a83 (round-2 tw2server re-decompile); arg order mirrors
// the binary register layout: entityID rax, a5 rbx, a6 rcx, method rdi,
// floats xmm0-5 (x,y,z,yaw,pitch,roll). avupBuild calls it with
// (eid, 0, 0, -1) -> method 0x13.
func BuildAvatarUpdateRel(entityID uint32, a5, a6 uint64, method int64, x, y, z, yaw, pitch, roll float64) []byte {
	_ = yaw
	ax := avupEncAxis(x)
	xs := uint32(0)
	if math.Signbit(x) {
		xs = 1
	}
	ay := avupEncAxis(y)
	ys := uint32(0)
	if math.Signbit(y) {
		ys = 1
	}
	ye := avupEncY(z)
	pe := uint32(avupEncPR(pitch)) & 0xff
	re := uint32(avupEncPR(roll)) & 0xff
	hy := uint16(ye >> 8)
	v30 := ((ay & 0x7ff) << 0xc) | ((xs & 1) << 0xb) | (ax & 0x7ff)
	p0 := ((uint32(uint8(ye)) << 0x18) | ((ys & 1) << 0x17) | v30)
	body := make([]byte, 0, 12)
	body = append(body, le32(entityID)...)
	body = append(body, le32(p0)...)
	body = append(body, byte(hy))
	body = append(body, byte(int64(avupRound(float64(hy)))))
	body = append(body, byte(pe))
	body = append(body, byte(re))
	methodID := uint8(method)
	if method < 0 {
		methodID = 0x13
	}
	return BuildClientInterfaceFixed(uint32(methodID), body, len(body), len(body), a5, a6)
}

// BuildAvatarStateAdd: [u16 LE stateID][u8 count][payload]
// — ORIG tw2106serverc 0x816960 (wc extract) guards: payload byte-length must
// be 2 or 4 (rsi) and stateID > 0 (rbx); count (rcx) carries NO guard —
// golden-1222 bd_2c frames carry count byte 00 with 4B payload (t=1005.052 /
// 1255.926). The old kind∈{2,4}/count>0 reading mislabeled rsi/rbx; ㉙ fix
// 2026-12-30. kind rides the ORIG a6 register slot, not guarded.
func BuildAvatarStateAdd(entityID uint32, stateID uint16, count int64, payload []byte, kind uint64, a5, a6 uint64) []byte {
	if len(payload) != 2 && len(payload) != 4 {
		return nil
	}
	if stateID == 0 {
		return nil
	}
	body := make([]byte, 0, len(payload)+3)
	body = append(body, le16(stateID)...)
	body = append(body, byte(count))
	body = append(body, payload...)
	// ⑱ bd-dispatch-model 2026-12-30: avatar family rides op 0xBD with the
	// subID selector (was: per-method ops 0x5e/0x5f, subID 0 — retired).
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubStateAdd, body, a5, a6, 0)
}

// BuildAvatarStoneBind: avatar stone bind payload via avatarStoneNameSpacePos
// then entity client method. Recovered at 0x7f6f16.
func BuildAvatarStoneBind(entityID uint32, stoneData []byte, nsPos uint32, a5, a6 uint64) []byte {
	body := avatarStoneNameSpacePos(stoneData, nsPos, 0, 0, 0)
	// ⑱: stone_bind = 0xBD/sub 0x0f (was plain per-method op 0x5f, no sub).
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubStoneBind, body, a5, a6, 0)
}

// avatarStoneNameSpacePos builds [u8 flag][stone bytes][u32 LE nsPos]
// [3 x f32 pos]. Recovered at 0x7f718e region.
func avatarStoneNameSpacePos(stone []byte, nsPos uint32, x, y, z float64) []byte {
	body := make([]byte, 0, len(stone)+1+4+12)
	body = append(body, 1) // namespace flag byte
	body = append(body, stone...)
	body = append(body, le32(nsPos)...)
	body = append(body, f32bits(float32(x))...)
	body = append(body, f32bits(float32(y))...)
	body = append(body, f32bits(float32(z))...)
	return body
}

func f32bits(f float32) []byte {
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], math_Float32bits(f))
	return b[:]
}

// BuildItemDurUpdate: [u8 slot][u16 LE itemID][u16 LE durability][u32 LE maxDur]
// (9 bytes) via entity client method sub. Recovered at 0x7ebd2a.
func BuildItemDurUpdate(entityID uint32, slot uint8, itemID, durability uint16, maxDur uint32, a5, a6 uint64) []byte {
	body := make([]byte, 0, 9)
	body = append(body, slot)
	body = append(body, le16(itemID)...)
	body = append(body, le16(durability)...)
	body = append(body, le32(maxDur)...)
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubItemDurUpdate, body, a5, a6, 0)
}

// BuildProgressBegin: [f32 LE progress][u16 LE stage][u32 LE total]
// (10 bytes) via entity client method sub. Recovered at 0x7efaa0.
func BuildProgressBegin(entityID uint32, progress float32, stage uint16, total uint32, a5, a6 uint64) []byte {
	body := make([]byte, 0, 10)
	body = append(body, f32bits(progress)...)
	body = append(body, le16(stage)...)
	body = append(body, le32(total)...)
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubProgressBegin, body, a5, a6, 0)
}

// BuildReliveQuest: [u32 LE questID][u16 LE flag] (6 bytes) via entity
// client method sub. Recovered at 0x7f3680.
func BuildReliveQuest(entityID uint32, questID uint32, flag uint16, a5, a6 uint64) []byte {
	body := make([]byte, 0, 6)
	body = append(body, le32(questID)...)
	body = append(body, le16(flag)...)
	// ⑱: 0x30 = pushQiXingReliveQuest (was catalog-order op 0x5a, sub 0).
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubQiXingReliveQuest, body, a5, a6, 0)
}

// BuildQuestDataUpdate: [u16 LE questID][u16 LE state][pickle int map blob]
// via entity client method sub. Recovered at 0x7e5472.
func BuildQuestDataUpdate(entityID uint32, questID, state uint16, dataMap map[uint64]int64, a5, a6 uint64) []byte {
	blob := PyPickleIntMap(dataMap)
	seg := packedShort(blob)
	body := make([]byte, 0, len(seg)+4)
	body = append(body, le16(questID)...)
	body = append(body, le16(state)...)
	body = append(body, le32(uint32(len(seg)))...)
	body = append(body, seg...)
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubQuestDataUpdate, body, a5, a6, 0)
}

// BuildServerTime: [u32 LE baseSec][u32 LE nowUnix] via entity client
// method. Recovered at 0x7f2048; wire 5 samples (pk L4B
// orig-downlink-l4-20261231): tA fixed per-session (g_19d7730
// 基準ts), tB increments with wall clock. Old [sec][frac] naming
// falsified. One extra ilen=5 sample ([eid][u8 0]) shape unresolved —
// not emitted here.
func BuildServerTime(entityID uint32, baseSec, nowUnix uint32, a5, a6 uint64) []byte {
	body := append(le32(baseSec), le32(nowUnix)...)
	return BuildEntityClientMethod(mthServerTime, entityID, body, a5, a6, 0)
}

// BuildSkillsUpdate: wire-verified 4/4 frames (pk L4B
// orig-downlink-l4-20261231 §0xEC, 41B, subID-less Sub variant — wire
// shows NO subID byte, body starts directly with v6 u16):
// [u32 LE count][u8 1][u8 1][u16 LE 3002][u8 pct][u16 LE 0]
// [ps PyPickleIntList(skills)][ps PyPickleIntList(nil)][f32 tsBits]
// [0x1e][0x2c][0x01]. 3002/pct/ts semantics 推論 (sample-pinned
// constants); NO subID byte on wire (old Go subID=0 emitted a phantom
// byte — bypass Sub wrapper via BuildClientInterface, ORIG
// BuildEntityClientMethodSub family has no subID here).
func BuildSkillsUpdate(entityID uint32, pct uint8, skills []uint32, tsBits uint32, a5, a6 uint64) []byte {
	body := make([]byte, 0, 128)
	body = append(body, le32(uint32(len(skills)))...)
	body = append(body, 0x01, 0x01)
	body = append(body, le16(3002)...)
	body = append(body, pct)
	body = append(body, le16(0)...)
	seg1 := packedShort(PyPickleIntList(skills))
	body = append(body, seg1...)
	seg2 := packedShort(PyPickleIntList(nil))
	body = append(body, seg2...)
	body = append(body, le32(tsBits)...)
	body = append(body, 0x1e, 0x2c, 0x01)
	var e [4]byte
	binary.LittleEndian.PutUint32(e[:], entityID)
	out := append(e[:], body...)
	return BuildClientInterface(mthSkillsUpdate, out, len(out), len(out), a5, a6)
}

// BuildDispatchClient: [u16 LE funcID][packedShort pickle args]; empty
// payload omits the packedShort entirely (wire 4/4, pk L4B
// orig-downlink-l4-20261231 §0x8D — pushTeamFunc/pushFriendFunc/
// pushShortcut→PicklePy2Tuple→BuildDispatchClient).
func BuildDispatchClient(entityID uint32, dispatchID uint16, payload []byte, a5, a6 uint64) []byte {
	body := le16(dispatchID)
	if len(payload) > 0 {
		body = append(body, packedShort(payload)...)
	}
	return BuildEntityClientMethod(mthDispatchClient, entityID, body, a5, a6, 0)
}

// BuildIntonateStart: [u32 LE skillID][u8 castBar][u8 unknown][u32 LE duration]
// (11 bytes) via entity client method 0xffffff80. Recovered at 0x7f37c1.
func BuildIntonateStart(entityID uint32, skillID uint32, castBar uint8, unknown uint8, duration uint32, a5, a6 uint64) []byte {
	body := make([]byte, 0, 11)
	body = append(body, le32(skillID)...)
	body = append(body, castBar)
	body = append(body, unknown)
	body = append(body, le32(duration)...)
	return BuildEntityClientMethod(0xffffff80, entityID, body, a5, a6, 0)
}

// BuildAcceptQuest: [u16 LE questID][30 zero bytes] via entity client
// method sub. Recovered at 0x7eef10.
func BuildAcceptQuest(entityID uint32, questID uint16, a5, a6 uint64) []byte {
	body := make([]byte, 0, 32)
	body = append(body, le16(questID)...)
	body = append(body, make([]byte, 30)...)
	// subID = g_1725ac0 = 0x5d on the ORIG wire (golden-1222 idx 4687 55B:
	// body [eid][5d][qid][30x00]); the old 0 sent sub=00.
	return BuildEntityClientMethodSub(mthAcceptQuest, entityID, 0x5d, body, a5, a6, 0)
}

// BuildFinishQuest: same 32-byte layout as BuildAcceptQuest. Recovered at
// 0x7ef050.
func BuildFinishQuest(entityID uint32, questID uint16, a5, a6 uint64) []byte {
	body := make([]byte, 0, 32)
	body = append(body, le16(questID)...)
	body = append(body, make([]byte, 30)...)
	// ⑱: finish_quest = 0xBD/sub 0x5e (was catalog-order op 0x54, sub 0);
	// golden-1222 idx (bd_5e t=402.259) body [eid][5e][qid][30×00].
	return BuildEntityClientMethodSub(mthAvatarChannel, entityID, bdSubFinishQuest, body, a5, a6, 0)
}

// BuildAcceptQuestProbe: test hook — [u8 kind][u32 LE questID][u16 LE sub]
// [30 zeros]. Recovered at 0x7ef1b3.
func BuildAcceptQuestProbe(kind uint8, questID uint32, sub uint16, a5, a6 uint64) []byte {
	body := make([]byte, 0, 36)
	body = append(body, kind)
	body = append(body, le32(questID)...)
	body = append(body, le16(sub)...)
	body = append(body, make([]byte, 30)...)
	return BuildEntityClientMethodSub(uint32(kind), questID, uint8(sub), body, a5, a6, 0)
}

// BuildOnMonsterKill: [u32 LE killerID][u32 LE victimID] via entity client
// method sub with method id from g_1725b28. Recovered in 0x7f3xxx family.
func BuildOnMonsterKill(entityID uint32, killerID, victimID uint32, a5, a6 uint64) []byte {
	body := append(le32(killerID), le32(victimID)...)
	return BuildEntityClientMethodSub(mthOnMonsterKill, entityID, 0, body, a5, a6, 0)
}

// BuildSightAlterPos: [u32 LE entityID][f32 x][f32 y][f32 z][f32 tx][f32 ty][tz]
// (0x1c=28 byte body + 0x28 cap) via entity client method sub. Recovered
// at 0x7f2ca0.
func BuildSightAlterPos(entityID uint32, x, y, z, tx, ty, tz float32, a5, a6 uint64) []byte {
	body := make([]byte, 0, 28)
	body = append(body, le32(entityID)...)
	body = append(body, f32bits(x)...)
	body = append(body, f32bits(y)...)
	body = append(body, f32bits(z)...)
	body = append(body, f32bits(tx)...)
	body = append(body, f32bits(ty)...)
	body = append(body, f32bits(tz)...)
	return BuildEntityClientMethodSub(mthSightAlterPos, entityID, 0, body, a5, a6, 0)
}

// BuildMonsterRemoveItem: [u8 slotCount clamped 0xff] via entity client
// method. Recovered at 0x7eddb9.
func BuildMonsterRemoveItem(entityID uint32, slotCount int64, a5, a6 uint64) []byte {
	var v int64 = slotCount
	if v < 0 {
		v = 0
	}
	if v > 0xff {
		v = 0xff
	}
	body := []byte{byte(v)}
	return BuildEntityClientMethod(mthMonsterRemoveItem, entityID, body, a5, a6, 0)
}

// BuildMonsterSay: [u16 LE sayID] via entity client method. Recovered at
// 0x7e5262.
func BuildMonsterSay(entityID uint32, sayID uint16, a5, a6 uint64) []byte {
	body := le16(sayID)
	return BuildEntityClientMethod(mthMonsterSay, entityID, body, a5, a6, 0)
}

// BuildMonsterShowItem: ORIG BuildMonsterShowItem @0x80f2e0 (objdump):
// BuildEntityClientMethod(config.LootShowItemMsgID @0x19d6bb5 — movzbl
// @80f315, entityID @0x34(%rsp) → ebx @80f32d, BuildShowItemArgs(items)
// @80f307-80f313). msgID is the config global (0x8b runtime, selfcheck
// @0xbfed77 asserts MonsterShowItemMsgID=0x8b which LootShowItemMsgID
// defaults to), NOT the invented constant 0x6a.
func BuildMonsterShowItem(entityID uint32, items []LootItemRef, a5, a6 uint64) []byte {
	return BuildEntityClientMethod(uint32(config.LootShowItemMsgID()), entityID, BuildShowItemArgs(items), a5, a6, 0)
}

// BuildShowItemArgs: ORIG BuildShowItemArgs @0x80f260 (objdump):
// PyPickleLootItemList(items) @80f279 → packedShort @0x7eeda0 @80f280
// (<0xff → 1-byte len; else 0xff + u32 LE full 4 bytes). The old
// [u8 count][u32 len][blob]… layout was inferred-from-docs, not ORIG.
func BuildShowItemArgs(items []LootItemRef) []byte {
	return packedShort(PyPickleLootItemList(items))
}

// BuildResInsert: [u32 LE resID][args blob] via entity client method
// 0xffffffbb. Recovered at 0x7ecb54.
func BuildResInsert(entityID uint32, resID uint32, args []byte, a5, a6 uint64) []byte {
	body := append(le32(resID), args...)
	return BuildEntityClientMethod(0xffffffbb, entityID, body, a5, a6, 0)
}

// BuildResInsertKind: [u32 LE resID][kind args]. Recovered at 0x7ecce3.
func BuildResInsertKind(entityID uint32, resID uint32, kindArgs []byte, a5, a6 uint64) []byte {
	body := append(le32(resID), kindArgs...)
	return BuildEntityClientMethod(0xffffffbb, entityID, body, a5, a6, 0)
}

// BuildResInsertItemArgsKind: builds the item-args kind segment:
// [u8 kind][payload]. Inferred-from-docs (helper inlined in binary).
func BuildResInsertItemArgsKind(kind uint8, payload []byte) []byte {
	body := make([]byte, 0, len(payload)+1)
	body = append(body, kind)
	body = append(body, payload...)
	return body
}

// BuildResInsertItemArgs: [u32 LE itemDBID][u8 count][args]. Inferred
// (symbol had no decompile; layout follows BuildResInsert family).
func BuildResInsertItemArgs(itemDBID uint32, count uint8, args []byte) []byte {
	body := make([]byte, 0, len(args)+5)
	body = append(body, le32(itemDBID)...)
	body = append(body, count)
	body = append(body, args...)
	return body
}

// BuildResRemove: [u32 LE resID] removal args via entity client method
// 0xffffffbc. R86 verdict (round-6A): res_remove wire msgID = 0xBC (the 0xC0
// guess is falsified; 0xBB was the off-by-one in the reconstruction).
func BuildResRemove(entityID uint32, resID uint32, a5, a6 uint64) []byte {
	body := le32(resID)
	return BuildEntityClientMethod(0xffffffbc, entityID, body, a5, a6, 0)
}

// BuildLeaveAoIBatch: [u32 LE count][u32 LE entityIDs...] via
// BuildClientInterface. Recovered at 0x7dd6c4.
func BuildLeaveAoIBatch(entityIDs []uint32, methodOverride int64, a5, a6 uint64) []byte {
	msgID := uint8(0x82)
	if methodOverride >= 0 {
		msgID = uint8(methodOverride)
	} else {
		msgID = uint8(ciID("leave_aoi_batch", 0x82))
	}
	if len(entityIDs) == 0 {
		body := make([]byte, 4)
		return BuildClientInterface(uint32(msgID), body, 4, 4, a5, a6)
	}
	body := make([]byte, 0, len(entityIDs)*4+4)
	body = append(body, le32(uint32(len(entityIDs)))...)
	for _, id := range entityIDs {
		body = append(body, le32(id)...)
	}
	return BuildClientInterface(uint32(msgID), body, len(body), len(body), a5, a6)
}

// BuildEnterAoI: [u32 LE entityID][u8 flags] (5 bytes) via
// BuildClientInterfaceFixed; suppressed when the AoI-disabled global is
// set. Recovered at 0x7deaf2.
func BuildEnterAoI(entityID uint32, flags uint8, a5, a6 uint64) []byte {
	if aoiDisabled != 0 {
		return nil
	}
	body := make([]byte, 0, 5)
	body = append(body, le32(entityID)...)
	body = append(body, flags)
	methodID := uint8(a5)
	// a5<=0 → default enterAIDef=g_1726118(12): ORIG decomp 0x7ffcc0 uses
	// `a5>=0 ? (u8)a5 : ciID(...,knob)` — ORIG callers never pass a5=0
	// (golden frames.json id 0x00 count=0), Go callers did, producing the
	// [0x00][0x00] C0000005@0x460CB3 crash class (pk-df05c962). Defensive
	// deviation: a5==0 maps to the knob default (0x0C = old-dial ENTER_AOI_ID)
	// instead of wire msgID 0. Same guard as BuildLeaveAoI.
	if int64(a5) <= 0 {
		methodID = uint8(ciID("enter_aoi", enterAIDef))
	}
	return BuildClientInterfaceFixed(uint32(methodID), body, len(body), len(body), a5, a6)
}

// aoiDisabled mirrors g_16c2e60 (set when AoI is off).
var aoiDisabled uint64

// enterAIDef mirrors g_1726118 default (12).
var enterAIDef = uint64(12)

// BuildEnterAoIOnVehicle: [u32 LE entityID][u16 LE vehicleID][u8 seat]
// (9 bytes) via BuildClientInterfaceFixed. Recovered at 0x7debd0.
func BuildEnterAoIOnVehicle(entityID, vehicleID uint32, seat uint8, a5, a6 uint64) []byte {
	if aoiDisabled != 0 {
		return nil
	}
	body := make([]byte, 0, 9)
	body = append(body, le32(entityID)...)
	body = append(body, le16(uint16(vehicleID))...)
	body = append(body, seat)
	methodID := ciID("enter_aoi_vehicle", 0xe)
	return BuildClientInterfaceFixed(uint32(methodID), body, len(body), len(body), a5, a6)
}

// BuildLeaveAoI: single-entity AoI leave. R87 verdict (round-6A): wire
// msgID = 0x0F (the 0x13 guess is falsified); glob default leaveAoIDef=0xf
// (g_1726128) agrees. Body = [BE16 bodyLen=4][u32 LE entityID] — crash-491533
// fix: the ORIG 0x0F varlen stub reads BE16 bodyLen first; the 6B no-len
// form made the client read the eid low 16 bits as len (parse dislocation,
// C0000005@0x491533). golden_shapes.json 0x0f00 class 8..8,
// sample 000f000402000000.
func BuildLeaveAoI(entityID uint32, a5, a6 uint64) []byte {
	if aoiDisabled != 0 {
		return nil
	}
	body := make([]byte, 0, 6)
	body = append(body, 0x00, 0x04) // BE16 bodyLen=4 (ORIG 0x0F varlen stub)
	body = append(body, le32(entityID)...)
	methodID := uint8(a5)
	if int64(a5) <= 0 {
		methodID = uint8(glob.leaveAoIDef)
	}
	return BuildClientInterfaceFixed(uint32(methodID), body, len(body), len(body), a5, a6)
}

// BuildForcedPosition: [u32 LE entityID][u32 LE x][u32 LE y][f32 z]
// [3 x f32 dir] (0x24=36 bytes) via BuildClientInterfaceFixed.
// Recovered at 0x7dd857; round-2 re-decompile (tw2server 0x7feb37) confirms
// the 36B body: u32@0 entityID, u32@4, u32@8, f32@0xc..0x20 (6 floats —
// pos3f + dir3f; dial2 pk-c77bb8f5: 0x34 body eid|space|0|pos3f|dir0).
// methodID: methodSel>0 -> u8(methodSel); methodSel<=0 -> ciID("forcedPosition") with the glob
// default 0x34 (binary server knob s.forcedPosID @0x420, env
// TW2_FORCED_POS_ID; go-re glob.forcedPosDef). methodSel==0 also falls to
// the default: ORIG never emits msgID 0 downlink (golden 0x00 count = 0).
// ORIG tail is three params (0x7fe9e0 decomp: frame a5 slot=param_7,
// a6 slot=param_8, methodSel=param_9@stack+0x58); 17585db conflated the a5
// slot with methodSel, so the method id (or 0xffffffff) landed in the frame
// key slot — key0-audit §4-G blind spot. golden-1222 b8/9c 0x34 frames
// carry the session channel key (e.g. 0x8a3d85ba) in the a5 slot.
func BuildForcedPosition(entityID uint32, x, y uint32, z float32, fx, fy, fz float32, dx, dy float32, key, a6, methodSel uint64) []byte {
	body := make([]byte, 0, 36)
	body = append(body, le32(entityID)...)
	body = append(body, le32(x)...)
	body = append(body, le32(y)...)
	body = append(body, f32bits(z)...)
	body = append(body, f32bits(fx)...)
	body = append(body, f32bits(fy)...)
	body = append(body, f32bits(fz)...)
	body = append(body, f32bits(dx)...)
	body = append(body, f32bits(dy)...)
	methodID := uint8(methodSel)
	if int64(methodSel) <= 0 {
		methodID = uint8(ciID("forcedPosition", glob.forcedPosDef))
	}
	return BuildClientInterfaceFixed(uint32(methodID), body, len(body), len(body), key, a6)
}

// BuildDetailedPosition: [u32 LE entityID][f32 x][f32 y][f32 z][f32 hx]
// [f32 hy][f32 hz] — body FIXED at 0x1c=28 bytes via BuildClientInterfaceFixed
// (ORIG tw2server 0x7feb80 decomp: body slice hard-bounded 0x1c, loop writes
// only entityID + 3 pos floats + 3 dir floats; NO target block — the 40B
// variant (extra 12B target) was the C0000005@0x460CB3 crash root, pk-df05c962:
// client parses lenBE16 → dislocation → 0x46xxxx entity-vector realloc flush).
// methodID: a5>0 -> u8(a5); a5<=0 -> ciID("detailed_position") default 0x33
// (ORIG BuildDetailedPosition: a5>=0?u8(a5):ciID; but ORIG never emits
// msgID 0 — golden 72,054-frame capture has 0x00 zero times — so a5==0 also
// falls to the default, killing the [0x00][0x00] downlink class at the
// builder level).
// NOT on any regular send path since fix/crash-460cb3-detailedpos: ORIG
// aoiSyncPos (0x97c100) calls this only as the avupBuild==nil fallback and
// golden capture shows the whole class 0 times; server send paths stopped.
func BuildDetailedPosition(entityID uint32, pos [3]float32, dir [3]float32, target [3]float32, a5, a6 uint64) []byte {
	body := make([]byte, 0, 28)
	body = append(body, le32(entityID)...)
	for i := 0; i < 3; i++ {
		body = append(body, f32bits(pos[i])...)
	}
	for i := 0; i < 3; i++ {
		body = append(body, f32bits(dir[i])...)
	}
	// ORIG body is fixed 0x1c (id+pos+dir); the 12B target block is dropped
	// (param kept for signature parity with the ORIG 7-arg call shape).
	_ = target
	methodID := uint8(a5)
	if int64(a5) <= 0 {
		methodID = uint8(ciID("detailed_position", 0x33))
	}
	return BuildClientInterfaceFixed(uint32(methodID), body, len(body), len(body), a5, a6)
}

// BuildSpaceViewport: [u32 LE spaceID][u32 LE playerEID][u32 LE vehicleID]
// [u8 viewport] = 13B body, via BuildClientInterfaceFixed (a5==0 -> the
// [00][09]+13B fixed form recorded by pk-9aade2be). Client contract (tw2.exe
// handler func_48dbe0, lane-55 client-entry-handlers slice): reads 12B
// [u32 a][u32 b=entityID][u32 c]; b==0 -> viewport remove (refcount--),
// b!=0 -> add/update; the canonical 13th byte is the viewport key the
// handler stores at [esi+0x2a74] and enterAoI 0x48ddd0 consumes
// (pk-dbaf4eac field-order adjudication: [spaceID][playerEID][vehicleID][viewport]).
// tw2-only frame: ORIG tw2106serverc never emits it (tw2e2e orig-mode mercury
// ids ff/05/06/07/08/80/81/82; pk-f75c33e5 D7 landed the 13B synth at commit
// e659759 gate PASS — real client received it, no side effects; that variant
// used the mercFrame [00][09][len BE16] envelope, the no-length fixed form
// here matches the pk-9aade2be/cheatsheet record — envelope shape stays A/B
// open, the 13B body is the byte-exact deliverable). No ORIG send site exists
// in decomp, so per 無觸發不發明 this builder is UNWIRED: no server path
// references it (reverse_gate only audits referenced builders). Proposed
// trigger (dial2 bridge.py:841 order): after 0x07 createCellPlayer, before
// the 0x0A createEntity storm — proposal only, not wired here.
func BuildSpaceViewport(spaceID, playerEID, vehicleID uint32, viewport uint8, a5, a6 uint64) []byte {
	body := make([]byte, 0, 13)
	body = append(body, le32(spaceID)...)
	body = append(body, le32(playerEID)...)
	body = append(body, le32(vehicleID)...)
	body = append(body, viewport)
	methodID := uint8(a5)
	if int64(a5) <= 0 {
		methodID = uint8(ciID("space_viewport", 0x09))
	}
	return BuildClientInterfaceFixed(uint32(methodID), body, len(body), len(body), a5, a6)
}
