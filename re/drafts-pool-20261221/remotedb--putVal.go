package server

import (
	"encoding/binary"
	"fmt"
	"testing"
	"time"
	"unsafe"
)

// putVal 對應 ORIG tx2/internal/remotedb.putVal：type switch 編碼 value 附加到 buf。
// tag 常數同 wire 格式照 ORIG 字面值。
func putVal(buf *[]byte, typ unsafe.Pointer, val unsafe.Pointer) {
	switch typ {
	case typeBool: // ORIG g_793440
		b := *(*bool)(val)
		*buf = append(*buf, tagBool)
		*buf = append(*buf, boolByte(b))
	case typeInt64: // ORIG g_794380
		n := *(*int64)(val)
		*buf = append(*buf, tagInt64)
		var tmp [8]byte
		binary.BigEndian.PutUint64(tmp[:], uint64(n))
		*buf = append(*buf, tmp[:]...)
	case typeUint64: // ORIG g_793940
		n := *(*uint64)(val)
		*buf = append(*buf, tagUint64)
		var tmp [8]byte
		binary.BigEndian.PutUint64(tmp[:], n)
		*buf = append(*buf, tmp[:]...)
	case typeBytes: // ORIG g_792f80
		b := *(*[]byte)(val)
		*buf = append(*buf, tagBytes)
		var tmp [4]byte
		binary.BigEndian.PutUint32(tmp[:], uint32(len(b)))
		*buf = append(*buf, tmp[:]...)
		*buf = append(*buf, b...)
	case typeString: // ORIG g_794a40
		s := *(*string)(val)
		*buf = append(*buf, tagString)
		var tmp [4]byte
		binary.BigEndian.PutUint32(tmp[:], uint32(len(s)))
		*buf = append(*buf, tmp[:]...)
		*buf = append(*buf, s...)
	case typeTime: // ORIG g_7c6240
		t := *(*time.Time)(val)
		*buf = append(*buf, tagTime)
		// unixNano 語義：wall bit63=hasMonotonic；有 monotonic 用 ext，否則 wall>>30-internalToInternal
		var sec int64
		if t.UnixNano() < 0 { // placeholder replaced below
			_ = sec
		}
		sec = unixSecFromTime(t)
		nsec := int64(t.Nanosecond())
		var tmp [8]byte
		binary.BigEndian.PutUint64(tmp[:], uint64(sec*1e9+nsec))
		*buf = append(*buf, tmp[:]...)
	default:
		s := fmt.Sprint(*(*interface{})(val))
		*buf = append(*buf, tagString) // ORIG default 都寫 5
		var tmp [4]byte
		binary.BigEndian.PutUint32(tmp[:], uint32(len(s)))
		*buf = append(*buf, tmp[:]...)
		*buf = append(*buf, s...)
	}
}

func unixSecFromTime(t time.Time) int64 {
	// 對應 ORIG: v53 = (wall>>63==0)? ext : (wall<<1)>>63 + 0xdd7b17f80; v54 = v53*1e9 + (wall & 0x3fffffff)
	wall := *(*uint64)(unsafe.Pointer(&t))
	ext := int64(*(*int64)(unsafe.Pointer(uintptr(unsafe.Pointer(&t)) + 8)))
	if wall&hasMonotonic != 0 {
		return ext
	}
	return int64(wall>>30) - internalToInternal
}

const (
	tagInt64  = 1
	tagUint64 = 2
	tagBool   = 3
	tagBytes  = 4
	tagString = 5
	tagTime   = 6

	hasMonotonic       = uint64(1) << 63
	internalToInternal = 62135596800 // unix epoch -> Go internal epoch (year 1)
)

// boolByte：draft 原句 append bool 落 []byte 係型別錯，ORIG wire 語義係 0/1 一字節。TODO-orphan
func boolByte(b bool) byte {
	if b {
		return 1
	}
	return 0
}

// TODO-orphan：putVal 真 wire 形參考 tx2/internal/remotedb/wire.go（encodeResult/encodeRows）。
// 未解：type descriptor 指標（ORIG g_794a40 等）對應嘅 Go type，需喺 runtime 對照先填
var (
	typeBool   unsafe.Pointer
	typeInt64  unsafe.Pointer
	typeUint64 unsafe.Pointer
	typeBytes  unsafe.Pointer
	typeString unsafe.Pointer
	typeTime   unsafe.Pointer
)

func TestPutValBasic(t *testing.T) {
	var buf []byte
	putVal(&buf, typeString, ptrToStr("hello"))
	if len(buf) != 6 || buf[0] != tagString {
		t.Fatalf("string encode: %v", buf)
	}
}

func ptrToStr(s string) unsafe.Pointer { return unsafe.Pointer(&s) }
