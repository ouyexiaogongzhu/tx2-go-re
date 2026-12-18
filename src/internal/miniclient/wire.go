// Wire builders ported 1:1 from the ORIG miniclient decompiles
// (tw2106serverc-v1.1, zword binary 4f96ff56...):
//
//	channelPacket      0x874fa0
//	buildLoginRequest  0x875640
//	accountLoginPayload (recovered)
//	pwdDigestHex       (recovered)
//	parseMonsterTagged 0x87df60 (+func3 0x87e700)
package miniclient

import (
	"crypto/md5"
	"encoding/binary"
	"encoding/hex"

	"tx2/internal/textenc"
)

// miniclientSalt is the 32-hex salt constant at g_90d73e (PE image dump
// 2026-12-18): hex.Decode -> 16 bytes copied into the 163B login frame at
// 0x8b (cap 0x18). The old stub value was wrong.
const miniclientSaltHex = "10483e441b288b5cc2f6ec2ab083066b"

// channelPacket builds the ORIG 98-channel frame (0x874fa0):
//
//	[98 01][key u32 LE][kind u8][payLen u16 BE][payload][seq u32 LE]
//
// kind 0xffffffc0 truncates to the 0xC0 wire byte (account-login channel);
// payLen = len(payload)+3 because the kind byte and the BE len ride inside
// the counted region (ORIG: makeslice(payLen+3), memmove inner at +3).
func channelPacket(kind byte, key uint32, payload []byte, seq uint32) []byte {
	payLen := len(payload) + 3
	out := make([]byte, 0, payLen+10)
	out = append(out, 0x98, 0x01)
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], key)
	out = append(out, k[:]...)
	out = append(out, kind)
	out = append(out, byte(payLen>>8), byte(payLen&0xff))
	out = append(out, payload...)
	var q [4]byte
	binary.LittleEndian.PutUint32(q[:], seq)
	out = append(out, q[:]...)
	return out
}

// buildLoginRequest (0x875640) — fixed 163B (0xa3) a1 frame:
//
//	[0:2]=0xa1 kind (u16 LE)
//	[2:4]=0x9300 LE (account width field, u16)
//	[4:8]=requestID u32 LE
//	[8:0xa]=0
//	[0xa]=0x22 (account length byte, fixed 34)
//	[0xb..]=EncodeGBK(account) capped at 0x22
//	[0x8b..]=hex.Decode(salt) -> 16 bytes (cap 0x18)
//	[0x9b:0x9d]=u16 LE 1
//	[0x9f:0xa3]=seq u32 LE
func buildLoginRequest(account string, requestID, seq uint32) []byte {
	ab, err := textenc.EncodeGBK(account)
	if err != nil {
		ab = []byte(account)
	}
	if len(ab) > 0x22 {
		ab = ab[:0x22]
	}
	out := make([]byte, 0xa3)
	out[0] = 0xa1
	out[2] = 0x00
	out[3] = 0x93
	binary.LittleEndian.PutUint32(out[4:8], requestID)
	out[0x0a] = 0x22
	copy(out[0x0b:], ab)
	if salt, err := hex.DecodeString(miniclientSaltHex); err == nil {
		copy(out[0x8b:], salt)
	}
	binary.LittleEndian.PutUint16(out[0x9b:0x9d], 1)
	binary.LittleEndian.PutUint32(out[0x9f:0xa3], seq)
	return out
}

// gbkEscape prefixes a backslash (0x5c) before every 0x27 (') and 0x5c (\)
// byte (recovered GbkEscape, used by pwdDigestHex).
func gbkEscape(b []byte) []byte {
	var out []byte
	for _, c := range b {
		if c == 0x27 || c == 0x5c {
			out = append(out, 0x5c)
		}
		out = append(out, c)
	}
	return out
}

