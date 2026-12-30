package server

import (
	"net"
	"testing"
	"time"

	"tx2/internal/protocol"
)

// Lane #22 builder-wiring 2026-12-30 — #14 corpus builders (f91d210de) wired
// into the server send path per the ORIG send-site evidence (ponytail 最小):
//
//	0xd5  killMonsterBy   ORIG killMonsterBy.c:514-523  (chanWrap broadcast)
//	0xd7  monsterIdleHealTick  ORIG monsterIdleHealTick.func2 @0xa3f840
//
// Frame identity on the wire is asserted byte-exact against the #14 builder
// output; the builders themselves carry 73 golden parity cases in
// internal/protocol (TestCorpusOpBuildersGolden, golden_shapes.v2.json).
// 0xd7 golden value 100 = lv1 monHpBase full HP, 450 = player HP — the
// healed-HP value mapping; 0xd5 golden value 0x00/0x01 kill/corpse flag.

// bwireDrain reads everything currently queued on the harness downlink.
func bwireDrain(rx *net.UDPConn) [][]byte {
	var frames [][]byte
	buf := make([]byte, 65535)
	_ = rx.SetReadDeadline(time.Now().Add(500 * time.Millisecond))
	for {
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		f := make([]byte, n)
		copy(f, buf[:n])
		frames = append(frames, f)
	}
	return frames
}

func TestBuilderWiringKillMonsterByD5(t *testing.T) {
	const key = 0x5bec55ec
	s, sess, rx := c2c3AckHarness(t, "bwired5", nil, key, 7)
	e := d20WorldEntry(s, sess)
	m := &monsterRec{EID: 5246135, Name: "BWireMob", Lv: 1, Hp: 100, Mhp: 100, Expf: 10}
	s.killMonsterBy(e, m)
	frames := bwireDrain(rx)
	want := protocol.BuildChanD5EidU8(uint32(m.EID), 0, 0, 0)
	if len(want) == 0 {
		t.Fatal("BuildChanD5EidU8 returned nil")
	}
	if n := chanWrapMatchCount(frames, want, key); n != 1 {
		t.Fatalf("0xd5 kill-flag push on wire: matched %d (want 1) of %d frames", n, len(frames))
	}
}

func TestBuilderWiringIdleHealD7(t *testing.T) {
	const key = 0x5bec55ec
	s, sess, rx := c2c3AckHarness(t, "bwired7", nil, key, 7)
	_ = d20WorldEntry(s, sess)
	m := &monsterRec{EID: 5246135, Name: "BWireMob", Lv: 1, Hp: 50, Mhp: 100, HealAt: time.Now().Add(-2 * time.Second)}
	s.monsterIdleHealTick(m, time.Now())
	if m.Hp != 52 {
		t.Fatalf("heal tick: Hp=%d (want 50+Mhp/40=52)", m.Hp)
	}
	frames := bwireDrain(rx)
	want := protocol.BuildChanD7EidU32(uint32(m.EID), m.Hp, 0, 0)
	if len(want) == 0 {
		t.Fatal("BuildChanD7EidU32 returned nil")
	}
	if n := chanWrapMatchCount(frames, want, key); n != 1 {
		t.Fatalf("0xd7 heal-HP push on wire: matched %d (want 1) of %d frames", n, len(frames))
	}
}
