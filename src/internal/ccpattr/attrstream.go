// Package ccpattr — S1 attrstream lock-in validator (plan v5.0 Track S1,
// 2026-12-20). Byte-level validation of the three CCP 0007 createCellPlayer
// attr-stream formats against the locked wire specs in data/wire/:
//
//	ccp_attr_plain32.json  (deprecated — dial2 32B plain shape)
//	ccp_attr_zword739.json (deprecated — zword 78-row attr stream)
//	ccp_attr_orig155.json  (CANONICAL — ORIG byte-exact 155B compact blob)
//
// Spec layer only VERIFIES, never generates (plan v5.0 review rule 1);
// builders stay imperative in src/internal/protocol/ccp.go and are locked
// by the wire_spec_test.go attr section through this validator.
package ccpattr

import (
	"encoding/binary"
	"fmt"
	"math"
)

// format byte anchors pinned by the specs (see the JSON sources):
const (
	orig155BlobLen  = 155        // compact attr blob length invariant (golden #013 decode)
	orig155BlobHdr  = 32         // body bytes before the blob ([spaceID][vehicleID][6xf32])
	orig155TailLen  = 421        // pickle tail after namelen+name
	orig155FFOffset = 141        // blob offset of the 0xff marker
	zwordTailLen    = 28         // golden tail constants at the end of zword739 bodies
	plain32Len      = 32         // [spaceID u32][vehicleID u32][6xf32]
)

// zwordTailConstants = golden #012/#013 tail constants (pre-G1
// server_login.go:800-806), verified against the live zword739 emission.
var zwordTailConstants = mustHex("00000046020000000000ec020000e808000002000000000000000000")

func mustHex(s string) []byte {
	b := make([]byte, len(s)/2)
	for i := range b {
		hi := hexVal(s[2*i])
		lo := hexVal(s[2*i+1])
		b[i] = hi<<4 | lo
	}
	return b
}

func hexVal(c byte) byte {
	switch {
	case c >= '0' && c <= '9':
		return c - '0'
	case c >= 'a' && c <= 'f':
		return c - 'a' + 10
	case c >= 'A' && c <= 'F':
		return c - 'A' + 10
	}
	panic("bad hex")
}

// ValidateAttrStream validates one CCP 0007 createCellPlayer BODY (the bytes
// after the [00 07][len BE16] envelope; callers holding a full frame must
// strip the 4-byte envelope first). The format is auto-classified:
//
//	plain32  — exactly 32B
//	orig155  — 32B header + 155B blob + namelen + name + 421B tail
//	zword739 — long body ending in the 28B golden tail constants
//
// Errors name the offending byte offset (assertBytesAt-style contract).
func ValidateAttrStream(body []byte) error {
	switch {
	case len(body) == plain32Len:
		return validatePlain32(body)
	case len(body) > orig155BlobHdr+orig155BlobLen &&
		len(body) == orig155BodyLenFor(body) &&
		(blobLevel(body) > 0 || body[orig155BlobHdr+orig155FFOffset] == 0xff):
		// orig155: exact length formula + at least one blob anchor, so a
		// zword739 body whose byte @187 coincidentally satisfies the
		// length formula still falls through to the zword branch.
		return validateOrig155(body)
	case len(body) > orig155BlobHdr+0x40 && len(body) > zwordTailLen:
		return validateZword739(body)
	default:
		return fmt.Errorf("attrstream: unknown body shape (len=%d)", len(body))
	}
}

// blobLevel reads the BE u16 level at the head of the 155B blob region.
func blobLevel(body []byte) uint16 {
	return binary.BigEndian.Uint16(body[orig155BlobHdr : orig155BlobHdr+2])
}

// orig155BodyLenFor reads the namelen byte and returns the exact orig155
// body length: 32 + 155 + 1 + namelen + 421.
func orig155BodyLenFor(body []byte) int {
	namelen := int(body[orig155BlobHdr+orig155BlobLen])
	return orig155BlobHdr + orig155BlobLen + 1 + namelen + orig155TailLen
}

// validatePlain32 — [spaceID u32][vehicleID u32][6xf32]; vehicleID MUST be 0
// (foot) and all six floats finite (spec ccp_attr_plain32.json).
func validatePlain32(body []byte) error {
	if v := binary.LittleEndian.Uint32(body[4:8]); v != 0 {
		return fmt.Errorf("attrstream plain32: byte offset 4: vehicleID=%d, want 0 (foot)", v)
	}
	for i := 0; i < 6; i++ {
		off := 8 + 4*i
		bits := binary.LittleEndian.Uint32(body[off : off+4])
		f := float64(math.Float32frombits(bits))
		if math.IsNaN(f) || math.IsInf(f, 0) {
			return fmt.Errorf("attrstream plain32: byte offset %d: pos[%d] not finite (%08x)", off, i, bits)
		}
	}
	return nil
}

// validateOrig155 — 155B compact attr blob (spec ccp_attr_orig155.json):
// BE u16 level, run-shaped vitals, 0xff marker @blob141, namelen echo, 421B
// tail. Value-level anchors (92/240 lv1 vs 748/2280 lv70) are
// capture-dependent and are pinned by the spec samples + golden tests, not
// here.
func validateOrig155(body []byte) error {
	blob := body[orig155BlobHdr : orig155BlobHdr+orig155BlobLen]
	if lvl := binary.BigEndian.Uint16(blob[0:2]); lvl == 0 {
		return fmt.Errorf("attrstream orig155: byte offset %d: level BE u16 = 0", orig155BlobHdr)
	}
	if blob[2] == 0 {
		return fmt.Errorf("attrstream orig155: byte offset %d: run2 count = 0, want >=1 (max vitals run)", orig155BlobHdr+2)
	}
	if blob[orig155FFOffset] != 0xff {
		return fmt.Errorf("attrstream orig155: byte offset %d: blob[141]=%02x, want ff marker",
			orig155BlobHdr+orig155FFOffset, blob[orig155FFOffset])
	}
	namelen := int(body[orig155BlobHdr+orig155BlobLen])
	if namelen == 0 {
		return fmt.Errorf("attrstream orig155: byte offset %d: namelen = 0", orig155BlobHdr+orig155BlobLen)
	}
	return nil
}

// validateZword739 — long attr-stream body ending in the 28B golden tail
// constants (spec ccp_attr_zword739.json; layout basis BuildCellPlayerAttrStream
// @0x7fba20 decompile invariant).
func validateZword739(body []byte) error {
	tail := body[len(body)-zwordTailLen:]
	for i := range zwordTailConstants {
		if tail[i] != zwordTailConstants[i] {
			return fmt.Errorf("attrstream zword739: byte offset %d: tail constant [%d]=%02x, want %02x",
				len(body)-zwordTailLen+i, i, tail[i], zwordTailConstants[i])
		}
	}
	return nil
}
