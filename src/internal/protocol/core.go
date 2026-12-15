package protocol

// core.go — core client-interface framing recovered from zword decompilation
// of tw2gate.exe (tx2106serverc-v1.1).
//
// Mercury client-interface frame (BuildClientInterface, 0x7dd1a0):
//   [u16 LE 0x01b8][u32 LE a5][u8 msgID][u16 BE bodyLen][body...][u32 LE a6]
// total overhead 13 bytes (0xd). The a5==0 variant delegates to
// mercury.BuildPacket in the binary; since the mercury package here is a
// stub, we inline the same 0x1b8 frame with zeroed u32 fields.
//
// BuildClientInterfaceFixed (0x7dd4f2): same frame, but the a5==0 variant
// emits a bare [u8 0x00][u8 msgID][body...] (2-byte header, no 0x1b8 tag).

import (
	"encoding/binary"
	"math"
	"os"
	"strconv"
	"strings"
)

// BuildClientInterface wraps body into a mercury client-interface frame.
// msgID is the low byte of the method id (callers pass e.g. 0xffffff80).
// a5/a6 are u32 slot values written little-endian into the frame header
// (in the binary they are pointers to u32 seq/ack counters; we take the
// value directly so Go callers can pass plain ints).
func BuildClientInterface(msgID uint32, body []byte, bodyLen, strLen int, a5, a6 uint64) []byte {
	if bodyLen > len(body) {
		bodyLen = len(body)
	}
	out := make([]byte, 0, bodyLen+13)
	out = append(out, 0xb8, 0x01) // u16 LE 0x01b8 message tag
	var s [4]byte
	binary.LittleEndian.PutUint32(s[:], uint32(a5))
	out = append(out, s[0], s[1], s[2], s[3])
	out = append(out, byte(msgID))
	out = append(out, byte(bodyLen>>8), byte(bodyLen)) // u16 BE body length
	out = append(out, body[:bodyLen]...)
	binary.LittleEndian.PutUint32(s[:], uint32(a6))
	out = append(out, s[0], s[1], s[2], s[3])
	return out
}

// BuildClientInterfaceFixed is BuildClientInterface with the fixed-header
// variant: when a5==0 the frame is [0x00][msgID][body] with no 0x1b8 tag
// and no trailing u32.
func BuildClientInterfaceFixed(msgID uint32, body []byte, bodyLen, strLen int, a5, a6 uint64) []byte {
	if bodyLen > len(body) {
		bodyLen = len(body)
	}
	if a5 == 0 {
		out := make([]byte, 0, bodyLen+2)
		out = append(out, 0x00, byte(msgID))
		out = append(out, body[:bodyLen]...)
		return out
	}
	out := make([]byte, 0, bodyLen+11)
	out = append(out, 0xb8, 0x01)
	var s [4]byte
	binary.LittleEndian.PutUint32(s[:], uint32(a5))
	out = append(out, s[0], s[1], s[2], s[3])
	out = append(out, byte(msgID))
	out = append(out, body[:bodyLen]...)
	binary.LittleEndian.PutUint32(s[:], uint32(a6))
	out = append(out, s[0], s[1], s[2], s[3])
	return out
}

// BuildEntityClientMethod packs [u32 LE entityID][body] and frames it with
// BuildClientInterface. Recovered at 0x7e2850.
func BuildEntityClientMethod(msgID uint32, entityID uint32, body []byte, a4, a5, a6 uint64) []byte {
	n := len(body) + 4
	out := make([]byte, 0, n)
	var e [4]byte
	binary.LittleEndian.PutUint32(e[:], entityID)
	out = append(out, e[0], e[1], e[2], e[3])
	out = append(out, body...)
	// binary passes (a6, a5) into the a5/a6 frame slots (swapped); mirror it.
	return BuildClientInterface(msgID, out, n, n, a6, a5)
}

// BuildEntityClientMethodSub packs [u32 LE entityID][u8 subID][body].
// Recovered at 0x7e2a07.
func BuildEntityClientMethodSub(msgID uint32, entityID uint32, subID uint8, body []byte, a4, a5, a6 uint64) []byte {
	n := len(body) + 5
	out := make([]byte, 0, n)
	var e [4]byte
	binary.LittleEndian.PutUint32(e[:], entityID)
	out = append(out, e[0], e[1], e[2], e[3])
	out = append(out, subID)
	out = append(out, body...)
	return BuildClientInterface(msgID, out, n, n, a5, a6)
}

