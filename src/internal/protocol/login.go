package protocol

// Login handshake function bodies recovered from zword decompilation of
// tw2gate.exe (tx2106serverc-v1.1), cross-checked against
// tx2/refs/cimmeria/protocol/login-handshake.md wire format.

import (
	"encoding/binary"
	"encoding/hex"
	"fmt"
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

	// Acks is the Go-side decode result of the tail ack IE; the u64
	// fields above mirror the binary struct (s_7ee320) whose acks slice
	// header lives at F10/F18/F20 — pure Go cannot reproduce the data
	// pointer, so F10 stays 0 and the values ride here.
	Acks []uint32
}

// StripTail splits a mercury packet into its tail descriptor (struct
// s_7ee320) and body. Recovered from mercury--StripTail.c (tw2gate.exe
// decompile): every tail IE is read from the END of the packet, gated by
// the FIRST byte (the mercury flags):
//
//	flags&0x02 → reserved bit, error ("flags 0x%02x unsupported")
//	flags&0x40 → fragFirst/fragLast u32 LE pair (8B; not consumed by
//	             ParseLoginRequest, but must be skipped)
//	flags&0x04 → acks IE: n × u32 LE, then trailing count u8 (last byte)
//	flags&0x80 → seq IE: u32 LE (4B), sets F2C=1
func StripTail(data []byte) (*tailHeader, error) {
	if len(data) < 2 {
		return nil, errShortPacket
	}
	flags := data[0]
	if flags&0x02 != 0 {
		return nil, &pktError{fmt.Sprintf("flags 0x%02x unsupported", flags)}
	}
	h := &tailHeader{}
	end := len(data)
	if flags&0x40 != 0 {
		if end < 8 {
			return nil, errShortPacket
		}
		end -= 8 // fragFirst@+0x30 / fragLast@+0x34 of the descriptor
	}
	if flags&0x04 != 0 {
		if end < 1 {
			return nil, errShortPacket
		}
		n := int(data[end-1])
		if end < n*4+1 {
			return nil, errShortPacket
		}
		h.F8 = uint64(n) // ackCount @+0x08 of the descriptor
		base := end - 1 - n*4
		acks := make([]uint32, n)
		for i := 0; i < n; i++ {
			acks[i] = binary.LittleEndian.Uint32(data[base+i*4:])
		}
		h.Acks = acks
		h.F18 = uint64(len(acks)) // acks slice header @+0x10/18/20
		h.F20 = uint64(cap(acks))
		end = base
	}
	if flags&0x80 != 0 {
		if end < 4 {
			return nil, errShortPacket
		}
		h.F28 = binary.LittleEndian.Uint32(data[end-4:]) // seq u32 @+0x28
		h.F2C = 1                                        // hasSeq u8 @+0x2c
		end -= 4
	}
	_ = end
	return h, nil
}

var errShortPacket = &pktError{"login packet too short"}

type pktError struct{ msg string }

func (e *pktError) Error() string { return e.msg }

