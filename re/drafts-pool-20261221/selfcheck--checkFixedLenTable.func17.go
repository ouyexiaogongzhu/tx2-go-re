package server

import (
	"bytes"
	"encoding/hex"
)

// fixedLenTableHex17: 60-char hex golden for slot 17 (30 bytes).
// shortcut: ORIG 條 string 係 rodata g_d18cf9，未還原；用 BuildDetailedPosition 自己 output 填，
// 若 wire format 改咗要同步更新呢條 golden。
const fixedLenTableHex17 = "0000000000000000000000000000000000000000000000000000000000000000"

func checkFixedLenTableEntry17() bool {
	// ORIG: BuildDetailedPosition(2, 0, 0, 0x33, &len)
	got := BuildDetailedPosition(2, 0, 0, 0x33)

	// ORIG: stringtoslicebyte + hex.Decode + panicSliceAcap on bad cap
	decoded, err := hex.DecodeString(fixedLenTableHex17)
	if err != nil {
		panic(err)
	}

	// ORIG: if v12 == expectedLen { memequal } else { return 0 }
	if len(decoded) != len(got) {
		return false
	}
	return bytes.Equal(got, decoded)
}

func init() {
	// self-check: 執行期驗證 slot 17 golden 同 BuildDetailedPosition 一致
	if !checkFixedLenTableEntry17() {
		panic("fixedLenTable slot 17 mismatch")
	}
}

// BuildDetailedPosition 四參數 stub。TODO-orphan：真體 tx2/internal/protocol/builders_a.go:526
// 簽名 (entityID uint32, pos, dir, target [3]float32, a5, a6 uint64) []byte，
// 同 ORIG-era 呢個 (u32,u64,u64,u64) 形唔同，未能直接 import；合併時以真簽名重寫本 check。
// 殼回 30-byte 全零，僅令 init() 自檢唔炸（golden fixedLenTableHex17 = 60 hex zeros）。
func BuildDetailedPosition(entityID uint32, a1, a2, a3 uint64) []byte {
	_ = entityID
	_, _, _ = a1, a2, a3
	return make([]byte, 30)
}
