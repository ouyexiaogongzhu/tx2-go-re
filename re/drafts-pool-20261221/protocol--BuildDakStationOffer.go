package server

import (
	"encoding/binary"
	"math"
)

// DakBidInfo 對應 ORIG PyPickleDakBidInfo 的引數（data/len/cap 三暫存器）
type DakBidInfo struct {
	Data []byte
	Len  int
	Cap  int
}

// BuildDakStationOffer 對應 ORIG tx2/internal/protocol.BuildDakStationOffer
// wire: [tagA][tagB][float32 price][packedShort(bidInfo)]
func BuildDakStationOffer(methodID uint32, tagA, tagB byte, price float32, bids DakBidInfo, tailA, tailB uint64) {
	buf := make([]byte, 0, 24*bids.Len+16) // ORIG: (n*3)<<3 + 0x10
	buf = append(buf, tagA, tagB)
	buf = binary.LittleEndian.AppendUint32(buf, math.Float32bits(price))

	payload, err := packedShort(PyPickleDakBidInfo(bids.Data, bids.Len, bids.Cap))
	if err != nil {
		payload = []byte{0} // ORIG: 失敗時寫入單一 0x00 byte，不中斷幀
	}
	buf = append(buf, payload...)

	entClientMethod(methodID, buf, tailA, tailB)
}

// TODO-orphan: tx2/internal/protocol core.go:168 packedShort([]byte) []byte（未導出）；
// draft 版回傳 ([]byte, error)，合併時對齊真簽名
func packedShort(data []byte) ([]byte, error) { return data, nil }

// TODO-orphan: protocol pickle.go:379 PyPickleDakBidInfo(*DakBidRow) []byte；draft 用
// (data, len, cap) raw 版（ORIG 暫存器映射），合併時對齊
func PyPickleDakBidInfo(data []byte, n, cap int) []byte { return data }

// TODO-orphan: protocol core.go:100 entClientMethod(msgID uint32, entityID int64,
// methodID uint32, body []byte, a4, a5, a6 uint64) []byte（未導出）；draft 用 4-arg
// 簡化版，合併時對齊
func entClientMethod(methodID uint32, buf []byte, tailA, tailB uint64) {}
