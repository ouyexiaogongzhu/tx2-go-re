// mercury implements the tw2 gate wire tail codec (seq/ack/fragment trailer).
//
// Tail layout, appended AFTER the body (little-endian), read right-to-left:
//
//	u8            flags              (last byte)
//	if flags&0x02: u32 fragFirst, u32 fragLast   (8 bytes before flags)
//	if flags&0x01: u32 seq, u8 ackCount, ackCount*u32 acks (before frag/flags)
//
// behavior-inferred: byte layout recovered from tw2gate mercury symbols;
// section order chosen so StripTail can decode without a length prefix.
package mercury

import (
	"encoding/binary"
	"errors"
)

const (
	flagSeq  = 0x01
	flagFrag = 0x02
)

// BuildPacket appends the tail to body and returns the full packet.
func BuildPacket(body []byte, seq uint32, flags uint8, acks []uint32) []byte {
	out := make([]byte, 0, len(body)+24)
	out = append(out, body...)
	if flags&flagSeq != 0 {
		var b [4]byte
		binary.LittleEndian.PutUint32(b[:], seq)
		out = append(out, b[:]...)
		out = append(out, byte(len(acks)))
		for _, a := range acks {
			binary.LittleEndian.PutUint32(b[:], a)
			out = append(out, b[:]...)
		}
	}
	if flags&flagFrag != 0 {
		var b [8]byte
		binary.LittleEndian.PutUint32(b[0:], seq) // fragFirst == seq of first fragment
		binary.LittleEndian.PutUint32(b[4:], seq) // fragLast == seq carried here
		out = append(out, b[:]...)
	}
	out = append(out, flags)
	return out
}

// StripTail splits a packet into body and its decoded Tail.
func StripTail(data []byte) (*Tail, []byte, error) {
	if len(data) < 1 {
		return nil, nil, errors.New("mercury: empty packet")
	}
	t := &Tail{}
	p := len(data)
	t.Flags = data[p-1]
	p--
	if t.Flags&flagFrag != 0 {
		if p < 8 {
			return nil, nil, errors.New("mercury: short frag tail")
		}
		t.FragLast = binary.LittleEndian.Uint32(data[p-4 : p])
		t.FragFirst = binary.LittleEndian.Uint32(data[p-8 : p-4])
		t.HasFrag = true
		p -= 8
	}
	if t.Flags&flagSeq != 0 {
		if p < 5 {
			return nil, nil, errors.New("mercury: short seq tail")
		}
		n := int(data[p-1])
		if p-5 < n*4 {
			return nil, nil, errors.New("mercury: short ack list")
		}
		t.AckCount = n
		t.Acks = make([]uint32, n)
		for i := 0; i < n; i++ {
			off := p - 5 - (n-1-i)*4
			t.Acks[i] = binary.LittleEndian.Uint32(data[off : off+4])
		}
		t.Seq = binary.LittleEndian.Uint32(data[p-5 : p-1])
		t.HasSeq = true
		p -= 5 + n*4
	}
	if p < 0 {
		return nil, nil, errors.New("mercury: tail overruns body")
	}
	t.BodyStart = 0
	t.BodyEnd = p
	return t, data[:p], nil
}
