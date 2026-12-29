package server

// Ticket A channel-stamp layer regression (fix/keystamp, Manager ruling
// 2026-12-27「只蓋零槽」): keyed-session b8/9c/bc envelopes whose key slot
// pkt[2..5] is all zero are channel-stamped with sess.ChannelKey on a copy
// (little-endian, same order as protocol builders' a5/a6 slots), except the
// 14B op=0x05 / 18B op=0x0b ghost blacklist which still drops. Non-zero key
// slots are never touched: ack echoes carry the frame's own key
// (bc01_seq_ack / fix9c01_bookkeeping / b8_opaque_movement goldens).

import (
	"bytes"
	"encoding/binary"
	"testing"

	"tx2/internal/protocol"
)

// ghostEnvelope builds a key0 reliable envelope with op at pkt[6].
func ghostEnvelope(op byte, length int) []byte {
	p := make([]byte, length)
	p[0] = 0xb8
	p[1] = 0x01
	p[6] = op
	return p
}

func wantFrame(t *testing.T, frames [][]byte, what string) []byte {
	t.Helper()
	if len(frames) != 1 {
		t.Fatalf("%s: want exactly 1 frame, captured %d:%s", what, len(frames), key0Hexes(frames))
	}
	return frames[0]
}

func wantKeySlot(t *testing.T, pkt []byte, key uint32, what string) {
	t.Helper()
	if got := binary.LittleEndian.Uint32(pkt[2:6]); got != key {
		t.Fatalf("%s: key slot = %08x, want %08x (hex %x)", what, got, key, pkt)
	}
}

// (a) keyed session, non-ghost key0 envelope: stamped with ChannelKey,
// no key0-drop.
func TestKeyStampKeyedZeroKeyEnvelopeStamped(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	pkt := protocol.BuildClientInterface(0x51, []byte{0x00, 0x24}, 2, 2, 0, 0)

	s.rawSend(sess, pkt)

	f := wantFrame(t, key0Capture(t, rx), "keyed key0 envelope")
	wantKeySlot(t, f, key0TestKey, "keyed key0 envelope")
}

// (b) 14B op=0x05 key0 ghost: still dropped, still key0-shaped per the gate.
func TestKeyStampGhost14BDropped(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	pkt := ghostEnvelope(0x05, 14)
	if !dropKeyZeroEnvelope(pkt) {
		t.Fatalf("14B ghost must be key0-shaped per dropKeyZeroEnvelope")
	}

	s.rawSend(sess, pkt)

	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("14B op=0x05 ghost must be dropped, captured %d:%s", len(frames), key0Hexes(frames))
	}
}

// (c) 18B op=0x0b key0 ghost: still dropped.
func TestKeyStampGhost18BDropped(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	pkt := ghostEnvelope(0x0b, 18)
	if !dropKeyZeroEnvelope(pkt) {
		t.Fatalf("18B ghost must be key0-shaped per dropKeyZeroEnvelope")
	}

	s.rawSend(sess, pkt)

	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("18B op=0x0b ghost must be dropped, captured %d:%s", len(frames), key0Hexes(frames))
	}
}

// (d) keyless session (ChannelKey==0): frame passes untouched.
func TestKeyStampKeylessUntouched(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0, 7)
	pkt := protocol.BuildClientInterface(0x51, []byte{0x00, 0x24}, 2, 2, 0, 0)
	want := append([]byte(nil), pkt...)

	s.rawSend(sess, pkt)

	f := wantFrame(t, key0Capture(t, rx), "keyless envelope")
	if !bytes.Equal(f, want) {
		t.Fatalf("keyless frame modified: got %x want %x", f, want)
	}
}

// (e) non-b8/9c/bc frame (stall-style raw frame): untouched.
func TestKeyStampNonEnvelopeUntouched(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	pkt := []byte{0x15, 0xde, 0xad, 0x00, 0x00, 0x00, 0xbe, 0xef}
	want := append([]byte(nil), pkt...)

	s.rawSend(sess, pkt)

	f := wantFrame(t, key0Capture(t, rx), "raw frame")
	if !bytes.Equal(f, want) {
		t.Fatalf("raw frame modified: got %x want %x", f, want)
	}
}

// (f) keyed session, non-zero key in slot (e.g. 0x00000001): b8 方法幀在
// 下行出口封裝成 9c01（fix/chanwrap；golden 下行 0 個 b8）— key 槽換成
// sess.ChannelKey、尾端 a6 換 [seq][echo][01]。9c01/bc01 非零槽不動的規則
// 由 bc01_seq_ack_golden_test 另行錨定。
func TestKeyStampNonZeroKeyKept(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	pkt := protocol.BuildClientInterface(0x51, []byte{0x00, 0x24}, 2, 2, 1, 0)
	want := chanWrapWant(pkt, key0TestKey, 7, [4]byte{})

	s.rawSend(sess, pkt)

	f := wantFrame(t, key0Capture(t, rx), "nonzero-key envelope")
	if !bytes.Equal(f, want) {
		t.Fatalf("b8 wrap mismatch: got %x want %x", f, want)
	}
}

// Caller buffers must not be mutated through the shared slice.
func TestKeyStampDoesNotMutateCallerBuffer(t *testing.T) {
	s, sess, _ := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	pkt := protocol.BuildClientInterface(0x51, []byte{0x00, 0x24}, 2, 2, 0, 0)
	before := append([]byte(nil), pkt...)

	s.rawSend(sess, pkt)

	if !bytes.Equal(pkt, before) {
		t.Fatalf("caller buffer mutated: got %x want %x", pkt, before)
	}
}
