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

import "encoding/binary"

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
	HP       uint32
	SP       uint32
	Attrs    [8]uint32 // str,con,dex,iq,vit,pow,loadCur,loadMax
	Name     string    // GBK wire bytes
	Skills   [][2]uint32 // (skillID, level) rows for orig155/zword739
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

// buildCCPOrig155 reproduces golden #013 byte-for-byte for the SeedChar
// shape: space 1, pos (100,0,100,0,0,0), hp/mp/sp vitals run, level row,
// skill rows, 10-row aspect run, ff marker, then the 421B pickle tail.
func buildCCPOrig155(ch CCPChar) []byte {
	body := ccpHeader(ch)

	// --- 155B compact attr blob (golden decode, ccp_golden_test.go) ---
	attr := make([]byte, 0, 155)
	attr = append(attr, 0x00, 0x46) // FIX u16 marker 0x4600 LE
	// RUN 2 vitals: golden [0x02ec0000, 0x08e80000] = (hp=748, mp=2280)
	// u16-packed pairs. Live chars: (hp, mp) from HP/SP-derived vitals;
	// SeedChar parity uses the golden values when HP/SP are unset.
	hp, mp := ch.HP, ch.SP
	if hp == 0 && mp == 0 {
		hp, mp = 748, 2280 // golden SeedChar vitals
	}
	attr = append(attr, ccpRun(u16pair(0, hp), u16pair(0, mp))...)
	attr = append(attr, 0x00, 0x00) // FIX 2B
	attr = append(attr, ccpRun(0, 0)...) // RUN 2 [0,0]
	attr = append(attr, 0x00, 0x00, 0x00, 0x80, 0x3f) // FIX 5B: 00 + f32 1.0
	// RUN 3: golden [0x320153, 0x30000, 0] = u16 (339,50) attrs, (0,3), 0.
	attr = append(attr, ccpRun(u16pair(339, 50), u16pair(0, 3), 0)...)
	attr = append(attr, ccpRun()...) // RUN 0 (es placeholder)
	// RUN 6: skill rows (id, lv) u16-packed; golden (5,5)(10,7)(7,10)(3,0)(15,11)(2,8)
	skills := ch.Skills
	if len(skills) == 0 {
		skills = [][2]uint32{{5, 5}, {10, 7}, {7, 10}, {3, 0}, {15, 11}, {2, 8}}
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
	attr = append(attr, 0x00, 0x00, 0x0a, 0x00) // FIX 4B
	// RUN 10: golden [0,0,0x30000,0,0,0x18,0,0,0,0] — aspect u16 pairs;
	// slot 2 = (0,3) con-ish, slot 5 = (24,0). Live: pack str/con/dex/iq/
	// vit/pow/loadCur/loadMax into the first rows, rest zero.
	a := ch.Attrs
	r10 := [10]uint32{0, 0, u16pair(0, 3), 0, 0, u16pair(24, 0), 0, 0, 0, 0}
	if a[0] != 0 || a[1] != 0 || a[2] != 0 || a[3] != 0 || a[4] != 0 || a[5] != 0 {
		r10 = [10]uint32{u16pair(a[0], a[1]), u16pair(a[2], a[3]),
			u16pair(a[4], a[5]), u16pair(a[6], a[7]), 0, u16pair(24, 0), 0, 0, 0, 0}
	}
	attr = append(attr, ccpRun(r10[:]...)...)
	attr = append(attr, make([]byte, 12)...) // RUN 0 ×3 = 12 zero bytes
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
	tail = append(tail, make([]byte, 18)...) // @0..17 zeros
	tail = append(tail, 0x01, 0x01, 0x00, 0x80, 0x3f) // @18..22
	tail = append(tail, make([]byte, 9)...) // @23..31 zeros
	tail = append(tail, 0xc8, 0x00, 0x01) // @32..34
	tail = append(tail, make([]byte, 37)...) // @35..71 zeros
	tail = append(tail, 0x01) // @72
	for i := 0; i < 13; i++ { // @73..98: 0a 00 ×13
		tail = append(tail, 0x0a, 0x00)
	}
	tail = append(tail, 0x62) // @99
	tail = append(tail, 0x00, 0x00, 0x00, 0x34) // @100..103
	tail = append(tail, 0x01, 0x00, 0x00, 0x03) // @104..107
	tail = append(tail, 0x00, 0x98, 0x66, 0xbf) // @108..111
	tail = append(tail, 0x08) // @112
	tail = append(tail, 0x22, 0x01) // @113..114
	tail = append(tail, make([]byte, 6)...) // @115..120 zeros
	tail = append(tail, 0x02, 0x00, 0x00, 0x00) // @121..124
	tail = append(tail, make([]byte, 9)...) // @125..133 zeros
	tail = append(tail, 0x02, 0x00, 0x00, 0x00) // @134..137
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