package protocol

import (
	"encoding/binary"
	"encoding/hex"
	"testing"
)

// G16 golden: the 0xE0 avatar attr push (wire msgID 0xA0) must carry the
// real attr block, not nil. Layout (BuildAttrBlockPayload):
//
//	[u32 LE lv][aspect 15B][physique 9B][6×u32 LE str con dex iq vit pow]
//
// Frame (BuildAvatarPropUpdate → BuildClientInterface):
//
//	[b8 01][skey u32 LE][A0][len BE16][u32 LE eid][payload...][skey u32 LE]
func TestGoldenAvatarPropUpdate0E0(t *testing.T) {
	aspect, _ := hex.DecodeString("00080109020a03000000" + "0000000000")  // 15B: 5xu16 parts + 5xu8 stars
	physique, _ := hex.DecodeString("050002000000000000")                  // 9B
	attrs := [6]uint32{150, 120, 90, 100, 80, 88}
	payload := BuildAttrBlockPayload(70, aspect, physique, attrs)
	if len(payload) != 4+15+9+24 {
		t.Fatalf("payload len = %d, want 52", len(payload))
	}
	// lv
	if got := binary.LittleEndian.Uint32(payload[0:4]); got != 70 {
		t.Fatalf("lv = %d, want 70", got)
	}
	// aspect at [4:19]
	if got := payload[4:19]; hex.EncodeToString(got) != "00080109020a03000000" + "0000000000" {
		t.Fatalf("aspect blob = %x", got)
	}
	// physique at [19:28]
	if got := hex.EncodeToString(payload[19:28]); got != "050002000000000000" {
		t.Fatalf("physique blob = %s", got)
	}
	// attrs at [28:52]
	for i, want := range attrs {
		off := 28 + i*4
		if got := binary.LittleEndian.Uint32(payload[off : off+4]); got != want {
			t.Fatalf("attr[%d] = %d, want %d", i, got, want)
		}
	}

	// Full frame with eid=6, skey=0x11223344.
	frame := BuildAvatarPropUpdate(6, 0xE0, payload, 0x11223344, 0, 0x55667788)
	// [b8 01][skey u32][A0][lenBE16 = 4+52 = 56][u32 eid=6][payload][skey2]
	wantHead := []byte{0xb8, 0x01}
	if hex.EncodeToString(frame[0:2]) != hex.EncodeToString(wantHead) {
		t.Fatalf("frame head = %x", frame[0:2])
	}
	if got := binary.LittleEndian.Uint32(frame[2:6]); got != 0x11223344 {
		t.Fatalf("skey = %x", got)
	}
	if frame[6] != 0xA0 {
		t.Fatalf("msgID = %02x, want A0 (0xE0-0x40)", frame[6])
	}
	if got := binary.BigEndian.Uint16(frame[7:9]); got != 56 {
		t.Fatalf("body len = %d, want 56", got)
	}
	if got := binary.LittleEndian.Uint32(frame[9:13]); got != 6 {
		t.Fatalf("eid = %d, want 6", got)
	}
	if hex.EncodeToString(frame[13:13+len(payload)]) != hex.EncodeToString(payload) {
		t.Fatal("payload mismatch in frame")
	}
	if got := binary.LittleEndian.Uint32(frame[13+len(payload):17+len(payload)]); got != 0x55667788 {
		t.Fatalf("tail skey = %x", got)
	}
	t.Logf("0xE0 golden frame (%dB): %s", len(frame), hex.EncodeToString(frame))
}

// G15 golden: chat_to_gm 0x93 echo — entity client method, body
// [u32 LE eid][u8 len][text].
func TestGoldenChatToGM(t *testing.T) {
	frame := BuildChatToGM(6, "level 1 → 70")
	if frame[0] != 0xb8 || frame[1] != 0x01 {
		t.Fatalf("head = %x", frame[0:2])
	}
	if frame[6] != 0x93 {
		t.Fatalf("msgID = %02x, want 93", frame[6])
	}
	n := int(binary.BigEndian.Uint16(frame[7:9]))
	body := frame[9 : 9+n]
	if got := binary.LittleEndian.Uint32(body[0:4]); got != 6 {
		t.Fatalf("eid = %d, want 6", got)
	}
	ln := int(body[4])
	want := "level 1 → 70"
	if got := string(body[5 : 5+ln]); got != want {
		t.Fatalf("text = %q, want %q", got, want)
	}
	t.Logf("0x93 golden frame (%dB): %s", len(frame), hex.EncodeToString(frame))
}