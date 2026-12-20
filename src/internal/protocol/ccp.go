package protocol

// ccp.go — G1: createCellPlayer (0007) 3-format reconciliation.
//
// Three client-accepted wire formats coexist (PROBLEMS.md G1):
//
//   plain32  — dial2 32B 純欄位 [spaceID u32][vehicleID=0 u32][6×f32 pos],
//     no attr block. BW-CKS verified claim gui-enters-world-20261122:
//     Vincent eyeballed the real client entering the world with this.
//     DEFAULT mode (TW2_CCP_MODE=plain32).
//
//   orig155  — Windows-original golden #013 (capture/vm-orig/frames.hex,
//     621B frame = 4B mercury header + 617B body):
//     [spaceID u32][0 u32][6×f32][155B compact attr blob][namelen u8]
//     [name GBK][421B pickle tail]. Byte-parity with the golden for the
//     SeedChar shape (space 1, pos 100/0/100, no skills/effects).
//
//   zword739 — tw2106serverc zword layout: 78-row attr table padded to
//     the BuildCellPlayerAttrStream invariant + runs r1,r2,es,pyEs,skill,
//     soul appended (server-side proven, real-client unaccepted).
//
// field2 (2nd u32) is the vehicleID in all three formats and MUST be 0
// for a foot character (dial2 contract + golden #013 body[4:8]=0).

import (
	"encoding/binary"

	"tx2/internal/config"
)

// CCPMode selects the 0007 createCellPlayer wire format.
type CCPMode int

const (
	CCPPlain32 CCPMode = iota // dial2 32B plain fields (default, client-verified)
	CCPOrig155                // Windows-original 155B compact attr blob
	CCPZword739               // zword 78-row attr stream
)

// CCPModeFromEnv reads TW2_CCP_MODE ∈ {plain32, orig155, zword739};
// unknown/empty → plain32 (the client-verified default).
func CCPModeFromEnv(env func(string) string) CCPMode {
	switch env("TW2_CCP_MODE") {
	case "orig155":
		return CCPOrig155
	case "zword739":
		return CCPZword739
	default:
		return CCPPlain32
	}
}

// CCPChar is the per-character input for BuildCellPlayerFrame.
type CCPChar struct {
	SpaceID  uint32
	VehicleID uint32 // field2; 0 = foot (MUST be 0 for the verified plain32)
	Pos      [6]float32 // x,y,z,pitch,yaw,roll
	Level    uint32
	School   int      // school 0-9; drives AttrBaseForLevelSchool + starter skills
	HP       uint32
	SP       uint32
	Attrs    [8]uint32 // str,con,dex,iq,vit,pow,loadCur,loadMax
	Name     string    // GBK wire bytes
	Skills   [][2]uint32 // (skillID, level) rows for orig155/zword739
	// Physique9 = the char's stored PHYSIQUE_INFO 9B ([school][sex][face]
	// [scale f32][hair][hc]); ORIG v1.0.106 embeds it verbatim in the CCP
	// tail @18..26 (origF frame 020: 甲乙 physique 090100000000000080).
	Physique9 [9]byte
	// MaxHP/MaxSP are the character's MAX vitals; they ride in the 0007
	// attr RUN2 (u16pair(0,maxHP),u16pair(0,maxSP)). When zero the builder
	// falls back to HP/SP then the golden SeedChar values.
	MaxHP uint32
	MaxSP uint32
	// TailProg is the verbatim 31B progress blob @107..137 of the 0007 tail
	// (current-hp/sp ride @99..106 separately). When zero the builder emits
	// the ORIG live lv1 school9 shape (14 zeros, u32 2, 9 zeros, u32 2).
	TailProg [31]byte
}

// BuildCellPlayerFrame assembles the 0007 body (no mercury header — the
// caller wraps with mercFrame(0x07, body) or varlen_msg(0x07, body)).
func BuildCellPlayerFrame(mode CCPMode, ch CCPChar) []byte {
	switch mode {
	case CCPOrig155:
		return buildCCPOrig155(ch)
	case CCPZword739:
		return buildCCPZword739(ch)
	default:
		return buildCPPPlain32(ch)
	}
}

func ccpHeader(ch CCPChar) []byte {
	out := make([]byte, 0, 32)
	out = append(out, le32(ch.SpaceID)...)
	out = append(out, le32(ch.VehicleID)...)
	for _, v := range ch.Pos {
		out = append(out, f32bits(v)...)
	}
	return out
}

