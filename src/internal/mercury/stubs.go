// mercury implements the tw2 gate wire tail codec.
//
// decompile-verified: mercury--BuildPacket.c / mercury--StripTail.c (tw2gate.exe).
// Wire layout, flags byte FIRST:
//
//	u8     flags
//	per body record: u8 kind, u32 BE payload-len (u16 BE when ver==2), payload bytes
//	if flags&0x40: u32 LE fragFirst, u32 LE fragLast   (8 bytes)
//	if flags&0x80: u32 LE seq                          (4 bytes)
//	if flags&0x04: u32 LE ack * n, then trailing u8 ackCount (last byte)
package mercury

import (
	"encoding/binary"
	"errors"
)

const (
	flagFrag     = 0x02
	flagAcks     = 0x04
	flagFragTail = 0x40
	flagSeq      = 0x80
)

// Record is one body record: a kind byte plus its payload.
type Record struct {
	Kind    uint8
	Payload []byte
}

// BuildPacket encodes flags + body records + optional frag/seq/ack tails.
// flags&0x02 is reserved: the binary errors out and emits no packet.
func BuildPacket(flags uint8, recs []Record, ver int, seq uint32, fragFirst, fragLast uint32, acks []uint32) []byte {
	if flags&flagFrag != 0 {
		return nil
	}
	out := make([]byte, 0, 0x40)
	out = append(out, flags)
	for _, r := range recs {
		out = append(out, r.Kind)
		if ver != 2 {
			var b [4]byte
			binary.BigEndian.PutUint32(b[:], uint32(len(r.Payload)))
			out = append(out, b[:]...)
		} else {
			var b [2]byte
			binary.BigEndian.PutUint16(b[:], uint16(len(r.Payload)))
			out = append(out, b[:]...)
		}
		out = append(out, r.Payload...)
	}
	if flags&flagFragTail != 0 {
		var b [8]byte
		binary.LittleEndian.PutUint32(b[0:], fragFirst)
		binary.LittleEndian.PutUint32(b[4:], fragLast)
		out = append(out, b[:]...)
	}
	if flags&flagSeq != 0 {
		var b [4]byte
		binary.LittleEndian.PutUint32(b[:], seq)
		out = append(out, b[:]...)
	}
	if flags&flagAcks != 0 {
		for _, a := range acks {
			var b [4]byte
			binary.LittleEndian.PutUint32(b[:], a)
			out = append(out, b[:]...)
		}
		out = append(out, byte(len(acks)))
	}
	return out
}

// StripTail decodes a packet built by BuildPacket, returning the tail
// descriptor and the body slice (records region, flags byte excluded).
func StripTail(data []byte) (*Tail, []byte, error) {
	if len(data) < 2 {
		return nil, nil, errors.New("mercury: short packet")
	}
	flags := data[0]
	if flags&flagFrag != 0 {
		return nil, nil, errors.New("mercury: reserved flag bit set")
	}
	t := &Tail{Flags: flags}
	end := len(data)
	if flags&flagFragTail != 0 {
		if end < 8 {
			return nil, nil, errors.New("mercury: short frag tail")
		}
		t.FragFirst = binary.LittleEndian.Uint32(data[end-8 : end-4])
		t.FragLast = binary.LittleEndian.Uint32(data[end-4 : end])
		t.HasFrag = true
		end -= 8
	}
	if flags&flagAcks != 0 {
		if end < 1 {
			return nil, nil, errors.New("mercury: missing ack count")
		}
		n := int(data[end-1])
		if end < n*4+1 {
			return nil, nil, errors.New("mercury: short ack tail")
		}
		t.AckCount = n
		t.Acks = make([]uint32, n)
		base := end - 1 - n*4
		for i := 0; i < n; i++ {
			t.Acks[i] = binary.LittleEndian.Uint32(data[base+i*4 : base+i*4+4])
		}
		end -= 1 + n*4
	}
	if flags&flagSeq != 0 {
		if end < 4 {
			return nil, nil, errors.New("mercury: short seq tail")
		}
		t.Seq = binary.LittleEndian.Uint32(data[end-4 : end])
		t.HasSeq = true
		end -= 4
	}
	t.BodyStart = 1
	t.BodyEnd = end
	return t, data[1:end], nil
}
