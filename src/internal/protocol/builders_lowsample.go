package protocol

// builders_lowsample.go — lane #75 lowsample-builders: byte-exact frame-shape
// builders for the #70 B-grade (named+const) REAL ops of the low-sample
// corpus (reports/lowsample-verify-20261230). Envelopes + corpus-observed
// fields only — no gameplay/skill logic, no invented semantics.
//
// Carriers (byte layouts anchored in the #70 report):
//   up_b8    [b8 01][u32 LE session][op][3B tail]            (10B empty-op frame)
//   up_b8+c2 [b8 01][u32 LE a5][op][u16 BE len][body][u32 LE a6] (BuildClientInterface, core.go)
//   down_00  [00][sub][u16 BE len][body]
//   down_9c  keyed channel frame; inner b8 wrapped by chanWrap
//            (checkChanGolden replica, builders_corpus_golden_test.go)

import "encoding/binary"

// BuildLowsampleUplinkB8 builds the 10-byte client→server empty-op frame:
//
//	[b8 01][u32 LE session][op][tail 3B]
//
// Corpus golden-session-1222: 52 ops observed with tail 000000; op 0x35's
// second unique packet shows tail 1d0000. Tail semantics unresolved —
// passed through verbatim, never fabricated.
func BuildLowsampleUplinkB8(session uint32, op byte, tail [3]byte) []byte {
	out := make([]byte, 0, 10)
	out = append(out, 0xb8, 0x01)
	var s [4]byte
	binary.LittleEndian.PutUint32(s[:], session)
	out = append(out, s[:]...)
	out = append(out, op)
	out = append(out, tail[:]...)
	return out
}

// BuildDown00Sub wraps a body into the down_00 sub frame:
//
//	[00][sub][u16 BE len][body]
//
// Corpus: subs 0x80/0x81/0x82/0xc3/0xcc (op ids 0x8000..0xcc00).
func BuildDown00Sub(sub byte, body []byte) []byte {
	out := make([]byte, 0, len(body)+4)
	out = append(out, 0x00, sub)
	out = append(out, byte(len(body)>>8), byte(len(body)))
	out = append(out, body...)
	return out
}

// BuildDown80Body — sub 0x80 body [u32 LE 1][code][name-tail]; name-tail is
// [00] when name empty, else [u8 len][GBK bytes]. ORIG: 0x80 at
// extract/pseudo-text/protocol/BuildAttackResult.c:108.
func BuildDown80Body(code byte, name []byte) []byte {
	body := append(le32(1), code)
	if len(name) == 0 {
		return append(body, 0x00)
	}
	body = append(body, byte(len(name)))
	return append(body, name...)
}

// BuildDown81Body — sub 0x81 body [u32 LE 1][a][b][u8 len][GBK name].
// ORIG: 0x81 at protocol/BuildAttackResult.c:71.
func BuildDown81Body(a, b byte, name []byte) []byte {
	body := append(le32(1), a, b, byte(len(name)))
	return append(body, name...)
}

// BuildDownC3Body — sub 0xc3 body [u32 LE a][u32 LE b] (same pair the keyed
// 9c01 op 0xc3 channel frame carries). ORIG: 0xc3 at
// protocol/ParseBaseAppPacketWith.c:227.
func BuildDownC3Body(a, b uint32) []byte {
	return append(le32(a), le32(b)...)
}

// BuildDownCCBody — sub 0xcc body [u32 LE a][u32 LE b][u16 LE c][u16 LE d]
// [u16 LE e]. ORIG: 0xcc at mercury/BuildPacket.c:176. Corpus observed
// (2,3,6,6,0); the trailing u16 triple beyond the two u32s is observed once —
// passed as explicit params, not hardcoded.
func BuildDownCCBody(a, b uint32, c, d, e uint16) []byte {
	out := append(le32(a), le32(b)...)
	out = append(out, le16(c)...)
	out = append(out, le16(d)...)
	return append(out, le16(e)...)
}

// BuildLowsampleChanC3Inner builds the inner b8 frame for keyed-channel op
// 0xc3: BuildClientInterface(0xc3, [u32 LE a][u32 LE b]) — wrap with the
// chanWrap replica (checkChanGolden) for the full 9c01 frame.
func BuildLowsampleChanC3Inner(a, b uint32) []byte {
	body := append(le32(a), le32(b)...)
	return BuildClientInterface(0xc3, body, len(body), len(body), 0, 0)
}