// buildCPPPlain32: exactly 32B — [spaceID][vehicleID][6×f32]. No attr,
// no name, no tail (dial2 DIAL2_CCP_PLAIN=1 shape; the client reads the
// fixed 32B and hands the remainder — here: nothing — to
// Entity::readCellPlayerData).
func buildCPPPlain32(ch CCPChar) []byte {
	return ccpHeader(ch)
}

// ---------------------------------------------------------------- orig155

// run encodes one compact attr run: [u8 cnt][00 00 00][u32 LE × cnt].
func ccpRun(vals ...uint32) []byte {
	out := []byte{byte(len(vals)), 0, 0, 0}
	for _, v := range vals {
		out = append(out, le32(v)...)
	}
	return out
}

// pickleEntry prefixes a python pickle blob with its u8 length (the
// golden tail's [len][blob] framing).
func pickleEntry(blob []byte) []byte {
	out := make([]byte, 0, len(blob)+1)
	out = append(out, byte(len(blob)))
	return append(out, blob...)
}

// pickleInt0 = \x80\x02 K\x00 . (proto2 BININT1 0 + STOP).
func pickleInt0() []byte {
	return []byte{0x80, 0x02, 0x4b, 0x00, 0x2e}
}

// pickleEmptyDict = \x80\x02 } q\x00 . (proto2 EMPTY_DICT BINPUT0 STOP).
func pickleEmptyDict() []byte {
	return []byte{0x80, 0x02, 0x7d, 0x71, 0x00, 0x2e}
}

// pickleSkillRow encodes one (skillID, lv) tuple row exactly as the
// golden tail carries them: \x1a \x80\x02 ]q\x00 ( ]q\x01 ( K id K lv e
// ]q\x02 ( K id K lv e e . — 26 bytes for small ids/lvs (BININT1).
func pickleSkillRow(id, lv uint32) []byte {
	out := []byte{0x1a, 0x80, 0x02, 0x5d, 0x71, 0x00, 0x28, 0x5d, 0x71, 0x01, 0x28}
	out = append(out, pickleIntBytes(id)...)
	out = append(out, pickleIntBytes(lv)...)
	out = append(out, 0x65, 0x5d, 0x71, 0x02, 0x28)
	out = append(out, pickleIntBytes(id)...)
	out = append(out, pickleIntBytes(lv)...)
	out = append(out, 0x65, 0x65, 0x2e)
	return out
}

// ccpStrCon returns (str, con) for the char. ch.Attrs is authoritative when
// set (server_login fills it from config.AttrBaseForLevelSchool); otherwise
// derive from the same ORIG table using Level + School.
func ccpStrCon(ch CCPChar) (int, int) {
	if ch.Attrs[0] > 0 || ch.Attrs[1] > 0 {
		return int(ch.Attrs[0]), int(ch.Attrs[1])
	}
	a := config.AttrBaseForLevelSchool(int(ch.Level), ch.School)
	return a[0], a[1]
}

// ccpStarterSkills returns the ORIG 0007 RUN6 starter skill rows for a
// (school, level). Verified anchors (ORIG live capture 2026-12-17):
//
//	lv1  school9 -> (3,3)(6,4)(4,6)(3,0)(6,6)(0,8)
//	lv70 school0 -> (5,5)(10,7)(7,10)(3,0)(15,11)(2,8)
//
// OPEN (PROBLEMS.md G1): the full 8-school x level starter matrix is not yet
// captured. Un-anchored combos fall back to the lv1 school9 starter set.
func ccpStarterSkills(school, level int) [][2]uint32 {
	if school == 0 && level >= 50 {
		return [][2]uint32{{5, 5}, {10, 7}, {7, 10}, {3, 0}, {15, 11}, {2, 8}}
	}
	return [][2]uint32{{3, 3}, {6, 4}, {4, 6}, {3, 0}, {6, 6}, {0, 8}}
}