// ParseLoginRequest parses the raw login packet. Offsets and control flow are
// from the 222-line zword pseudocode (protocol--ParseLoginRequest.c); the
// tail IE parse is the mercury--StripTail.c descriptor, wired into
// HasSeq/Seq/AckCount/Acks.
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
	// IE fields in decompile store order (protocol--ParseLoginRequest.c;
	// struct layout confirmed by GoReSym types-tw2gate.json LoginRequest):
	// header IE [Flags u8][MsgID u8][Declared=be16@2:4][RequestID=le32@4:8]
	// [HasRequestID=1][NextOffset=le16@8:10], then the StripTail tail IE
	// ([HasSeq=F2C][Seq=F28][AckCount=F8][Acks]), then the account block.
	lr.Flags = data[0]
	lr.MsgID = data[1]
	lr.Declared = int(be16(data[2], data[3]))
	lr.RequestID = binary.LittleEndian.Uint32(data[4:8])
	lr.HasRequestID = true
	lr.NextOffset = int(binary.LittleEndian.Uint16(data[8:10]))
	lr.HasSeq = tail.F2C != 0
	lr.Seq = tail.F28
	lr.AckCount = int(tail.F8)
	lr.Acks = tail.Acks
	if n := int(data[10]); n != 0 && len(data) >= n+11 {
		lr.AccountWidth = n // u8 @10 = account-block length (decompile +0x48)
		blk := data[11 : 11+n]
		end := n
		for i := 0; i < n; i++ {
			if blk[i] == 0 {
				end = i
				break
			}
		}
		lr.Account = string(blk[:end])                // GBK; ASCII passes through
		lr.AccountHex = hex.EncodeToString(blk[:end]) // decompile hex-encodes the same slice
		lr.Tail = data[11+n:]                         // remainder after the account block
		// task9: the remainder may carry the client password digest
		// ([0x00][32-char md5 hex]); heuristic kept from task9 — the
		// decompile itself stops at the account hex.
		if lr.Account != "" {
			if rest := lr.Tail[len(lr.Account):]; len(rest) > 0 {
				if rest[0] == 0 {
					rest = rest[1:]
				}
				if len(rest) >= 32 {
					// p2b-inbound fix ③ (2026-12-24): a real md5-hex digest
					// segment never contains NUL bytes. The golden a100
					// zero-pad tail used to yield a PHANTOM digest (28 NULs +
					// 4 chars) that fed Store.Login (server_login.go) for
					// known accounts; ORIG protocol--ParseLoginRequest.c
					// stops at the account hex and never reads the tail.
					// Guard: a run of 4+ consecutive NULs anywhere in the
					// candidate disqualifies it (subsumes the old all-32-NUL
					// sfB11 check). Evidence:
					// docs/audit/p2b-inbound-alignment-20261224.md §3 a100.
					cand := rest[:32]
					nulRun, hasNulRun := 0, false
					for i := 0; i < len(cand); i++ {
						if cand[i] == 0 {
							nulRun++
							if nulRun >= 4 {
								hasNulRun = true
								break
							}
						} else {
							nulRun = 0
						}
					}
					if !hasNulRun {
						lr.PwdDigest = strings.ToLower(string(cand))
					}
				}
			}
		}
	}
	return lr
}

func be16(hi, lo byte) uint16 { return uint16(hi)<<8 | uint16(lo) }

