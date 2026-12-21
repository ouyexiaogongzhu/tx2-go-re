package server

import (
	"encoding/binary"
	"fmt"
	"math"
	"unsafe"
)

// vecElemSize: 每 component 4 bytes (float32)
var vecElemSize = map[string]int{"vec2": 2, "vec3": 3, "vec4": 4}

// EncodeValue encodes a JS value into bytes according to typeName.
// jsVal is an opaque handle; jsTrunc/jsNumber/jsArray/asString are store helpers.
func EncodeValue(jsVal uintptr, typeName string, seqKind string, seqData []byte, seqLen int,
	gbkMode bool, fixedLen int, fixedData []byte, strVal string) ([]byte, error) {

	// sequence / struct-with-sequence: delegate to encodeSequence
	if seqKind == "sequence" || seqKind == "struct" {
		n := seqLen
		if n <= 0 {
			n = 0
		}
		return encodeSequence(seqData, fixedData, n)
	}

	switch typeName {

	case "i8", "u8":
		return []byte{byte(jsTrunc(jsVal))}, nil

	case "i16", "u16":
		b := make([]byte, 2)
		binary.LittleEndian.PutUint16(b, uint16(jsTrunc(jsVal)))
		return b, nil

	case "i32", "u32":
		b := make([]byte, 4)
		binary.LittleEndian.PutUint32(b, uint32(jsTrunc(jsVal)))
		return b, nil

	case "i64", "u64":
		b := make([]byte, 8)
		binary.LittleEndian.PutUint64(b, uint64(jsTrunc(jsVal)))
		return b, nil

	case "f32":
		b := make([]byte, 4)
		binary.LittleEndian.PutUint32(b, math.Float32bits(float32(jsNumber(jsVal))))
		return b, nil

	case "f64":
		b := make([]byte, 8)
		binary.LittleEndian.PutUint64(b, math.Float64bits(jsNumber(jsVal)))
		return b, nil

	case "str":
		s := asString(jsVal)
		var encoded []byte
		if gbkMode {
			encoded = encodeGBK(s)
		} else {
			encoded = []byte(s)
		}
		n := len(encoded)
		if n > 0xff {
			n = 0xff
		}
		out := make([]byte, n+1)
		out[0] = byte(n)
		copy(out[1:], encoded[:n])
		return out, nil

	case "blob":
		if jsVal == 0 {
			return nil, fmt.Errorf("blob: nil value")
		}
		return []byte(*(*string)(unsafe.Pointer(&jsVal))), nil

	case "mat4":
		arr := jsArray(jsVal)
		out := make([]byte, 16*4)
		for i := 0; i < 16 && i < len(arr); i++ {
			binary.LittleEndian.PutUint32(out[i*4:], math.Float32bits(float32(jsNumber(arr[i]))))
		}
		return out, nil

	case "vec2", "vec3", "vec4":
		elemSize := vecElemSize[typeName]
		arr := jsArray(jsVal)
		out := make([]byte, elemSize*4)
		for i := 0; i < elemSize && i < len(arr); i++ {
			binary.LittleEndian.PutUint32(out[i*4:], math.Float32bits(float32(jsNumber(arr[i]))))
		}
		return out, nil

	default:
		return nil, fmt.Errorf("unsupported type: %s", typeName)
	}
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 helper 簽名同本 draft（uintptr / []byte 形）唔同：
//
//	tx2/internal/store/store_impl.go — asString(interface{}) string(:91)、jsNumber(float64) string(:169)、
//	jsTrunc(float64) int64(:176)、jsArray([]interface{}) string(:183)、encodeSequence(v, TypeExpr) (string, error)(:863)；
//	encodeGBK 在 tx2/internal/protocol/core.go:261 (s string) []byte（未導出）。
//
// 合併時以真簽名重寫 EncodeValue 或對齊參數形。
func jsTrunc(v uintptr) int64     { _ = v; return 0 }
func jsNumber(v uintptr) float64  { _ = v; return 0 }
func jsArray(v uintptr) []uintptr { _ = v; return nil }
func asString(v uintptr) string   { _ = v; return "" }
func encodeGBK(s string) []byte   { return []byte(s) }
func encodeSequence(data, fixed []byte, n int) ([]byte, error) {
	_, _, _ = data, fixed, n
	return nil, nil
}
