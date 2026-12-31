package protocol

import "encoding/binary"

// Avatar-channel IE builders for the down 0xbd carrier (orig-spec-0xbd-20261231):
// inner stallVarlen(0xbd, [eid u32le][subID u8][args]) rides the same
// chanWrapB801 9c01 keyed envelope as every other down varlen (L3 golden:
// 9c01 d43d9423 bd 00XX [eid][sub][args] [seq][echo][01]).
// sub 0x1d = pickle-pair avatar update (ctr u16 184/185 flip; semantics
// UNKNOWN — builder+golden only, not wired); sub 0x20 = killMonster notify
// ([u32le target], killMonsterBy.func3, log-paired be8c7450@0x9a9300).

// py2 PROTO2 pickle for [0,0,0]: PROTO2, EMPTY_LIST, BINPUT 0, MARK,
// 3×BININT1 0, APPENDS, STOP — byte-identical in all 0x1d samples (978×).
var pickleZero3 = []byte{0x80, 0x02, 0x5d, 0x71, 0x00, 0x28, 0x4b, 0x00, 0x4b, 0x00, 0x4b, 0x00, 0x65, 0x2e}

// BuildAvatarSubIE encodes [eid u32le][sub][args] as a 0xbd channel varlen.
func BuildAvatarSubIE(eid uint32, sub byte, args []byte) []byte {
	body := make([]byte, 0, 5+len(args))
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24), sub)
	body = append(body, args...)
	return stallVarlen(0xbd, body)
}

// BuildAvatarIE1D encodes the 0x1d avatar update: [u16le ctr][u16le 1]
// [pstr-pickle]×2 where pstr = [len u8=14][py2 pickle [0,0,0]]
// (golden 57B, L=0x27; ctr 184/185 flip observed, meaning UNKNOWN).
func BuildAvatarIE1D(eid uint32, ctr uint16) []byte {
	args := make([]byte, 0, 4+2*15)
	args = append(args, byte(ctr), byte(ctr>>8), 0x01, 0x00)
	for i := 0; i < 2; i++ {
		args = append(args, byte(len(pickleZero3)))
		args = append(args, pickleZero3...)
	}
	return BuildAvatarSubIE(eid, 0x1d, args)
}

// BuildKillNotify20 encodes sub 0x20 killMonster notify: args = [u32le target].
// Golden 27B: 9c01 d43d9423 bd 0009 02000000 20 d10c5000 [footer].
func BuildKillNotify20(eid, target uint32) []byte {
	var args [4]byte
	binary.LittleEndian.PutUint32(args[:], target)
	return BuildAvatarSubIE(eid, 0x20, args[:])
}

// BuildEntityDetail0B encodes createEntityDetailed 0x0b:
// body = [u32 eid][dataID-tagged detail records]. The record stream is
// caller-supplied verbatim — record widths are partially OPEN
// (orig-spec-0xbd-20261231 §③: cash/questData/48-tail unresolved), so no
// per-field synthesis is attempted here (spec §④ rule 4: 禁猜欄位).
func BuildEntityDetail0B(eid uint32, detail []byte) []byte {
	body := make([]byte, 0, 4+len(detail))
	body = append(body, byte(eid), byte(eid>>8), byte(eid>>16), byte(eid>>24))
	body = append(body, detail...)
	return stallVarlen(0x0b, body)
}
