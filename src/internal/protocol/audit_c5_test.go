package protocol

// audit_c5_test.go — 軌C5 protocol 語義審計切片測試。
// 釘住 ORIG decompile 幀形（0x804b80 select / 0x7e3ae0 create / 0x7e19a0
// ParseBaseAppPacketWith），防判級回退：
//   - select/create 無 leading kind byte：data[0] = nameLen
//     （對照 CLIENT-WIRE-CHEATSHEET §2 例外條註 24B varlen：
//       [c3][00][len BE16][nameLen u8][GBK name][seq u32 LE]）
//   - create 後綴 9B：[sex][face][f32 rate][hair][hairColor][birthplace]
//   - ParseBaseAppPacketWith 走真 mercury.StripTail（seq 尾不進 IE 區，
//     server_login.go「raw split re-parsed the seq bytes」回歸的根源）
import (
	"bytes"
	"encoding/binary"
	"testing"

	"tx2/internal/textenc"
)

func TestC5SelectCharacterORIGShape(t *testing.T) {
	name := "測試角色"
	nb, err := textenc.EncodeGBK(name)
	if err != nil {
		t.Skip("gbk encode unavailable")
	}
	// miniclient SendSelect body（ORIG 0x877895）= [nameLen][GBK name]
	body := append([]byte{byte(len(nb))}, nb...)
	ie, err := ParseSelectCharacter(body)
	if err != nil || ie == nil {
		t.Fatalf("parse err %v", err)
	}
	if ie.Error != "" {
		t.Fatalf("unexpected IE.Error %q", ie.Error)
	}
	if ie.Name != name {
		t.Fatalf("Name=%q want %q", ie.Name, name)
	}
	if len(ie.NameHex) != 2*len(nb) {
		t.Fatalf("NameHex len %d want %d", len(ie.NameHex), 2*len(nb))
	}
	// empty → "empty"; len < nameLen+1 → "name truncated"（ORIG 5/14 字）
	if ie, _ := ParseSelectCharacter(nil); ie.Error != "empty" {
		t.Fatalf("empty err=%q want empty", ie.Error)
	}
	if ie, _ := ParseSelectCharacter([]byte{9, 1, 2}); ie.Error != "name truncated" {
		t.Fatalf("truncated err=%q want name truncated", ie.Error)
	}
}

func TestC5CreateCharacterORIGShape(t *testing.T) {
	nb := []byte{0xa1, 0xa2} // 2-byte GBK name
	body := []byte{byte(len(nb))}
	body = append(body, nb...)
	body = append(body,
		1,                     // sex
		7,                     // face
		0, 0, 0x80, 0x3f,      // rate f32 LE = 1.0
		3, 4, 5,               // hair, hairColor, birthplace
	)
	ie, err := ParseCreateCharacter(body)
	if err != nil || ie == nil {
		t.Fatalf("parse err %v", err)
	}
	if ie.Error != "" {
		t.Fatalf("IE.Error %q", ie.Error)
	}
	if ie.Sex != 1 || ie.Face != 7 || ie.Hair != 3 || ie.HairColor != 4 || ie.Birthplace != 5 {
		t.Fatalf("fields %+v", ie)
	}
	if ie.Rate != 1.0 {
		t.Fatalf("Rate=%v want 1.0", ie.Rate)
	}
	// 短後綴：不得 panic（舊版 guard 不足會 index-out-of-range）
	if ie, _ := ParseCreateCharacter([]byte{2, 0xa1, 0xa2, 1, 7, 0, 0}); ie == nil || ie.Error == "" {
		t.Fatalf("short tail must set IE.Error, got %+v", ie)
	}
	if ie, _ := ParseCreateCharacter([]byte{200, 1}); ie == nil || ie.Error != "name truncated" {
		t.Fatalf("short name must set name truncated, got %+v", ie)
	}
}

// D16 live 24B varlen select（cheatsheet §2 例外條註的 b801 通道形）剝掉
// [b8 01][key u32] 包頭與 [seq u32] 尾後，IE 區 = [c3][00][len BE16][nl][name]。
// ParseBaseAppPacketWith 的 IE 區不得含 seq 尾（server 層 raw-split 回歸）。
func TestC5BaseAppPacketSeqTailExcluded(t *testing.T) {
	key := uint32(0x11223344)
	name := []byte{'B', '8', '6', 'A'}
	ieBody := []byte{0xc3, 0x00, 0x00, byte(len(name) + 1), byte(len(name))}
	ieBody = append(ieBody, name...)
	pkt := []byte{0xb8, 0x01}
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], key)
	pkt = append(pkt, k[:]...)
	pkt = append(pkt, ieBody...)
	var q [4]byte
	binary.LittleEndian.PutUint32(q[:], 7) // client send-ring seq
	pkt = append(pkt, q[:]...)

	bp := ParseBaseAppPacketWith(pkt, 0, nil)
	if bp == nil {
		t.Fatal("nil packet")
	}
	if !bp.HasReqID || bp.Seq != 7 {
		t.Fatalf("seq not stripped: %+v", bp)
	}
	for _, ie := range bp.IEs {
		if ie.ID == 0xc3 && !bytes.Contains(ie.Body, name) && !bytes.Contains(ie.Body, []byte{byte(len(name))}) {
			t.Fatalf("c3 body %v missing name", ie.Body)
		}
	}
	if bp.IECount == 0 {
		t.Fatal("no IEs split")
	}
	last := bp.IEs[bp.IECount-1]
	if bytes.Contains(last.Body, q[:]) {
		t.Fatal("seq tail leaked into last IE body")
	}
}

// ack-only 條件（ORIG：Kind&1 && Flags==0 && len>=0xa）與 Flags!=1 拒收。
func TestC5BaseAppPacketAckAndFlags(t *testing.T) {
	// [09][00][pad2][req u32 LE][pad2] — Kind&1=1, Flags=0, len>=0xa → ack-only
	pkt := []byte{0x09, 0x00, 0, 0, 0x78, 0x56, 0x34, 0x12, 0, 0}
	bp := ParseBaseAppPacketWith(pkt, 0, nil)
	if bp.Error != "ack-only" || !bp.HasReqID || bp.RequestID != 0x12345678 {
		t.Fatalf("ack-only: %+v", bp)
	}
	// Flags=0x03（≠1）→ ORIG 拒收、不切 IE
	pkt2 := []byte{0xb8, 0x03, 1, 2, 3, 4, 5, 6, 7, 8, 0, 0, 0, 0}
	bp2 := ParseBaseAppPacketWith(pkt2, 0, nil)
	if bp2.IECount != 0 || bp2.Error == "" {
		t.Fatalf("flags!=1 must reject without IE split: %+v", bp2)
	}
}
