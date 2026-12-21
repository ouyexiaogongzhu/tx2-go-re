package server

import (
	"encoding/binary"
	"io"
)

// snapReader mirrors the ORIG reader struct: {buf []byte; err error}
type snapReader struct {
	buf []byte
	err error
}

func (r *snapReader) readU32() uint32 {
	if r.err != nil {
		return 0
	}
	if len(r.buf) < 4 {
		r.err = io.EOF
		return 0
	}
	v := binary.BigEndian.Uint32(r.buf[:4])
	r.buf = r.buf[4:]
	return v
}

func (r *snapReader) readU16() uint16 {
	if r.err != nil {
		return 0
	}
	if len(r.buf) < 2 {
		r.err = io.EOF
		return 0
	}
	v := binary.BigEndian.Uint16(r.buf[:2])
	r.buf = r.buf[2:]
	return v
}

func (r *snapReader) readStr() string {
	if r.err != nil {
		return ""
	}
	n := int(r.readU16())
	if r.err != nil || len(r.buf) < n {
		r.err = io.EOF
		return ""
	}
	s := string(r.buf[:n])
	r.buf = r.buf[n:]
	return s
}

type teamPeer struct{ _ [128]byte } // ORIG element size = 0x80

type teamSnapshot struct {
	id      uint32
	name    string
	field32 uint32
	field16 uint16
	name2   string
	peers   []teamPeer
}

func readTeamSnapshot(r *snapReader) teamSnapshot {
	var s teamSnapshot
	s.id = r.readU32()
	s.name = r.readStr()
	s.field32 = r.readU32()
	s.field16 = r.readU16()
	s.name2 = r.readStr()
	n := int(r.readU16())
	s.peers = make([]teamPeer, 0, n)
	for i := 0; i < n; i++ {
		if r.err != nil {
			break
		}
		s.peers = append(s.peers, readTeamPeer(r))
	}
	return s
}

// TODO-orphan: 真定義喺 cluster--readTeamPeer.go（[]byte 版）同 tx2/internal/cluster
// impl.go:1006（*reader 版）；呢個 snapReader 版係第三種簽名，合併時要統一。
// err 設 EOF 令 snapshot peers 迴圈安全中止。
func readTeamPeer(r *snapReader) teamPeer {
	r.err = io.EOF
	return teamPeer{}
}