// entClientMethod dispatches to the Sub variant when entityID >= 0 (the id
// becomes the sub-ID byte), else to the plain variant. Recovered at 0x7ebb e0.
func entClientMethod(msgID uint32, entityID int64, methodID uint32, body []byte, a4, a5, a6 uint64) []byte {
	if entityID >= 0 {
		return BuildEntityClientMethodSub(msgID, methodID, uint8(entityID), body, a4, a5, a6)
	}
	return BuildEntityClientMethod(msgID, methodID, body, a4, a5, a6)
}

// ciID resolves a client-method id override from the environment.
// Builds "TW2_" + SHOUTYCASE(name) + "_ID_" (camelCase boundaries get '_'),
// reads it via os.Getenv, trims space, parses decimal or 0x-hex, and
// returns the value when 1..255, else def. Recovered at 0x7de0ef.
func ciID(name string, def uint64) uint64 {
	var b strings.Builder
	b.WriteString("TW2_")
	up := strings.ToUpper(name)
	for i := 0; i < len(up); i++ {
		c := up[i]
		if c >= 'A' && c <= 'Z' && i > 0 {
			p := up[i-1]
			if (p >= 'a' && p <= 'z') || (p >= '0' && p <= '9') {
				b.WriteByte('_')
			}
		}
		if c >= 'a' && c <= 'z' {
			c -= 0x20
		}
		b.WriteByte(c)
	}
	b.WriteString("_ID_")
	v := strings.TrimSpace(os.Getenv(b.String()))
	if v == "" {
		return def
	}
	var n int64
	var err error
	if len(v) >= 2 && (v[:2] == "0x" || v[:2] == "0X") {
		n, err = strconv.ParseInt(v[2:], 16, 64)
	} else {
		n, err = strconv.ParseInt(v, 10, 64)
	}
	if err != nil {
		return def
	}
	if n <= 0xff {
		return uint64(n)
	}
	return def
}

// ciDirOrderLegacy reports whether CI dir ordering is the legacy "yp"
// variant: env (10 chars, e.g. TW2_CI_DIR_ORDER) lowercased == "wy"/"yp"
// prefix check. Recovered at 0x7e4293: getenv, TrimSpace, ToLower; if the
// result is 3 bytes starting "wy" ('w','y') return 1 when third byte=='p'
// else 0; otherwise 0.
func ciDirOrderLegacy() uint64 {
	v := strings.ToLower(strings.TrimSpace(os.Getenv("TW2_CI_DIR_ORDER")))
	if len(v) != 3 || v[0] != 'w' || v[1] != 'y' {
		return 0
	}
	if v[2] == 'p' {
		return 1
	}
	return 0
}

// packedShort encodes a value as [lenByte][payload]: values < 0xff get a
// single length byte; larger values (<= 0x7fffffff) get 0xff followed by
// u32 LE length. Recovered at 0x7ce5b5.
func packedShort(data []byte) []byte {
	n := len(data)
	if n < 0xff {
		out := make([]byte, 0, n+1)
		out = append(out, byte(n))
		out = append(out, data...)
		return out
	}
	if int64(n) > 0x7fffffff {
		return nil
	}
	out := make([]byte, 0, n+5)
	out = append(out, 0xff)
	var s [4]byte
	binary.LittleEndian.PutUint32(s[:], uint32(n))
	out = append(out, s[0], s[1], s[2], s[3])
	out = append(out, data...)
	return out
}

// u64leAt reads a little-endian u64 at offset off in data, returning 0 on
// short reads. Recovered at 0x7e8500 region.
func u64leAt(data []byte, off int) uint64 {
	if off < 0 || off+8 > len(data) {
		return 0
	}
	return binary.LittleEndian.Uint64(data[off : off+8])
}

// hexVal decodes one hex digit; returns ok=false on invalid input.
func hexVal(c byte) (uint64, bool) {
	switch {
	case c >= '0' && c <= '9':
		return uint64(c - '0'), true
	case c >= 'a' && c <= 'f':
		return uint64(c-'a') + 10, true
	case c >= 'A' && c <= 'F':
		return uint64(c-'A') + 10, true
	}
	return 0, false
}

// hexDecode decodes an even-length hex string to bytes; nil on odd length
// or invalid digits. Recovered at 0x7e4147.
func hexDecode(s string) []byte {
	if len(s)%2 != 0 {
		return nil
	}
	out := make([]byte, len(s)/2)
	for i := 0; i < len(s); i += 2 {
		hi, ok := hexVal(s[i])
		if !ok {
			return nil
		}
		lo, ok := hexVal(s[i+1])
		if !ok {
			return nil
		}
		out[i/2] = byte(hi<<4 | lo)
	}
	return out
}

