package server

import (
	"encoding/binary"
	"errors"
)

const msgSessionGrant byte = 0x14 // ORIG 硬編碼 tag；若協定版本化再抽去 config

type envelopReader struct {
	b   []byte
	err error
}

var errEnvelopShort = errEnvelopTruncated // ORIG 失敗分支只寫同一個 sentinel error

func (r *envelopReader) take(n int) []byte {
	if r.err != nil || len(r.b) < n {
		r.err = errEnvelopShort
		return nil
	}
	s := r.b[:n]
	r.b = r.b[n:]
	return s
}

func (r *envelopReader) u32() uint32 {
	b := r.take(4)
	if r.err != nil {
		return 0
	}
	return binary.BigEndian.Uint32(b)
}

func (r *envelopReader) u64() uint64 {
	b := r.take(8)
	if r.err != nil {
		return 0
	}
	return binary.BigEndian.Uint64(b)
}

func (r *envelopReader) byte() byte {
	b := r.take(1)
	if r.err != nil {
		return 0
	}
	return b[0]
}

func (r *envelopReader) str() string {
	n := int(r.u16())
	if r.err != nil {
		return ""
	}
	b := r.take(n)
	if r.err != nil {
		return ""
	}
	return string(b)
}

func (r *envelopReader) u16() uint16 {
	b := r.take(2)
	if r.err != nil {
		return 0
	}
	return binary.BigEndian.Uint16(b)
}

func (e *Envelop) AsSessionGrant() (SessionGrant, bool) {
	p := e.payload()
	if len(p) == 0 || p[0] != msgSessionGrant {
		return SessionGrant{}, false
	}
	r := &envelopReader{b: p[1:]}

	var g SessionGrant
	g.A = r.u32()
	g.B = r.str()
	g.C = r.str()
	g.D = r.u32()
	g.E = r.str()
	g.F = r.u32()
	g.G = r.u32()
	g.H = r.u32()
	g.I = r.byte()
	g.J = r.u32()
	g.K = r.u64()
	g.L = r.u64()
	g.M = r.u64()
	g.N = r.u32()
	g.O = r.u32()
	g.P = r.u32()
	g.Q = r.u64()
	g.R = r.str()
	g.S = r.u32()
	g.T = r.str()
	// ... pseudocode 喺呢度截斷，後面字段照此順序補
	return g, r.err == nil
}

// ---- stub 區（TODO-orphan：合併期對返 tx2/internal/cluster 真符號後刪除）----

// TODO-orphan: ORIG sentinel error；cluster/impl.go 無同名符號（Err() 見 impl.go:405）
var errEnvelopTruncated = errors.New("envelop: truncated payload")

// TODO-orphan: 對應 tx2/internal/cluster/types.go:21 Envelop{Type uint8; body *reader}；
// 本 draft 需要 payload() 存取，合併入 cluster 時刪除本 stub
type Envelop struct {
	data []byte
}

// stub: ORIG payload 解參考；cluster 版 Envelop 冇此方法
func (e *Envelop) payload() []byte { return e.data }

// TODO-orphan: 對應 cluster/impl.go:206 SessionGrant（Tag/Account/... 已對名）；
// 本 draft 欄位 A–T 係 ORIG 暫存器映射未對名，合併時以 cluster.SessionGrant 為準
type SessionGrant struct {
	A uint32
	B string
	C string
	D uint32
	E string
	F uint32
	G uint32
	H uint32
	I byte
	J uint32
	K uint64
	L uint64
	M uint64
	N uint32
	O uint32
	P uint32
	Q uint64
	R string
	S uint32
	T string
}
