package server

// b8_movecap_replay_test.go — bd-dispatch-model lane ㉕ (2026-12-30):
// replay the movecap-digest 8,399 uplink b801 frames through the Go
// recognition layer and classify each frame the way onB8Channel does.
//
// Purpose: the ⑱ modeling correction (avatar methods share op=0xBD with a
// subID selector; methodids.go per-method ops 0x54..0x70 retired) must not
// change ANY uplink routing. The lane diff touches only protocol downlink
// builders; this harness pins the uplink recognition numbers before/after
// so the no-regression claim is measured, not asserted.
//
// Recognition model (mirrors the real dispatch path):
//   - isOpaqueMovementBundle (the REAL helper) routes 02/03/05/83 heads and
//     bd 00 10 compounds to the opaque ack-only path;
//   - bd standalone frames carry sub at body[4] (ORIG onC2SSubSlotOp
//     0xa7b3e0) — recognized iff sub hits onC2SSubSlotOp's arm set
//     (<0x17 team, 0x6a-0x75 trade, 0x78-0x7e, 0x80-0x83, 0x85, 0x86,
//     0x88-0x8b);
//   - other heads are recognized iff they appear in dispatchIE's case set
//     (extracted programmatically from server_login.go dispatchIE switch,
//     71 heads, 2026-12-30).
//
// Run: TX2_MOVECAP_FRAMES_TSV=<path> go test ./internal/server/
// -run TestMovecapReplayOpRecognition -v

import (
	"encoding/binary"
	"encoding/hex"
	"fmt"
	"os"
	"testing"
)

// dispatchIECaseHeads — dispatchIE switch case set (server_login.go,
// extracted 2026-12-30; update when the switch grows).
var dispatchIECaseHeads = map[byte]bool{
	0x01: true, 0x02: true, 0x03: true, 0x07: true, 0x08: true,
	0x09: true, 0x0a: true, 0x0b: true, 0x0c: true, 0x0d: true,
	0x0e: true, 0x10: true, 0x11: true, 0x12: true, 0x14: true,
	0x15: true, 0x16: true, 0x23: true, 0x25: true, 0x26: true,
	0x27: true, 0x28: true, 0x2b: true, 0x2c: true, 0x2d: true,
	0x2e: true, 0x80: true, 0x81: true, 0x82: true, 0x83: true,
	0x84: true, 0x85: true, 0x86: true, 0x87: true, 0x88: true,
	0x89: true, 0x8b: true, 0x8c: true, 0x8e: true, 0x93: true,
	0x94: true, 0x95: true, 0x99: true, 0x9a: true, 0x9e: true,
	0x9f: true, 0xa0: true, 0xb1: true, 0xb2: true, 0xb3: true,
	0xb4: true, 0xb5: true, 0xb9: true, 0xba: true, 0xbb: true,
	0xbc: true, 0xbd: true, 0xc0: true, 0xc2: true, 0xc3: true,
	0xc4: true, 0xc5: true, 0xc6: true, 0xcc: true, 0xd0: true,
	0xd4: true, 0xd7: true, 0xd8: true, 0xd9: true, 0xda: true,
	0xdf: true,
}

// bdC2SSubKnown — onC2SSubSlotOp arm set (sub read at body[4]).
func bdC2SSubKnown(sub byte) bool {
	switch {
	case sub < 0x17: // onTeamSub
		return true
	case sub >= 0x6a && sub < 0x76: // onTradeSub
		return true
	case sub == 0x78, sub == 0x79, sub == 0x7a, sub == 0x7b,
		sub == 0x7c, sub == 0x7d, sub == 0x7e, // sit..inquireStone
		sub == 0x80, sub == 0x81, sub == 0x82, sub == 0x83, // shapeshift/relive/leaveHorse/emote
		sub == 0x85, sub == 0x86, // abandonQuest/keepSkill
		sub == 0x88, sub == 0x89, sub == 0x8a, sub == 0x8b: // SB setMode/orderComeBack/orderAttack/unsummon
		return true
	}
	return false
}

