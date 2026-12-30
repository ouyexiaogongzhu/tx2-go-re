package server

// envelope_family_491533_test.go — crash-491533 round 2（Lane 91）RED/GREEN：
// 信封違規族。根因（87 報告 §0，台帳 pk-90e244f5 延伸）：keyed session 下行
// 照發 raw 幀（未經 9c01 通道封裝）——golden-1222 keyed 下行 40,967 幀 100%
// 9c01、0 條 raw。實錄：raw 8B leaveAoI `000f0004eb270000`（session2
// 11:04:18.758 burst 即場死）；raw b8 0xbd 18B／0xe5·0xe6 21B（session1
// 10:56:40.8 死，23s 延遲）；raw b8 0x0006 34/44/46B（session2）。
//
// RED hex 照抄 87 報告 §5（RED-1/2/3 原案）。

import (
	"bytes"
	"encoding/hex"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

const envelopeKey = 0xed63d661 // session2 實錄 key（87 報告 §0）

// RED-1（信封 choke point，87 報告 §5.1）：keyed sess 的零槽 b8（pushVital
// 之 BuildEntityProperty(3,0x25,hp) 21B 零槽形＝crash 實錄
// `b801ad2d65d2e50008030000006500000000000000` 同構）必須經 chanWrapB801
// 出 9c01 26B 通道形＝golden 0x019c/0x00e5 [26] parity。
func TestEnvelopeFamily491533KeyedRawB8Wrapped(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "e491533", nil, envelopeKey, 7)
	pkt := protocol.BuildEntityProperty(3, 0x25, u32le(101), 0, 0, 0)
	if len(pkt) != 21 || pkt[0] != 0xb8 || pkt[6] != 0xe5 {
		t.Fatalf("precond: builder form changed len=%d hex=%x", len(pkt), pkt)
	}
	s.rawSend(sess, pkt)
	f := wantFrame(t, key0Capture(t, rx), "keyed e5 raw b8")
	want := chanWrapWant(pkt, envelopeKey, 7, [4]byte{})
	if !bytes.Equal(f, want) {
		t.Fatalf("RED-1: keyed zero-slot b8 必須行 chanWrapB801 出 9c01\ngot:  %x\nwant: %x", f, want)
	}
	// golden 0x019c/0x00e5 [26]：9c01 + key(LE) + e5 0008 + [eid=3][hp=101] + seq + echo + 01
	exp := "9c01" + "61d663ed" + "e5" + "0008" + "03000000" + "65000000" +
		"07000000" + "00000000" + "01"
	if got := hex.EncodeToString(f); got != exp {
		t.Fatalf("RED-1 golden parity: got %s want %s", got, exp)
	}
}

// RED-2（leaveAoI 信封，87 報告 §5.2）：keyed sess sendLeaveAoI(0x27eb) →
// 22B `9c01 <key> 0f 0004 27eb0000 <seq4> <echo4> 01`＝golden
// 0x019c/0x000f [22] parity；keyless 保持 8B raw `000f0004eb270000`
// （golden 0x0f00 [8] flows=phase2,proxy 屬 keyless）。
func TestEnvelopeFamily491533LeaveAoIChannelForm(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "e491533b", nil, envelopeKey, 7)
	s.sendLeaveAoIFrame(sess, 0x27eb)
	f := wantFrame(t, key0Capture(t, rx), "keyed leaveAoI")
	exp := "9c01" + "61d663ed" + "0f" + "0004" + "eb270000" +
		"07000000" + "00000000" + "01"
	if got := hex.EncodeToString(f); got != exp {
		t.Fatalf("RED-2: keyed leaveAoI 應出 22B 0x019c/0x000f 通道形\ngot:  %s\nwant: %s", got, exp)
	}

	// keyless：8B raw 原樣（phase2/proxy 合法形）。
	s2, sess2, rx2 := c2c3AckHarness(t, "e491533c", nil, 0, 7)
	s2.sendLeaveAoIFrame(sess2, 0x27eb)
	f2 := wantFrame(t, key0Capture(t, rx2), "keyless leaveAoI")
	if got := hex.EncodeToString(f2); got != "000f0004eb270000" {
		t.Fatalf("keyless leaveAoI 應保持 8B raw，got %s", got)
	}
}

// RED-3（gate enforce，87 報告 §5.3 server 側）：keyed session 下行 raw b8
// （P0 wrap 後僅餘 len<13／畸形）與 raw headerless 0x0f00（8B raw 屬 keyless
// phase2/proxy）在 enforce 模式必丟；observe 放行、keyless 不受影響。
func TestEnvelopeFamily491533GateEnforceKeyedRaw(t *testing.T) {
	s := &Server{world: map[string]*aoiEntry{}, Log: logg.New("e491533-g", false, "")}
	keyed := &session.Session{Tag: "e491533-g", ChannelKey: envelopeKey}
	keyless := &session.Session{Tag: "e491533-g-keyless"}
	raw8B := []byte{0x00, 0x0f, 0x00, 0x04, 0xeb, 0x27, 0x00, 0x00} // crash 實錄形

	// enforce：keyed raw 0x0f00 → 丟。
	t.Setenv("TX2_WIRE_GATE", "enforce")
	s.rawSend(keyed, raw8B)
	if keyed.AvatarUpdates != 0 {
		t.Fatal("RED-3: enforce keyed raw 8B 0x0f00 應丟棄（AvatarUpdates 未動）")
	}
	// enforce：keyed 畸形短 b8（len<13，chanWrapB801 拒）→ 丟。
	s.rawSend(keyed, []byte{0xb8, 0x01, 0, 0, 0, 0, 0x51})
	if keyed.AvatarUpdates != 0 {
		t.Fatal("RED-3: enforce keyed raw b8 短形應丟棄")
	}
	// observe：keyed raw 8B 0x0f00 只記錄不擋（既有行為）。
	t.Setenv("TX2_WIRE_GATE", "observe")
	s.rawSend(keyed, raw8B)
	if keyed.AvatarUpdates != 1 {
		t.Fatalf("observe keyed raw 8B 應放行, AvatarUpdates=%d", keyed.AvatarUpdates)
	}
	// enforce：keyless 8B 0x0f00 屬合法 phase2/proxy 形 → 放行。
	t.Setenv("TX2_WIRE_GATE", "enforce")
	s.rawSend(keyless, raw8B)
	if keyless.AvatarUpdates != 1 {
		t.Fatalf("enforce keyless 8B 0x0f00 應放行（gate 不因 keyed 條件誤傷）, AvatarUpdates=%d", keyless.AvatarUpdates)
	}
}
