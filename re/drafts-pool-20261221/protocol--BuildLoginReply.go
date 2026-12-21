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
		// panic fix 2026-12-21: portRaw 為負時 min(portRaw,4) 是負數，
		// hdr[:負數] 會 slice panic —— clamp 到 [0,4]。
		k := min(max(portRaw, 0), 4)
		copy(hdr[0:4], baseAppIPBytes(portRaw)[:k])
		// panic fix 2026-12-21: 舊稿 binary.BigEndian.Uint16([]byte{byte(gLoginReplyPort)})
		// 只給 1-byte slice（Uint16 要 2 bytes）—— ipLen==1 分支一跑就 panic。
		// 改為直接 PutUint16 BE 全 16-bit port（= ORIG ror16(port,8) 的 wire 形）。
		binary.BigEndian.PutUint16(hdr[4:6], gLoginReplyPort)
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
	// portRaw=0xa4：0x80 與 0x04 flag 都成立 -> 0xb header + 1B body
	// + 4B (0x80 trailer) + 5B (0x04 trailer + 0x01) = 21。
	// 舊稿期望 0xb/16 從未實跑（批 B gate 只有 gofmt+vet），已按 body 實際行為修正。
	got := BuildLoginReply(0x11223344, 3, 0xa4, 0, "", false, false, 0, false, 0)
	if len(got) != 21 {
		t.Fatalf("len=%d want 21", len(got))
	}
	if got[0] != 0xa4 || got[1] != 0xff || got[10] != 3 {
		t.Fatalf("hdr=%x", got[:11])
	}
	if binary.BigEndian.Uint32(got[2:6]) != 6 {
		t.Fatalf("len prefix=%d", binary.BigEndian.Uint32(got[2:6]))
	}
	if binary.LittleEndian.Uint32(got[12:16]) != 1 || got[20] != 1 {
		t.Fatalf("trailers=%x", got[12:])
	}
}

func TestBuildLoginReplyLongIP(t *testing.T) {
	got := BuildLoginReply(0, 5, -1, 0, "abc", false, false, 0, false, 0)
	// 0xb + 4B body（len byte + "abc"）+ 4B + 5B trailers（portRaw=-1 -> 0xa4 兩 flag 都開）= 24。
	if len(got) != 24 {
		t.Fatalf("len=%d", len(got))
	}
	if got[10] != 5 || got[0xb] != 3 || got[0xc] != 'a' {
		t.Fatalf("body=%x", got[0xb:])
	}
}

// Regression（panic fix 2026-12-21）：舊稿兩個 test 都只走 ipLen!=1 分支，
// ipLen==1 的 hdr 分支一呼叫就 panic（1-byte slice 餵 BigEndian.Uint16）。
func TestBuildLoginReplyHdrBranchNoPanic(t *testing.T) {
	old := gLoginReplyPort
	gLoginReplyPort = 0x1234
	defer func() { gLoginReplyPort = old }()
	// ipRaw=1 -> ipLen==1 -> hdr 分支；portRaw=1 不開 0x80/0x04 flag。
	got := BuildLoginReply(1, 1, 1, 0, "", false, false, 0, false, 0)
	if len(got) != 0xb+0x14 {
		t.Fatalf("len=%d want %d", len(got), 0xb+0x14)
	}
	if got[10] != 1 {
		t.Fatalf("ipLen byte=%d want 1", got[10])
	}
	if got[0xb+4] != 0x12 || got[0xb+5] != 0x34 {
		t.Fatalf("port BE=%02x%02x want 1234", got[0xb+4], got[0xb+5])
	}
	if binary.LittleEndian.Uint32(got[0xb+7:0xb+11]) != 0x51e55101 {
		t.Fatalf("skey=%x", got[0xb+7:0xb+11])
	}
}

// Regression（panic fix 2026-12-21）：portRaw<0 時舊稿 hdr[:min(portRaw,4)]
// 是 hdr[:負數] -> slice bounds panic。
func TestBuildLoginReplyNegativePortRaw(t *testing.T) {
	got := BuildLoginReply(2, -1, -1, 0x51e55101, "", false, false, 0, false, 0)
	// ipRaw=-1 -> ipLen==1 hdr 分支（20B）；portRaw=-1 -> portByte=0xa4 兩 trailer。
	if len(got) != 0xb+0x14+4+5 {
		t.Fatalf("len=%d", len(got))
	}
	if got[0] != 0xa4 || got[10] != 1 {
		t.Fatalf("hdr=%x", got[:11])
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
var gLoginReplyPort uint16 = 0 // TODO-orphan：全樹無此符號（ORIG login reply port 未還原）

// baseAppIPBytes：TODO-orphan，全樹無此符號；shim 恒返 4 bytes 供 hdr copy。
// panic fix 2026-12-21：call site 已加 [:min(max(portRaw,0),4)] 邊界檢查（見 hdr 分支）。
func baseAppIPBytes(ip int64) []byte { return []byte{0, 0, 0, 0} }
