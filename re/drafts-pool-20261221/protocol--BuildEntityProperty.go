package protocol

import "encoding/binary"
import "bytes"
import "errors"
import "testing"

// BuildEntityProperty 對應 ORIG 0x801480：index 摺入 opcode 低 6 位（0xc0|idx），
// payload 前面 4 bytes 細序放 propID。
func BuildEntityProperty(propID uint32, propIndex int64, data []byte, tailA, tailB uint64) []byte {
	if propIndex > 0x3f {
		panic("protocol: entity property index out of range")
	}
	buf := make([]byte, len(data)+4)
	binary.LittleEndian.PutUint32(buf, propID)
	copy(buf[4:], data)
	return BuildClientInterface(byte(propIndex&0x3f)|0xc0, buf, len(buf), len(buf), tailA, tailB)
}

func TestBuildEntityPropertyLayout(t *testing.T) {
	got := BuildEntityProperty(0x11223344, 5, []byte{1, 2, 3}, 7, 9)
	if len(got) != 7 {
		t.Fatalf("len = %d, want 7", len(got))
	}
	if binary.LittleEndian.Uint32(got) != 0x11223344 {
		t.Fatalf("propID = %x", binary.LittleEndian.Uint32(got))
	}
	if !bytes.Equal(got[4:], []byte{1, 2, 3}) {
		t.Fatalf("payload = %v", got[4:])
	}
	if err := func() (err error) {
		defer func() {
			if recover() != nil {
				err = errIndex
			}
		}()
		BuildEntityProperty(0, 64, nil, 0, 0)
		return nil
	}(); err != errIndex {
		t.Fatal("index 64 must panic")
	}
}

var errIndex = errors.New("index")

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// BuildClientInterface：draft 傳 msgID 為 byte；real protocol/core.go:30 參數為 uint32（併入時要轉換）。
func BuildClientInterface(msgID byte, body []byte, bodyLen, strLen int, a5, a6 uint64) []byte {
	out := make([]byte, bodyLen)
	out[0] = msgID
	copy(out[1:], body[1:])
	return out
}