// buildCCPOrig155 reproduces golden #013 byte-for-byte for the SeedChar
// shape: space 1, pos (100,0,100,0,0,0), hp/mp/sp vitals run, level row,
// skill rows, 10-row aspect run, ff marker, then the 421B pickle tail.
func buildCCPOrig155(ch CCPChar) []byte {
	body := ccpHeader(ch)

	// --- 155B compact attr blob (golden decode, ccp_golden_test.go) ---
	attr := make([]byte, 0, 155)
	// T10 dual-run (ORIG v1.0.106 origF 0007 frame): the attr blob's first
	// u16 = the character LEVEL (live lv1 char sent 00 01). The hardcoded
	// 0x46 was the golden lv70 SeedChar's level.
	attr = append(attr, byte(ch.Level>>8), byte(ch.Level&0xff)) // BE u16 (ORIG 00 01 lv1 / 00 46 lv70)
	// RUN 2 vitals: golden [0x02ec0000, 0x08e80000] = (hp=748, mp=2280)
	// u16-packed pairs. Live chars: (hp, mp) from HP/SP-derived vitals;
	// SeedChar parity uses the golden values when HP/SP are unset.
	// RUN2 vitals carry the MAX hp/mp (ORIG: lv1 school9 92/240, lv70
	// school0 748/2280). The tail @99..106 carries the CURRENT hp/mp.
	hp, mp := ch.MaxHP, ch.MaxSP
	if hp == 0 && mp == 0 {
		hp, mp = ch.HP, ch.SP
	}
	if hp == 0 && mp == 0 {
		hp, mp = 748, 2280 // golden SeedChar max vitals
	}
	// ORIG live lv1 school9 (origF): u16pair(0,92)/u16pair(0,240) — hp/mp
	// ride in the HIGH u16, same packing as the golden lv70 capture.
	attr = append(attr, ccpRun(u16pair(0, hp), u16pair(0, mp))...)
	attr = append(attr, 0x00, 0x00) // FIX 2B
	attr = append(attr, ccpRun(0, 0)...) // RUN 2 [0,0]
	attr = append(attr, 0x00, 0x00, 0x00, 0x80, 0x3f) // FIX 5B: 00 + f32 1.0
	// str/con drive RUN3, FIX4, @32 load and the tail pairVal. ch.Attrs is
	// filled by server_login from config.AttrBaseForLevelSchool(level,school);
	// fall back to the same table when unset (golden tests).
	strA, _ := ccpStrCon(ch) // conA unused since load proof: ORIG MaxLoad=str*20
	// RUN 3 (OPEN PROBLEMS.md G1: only 2 ORIG anchors). Fit through
	//   lv1 school9 str=6 -> (330,48)  and  lv70 school0 str=10 -> (339,50):
	//     lo = 330 + (str-6)*9/4 ;  hi = 45 + str/2.
	// School-dependence beyond str is unverified.
	r3lo := uint32(330 + (strA-6)*9/4)
	r3hi := uint32(45 + strA/2)
	attr = append(attr, ccpRun(u16pair(r3lo, r3hi), u16pair(0, 3), 0)...)
	attr = append(attr, ccpRun()...) // RUN 0 (es placeholder)
	// RUN 6: skill rows (id, lv) u16-packed; golden (5,5)(10,7)(7,10)(3,0)(15,11)(2,8)
	skills := ch.Skills
	if len(skills) == 0 {
		skills = ccpStarterSkills(ch.School, int(ch.Level))
	}
	if len(skills) > 6 {
		skills = skills[:6]
	}
	skRun := make([]byte, 0, 4+4*6)
	skRun = append(skRun, byte(len(skills)), 0, 0, 0)
	for i := 0; i < 6; i++ {
		if i < len(skills) {
			skRun = append(skRun, le32(u16pair(skills[i][0], skills[i][1]))...)
		} else {
			skRun = append(skRun, le32(0)...)
		}
	}
	attr = append(attr, skRun...)
	// FIX 4B @81..84 = 00 00 <str> 00. ORIG anchors: lv1 school9 str=6 ->
	// 00 00 06 00; lv70 school0 str=10 -> 00 00 0a 00.
	attr = append(attr, 0x00, 0x00, byte(strA&0xff), 0x00) // FIX 4B
	// RUN 10: golden [0,0,0x30000,0,0,0x18,0,0,0,0] — aspect u16 pairs;
	// slot 2 = (0,3) con-ish, slot 5 = (24,0). Live: pack str/con/dex/iq/
	// vit/pow/loadCur/loadMax into the first rows, rest zero.
	// RUN 10: ORIG live lv1 school9 (origF) = cnt 6, RAW vals [0,0,3,0,0,24]
	// (no u16 packing) + 28 zero bytes; golden lv70 SeedChar = cnt 10,
	// u16pair-packed [0,0,0x30000,0,0,0x180000,0,0,0,0] + 12 zero bytes.
	// Both layouts occupy the same fixed 56B section (@85..140) so the ff
	// marker lands at @141 either way.
	// RUN 10 @85..140 (fixed 56B section so the ff marker lands @141).
	// Same 6 u16pair values for both anchors; only the run count differs:
	// lv1 school9 (str=6) -> cnt 6 + 28 trailing zeros; lv70 school0
	// (str=10) -> cnt 10 + 12 trailing zeros. (OPEN: count rule keyed on
	// str==6 vs >6 from 2 anchors only.)
	r10 := [10]uint32{0, 0, u16pair(0, 3), 0, 0, u16pair(24, 0), 0, 0, 0, 0}
	r10cnt := 10
	if strA <= 6 {
		r10cnt = 6
	}
	attr = append(attr, ccpRun(r10[:r10cnt]...)...)
	attr = append(attr, make([]byte, 56-(4+4*r10cnt))...)
	attr = append(attr, 0xff) // FIX 1B
	attr = append(attr, make([]byte, 12)...) // RUN 0 ×3
	attr = append(attr, 0x00) // FIX 1B
	if len(attr) != 155 {
		// pad/trim to the invariant 155B (golden blob length)
		if len(attr) < 155 {
			attr = append(attr, make([]byte, 155-len(attr))...)
		} else {
			attr = attr[:155]
		}
	}
	body = append(body, attr...)

	// --- namelen + name ---
	nb := NameBytes("", 0, ch.Name, len(ch.Name))
	body = append(body, byte(len(nb)))
	body = append(body, nb...)

	// --- 421B pickle tail (golden #013 byte-exact layout, verified
	// 2026-12-17 against capture/vm-orig #013 decode) ---
	tail := make([]byte, 0, 421)
	tail = append(tail, make([]byte, 16)...) // @0..15 zeros
	// T10 dual-run (ORIG origF frame 020 tail decode):
	//   @16      = 00
	//   @17..25  = the char's PHYSIQUE_INFO 9B verbatim (甲乙: 090100000000000080)
	//   @26..31  = zeros
	//   @32..33  = u16 LE load-ish (ORIG lv1 school9 = 0x0078=120; golden
	//              lv70 SeedChar = 0x00c8=200)
	//   @34      = 01
	tail = append(tail, 0x00) // @16
	tail = append(tail, ch.Physique9[:]...) // @17..25 physique verbatim
	tail = append(tail, make([]byte, 6)...) // @26..31 zeros
	// @32..33 load -- ORIG bit-form VERIFIED 2026-12-20 (proofing-hot85):
	// config.MaxLoadFinal (0x5203a0) calls config.DerivedOfAttr (0x51f980)
	// and returns exactly its -0x58 slot = (str + str*4) << 2 = str*20
	// (pure int mult, legacy flag irrelevant). Old fit (str+con/2)*40/3 is
	// VETOED -- no such combination exists anywhere in DerivedOfAttr.
	// Anchors still fit: lv1 school9 str=6 -> 120; lv70 school0 str=10 -> 200.
	// Pending: live anchor with str!=con (both captures have str==con).
	load := uint16(strA * 20)
	tail = append(tail, byte(load), byte(load>>8)) // @32..33
	tail = append(tail, 0x01) // @34
	tail = append(tail, make([]byte, 37)...) // @35..71 zeros
	tail = append(tail, 0x01) // @72
	// T10 dual-run: ORIG lv1 school9 sends 06 00 ×13 @73..98 (origF); the
	// golden lv70 SeedChar sent 0a 00 ×13. Derive from level: lv1 -> 6.
	// @73..98 = u16 str ×13 (ORIG anchors: lv1 school9 str=6 -> 0600×13;
	// lv70 school0 str=10 -> 0a00×13).
	pairVal := uint16(strA)
	for i := 0; i < 13; i++ { // @73..98
		tail = append(tail, byte(pairVal), 0x00)
	}
	// T10 dual-run (ORIG origF): @99..102 = hp u32 LE (lv1 school9: 92),
	// @103..106 = mp u32 LE (240), @107..114 = 8 zeros, @115..120 = 6
	// zeros, @121..124 = u32 2, @125..133 = 9 zeros, @134..137 = u32 2,
	// then the pickle stream. Golden SeedChar had 0x62 + 00000034 +
	// 01000003 + 009866bf + 08 + 2201 constants at @99..114; ORIG live
	// writes the real vitals + zeros.
	// @99..102 = CURRENT hp u32 LE, @103..106 = CURRENT sp u32 LE (ORIG
	// lv1 school9: 92/240; golden lv70 SeedChar: 98/308).
	tail = append(tail, le32(ch.HP)...) // @99..102 current hp u32 LE
	tail = append(tail, le32(ch.SP)...) // @103..106 current sp u32 LE
	// @107..137 = 31B progress blob. When TailProg is set use it verbatim
	// (golden lv70 SeedChar carries exp/progress constants); otherwise emit
	// the ORIG live lv1 school9 shape (14 zeros, u32 2 @121, 9 zeros, u32 2
	// @134). OPEN PROBLEMS.md G1: the lv70 constants are capture-specific
	// (exp), no formula yet.
	if ch.TailProg != [31]byte{} {
		tail = append(tail, ch.TailProg[:]...) // @107..137 verbatim
	} else {
		tail = append(tail, make([]byte, 14)...)    // @107..120 zeros
		tail = append(tail, 0x02, 0x00, 0x00, 0x00) // @121..124
		tail = append(tail, make([]byte, 9)...)    // @125..133 zeros
		tail = append(tail, 0x02, 0x00, 0x00, 0x00) // @134..137
	}
	tail = append(tail, pickleEntry(pickleInt0())...) // @138..143
	tail = append(tail, pickleEntry(pickleInt0())...) // @144..149
	tail = append(tail, make([]byte, 8)...) // @150..157 zeros
	tail = append(tail, pickleEntry(pickleEmptyDict())...) // @158..164
	tail = append(tail, make([]byte, 10)...) // @165..174 zeros
	tail = append(tail, pickleEntry(pickleEmptyDict())...) // @175..181
	tail = append(tail, make([]byte, 12)...) // @182..193 zeros
	tail = append(tail, pickleEntry(pickleEmptyDict())...) // @194..200
	tail = append(tail, make([]byte, 16)...) // @201..216 zeros
	tail = append(tail, le32(6)...) // @217..220: u32 row count = 6
	// 6 × 27B pickle skill rows. Golden SeedChar rows are all (0,0) —
	// the skill IDs ride in the attr RUN 6, not here. Live chars: same
	// (0,0) rows (byte-parity with the golden; the client reads the
	// attr run for ids).
	for i := 0; i < 6; i++ {
		tail = append(tail, pickleSkillRow(0, 0)...)
	}
	tail = append(tail, pickleEntry(pickleEmptyDict())...) // @383..389
	tail = append(tail, le32(4)...) // @390..393
	tail = append(tail, make([]byte, 27)...) // @394..420 zeros → 421 total
	if len(tail) != 421 {
		if len(tail) < 421 {
			tail = append(tail, make([]byte, 421-len(tail))...)
		} else {
			tail = tail[:421]
		}
	}
	body = append(body, tail...)
	return body
}

