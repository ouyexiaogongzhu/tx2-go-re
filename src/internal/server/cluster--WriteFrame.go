package server

import (
	"encoding/binary"
	"errors"
	"io"
	"testing"
)

// wire 常數：4 MiB payload 上限，唔可調（規則 10）
const maxFramePayload = 0x400000

var errFrameTooLarge = errors.New("frame too large")

// WriteFrame: 4-byte big-endian 長度前綴 + payload，經 w.Write 一次送出
func WriteFrame(w io.Writer, payload []byte) error {
	if len(payload) > maxFramePayload {
		return errFrameTooLarge
	}
	buf := make([]byte, len(payload)+4)
	binary.BigEndian.PutUint32(buf[:4], uint32(len(payload)))
	copy(buf[4:], payload)
	_, err := w.Write(buf)
	return err
}

func TestWriteFrame(t *testing.T) {
	var got []byte
	w := writerFunc(func(b []byte) (int, error) { got = append([]byte(nil), b...); return len(b), nil })

	if err := WriteFrame(w, []byte{1, 2, 3}); err != nil {
		t.Fatal(err)
	}
	if len(got) != 7 || got[0] != 0 || got[1] != 0 || got[2] != 0 || got[3] != 3 || got[4] != 1 || got[6] != 3 {
		t.Fatalf("bad frame: %v", got)
	}

	if err := WriteFrame(w, make([]byte, maxFramePayload+1)); err != errFrameTooLarge {
		t.Fatalf("want errFrameTooLarge, got %v", err)
	}
	if err := WriteFrame(w, nil); err != nil || len(got) != 4 {
		t.Fatalf("empty payload: err=%v len=%d", err, len(got))
	}
}

type writerFunc func([]byte) (int, error)

func (f writerFunc) Write(b []byte) (int, error) { return f(b) }
