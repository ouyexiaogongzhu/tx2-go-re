package server

import (
	"encoding/binary"
	"testing"
)

// readTeamPeer 由 wire buffer 順序拆一個 team peer 記錄。
// 欄位順序/型別由反編譯偏移還原；短讀一律留零值（ORIG 唔報錯）。
func readTeamPeer(b []byte) (teamPeer, []byte) {
	var p teamPeer
	var ok bool
	if p.name, b, ok = takeString(b); !ok {
		return p, b
	}
	if p.uid, b, ok = takeU64(b); !ok {
		return p, b
	}
	if p.zone, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.flags, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.hp, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.maxHp, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.x, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.y, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.z, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.team, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.role, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.state, b, ok = takeU32(b); !ok {
		return p, b
	}
	if p.mask, b, ok = takeU64(b); !ok {
		return p, b
	}
	if p.seq, b, ok = takeU64(b); !ok {
		return p, b
	}
	if p.stamp, b, ok = takeU64(b); !ok {
		return p, b
	}
	return p, b
}

func takeU16(b []byte) (uint16, []byte, bool) {
	if len(b) < 2 {
		return 0, b, false
	}
	return binary.BigEndian.Uint16(b), b[2:], true
}

func takeU32(b []byte) (uint32, []byte, bool) {
	if len(b) < 4 {
		return 0, b, false
	}
	return binary.BigEndian.Uint32(b), b[4:], true
}

func takeU64(b []byte) (uint64, []byte, bool) {
	if len(b) < 8 {
		return 0, b, false
	}
	return binary.BigEndian.Uint64(b), b[8:], true
}

func takeString(b []byte) (string, []byte, bool) {
	n, rest, ok := takeU16(b)
	if !ok || len(rest) < int(n) {
		return "", b, false // 短讀回原 slice，唔消耗（self-check 要求）
	}
	s := string(rest[:n])
	return s, rest[n:], true
}

func TestReadTeamPeer(t *testing.T) {
	buf := []byte{
		0x00, 0x02, 'h', 'i',
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, // uid
		0x00, 0x00, 0x00, 0x01, // zone
		0x00, 0x00, 0x00, 0x02, // flags
		0x00, 0x00, 0x00, 0x03, // hp
		0x00, 0x00, 0x00, 0x04, // maxHp
		0x00, 0x00, 0x00, 0x05, // x
		0x00, 0x00, 0x00, 0x06, // y
		0x00, 0x00, 0x00, 0x07, // z
		0x00, 0x00, 0x00, 0x08, // team
		0x00, 0x00, 0x00, 0x09, // role
		0x00, 0x00, 0x00, 0x0a, // state
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0b, // mask
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, // seq
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0d, // stamp
	}
	p, rest := readTeamPeer(buf)
	if p.name != "hi" || p.uid != 7 || p.zone != 1 || p.stamp != 13 || len(rest) != 0 {
		t.Fatalf("%+v rest=%d", p, len(rest))
	}
	if _, r2 := readTeamPeer(buf[:3]); r2 == nil || len(r2) != 3 {
		t.Fatal("short read must not consume")
	}
}

// TODO-orphan: 對應 tx2/internal/cluster impl.go:1006 readTeamPeer 回傳嘅 TeamPeer；
// 欄位名由反編譯偏移還原（name/uid/zone/...），合併時對返 cluster.TeamPeer
type teamPeer struct {
	name  string
	uid   uint64
	zone  uint32
	flags uint32
	hp    uint32
	maxHp uint32
	x     uint32
	y     uint32
	z     uint32
	team  uint32
	role  uint32
	state uint32
	mask  uint64
	seq   uint64
	stamp uint64
}