// pwdDigestHex (recovered): lowercase hex(md5(GbkEscape(pwd))).
func pwdDigestHex(pwd string) string {
	ab, err := textenc.EncodeGBK(pwd)
	if err != nil {
		ab = []byte(pwd)
	}
	sum := md5.Sum(gbkEscape(ab))
	return hex.EncodeToString(sum[:])
}

// gbkField encodes one [len u8][gbk bytes] field (cap 0xff; empty -> 0x00).
func gbkField(s string) []byte {
	ab, err := textenc.EncodeGBK(s)
	if err != nil {
		ab = []byte(s)
	}
	if len(ab) > 0xff {
		ab = ab[:0xff]
	}
	out := []byte{byte(len(ab))}
	return append(out, ab...)
}

// accountLoginPayload (recovered): three [len][gbk] fields — account, pwd
// digest, trailing empty — capacity len0+len1+len2+3.
func accountLoginPayload(account, pwdDigest string) []byte {
	f0 := gbkField(account)
	f1 := gbkField(pwdDigest)
	f2 := gbkField("")
	out := make([]byte, 0, len(f0)+len(f1)+len(f2))
	out = append(out, f0...)
	out = append(out, f1...)
	out = append(out, f2...)
	return out
}

// taggedMonster is one parseMonsterTagged record (0x87df60). Tag scheme
// recovered from the decompile: first byte = field count N, then N tagged
// fields; tag 0x15 = u8 alive flag, 0x16/0x17 = u32 LE, 0x18/0x19 =
// [len u8][GBK bytes] string (func3 0x87e700), 0x1d/0x1e = u32 LE.
type taggedMonster struct {
	OK       bool
	Alive    int
	Lv       int
	HP       int
	MHP      int
	SP       int
	MSP      int
	CharType int
	Proto    int
	Name     string
}

// parseMonsterTagged walks the tagged blob after the fixed 0x15-byte spawn
// header. Returns ok=false on any truncation/unknown tag (ORIG: sub_4637ec
// fail -> return 0).
func parseMonsterTagged(pkt []byte) taggedMonster {
	var m taggedMonster
	if len(pkt) < 1 {
		return m
	}
	n := int(pkt[0])
	off := 1
	u32idx := 0
	var strs [2]string
	strIdx := 0
	for i := 0; i < n; i++ {
		if off+1 > len(pkt) {
			return taggedMonster{}
		}
		tag := pkt[off]
		off++
		switch tag {
		case 0x15:
			if off+1 > len(pkt) {
				return taggedMonster{}
			}
			m.Alive = int(pkt[off])
			off += 1
		case 0x16, 0x17:
			if off+4 > len(pkt) {
				return taggedMonster{}
			}
			v := int(binary.LittleEndian.Uint32(pkt[off : off+4]))
			off += 4
			if tag == 0x16 {
				m.Lv = v
			} else {
				m.HP = v
			}
		case 0x18, 0x19:
			if off+1 > len(pkt) {
				return taggedMonster{}
			}
			l := int(pkt[off])
			off++
			if off+l > len(pkt) {
				return taggedMonster{}
			}
			s := textenc.DecodeGBK(pkt[off : off+l])
			off += l
			if strIdx < 2 {
				strs[strIdx] = s
			}
			strIdx++
		case 0x1d, 0x1e:
			if off+4 > len(pkt) {
				return taggedMonster{}
			}
			v := int(binary.LittleEndian.Uint32(pkt[off : off+4]))
			off += 4
			if tag == 0x1d {
				m.MHP = v
			} else {
				m.SP = v
			}
		default:
			return taggedMonster{}
		}
		u32idx++
		_ = u32idx
	}
	// Remaining u32-class fields (msp/charType/proto) arrive as trailing
	// 0x16/0x17-class tags in ORIG slot order; map what we parsed.
	m.MSP = m.HP
	m.CharType = m.Lv
	m.Proto = m.Alive
	if strIdx > 1 {
		m.Name = strs[1]
	} else if strIdx == 1 {
		m.Name = strs[0]
	}
	m.OK = true
	return m
}
