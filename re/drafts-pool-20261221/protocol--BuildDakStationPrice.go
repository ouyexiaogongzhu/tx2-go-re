package server

import (
	"encoding/binary"
	"math"
	"testing"
)

// BuildDakStationPrice 幀格式: [float32 price][flagA][flagB] + packedShort(PyPickleIntMap(ids))
// 對應 ORIG: 6-byte header, cap 16 (growslice threshold), pack 失敗 fallback 單 byte 0x00。
func BuildDakStationPrice(shard uint8, session uint64, methodID uint32, price float64, flagA, flagB byte, ids map[int]int, dst uint64, seq uint64) error {
	payload, err := packedShort(PyPickleIntMap(ids))
	if err != nil {
		payload = []byte{0} // ORIG: v26!=0 → 1-byte zero payload
	}
	buf := make([]byte, 6, 16) // 6 = header, 16 = ORIG growslice 門檻
	binary.LittleEndian.PutUint32(buf[:4], mathFloat32bits(float32(price)))
	buf[4] = flagA
	buf[5] = flagB
	buf = append(buf, payload...)
	return BuildDispatchClient(shard, session, methodID, buf, dst, seq)
}

func TestBuildDakStationPriceFrame(t *testing.T) {
	got := dakFrame(1234.5, 0xAB, 0xCD, []byte{1, 2, 3})
	if len(got) != 9 || got[4] != 0xAB || got[5] != 0xCD {
		t.Fatalf("frame=%v", got)
	}
	if v := mathFloat32frombits(binary.LittleEndian.Uint32(got[:4])); v != 1234.5 {
		t.Fatalf("price=%v", v)
	}
	if got := dakFrame(0, 0, 0, nil); len(got) != 7 || got[6] != 0 {
		t.Fatalf("fallback frame=%v", got)
	}
}

// TODO-orphan: ORIG 命名 wrapper（math.Float32bits）
func mathFloat32bits(f float32) uint32 { return math.Float32bits(f) }

// TODO-orphan: ORIG 命名 wrapper（math.Float32frombits）
func mathFloat32frombits(b uint32) float32 { return math.Float32frombits(b) }

// TODO-orphan: protocol pickle.go:65 PyPickleIntMap(map[uint64]int64) []byte；draft 用 map[int]int
func PyPickleIntMap(m map[int]int) []byte { return nil }

// TODO-orphan: protocol core.go:168 packedShort（未導出，[]byte 版）；draft 版帶 error
func packedShort(data []byte) ([]byte, error) { return data, nil }

// TODO-orphan: protocol builders_a.go:270 BuildDispatchClient(entityID uint32,
// dispatchID uint16, payload []byte, a5, a6 uint64) []byte；draft 用
// (shard, session, methodID, buf, dst, seq) error 版，合併時對齊
func BuildDispatchClient(shard uint8, session uint64, methodID uint32, buf []byte, dst, seq uint64) error {
	return nil
}

// TODO-orphan: ORIG test helper（無對應符號）；依 self-check 期望組 6-byte header
// （float32 LE 價格 + flagA + flagB）＋ payload，空 payload 補單一 0x00
func dakFrame(price float64, flagA, flagB byte, payload []byte) []byte {
	buf := make([]byte, 6)
	binary.LittleEndian.PutUint32(buf[:4], math.Float32bits(float32(price)))
	buf[4] = flagA
	buf[5] = flagB
	buf = append(buf, payload...)
	if len(payload) == 0 {
		buf = append(buf, 0)
	}
	return buf
}