// u16pair packs two u16 into a u32 LE (golden run values are u16 pairs).
func u16pair(lo, hi uint32) uint32 {
	return lo&0xffff | (hi&0xffff)<<16
}

// ---------------------------------------------------------------- zword739

// buildCCPZword739: the current Go layout — 78-row attr table + appended
// runs (BuildCellPlayerAttrStream), namelen + name, golden tail constants.
func buildCCPZword739(ch CCPChar) []byte {
	body := ccpHeader(ch)
	attrPayload := BuildCellPlayerAttrStream(nil,
		[]uint32{ch.Level, ch.HP, ch.SP},
		[]uint32{ch.Attrs[0], ch.Attrs[1], ch.Attrs[2], ch.Attrs[3],
			ch.Attrs[4], ch.Attrs[5], ch.Attrs[6], ch.Attrs[7]})
	body = append(body, attrPayload...)
	nb := NameBytes("", 0, ch.Name, len(ch.Name))
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	// golden #012/#013 tail constants (pre-G1 server_login.go:800-806).
	body = append(body, 0x00, 0x00, 0x00, 0x46)
	body = append(body, 0x02, 0x00, 0x00, 0x00)
	body = append(body, 0x00, 0x00, 0xec, 0x02)
	body = append(body, 0x00, 0x00, 0xe8, 0x08)
	body = append(body, 0x00, 0x00, 0x02, 0x00)
	body = append(body, 0x00, 0x00, 0x00, 0x00)
	body = append(body, 0x00, 0x00, 0x00, 0x00)
	return body
}

// ccpField2 reads the vehicleID u32 from a built 0007 body (probe assert).
func CCPField2(body []byte) uint32 {
	if len(body) < 8 {
		return 0xffffffff
	}
	return binary.LittleEndian.Uint32(body[4:8])
}