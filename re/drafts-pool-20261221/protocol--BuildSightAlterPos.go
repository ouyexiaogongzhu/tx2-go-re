package protocol

import "math"

// BuildSightAlterPos 對應 ORIG tx2/internal/protocol.BuildSightAlterPos。
// payload 28 bytes (0x1c)，幀上限 0x28，全部照 ORIG 字面常數。
func BuildSightAlterPos(entityID uint32, x, y, z, yaw, pitch, roll float32, arg1, arg2 uint64) []byte {
	b := make([]byte, 0x1c)
	b = appendUint32(b, entityID)
	b = appendFloat32(b, x)
	b = appendUint32(b, 0) // ORIG 明確寫 0 的 padding slot
	b = appendFloat32(b, y)
	b = appendFloat32(b, z)
	b = appendUint32(b, 0) // ORIG 此處未見寫入，保留 gap
	b = appendFloat32(b, yaw)
	b = appendUint32(b, 0) // 同上
	b = appendFloat32(b, pitch)
	b = appendFloat32(b, roll)
	return BuildEntityClientMethodSub(entityID, b, 0x1c, 0x28, arg1, arg2)
}

func appendUint32(b []byte, v uint32) []byte {
	return append(b, byte(v), byte(v>>8), byte(v>>16), byte(v>>24))
}

func appendFloat32(b []byte, f float32) []byte {
	return appendUint32(b, math.Float32bits(f))
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// BuildEntityClientMethodSub：draft 假設 6 參 (u32, []byte, int, int, u64, u64)；real protocol/core.go:87 為 8 參 —— 簽名不符。
func BuildEntityClientMethodSub(entityID uint32, body []byte, bodyLen, capLen int, a5, a6 uint64) []byte {
	return body
}
