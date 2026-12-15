package protocol

// Login handshake function bodies recovered from zword decompilation of
// tw2gate.exe (tx2106serverc-v1.1), cross-checked against
// tx2/refs/cimmeria/protocol/login-handshake.md wire format.

import (
	"encoding/hex"
	"strings"

	_ "unsafe" // offsets recovered from runtime layout; no cgo
)

// tailHeader is mercury.StripTail's returned tail descriptor (struct s_7e0ac0_1).
type tailHeader struct {
	F8  uint64
	F10 uint64
	F18 uint64
	F20 uint64
	F28 uint32
	F2C uint8
}

// StripTail splits a mercury packet body into payload and tail descriptor.
// Recovered as tx2/internal/mercury.StripTail call in ParseLoginRequest.
func StripTail(data []byte) (*tailHeader, error) {
	// TODO(body): recover mercury.StripTail decompile; layout above is proven,
	// split point inferred: tail begins at data[10] length prefix.
	if len(data) < 11 {
		return nil, errShortPacket
	}
	n := int(data[10])
	h := &tailHeader{}
	if n > 0 && len(data) >= n+11 {
		h.F2C = data[11]
		// remaining fields parsed from tail IE — TODO exact offsets
	}
	return h, nil
}

var errShortPacket = &pktError{"login packet too short"}

type pktError struct{ msg string }

func (e *pktError) Error() string { return e.msg }

// ParseLoginRequest parses the raw login packet. Offsets and control flow are
// from the 222-line zword pseudocode; tail IE parse beyond F40 is TODO.
func ParseLoginRequest(data []byte) *LoginRequest {
	lr := &LoginRequest{}
	tail, err := StripTail(data)
	if err != nil {
		lr.Error = err.Error()
		lr.ErrCode = 5
		return lr
	}
	if len(data) < 11 {
		lr.ErrCode = 5
		lr.Error = "login packet too short"
		return lr
	}
	// offsets from newobject layout: +0x00 MsgID(Kind), +0x01 Flags,
	// +0x08 be16 WordLen(=AccountWidth), +0x10 le32 (Declared),
	// +0x14 HasSeq=true, +0x18 le16 Seq
	lr.MsgID = data[0]
	lr.Flags = data[1]
	lr.AccountWidth = int(be16(data[2], data[3]))
	lr.Declared = int(uint32(data[4]) | uint32(data[5])<<8 | uint32(data[6])<<16 | uint32(data[7])<<24)
	lr.HasSeq = true
	lr.Seq = uint32(data[8]) | uint32(data[9])<<8
	if n := int(data[10]); n != 0 && len(data) >= n+11 {
		lr.Tail = data[11 : 11+n]
	}
	// task9: the tail carries the account (and optionally the client password
	// digest): [account bytes][0x00][32-char md5 hex]. AccountWidth (be16 at
	// [2:4]) bounds the account when set. Without this the server never learns
	// the account and onLoginPacketLocked rejects with "missing account".
	{
		acc := lr.Tail
		if lr.AccountWidth > 0 && lr.AccountWidth <= len(acc) {
			acc = acc[:lr.AccountWidth]
		}
		if i := strings.IndexByte(string(acc), 0); i >= 0 {
			acc = acc[:i]
		}
		lr.Account = strings.TrimRight(string(acc), "\x00")
		lr.AccountHex = hex.EncodeToString([]byte(lr.Account))
		if lr.Account != "" {
			if rest := lr.Tail[len(lr.Account):]; len(rest) > 0 {
				if rest[0] == 0 {
					rest = rest[1:]
				}
				if len(rest) >= 32 {
					lr.PwdDigest = strings.ToLower(string(rest[:32]))
				}
			}
		}
	}
	lr.RequestID = uint32(lr.Declared)
	lr.HasRequestID = lr.Declared != 0
	// tail descriptor fields (StripTail): F2C->TailFlag etc. — recovered struct
	// keeps them in tailHeader; wire them into IE fields when IE parse lands.
	_ = tail
	return lr
}

func be16(hi, lo byte) uint16 { return uint16(hi)<<8 | uint16(lo) }

// BuildLoginReply builds the server login reply. Two branches recovered from
// the 159-line pseudocode:
//   - nameLen != 1: [lenByte clamped 0xff][string bytes] body
//   - nameLen == 1: fixed 20-byte IP:port block — [4B baseAppIP][2B port ror16]
//     [2B zero][4B fallback 0x51e55101][4B 0xd3d3d3d3][4B 0xd4d4d4d4]
// then an 11-byte mercury header wraps the body.
func BuildLoginReply(status uint32, ip string, port uint32, nameLen int, name string) []byte {
	nameLenClamped := nameLen
	if nameLenClamped < 1 {
		nameLenClamped = 1
	}
	ipLen := len(ip)
	if ipLen < 0 {
		ipLen = 0xa4
	}

	var body []byte
	if nameLen != 1 {
		s := []byte(name)
		body = make([]byte, len(s)+1)
		l := len(s)
		if l >= 0xff {
			body[0] = 0xff
		} else {
			body[0] = byte(l)
		}
		copy(body[1:], s)
	} else {
		// 20-byte fixed block
		ipb := baseAppIPBytes(ip)
		body = make([]byte, 20)
		copy(body[0:4], ipb)
		body[4] = byte(port >> 8) // ror16 of global base port — TODO exact global
		body[5] = byte(port)
		body[6] = 0
		body[7] = 0
		fallback := port
		if fallback == 0 {
			fallback = 0x51e55101
		}
		body[8] = byte(fallback)
		body[9] = byte(fallback >> 8)
		body[10] = byte(fallback >> 16)
		body[11] = byte(fallback >> 24)
		copy(body[12:16], []byte{0xd3, 0xd3, 0xd3, 0xd3})
		copy(body[16:20], []byte{0xd4, 0xd4, 0xd4, 0xd4})
	}

	// 11-byte mercury header: [kind][flags][be16 bodyLen][...]
	out := make([]byte, 11+len(body))
	out[0] = byte(status)
	out[1] = 0 // flags
	out[2] = byte(len(body) >> 8)
	out[3] = byte(len(body))
	copy(out[11:], body)
	return out
}

// baseAppIPBytes recovers the 4-byte IP for the reply block.
func baseAppIPBytes(ip string) []byte {
	b := []byte{127, 0, 0, 1}
	parts := 0
	start := 0
	for i := 0; i <= len(ip) && parts < 4; i++ {
		if i == len(ip) || ip[i] == '.' {
			v := 0
			for _, c := range []byte(ip[start:i]) {
				v = v*10 + int(c-'0')
			}
			b[parts] = byte(v)
			parts++
			start = i + 1
		}
	}
	return b
}

// BuildLoginStatus builds the login-status packet. Wire layout proven from the
// 78-line pseudocode: [u32 LE status][u8 flag][u8 totalLen=strlen+6][string],
// wrapped by BuildClientInterface(0xffffff80, ...).
func BuildLoginStatus(status uint32, flag byte, ip string, arg5, arg6 uint64) []byte {
	s := []byte(ip)
	total := len(s) + 6
	out := make([]byte, total)
	out[0] = byte(status)
	out[1] = byte(status >> 8)
	out[2] = byte(status >> 16)
	out[3] = byte(status >> 24)
	out[4] = flag
	out[5] = byte(total)
	copy(out[6:], s)
	return BuildClientInterface(0xffffff80, out, len(out), len(s), arg5, arg6)
}
