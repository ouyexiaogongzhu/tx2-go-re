package protocol

import (
	"encoding/hex"
	"testing"
)

// ORIG skillMem row wire form — pcap 814B row sample [[185,1],[185,2]]
// (orig-attr-stream-20261231 §4): proto-2 list-of-two-lists, BINPUT memos
// 00/01/02, APPENDS x3, STOP. The old TUPLE form is falsified.
func TestSkillMemRow2x2GoldenHex(t *testing.T) {
	got := hex.EncodeToString(pyList2x2(185, 1, 185, 2))
	want := "80025d7100285d7101284bb94b01655d7102284bb94b0265652e"
	if got != want {
		t.Fatalf("skillMem row hex=%s want %s", got, want)
	}
}
