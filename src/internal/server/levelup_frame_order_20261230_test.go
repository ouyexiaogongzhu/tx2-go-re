package server

// Lane 77 levelup-frame-fix 2026-12-30 — ORIG upgrade sequence order
// (applyExpGain fn @0xa26660 → pushLevelCurve, pk-81135520 §1.3):
//
//	exp prop 0xE8 → level prop 0xC1 (1B u8) → notify 0xBD/sub 0x2D
//
// The level prop frame must precede the notify frame; both only fire when the
// curve walk actually raises the level (ORIG guard newLv>oldLv, pushLevelCurve
// :51 — inherent in the walk loop).
import (
	"bytes"
	"encoding/binary"
	"testing"

	"tx2/internal/protocol"
	"tx2/internal/questdata"
)

// findStampedFrame — index of frames[i] equal to want with the a5 front slot
// stamped with the session key (KEY0-gate wire form).
func findStampedFrame(frames [][]byte, want []byte, key uint32) int {
	stamped := append([]byte{}, want...)
	binary.LittleEndian.PutUint32(stamped[2:6], key)
	for i, f := range frames {
		if bytes.Equal(f, stamped) {
			return i
		}
	}
	return -1
}

// findChanWrappedFrame — index of the 9c01 reliable wrap carrying b8's inner
// (msgID+bodyLen+body) keyed with the session key (same shape chanWrapMatchCount
// pins, but positional for the order assertion).
func findChanWrappedFrame(frames [][]byte, b8 []byte, key uint32) int {
	inner := b8[6 : len(b8)-4]
	for i, f := range frames {
		if len(f) != 15+len(inner) || f[0] != 0x9c || f[1] != 0x01 || f[len(f)-1] != 0x01 {
			continue
		}
		if binary.LittleEndian.Uint32(f[2:6]) != key || !bytes.Equal(f[6:6+len(inner)], inner) {
			continue
		}
		return i
	}
	return -1
}

// TestApplyExpGainLevelupFrameOrder — kill path: crossing a level boundary must
// emit 0xC1 level prop before the 0xBD/0x2D notify, per ORIG sequence.
func TestApplyExpGainLevelupFrameOrder(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Level = 1
	e.Exp = int(expCurveCum[2]) - 1
	s.applyExpGain(e, 5)
	if e.Level != 2 {
		t.Fatalf("exp gain must cross lv2: got level %d (exp=%d)", e.Level, e.Exp)
	}
	frames := key0Capture(t, rx)
	// crash-491533 round 2（Lane 91）：keyed 下行不再出 stamped raw b8，
	// 一律 9c01 通道形（P0 choke point）→ C1 以 chanWrap 形比對。
	c1 := findChanWrappedFrame(frames, protocol.BuildLvPropUpdate(uint32(e.WireEID), 2, 0, 0), key0TestKey)
	bd := findChanWrappedFrame(frames, protocol.BuildLevelUp(uint32(e.WireEID), 2, 0, 0), key0TestKey)
	if c1 < 0 {
		t.Fatalf("0xC1 level prop frame missing on kill path (captured %d frames)", len(frames))
	}
	if bd < 0 {
		t.Fatalf("0xBD/0x2D notify frame missing on kill path (captured %d frames)", len(frames))
	}
	if c1 > bd {
		t.Fatalf("ORIG order violated: 0xC1 level prop must precede 0xBD notify (c1=%d bd=%d)", c1, bd)
	}
}

// TestQuestCompleteLevelupFrameOrder — quest path: same ORIG order for the
// quest-exp level walk (questComplete bonus exp crossing a boundary).
func TestQuestCompleteLevelupFrameOrder(t *testing.T) {
	qid := 0
	var be int64
	for _, q := range questdata.AllChainIDs() {
		if questdata.BonusExp(q) > 0 {
			qid, be = q, questdata.BonusExp(q)
			break
		}
	}
	if qid == 0 {
		t.Skip("no chain quest pays exp")
	}
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Quests = []int{qid}
	e.Level = 1
	e.AttribPoint = 0
	e.Exp = int(expCurveCum[2]) - int(be)
	if e.Exp < 0 {
		e.Exp = 0
	}
	s.questComplete(e, qid)
	if e.Level < 2 {
		t.Skipf("quest exp %d cannot cross lv2 from this harness", e.Exp)
	}
	frames := key0Capture(t, rx)
	// crash-491533 round 2（Lane 91）：keyed 下行不再出 stamped raw b8，
	// 0xBD/0x2D notify 以 chanWrap 9c01 形比對（P0 choke point）。
	c1 := findChanWrappedFrame(frames, protocol.BuildLvPropUpdate(uint32(e.WireEID), uint32(e.Level), uint64(key0TestKey), 0), key0TestKey)
	bd := findChanWrappedFrame(frames, protocol.BuildLevelUp(uint32(e.WireEID), uint32(e.Level), 0, 0), key0TestKey)
	if c1 < 0 {
		t.Fatalf("0xC1 level prop frame missing on quest path (captured %d frames)", len(frames))
	}
	if bd < 0 {
		t.Fatalf("0xBD/0x2D notify frame missing on quest path (captured %d frames)", len(frames))
	}
	if c1 > bd {
		t.Fatalf("ORIG order violated: 0xC1 level prop must precede 0xBD notify (c1=%d bd=%d)", c1, bd)
	}
	key0AssertNoZeroKey(t, frames, "questComplete levelup order")
}
