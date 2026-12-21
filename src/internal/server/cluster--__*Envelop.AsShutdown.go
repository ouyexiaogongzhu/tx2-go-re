package server

import (
	"encoding/binary"
	"testing"

	"tx2/internal/config"
)

// envelopShutdownTag: ORIG 係比 Envelop 首 byte == 0x30 先落去解析；含義未逆向到，
// 先用 config 接住，確認 protocol tag 後改返 const。
var envelopShutdownTag = byte(config.EnvInt("TW2_ENVELOP_SHUTDOWN_TAG", 0x30))

// Envelop/RdBuf 對應 0x4dee20 嘅 struct layout：RdBuf = []byte(0x00/0x08/0x10) + 一個 interface(0x18/0x20)。
type Envelop struct {
	Tag byte
	_   [7]byte
	Rd  RdBuf
}

type RdBuf struct {
	Buf []byte
	Src any // ORIG +0x18/+0x20：非 nil 即係已 consume/失效
}

func (e *Envelop) AsShutdown() (string, bool) {
	if e.Tag != envelopShutdownTag {
		return "", false
	}
	if e.Rd.Src != nil { // ORIG 失敗路徑一律清呢個 field 再 return 0
		e.Rd.Src = nil
		return "", false
	}
	if int64(len(e.Rd.Buf)) < 2 {
		e.Rd.Src = nil
		return "", false
	}
	n := int(binary.BigEndian.Uint16(e.Rd.Buf[:2])) // ORIG: bswap16(2 bytes)
	e.Rd.Buf = e.Rd.Buf[2:]
	if int64(len(e.Rd.Buf)) < int64(n) {
		e.Rd.Src = nil
		return "", false
	}
	s := string(e.Rd.Buf[:n])
	e.Rd.Buf = e.Rd.Buf[n:]
	return s, true
}

func TestEnvelopAsShutdown(t *testing.T) {
	e := &Envelop{Tag: envelopShutdownTag, Rd: RdBuf{Buf: append([]byte{0x00, 0x02}, "hi shutdown"...)}} // 補返 2-byte 長度前綴（同下面 0x00,0x05 個案一致）
	s, ok := e.AsShutdown()
	if !ok || s != "hi" || string(e.Rd.Buf) != " shutdown" {
		t.Fatalf("got %q ok=%v rest=%q", s, ok, e.Rd.Buf)
	}
	e.Tag = 0x31
	if _, ok := e.AsShutdown(); ok {
		t.Fatal("bad tag must fail")
	}
	e = &Envelop{Tag: envelopShutdownTag, Rd: RdBuf{Buf: []byte{0x00, 0x05, 'a'}, Src: new(int)}}
	if _, ok := e.AsShutdown(); ok || e.Rd.Src != nil {
		t.Fatal("non-nil Src must fail and be cleared")
	}
	e = &Envelop{Tag: envelopShutdownTag, Rd: RdBuf{Buf: []byte{0x00, 0x05, 'a'}}}
	if _, ok := e.AsShutdown(); ok {
		t.Fatal("short payload must fail")
	}
}