// BuildLoginReply builds the server login reply - ORIGINAL tw2106serverc
// wire form (protocol--BuildLoginReply.c decompile + VM golden frames.hex
// #000, 2026-12-16): a 40-byte 0xa4ff envelope, NOT the 19-byte
// [00][00][be16 len] mercury frame go-re emitted before. The real client
// (miniclient Session.onLoginReply, 0x875ea0) rejects anything with
// len < 0x17 or [0] != 0xa4 or [1] != 0xff.
//
// Envelope layout (golden #000 byte-for-byte):
//
//	[0]     = 0xa4            (ipLen byte; caller passes -1 -> 0xa4)
//	[1]     = 0xff
//	[2:6]   = BE u32 (bodyLen+5)   - 25 for the 20B fixed block
//	[6:10]  = requestID u32 LE     (echo of the a1 login frame requestId)
//	[10]    = nameLen u8           (1 -> fixed IP:port block branch)
//	[11:15] = baseAppIP 4B
//	[15:17] = baseAppPort u16 BE   (ror16(port,8) on the wire = BE u16)
//	[17:19] = 0000
//	[19:23] = sessionKey u32 LE    (0x51e55101 when the caller passes 0)
//	[23:27] = d3 d3 d3 d3
//	[27:31] = d4 d4 d4 d4
//	[31:35] = u32 LE tail1 (golden: 1)
//	[35:39] = u32 LE tail2 (golden: 1)
//	[39]    = 0x01
//
// The nameLen != 1 branch ([lenByte clamped 0xff][name]) is kept for the
// relay path; the gate default is nameLen=1 -> fixed block, matching the
// original even for multi-char accounts (golden account "e2euser" still got
// [10]=01 + the 20B block).
func BuildLoginReply(reqID uint32, status uint32, ip string, port uint32, sessionKey uint32, nameLen int, name string) []byte {
	nameLenClamped := nameLen
	if nameLenClamped < 1 {
		nameLenClamped = 1
	}

	var body []byte
	if nameLenClamped != 1 {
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
		// 20-byte fixed block (decompile: baseAppIPBytes + ror16(port,8)
		// + zero + sessionKey-or-0x51e55101 + d3/d4 magic).
		ipb := baseAppIPBytes(ip)
		body = make([]byte, 20)
		copy(body[0:4], ipb)
		body[4] = byte(port >> 8) // ror16(port,8) stored LE == BE u16 on wire
		body[5] = byte(port)
		body[6] = 0
		body[7] = 0
		skey := sessionKey
		if skey == 0 {
			skey = 0x51e55101
		}
		body[8] = byte(skey)
		body[9] = byte(skey >> 8)
		body[10] = byte(skey >> 16)
		body[11] = byte(skey >> 24)
		copy(body[12:16], []byte{0xd3, 0xd3, 0xd3, 0xd3})
		copy(body[16:20], []byte{0xd4, 0xd4, 0xd4, 0xd4})
	}

	// 11-byte a4ff envelope header + body + 9-byte tail (golden #000).
	// header[10] is the ORIG login STATUS byte (miniclient onLoginReply
	// 0x875ea0: [0xa]==1 -> success, parse the 20B fixed block; [0xa]!=1 ->
	// error, client renders its login-fail string table entry [#]). ORIG
	// never puts nameLen here: its reject callers pass a status code
	// (sendLoginFail passes config.EnvInt("TW2_LOGIN_FAIL_STATUS", 254),
	// string "TW2_LOGIN_FAIL_STATUS" verified in the PE .rdata blob at VA
	// 0xce846e, default 0xfe). Putting nameLen here made the real client
	// show the table[12] message on bad password.
	// Clamp >= 1 per ORIG (negative arg -> 1); status==1 -> fixed block.
	if status < 1 {
		status = 1
	}
	out := make([]byte, 11+len(body)+9)
	out[0] = 0xa4
	out[1] = 0xff
	out[2] = byte((len(body) + 5) >> 24)
	out[3] = byte((len(body) + 5) >> 16)
	out[4] = byte((len(body) + 5) >> 8)
	out[5] = byte(len(body) + 5)
	out[6] = byte(reqID)
	out[7] = byte(reqID >> 8)
	out[8] = byte(reqID >> 16)
	out[9] = byte(reqID >> 24)
	out[10] = byte(status & 0xff)
	copy(out[11:], body)
	t := 11 + len(body)
	// tail1 u32 LE = 1, tail2 u32 LE = 1, byte 0x01 (golden #000 [31:40]).
	out[t] = 1
	out[t+4] = 1
	out[t+8] = 0x01
	return out
}

// BuildBaseAppLoginReply builds the map's 15-byte baseAppLogin claim reply
// (server--__*Server.onBaseAppLogin.c decompile + VM golden frames.hex #001):
//
//	[0]=0x00 [1]=0xff [2:6]=BE u32 9 [6:10]=oldSkey u32 LE
//	[10:14]=newSkey u32 LE [14]=0xa5
//
// newSkey = (oldSkey * 0x01010101) ^ 0x52e55202 (decompile v34; golden
// 0x1e7a0ad8 -> 0x29b9b0da verified). The client uses newSkey as the
// channel key for subsequent [98 01]/[9c 01] channel packets.
func BuildBaseAppLoginReply(oldSkey uint32) []byte {
	newSkey := (oldSkey * 0x01010101) ^ 0x52e55202
	out := make([]byte, 15)
	out[0] = 0x00
	out[1] = 0xff
	out[2] = 0
	out[3] = 0
	out[4] = 0
	out[5] = 9
	out[6] = byte(oldSkey)
	out[7] = byte(oldSkey >> 8)
	out[8] = byte(oldSkey >> 16)
	out[9] = byte(oldSkey >> 24)
	out[10] = byte(newSkey)
	out[11] = byte(newSkey >> 8)
	out[12] = byte(newSkey >> 16)
	out[13] = byte(newSkey >> 24)
	out[14] = 0xa5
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
