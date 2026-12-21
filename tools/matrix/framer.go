package matrix

// UDP client frame builders for the gate/base flow. Layout mirrors
// src/internal/miniclient/wire.go and src/internal/protocol (read-only).

import (
	"crypto/md5"
	"encoding/binary"
	"encoding/hex"

	"tx2/internal/textenc"
)

const framerSaltHex = "10483e441b288b5cc2f6ec2ab083066b"

// Framer builds wire packets for matrix scenarios.
type Framer struct {
	Account    string
	Password   string
	RequestID  uint32
	Seq        uint32
	SessionKey uint32
	CharName   string
}

// GateLoginA1 returns the 163B gate login frame (mercury a1).
func (f *Framer) GateLoginA1() []byte {
	ab, err := textenc.EncodeGBK(f.Account)
	if err != nil {
		ab = []byte(f.Account)
	}
	if len(ab) > 0x22 {
		ab = ab[:0x22]
	}
	out := make([]byte, 0xa3)
	out[0] = 0xa1
	out[2] = 0x00
	out[3] = 0x93
	binary.LittleEndian.PutUint32(out[4:8], f.RequestID)
	out[0x0a] = 0x22
	copy(out[0x0b:], ab)
	if salt, err := hex.DecodeString(framerSaltHex); err == nil {
		copy(out[0x8b:], salt)
	}
	binary.LittleEndian.PutUint16(out[0x9b:0x9d], 1)
	seq := f.Seq
	if seq == 0 {
		seq = 1
	}
	binary.LittleEndian.PutUint32(out[0x9f:0xa3], seq)
	return out
}

// ChannelPacket builds [98 01][key][kind][payLen BE][payload][seq].
func ChannelPacket(kind byte, key uint32, payload []byte, seq uint32) []byte {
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

// BaseAccountLogin builds the 0xC0 account-login channel packet.
func (f *Framer) BaseAccountLogin(key uint32) []byte {
	dig := f.pwdDigestHex()
	payload := accountLoginPayload(f.Account, dig)
	seq := f.nextSeq()
	return ChannelPacket(0xC0, key, payload, seq)
}

// BaseSelectC3 builds a varlen 0xC3 selectCharacter packet.
func (f *Framer) BaseSelectC3(key uint32) []byte {
	name := f.CharName
	if name == "" {
		name = "甲乙"
	}
	nb, err := textenc.EncodeGBK(name)
	if err != nil {
		nb = []byte(name)
	}
	body := []byte{byte(len(nb))}
	body = append(body, nb...)
	seq := f.nextSeq()
	return ChannelPacket(0xC3, key, body, seq)
}

func (f *Framer) nextSeq() uint32 {
	f.Seq++
	return f.Seq
}

func (f *Framer) pwdDigestHex() string {
	ab, err := textenc.EncodeGBK(f.Password)
	if err != nil {
		ab = []byte(f.Password)
	}
	sum := md5.Sum(gbkEscape(ab))
	return hex.EncodeToString(sum[:])
}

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

func accountLoginPayload(account, pwdDigest string) []byte {
	out := make([]byte, 0)
	out = append(out, gbkField(account)...)
	out = append(out, gbkField(pwdDigest)...)
	out = append(out, gbkField("")...)
	return out
}