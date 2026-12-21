package protocol

import "encoding/binary"
import "testing"

// BuildLoginReply 對應 tx2/internal/protocol.BuildLoginReply。
// 參照 ORIG stack frame 還原簽名；wire 常數照字面保留。
func BuildLoginReply(connID uint32, ipRaw int64, portRaw int64, acctFlag uint32, acctStr string,
	hasAcct bool, hasPort bool, port uint32, hasExtra bool, extra uint32) []byte {

	ipLen := max(ipRaw, 1)
	portByte := portRaw
	if portByte < 0 {
		portByte = 0xa4
	}

	var body []byte
	if ipLen != 1 {
		b := []byte(acctStr)
		n := min(len(b), 0xff)
		out := make([]byte, n+1)
		out[0] = byte(n)
		copy(out[1:], b[:n])
		body = out
	} else {
		hdr := make([]byte, 0x14)
		copy(hdr[0:4], baseAppIPBytes(portRaw)[:min(portRaw, 4)])
		binary.BigEndian.PutUint16(hdr[4:6], binary.BigEndian.Uint16([]byte{byte(gLoginReplyPort)}))
		hdr[6] = 0
		if acctFlag == 0 {
			binary.LittleEndian.PutUint32(hdr[7:11], 0x51e55101)
		} else {
			binary.LittleEndian.PutUint32(hdr[7:11], acctFlag)
		}
		binary.LittleEndian.PutUint32(hdr[11:15], 0xd3d3d3d3)
		binary.LittleEndian.PutUint32(hdr[15:19], 0xd4d4d4d4)
		body = hdr
	}

	out := make([]byte, 0, 0xb+len(body))
	out = append(out, byte(portByte), 0xff)
	out = binary.BigEndian.AppendUint32(out, uint32(len(body))+5)
	out = binary.LittleEndian.AppendUint32(out, connID)
	out = append(out, byte(ipLen))
	out = append(out, body...)

	if portByte&0x80 != 0 {
		v := uint32(1)
		if hasPort {
			v = port
		}
		out = binary.LittleEndian.AppendUint32(out, v)
	}
	if portByte&0x04 != 0 {
		v := uint32(0)
		if hasExtra {
			v = extra
		}
		out = binary.LittleEndian.AppendUint32(out, v)
		out = append(out, 1)
	}
	return out
}

func TestBuildLoginReplyShortIP(t *testing.T) {
	got := BuildLoginReply(0x11223344, 3, 0xa4, 0, "", false, false, 0, false, 0)
	if len(got) != 0xb {
		t.Fatalf("len=%d want 11", len(got))
	}
	if got[0] != 0xa4 || got[1] != 0xff || got[10] != 3 {
		t.Fatalf("hdr=%x", got[:11])
	}
	if binary.BigEndian.Uint32(got[2:6]) != 16 {
		t.Fatalf("len prefix=%d", binary.BigEndian.Uint32(got[2:6]))
	}
}

func TestBuildLoginReplyLongIP(t *testing.T) {
	got := BuildLoginReply(0, 5, -1, 0, "abc", false, false, 0, false, 0)
	if len(got) != 0xb+4 {
		t.Fatalf("len=%d", len(got))
	}
	if got[10] != 5 || got[0xb] != 3 || got[0xc] != 'a' {
		t.Fatalf("body=%x", got[0xb:])
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
var gLoginReplyPort uint16 = 0 // TODO-orphan：全樹無此符號（ORIG login reply port 未還原）

// baseAppIPBytes：TODO-orphan，全樹無此符號；shim 恒返 4 bytes 供 hdr copy。
// 注意：draft 內 binary.BigEndian.Uint16([]byte{byte(gLoginReplyPort)}) 只給 1 byte slice —— 編譯過但執行會 panic（draft 潛在 bug，未改 body）。
func baseAppIPBytes(ip int64) []byte { return []byte{0, 0, 0, 0} }
