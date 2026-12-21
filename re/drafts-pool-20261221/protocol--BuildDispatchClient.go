package protocol

// BuildDispatchClient 對應 tx2/internal/protocol.BuildDispatchClient @0x813e20。
// 幀格式：[2 bytes LE tag][packedShort payload]，cap = len(payload)+3。
func BuildDispatchClient(methodID uint32, tag uint64, payload []byte, tailA, tailB uint64) []byte {
	packed, err := packedShort(payload)
	if err != nil {
		packed = []byte{0} // ORIG：encode 失敗降做單 byte 0，唔中斷 dispatch
	}

	buf := make([]byte, 0, len(payload)+3)
	buf = append(buf, byte(tag), byte(tag>>8)) // 2 bytes LE，ORIG 直接寫死兩 byte
	buf = append(buf, packed...)

	return BuildEntityClientMethod(dispatchConn, methodID, buf, tailA, tailB)
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
var dispatchConn uint32 = 0 // TODO-orphan：全樹無此符號（ORIG dispatch conn slot 未還原）

// packedShort：draft 假設 ([]byte, error) 雙返回；real protocol/core.go:168 為 []byte 單返回 —— 簽名不符。
func packedShort(data []byte) ([]byte, error) {
	if data == nil {
		return nil, errShimPacked
	}
	return append([]byte{byte(len(data))}, data...), nil
}

var errShimPacked = errorShim("packedShort: nil payload")

type errorShim string

func (e errorShim) Error() string { return string(e) }

// BuildEntityClientMethod：draft 假設 5 參；real protocol/core.go:74 為 6 參 (msgID, entityID, body, a4, a5, a6) —— 簽名不符。
func BuildEntityClientMethod(conn uint32, methodID uint32, body []byte, a5, a6 uint64) []byte {
	return body
}
