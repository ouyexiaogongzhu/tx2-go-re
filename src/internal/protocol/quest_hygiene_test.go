package protocol

import (
	"encoding/hex"
	"testing"
)

// Lane #13 quest-hygiene (2026-12-30): lane 91b
// (tx2/reports/decode-019c-inner-20261230/report.md) pinned the 0x00f1
// wire form as body = [eid u32][u8 count][3x00 pad][u32 LE qid x count]
// (golden idx 4685: 30B, eid=2, count=1, id=1301). The decompile read
// behind BuildQuestsOwnValue (0x7ef432) emits [u8 count][3x00][u64 LE
// ids] with no eid prefix — wire-incompatible, and because both op bytes
// are 0xf1 (clientInterface 0xfffffff1) a misuse would pass every op-byte
// gate. BuildQuestsOwnValue has no production call site, so it is
// deprecated in favour of BuildQuestsPropUpdate; this test pins that the
// deprecated builder must never accidentally satisfy the canonical form.

const questsF1GoldenWire = "9c01ba853d8af1000c0200000001000000150500006c0500009602000001"

func f1InnerPayload(frame []byte) string {
	return hex.EncodeToString(frame[6 : len(frame)-4])
}

func TestBuildQuestsOwnValueNotF1WireShape(t *testing.T) {
	const key = uint64(0x8a3dba85) // wire key slot ba853d8a LE

	wire, err := hex.DecodeString(questsF1GoldenWire)
	if err != nil {
		t.Fatalf("golden hex: %v", err)
	}
	want := hex.EncodeToString(wire[6 : len(wire)-9])

	// Positive anchor (restated here so the negative arm below can never
	// rot): the real 0x00f1 builder is byte-exact against the golden wire.
	if got := f1InnerPayload(BuildQuestsPropUpdate(2, []uint64{1301}, key, key)); got != want {
		t.Fatalf("BuildQuestsPropUpdate inner = %s, want golden %s", got, want)
	}

	// Negative arm: the deprecated builder shares the 0xf1 op byte but must
	// never reproduce the canonical [eid][count][pad][u32 qids] payload —
	// not for count=1 (the lucky bodyLen collision) and not for count=2.
	own1 := f1InnerPayload(BuildQuestsOwnValue([]uint64{1301}, key, key))
	if own1 == want {
		t.Fatal("BuildQuestsOwnValue matched the 0x00f1 canonical payload — deprecation rationale void, re-check lane 91b")
	}
	prop2 := f1InnerPayload(BuildQuestsPropUpdate(2, []uint64{925, 2529}, key, key))
	own2 := f1InnerPayload(BuildQuestsOwnValue([]uint64{925, 2529}, key, key))
	if own2 == prop2 {
		t.Fatal("BuildQuestsOwnValue(count=2) matched BuildQuestsPropUpdate payload — misuse hazard")
	}
	// Structural discriminator: canonical body[0:4] is the eid u32 LE
	// (02 00 00 00); the deprecated body[0:4] is count+pad (01 00 00 00).
	if want[6:14] != "02000000" {
		t.Fatalf("golden anchor shifted: want[6:14]=%s, expected eid 02000000", want[6:14])
	}
	if own1[6:14] != "01000000" {
		t.Fatalf("deprecated builder shape drifted: own1[6:14]=%s, expected count+pad 01000000", own1[6:14])
	}
}
