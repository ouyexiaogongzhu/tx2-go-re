package server

import (
	"encoding/binary"
	"net"

	"tx2/internal/cluster"
)

// wire opcodes (protocol constants — not tunable)
const (
	opQueryAckReq = 0x01
	opPing        = 0x03
	opQueryBatch  = 0x12
	opSessionGrnt = 0x14
	opFwdA        = 0x15
	opBcastAll3   = 0x20
	opBcastAll2   = 0x21
	opBcastAll    = 0x30
	opStats       = 0x32
	opFwdB        = 0x34
	opFwdC        = 0x40
	opFwdD        = 0x44
	opBcastE      = 0x45
	opBcastF      = 0x47
	opRoute       = 0x48
)

func (r *Registry) serve(conn net.Conn) {
	var seq uint32 // ORIG: zero-init local, bumped by touch()
	for {
		frame, err := cluster.ReadFrame(conn)
		if err != nil {
			return
		}
		env, err := Parse(frame)
		if err != nil {
			r.touch(seq)
			return
		}
		switch env.op {
		case opQueryAckReq: // 0x01
			kind := env.u8()
			n := env.u16()
			if len(env.body) < int(n) {
				panic("slice out of range") // ORIG: runtime_panicSliceB
			}
			name := string(env.body[:n])
			_ = kind
			_ = name
		case opPing: // 0x03
			r.touch(seq)
			cluster.WriteFrame(conn, []byte{4})
		case opQueryBatch: // 0x12
			kind := env.u8()
			seq := env.u32()
			count := env.u16()
			ids := make([]uint32, 0, count)
			for i := uint16(0); i < count; i++ {
				ids = append(ids, env.u32())
			}
			node, ok := r.Pick(kind, seq, ids)
			if !ok {
				continue
			}
			cluster.WriteFrame(conn, cluster.QueryAck_Encode(node))
		case opSessionGrnt: // 0x14
			if g, ok := env.AsSessionGrant(); ok {
				r.ForwardTo(g.Node, frame)
			}
		case opFwdA, opFwdB, opFwdC, opFwdD: // 0x15/0x34/0x40/0x44
			r.ForwardTo(env.u32(), frame)
		case opBcastAll3: // 0x20
			r.Broadcast(3, frame)
		case opBcastAll2, opBcastE, opBcastF: // 0x21/0x45/0x47
			r.Broadcast(2, frame)
		case opBcastAll: // 0x30
			r.BroadcastAll(frame)
		case opStats: // 0x32
			if st, ok := env.AsStats(); ok {
				r.setStats(seq, st)
			}
		case opRoute: // 0x48
			if dst := env.u32(); dst == 0 {
				r.Broadcast(2, frame)
			} else {
				r.ForwardTo(dst, frame)
			}
		}
	}
}

func (e *Envelope) u8() byte {
	if len(e.body) < 1 {
		return 0
	}
	b := e.body[0]
	e.body = e.body[1:]
	return b
}

func (e *Envelope) u16() uint16 {
	if len(e.body) < 2 {
		return 0
	}
	v := binary.BigEndian.Uint16(e.body)
	e.body = e.body[2:]
	return v
}

func (e *Envelope) u32() uint32 {
	if len(e.body) < 4 {
		return 0
	}
	v := binary.BigEndian.Uint32(e.body)
	e.body = e.body[4:]
	return v
}

// ---- stub 區（TODO-orphan：合併期對返 tx2/internal/cluster 真符號後刪除）----

// TODO-orphan: 對應 tx2/internal/cluster/types.go:83 Registry；本 draft 只定義 serve 行為
type Registry struct{}

// stub: 簽名對應 cluster/impl.go:1533 touch(id uint32)
func (r *Registry) touch(seq uint32) {}

// stub: impl.go:1620 Pick(kind Kind, space uint32) 簽名唔同（draft 多 seq/ids）；合併時統一
func (r *Registry) Pick(kind byte, seq uint32, ids []uint32) (cluster.QueryAck, bool) {
	return cluster.QueryAck{}, false
}

// stub: impl.go:1609 ForwardTo(id uint32, payload []byte) error 同形（error 喺 draft 被忽略）
func (r *Registry) ForwardTo(id uint32, payload []byte) {}

// stub: impl.go:1578 Broadcast(payload)（draft 多 fanout n 參數）
func (r *Registry) Broadcast(n int, payload []byte) {}

// stub: impl.go broadcastAll（未導出）
func (r *Registry) BroadcastAll(payload []byte) {}

// stub: impl.go:1525 setStats(id uint32, st Stats)
func (r *Registry) setStats(seq uint32, st Stats) {}

// TODO-orphan: ORIG wire envelope；types.go:21 Envelop{Type, body *reader} 欄位唔同
// （本 draft 用 op/body 拆包），合併時統一
type Envelope struct {
	op   byte
	body []byte
}

// stub: 對應 cluster/impl.go:507 AsSessionGrant；本 draft 只取 g.Node
func (e *Envelope) AsSessionGrant() (SessionGrant, bool) { return SessionGrant{}, false }

// stub: impl.go:586 AsStats
func (e *Envelope) AsStats() (Stats, bool) { return Stats{}, false }

// TODO-orphan: ORIG Stats；impl.go:586 有同名回傳型別，欄位未還原
type Stats struct{}

// TODO-orphan: impl.go:206 SessionGrant 無 Node 欄位；本 draft 只用 Node 轉傳
type SessionGrant struct {
	Node uint32
}

// stub: impl.go:396 Parse(payload) (*Envelop, error)；呢度回傳本檔 Envelope
func Parse(payload []byte) (*Envelope, error) { return &Envelope{}, nil }
