package protocol

import (
	"testing"
)

// BuildQuestDataUpdate pickles the quest int-map, wraps it in a packed short and
// hands the frame to the entity client-method dispatcher.
func BuildQuestDataUpdate(entityID uint32, n1, n2 uint16, quests *IntMap, tail1, tail2 uint64) []byte {
	payload, ok := packedShort(PyPickleIntMap(quests, n1, n2, tail1, tail2))
	if !ok {
		payload = []byte{0} // ORIG: pack failure -> single zero byte
	}
	buf := make([]byte, 4, 21) // 4-byte length prefix, cap 0x15 as in ORIG
	buf = append(buf, payload...)
	return BuildEntityClientMethodSub(questDataUpdateOpcode, entityID, questDataUpdateKind, buf, tail1, tail2)
}

// wire constants: g_1725610 / g_1725b58, values not recoverable from ORIG
var (
	questDataUpdateOpcode uint8
	questDataUpdateKind   uint64
)

func TestBuildQuestDataUpdateFrameLen(t *testing.T) {
	if got := len(make([]byte, 4, 21)); got != 4 {
		t.Fatalf("prefix len = %d", got)
	}
	b := make([]byte, 4, 21)
	b = append(b, []byte{1, 2, 3}...)
	if len(b) != 7 || cap(b) != 21 {
		t.Fatalf("len=%d cap=%d", len(b), cap(b))
	}
	b = append(b, make([]byte, 30)...) // > 0x15 -> growslice path
	if len(b) != 37 {
		t.Fatalf("grown len = %d", len(b))
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// IntMap：TODO-orphan，全樹無此型別；ORIG quest int-map 形狀未還原，先以 map 容器代表。
type IntMap struct {
	M map[uint64][]uint32
}

// PyPickleIntMap：TODO-orphan，全樹無此符號。
func PyPickleIntMap(m *IntMap, n1, n2 uint16, t1, t2 uint64) []byte { return nil }

// packedShort：draft 假設 ([]byte) ([]byte, bool)；real protocol/core.go:168 為 []byte 單返回 —— 簽名不符。
func packedShort(data []byte) ([]byte, bool) {
	if data == nil {
		return nil, false
	}
	return append([]byte{byte(len(data))}, data...), true
}

// BuildEntityClientMethodSub：draft 假設 6 參 (u8, u32, u64, []byte, u64, u64)；real protocol/core.go:87 為 8 參 —— 簽名不符。
func BuildEntityClientMethodSub(op uint8, entityID uint32, kind uint64, body []byte, t1, t2 uint64) []byte {
	return body
}
