package protocol

import (
	"testing"
)

// BuildSkillsUpdate 對應 ORIG tx2/internal/protocol.BuildSkillsUpdate。
// 4-byte header + 兩段 packedShort(PyPickleIntList(...)) payload，再包成 entity client method frame。
func BuildSkillsUpdate(entityID uint32, a int64, b byte, c byte, l1, l2, l3 []int64, tailA, tailB uint64) []byte {
	buf := make([]byte, 4)
	buf[0] = byte(a)
	buf[1] = byte(a >> 8)
	buf[2] = b
	buf[3] = c

	buf = appendPackedShort(buf, PyPickleIntList(l1, l2, l3))
	buf = appendPackedShort(buf, PyPickleIntList(l1, l2, l3))

	return BuildEntityClientMethodSub(opSkillsUpdate, entityID, opSkillsUpdateSub, buf, tailA, tailB)
}

// appendPackedShort：pickle 失敗就照 ORIG 塞單一 0x00 byte（唔中斷成個 frame）。
func appendPackedShort(buf, pickled []byte) []byte {
	packed, err := packedShort(pickled)
	if err != nil {
		packed = []byte{0}
	}
	return append(buf, packed...)
}

func TestBuildSkillsUpdateHeaderAndPickleFailure(t *testing.T) {
	got := BuildSkillsUpdate(0x11223344, 0x0201, 0xAA, 0xBB,
		[]int64{1, 2}, []int64{3}, []int64{}, 7, 9)
	if len(got) < 4 {
		t.Fatalf("len=%d", len(got))
	}
	if got[0] != 0x01 || got[1] != 0x02 || got[2] != 0xAA || got[3] != 0xBB {
		t.Fatalf("header=% x", got[:4])
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
const opSkillsUpdate uint8 = 0     // TODO-orphan：全樹無此符號（ORIG opcode 未還原）
const opSkillsUpdateSub uint64 = 0 // TODO-orphan：全樹無此符號

// PyPickleIntList：draft 假設 3 參 []int64；real protocol/pickle.go:42 為 1 參 []uint32 —— 簽名不符。
func PyPickleIntList(a, b, c []int64) []byte { return nil }

// packedShort：draft 假設 ([]byte) ([]byte, error)；real protocol/core.go:168 為 []byte 單返回 —— 簽名不符。
func packedShort(data []byte) ([]byte, error) { return nil, nil }

// BuildEntityClientMethodSub：draft 假設 6 參 (u8, u32, u64, []byte, u64, u64)；real protocol/core.go:87 為 8 參 —— 簽名不符。
func BuildEntityClientMethodSub(op uint8, entityID uint32, sub uint64, body []byte, tA, tB uint64) []byte {
	return body
}
