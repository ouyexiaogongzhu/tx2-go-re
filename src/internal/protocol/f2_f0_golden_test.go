// f2_f0_golden_test.go — golden pins cut byte-for-byte from the real
// downlink frames in reports/f0-family-decode-20261230/families.csv (wt-f0
// captures). Ported from deploy/batch5-pre (lanes ㊓/㊱) onto fix/a112-emote.
// Only the F0 emote pins are carried here: the F2 quest-flag pins pin the
// lane-㊓ bitmap builder form which is not on this base (obs/
// t10-jaeger-coverage) — importing them would fail for unrelated reasons.
// The a6 frame slot is the transport seq on the wire, so the builder golden
// uses a6=0; the a5 slot carries the channel key (0x23943DD4, loopcap).
package protocol

import "testing"

func TestGoldenF0EmoteRealFrames(t *testing.T) {
	// movecap f0 rows: [eid 4][u32 2][05 80 02 4b <v> 2e] x2, v=0x6f / 0x7f.
	goldenHex(t, BuildEmotePropertyF0(4, 0x6f, 0, 0, 0),
		"b80100000000f0001404000000020000000580024b6f2e0580024b002e00000000", "f0 emote 0x6f")
	goldenHex(t, BuildEmotePropertyF0(4, 0x7f, 0, 0, 0),
		"b80100000000f0001404000000020000000580024b7f2e0580024b002e00000000", "f0 emote 0x7f")
}