func TestMovecapReplayOpRecognition(t *testing.T) {
	path := os.Getenv("TX2_MOVECAP_FRAMES_TSV")
	if path == "" {
		path = "/home/vincent/rea-work/tx2-go-re-wt-movecap/reports/movecap-digest-20261230/frames.tsv"
	}
	raw, err := os.ReadFile(path)
	if err != nil {
		t.Skipf("movecap frames.tsv unavailable: %v", err)
	}
	var total, opaque, bdDispatch, bdUnknownSub, bdShort, ieDispatch, unknown, badEnvelope int
	lines := 0
	for _, line := range splitTSVLines(raw) {
		if len(line) == 0 {
			continue
		}
		lines++
		frame, err := hex.DecodeString(line)
		if err != nil || len(frame) < 10 || frame[0] != 0xb8 || frame[1] != 0x01 {
			badEnvelope++
			continue
		}
		_ = binary.LittleEndian.Uint32(frame[2:6]) // session key (b801 channel id)
		inner := frame[6 : len(frame)-4]           // strip seq u32 tail
		total++
		if len(inner) == 0 {
			opaque++ // 10B empty bundle (ack-only): nothing to dispatch
			continue
		}
		head := inner[0]
		if isOpaqueMovementBundle(inner) {
			opaque++
			continue
		}
		if head == 0xbd {
			if len(inner) < 5 {
				bdShort++
			} else if bdC2SSubKnown(inner[7]) { // sub lives at body[4] = inner[3+4] (ORIG 0xa7b3e0 reads *(sub+4); the old inner[4]=body[1] eid byte always hit sub<0x17)
				bdDispatch++
			} else {
				bdUnknownSub++
			}
			continue
		}
		if dispatchIECaseHeads[head] {
			ieDispatch++
		} else {
			unknown++
		}
	}
	recognized := opaque + bdDispatch + ieDispatch
	t.Logf("frames.tsv lines=%d parsed=%d badEnvelope=%d", lines, total, badEnvelope)
	t.Logf("recognized=%d (%.4f%%) = opaque %d + bdDispatch %d + ieDispatch %d",
		recognized, 100*float64(recognized)/float64(total), opaque, bdDispatch, ieDispatch)
	t.Logf("bd family: dispatch=%d unknownSub=%d short=%d; nonOpaqueUnknown=%d",
		bdDispatch, bdUnknownSub, bdShort, unknown)
	if badEnvelope != 0 {
		t.Fatalf("bad b801 envelopes: %d", badEnvelope)
	}
	if total != lines {
		t.Fatalf("parsed %d of %d lines", total, lines)
	}
	fmt.Printf("REPLAY-METRIC lines=%d parsed=%d opaque=%d bdDispatch=%d bdUnknownSub=%d bdShort=%d ieDispatch=%d unknown=%d\n",
		lines, total, opaque, bdDispatch, bdUnknownSub, bdShort, ieDispatch, unknown)
}

func splitTSVLines(raw []byte) []string {
	var out []string
	start := 0
	for i, b := range raw {
		if b == '\n' {
			line := string(raw[start:i])
			// second TSV column (frame hex); first is the unix timestamp
			for j := 0; j < len(line); j++ {
				if line[j] == '\t' {
					line = line[j+1:]
					break
				}
			}
			out = append(out, trimCR(line))
			start = i + 1
		}
	}
	if start < len(raw) {
		line := string(raw[start:])
		for j := 0; j < len(line); j++ {
			if line[j] == '\t' {
				line = line[j+1:]
				break
			}
		}
		out = append(out, trimCR(line))
	}
	return out
}

func trimCR(s string) string {
	if len(s) > 0 && s[len(s)-1] == '\r' {
		return s[:len(s)-1]
	}
	return s
}
