package protocol

// Lane 77 levelup-frame-fix 2026-12-30 — byte-level golden for the two
// level-up frames, pinned to ORIG tw2106serverc-v1.1 pseudocode (pk-81135520,
// lane 73 切解):
//   notify     : pushLevelCurve.c:140 (fn @0x9a0320) — op g_19d6b48=0xBD,
//                sub g_19d7058=0x2D, body [u32 LE eid][u8 0x2d] zero extra
//                payload (R240SmokeForTest asserts the sub byte @0xa9e780).
//                The level value is NOT in this frame — the client reads the
//                new level from the property flow.
//   level prop : pushLevelCurve.c:103 BuildAvatarPropUpdate(eid,1,&lvByte,1,…)
//                (fn @0x8113a0, msg = avatar family base + propType) →
//                propType 1 → msg 0xC1, 1-byte u8 value.
// CORRECTION 2026-12-30: previous inferred forms (msg 0x70 +
// [u32 eid][u32 lv]; propType 0x29 → 0xE9 4-byte) are falsified by the
// decompile — this test pins the corrected wire.
import (
	"bytes"
	"testing"
)

// b8 CI envelope: [b8 01][u32 a5][msgID][u16 BE bodyLen][body][u32 a6].
func TestBuildLevelUpNotifyFrameBD2D(t *testing.T) {
	f := BuildLevelUp(0x1234abcd, 7, 0, 0)
	want := []byte{
		0xb8, 0x01,
		0x00, 0x00, 0x00, 0x00, // a5=0 front slot (KEY0 gate stamps session key)
		0xbd,       // msg: avatar channel op 0xBD
		0x00, 0x05, // bodyLen 5
		0xcd, 0xab, 0x34, 0x12, // u32 LE eid
		0x2d,                   // sub: levelup selector 0x2D
		0x00, 0x00, 0x00, 0x00, // a6=0
	}
	if !bytes.Equal(f, want) {
		t.Fatalf("BuildLevelUp frame:\n got %x\nwant %x", f, want)
	}
}

// ORIG pushLevelCurve.c:140 passes (0,0) body tail — the notify frame must
// not encode the level; the client takes the value from the 0xC1 prop flow.
func TestBuildLevelUpCarriesNoLevelValue(t *testing.T) {
	a := BuildLevelUp(7, 1, 0, 0)
	b := BuildLevelUp(7, 99, 0, 0)
	if !bytes.Equal(a, b) {
		t.Fatalf("notify frame must not encode the level (ORIG zero payload): lv1 %x vs lv99 %x", a, b)
	}
}

func TestBuildLvPropUpdateC1OneByte(t *testing.T) {
	f := BuildLvPropUpdate(0x1234abcd, 7, 0, 0)
	want := []byte{
		0xb8, 0x01,
		0x00, 0x00, 0x00, 0x00,
		0xc1,       // msg: avatar prop family, propType 1 (level)
		0x00, 0x05, // bodyLen 5 = [u32 eid][u8 lv]
		0xcd, 0xab, 0x34, 0x12,
		0x07, // u8 level value
		0x00, 0x00, 0x00, 0x00,
	}
	if !bytes.Equal(f, want) {
		t.Fatalf("BuildLvPropUpdate frame:\n got %x\nwant %x", f, want)
	}
	// ORIG &lvByte — the value truncates to u8 (pushLevelCurve.c:103).
	if got := BuildLvPropUpdate(7, 257, 0, 0); got[len(got)-5] != 0x01 {
		t.Fatalf("level value must truncate to u8: got %x", got)
	}
}