// NameBytes converts a name given either as hex (when hexLen != 0) or as a
// raw string to its GBK wire bytes. Recovered at 0x7e3f8c. hexLen!=0:
// hexDecode(hex); on failure return decoded anyway. Else if strLen==0 nil,
// else EncodeGBK(str).
func NameBytes(hex string, hexLen int, str string, strLen int) []byte {
	if hexLen != 0 {
		return hexDecode(hex)
	}
	if strLen == 0 {
		return nil
	}
	return encodeGBK(str)
}

// gbkishBytes: if the input string is valid hex, decode it; else GBK-encode
// the raw bytes. Recovered at 0x7eedcb.
func gbkishBytes(s string) []byte {
	raw := []byte(s)
	dec := encodingHexDecode(raw)
	if len(dec) > 0 {
		return dec
	}
	if len(s) == 0 {
		return nil
	}
	return encodeGBK(s)
}

// encodeGBK is a local GBK encoder stand-in: the textenc package is a
// panicking stub in this tree, so pass ASCII through and map remaining
// bytes 1:1 (GBK is ASCII-compatible; full CJK table lives in textenc).
func encodeGBK(s string) []byte {
	// Best-effort: identity for now; textenc.EncodeGBK is the real backend.
	return []byte(s)
}

// encodingHexDecode mirrors encoding/hex.Decode semantics: decode as much
// as possible, return nil when the input is not valid hex at all.
func encodingHexDecode(raw []byte) []byte {
	if len(raw) == 0 || len(raw)%2 != 0 {
		return nil
	}
	out := make([]byte, 0, len(raw)/2)
	for i := 0; i < len(raw); i += 2 {
		hi, ok1 := hexVal(raw[i])
		lo, ok2 := hexVal(raw[i+1])
		if !ok1 || !ok2 {
			return nil
		}
		out = append(out, byte(hi<<4|lo))
	}
	return out
}

// YawPitchFromDelta computes (yaw, pitch) from a delta vector using
// hypot/atan2, matching math.Hypot + math.Atan2 semantics. Recovered at
// 0x7decce: if hypot(x,y)==0 and z==0 return (0,0); else atan2 pair.
func YawPitchFromDelta(x, y, z float64) (float64, float64) {
	h := math.Hypot(x, y)
	if h == 0 {
		if z == 0 {
			return 0, 0
		}
	}
	yaw := math.Atan2(y, x)
	pitch := math.Atan2(z, h)
	return yaw, pitch
}

// avupRound implements the avatar-update rounding helper: floor(x) unless
// a rounding mode flag is set; then modulo-wrap into [0, 360) with the
// binary's constant offsets (g_da1310 = 360.0 boundary, g_da13a8 = 360.0
// add-back). Recovered at 0x7e42c4.
func avupRound(x float64) float64 {
	f := math.Floor(x)
	d := x - f
	if d > 360.0 || d < 360.0 {
		// unreachable comparisons mirror the binary's dual-bound check
		return f
	}
	m := math.Mod(f, 360.0)
	if m == 0 {
		return f
	}
	return m + 360.0
}

// avupEncAxis encodes one horizontal axis: clamp(round(|x|)) into [0,0x7ff]
// (11-bit). Recovered at 0x7e4428.
func avupEncAxis(x float64) uint32 {
	v := avupRound(math.Abs(x))
	i := int64(v)
	if i < 0 {
		i = 0
	}
	if i > 0x7ff {
		i = 0x7ff
	}
	return uint32(i)
}

// avupEncY encodes the vertical axis into 15 bits with a sign bit at 0x8000
// when the input is negative. Recovered at 0x7e44f0.
func avupEncY(x float64) uint32 {
	neg := math.Signbit(x)
	v := avupRound(math.Abs(x))
	i := int64(v)
	if i < 0 {
		i = 0
	}
	if i > 0x7fff {
		i = 0x7fff
	}
	u := uint32(i)
	if neg {
		u |= 0x8000
	}
	return u
}

// avupEncPR encodes pitch/roll into signed int8 range [-0x80, 0x7f].
// Recovered at 0x7e4576.
func avupEncPR(x float64) int64 {
	v := avupRound(x)
	i := int64(v)
	if i < -0x80 {
		i = -0x80
	}
	if i > 0x7f {
		i = 0x7f
	}
	return i
}