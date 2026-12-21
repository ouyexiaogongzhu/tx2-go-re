package protocol

import "encoding/binary"

// SoulValBytes serialises one soul value into the wire buffer.
// mode is the global format string (g_16ce2c8): "raw" | "none" | "pickle" | "pickle1".
func SoulValBytes(mode string, b0 uint8, v16 int64, v18 uint16, v20 uint8,
	name1, name2 string, v58 uint32, v60 uint8, v68 uint16) []byte {

	// shortcut: ORIG 用 g_1726030 做 v16 覆蓋；未解係咪可調，暂当 0（=唔覆蓋）。
	// 若確認係執行期可調 override，先升級做 config.EnvInt("TW2_SOUL_VAL_ID_OVERRIDE", 0)。
	v16Override := int64(0) // TODO: config.EnvInt("TW2_SOUL_VAL_ID_OVERRIDE", 0)
	id := v16
	if v16Override > 0 {
		id = v16Override
	}

	// ORIG 對 mode 做 switch，但結果只影響呢三處；unknown mode 同 default 分支同價，故摺埋。
	pickle1 := mode == "pickle1"
	defName := func() string {
		switch mode {
		case "raw":
			return ""
		case "none":
			return "N."
		default:
			return soulValDefaultName // shortcut: ORIG g_16b5700/g_16b5708，5 bytes，未還原
		}
	}()

	n1, n2 := name1, name2
	if len(n1) == 0 {
		n1 = defName
	}
	if len(n2) == 0 {
		n2 = defName
	}
	if len(n1) > 0xfe { // ORIG clamp 0xfe
		n1 = n1[:0xfe]
	}
	if len(n2) > 0xfe {
		n2 = n2[:0xfe]
	}

	buf := make([]byte, 0, len(name1)+len(name2)+21) // 21 = ORIG 固定 overhead
	if pickle1 {
		buf = append(buf, 1)
	}
	buf = append(buf, b0)
	buf = binary.LittleEndian.AppendUint16(buf, uint16(id))
	buf = binary.LittleEndian.AppendUint16(buf, v18)
	buf = append(buf, v20)
	buf = append(buf, byte(len(n1)))
	buf = append(buf, n1...)
	buf = append(buf, byte(len(n2)))
	buf = append(buf, n2...)
	buf = binary.LittleEndian.AppendUint32(buf, v58)
	buf = append(buf, v60)
	return binary.LittleEndian.AppendUint16(buf, v68)
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
var soulValDefaultName = "" // TODO-orphan：ORIG g_16b5700/g_16b5708（5 bytes）未還原，全樹無此符號。
