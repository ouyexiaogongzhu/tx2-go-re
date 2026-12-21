package server

import (
	"encoding/binary"
	"errors"
)

const envelopTagTeamReq = 0x43 // ORIG 0x43 wire tag; 若 team req 改用其他 tag 先要改

var errEnvelopShort = errors.New("envelop: short payload")

type envelopPayload struct {
	buf []byte
	err error
}

// u32 consumes one big-endian uint32; sticky err mirrors ORIG (short/err -> sentinel, 0).
func (p *envelopPayload) u32() uint64 {
	if p.err != nil || len(p.buf) < 4 {
		p.err = errEnvelopShort
		return 0
	}
	v := binary.BigEndian.Uint32(p.buf)
	p.buf = p.buf[4:]
	return uint64(v)
}

// AsTeamReq returns the first u32 field; second u32 is consumed and discarded (ORIG).
func (e *Envelop) AsTeamReq() uint64 {
	if e.tag != envelopTagTeamReq {
		return 0
	}
	id := e.payload.u32()
	e.payload.u32()
	return id
}

// TODO-orphan: 對應 tx2/internal/cluster/types.go:21 Envelop{Type uint8; body *reader}；
// tag/payload 係本 draft 嘅 wire 拆包欄位（cluster 版結構唔同），合併時統一
type Envelop struct {
	tag     byte
	payload envelopPayload
}
