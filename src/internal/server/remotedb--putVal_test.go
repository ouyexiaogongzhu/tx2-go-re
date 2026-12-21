package server

import (
	"encoding/binary"
	"fmt"
	"testing"
	"time"
)

// putVal appends the wire encoding of v to *buf: 1 tag byte + payload.
// Tags: 1 int64, 2 uint64, 3 bool, 4 length-prefixed bytes, 5 string, 6 time.Time.
func putVal(buf *[]byte, v any) {
	switch t := v.(type) {
	case int64:
		*buf = append(*buf, 1)
		var b [8]byte
		binary.BigEndian.PutUint64(b[:], uint64(t))
		*buf = append(*buf, b[:]...)
	case uint64:
		*buf = append(*buf, 2)
		var b [8]byte
		binary.BigEndian.PutUint64(b[:], t)
		*buf = append(*buf, b[:]...)
	case bool:
		*buf = append(*buf, 3)
		if t {
			*buf = append(*buf, 1)
		} else {
			*buf = append(*buf, 0)
		}
	case []byte:
		*buf = append(*buf, 4)
		var lb [4]byte
		binary.BigEndian.PutUint32(lb[:], uint32(len(t)))
		*buf = append(*buf, lb[:]...)
		*buf = append(*buf, t...)
	case string:
		*buf = append(*buf, 5)
		var lb [4]byte
		binary.BigEndian.PutUint32(lb[:], uint32(len(t)))
		*buf = append(*buf, lb[:]...)
		*buf = append(*buf, t...)
	case time.Time:
		*buf = append(*buf, 6)
		// shortcut: ORIG 用 time.Time 內部 wall/ext 直接算，呢度用 UnixNano；
		// 升級位：要同舊 client 逐 byte 對齊先改返內部表示
		var nb [8]byte
		binary.BigEndian.PutUint64(nb[:], uint64(t.UnixNano()))
		*buf = append(*buf, nb[:]...)
		_, off := t.Zone()
		var ob [4]byte
		binary.BigEndian.PutUint32(ob[:], uint32(off))
		*buf = append(*buf, ob[:]...)
	default:
		*buf = append(*buf, 5)
		s := fmt.Sprint(t)
		var lb [4]byte
		binary.BigEndian.PutUint32(lb[:], uint32(len(s)))
		*buf = append(*buf, lb[:]...)
		*buf = append(*buf, s...)
	}
}

func TestPutValTags(t *testing.T) {
	var b []byte
	putVal(&b, int64(-1))
	putVal(&b, uint64(2))
	putVal(&b, true)
	putVal(&b, []byte{9})
	putVal(&b, "hi")
	putVal(&b, 1.5)
	want := []byte{1, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
		2, 0, 0, 0, 0, 0, 0, 0, 2,
		3, 1,
		4, 0, 0, 0, 1, 9,
		5, 0, 0, 0, 2, 'h', 'i',
		5, 0, 0, 0, 3, '1', '.', '5'}
	if len(b) != len(want) {
		t.Fatalf("len=%d want %d", len(b), len(want))
	}
	for i := range want {
		if b[i] != want[i] {
			t.Fatalf("byte %d: %d want %d", i, b[i], want[i])
		}
	}
}
