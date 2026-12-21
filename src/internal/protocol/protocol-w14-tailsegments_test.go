package protocol

import "testing"

func TestTailSegmentsSplitAndHex(t *testing.T) {
	oldSeg, oldHex := tailSegFmt, tailHexFmt
	tailSegFmt, tailHexFmt = "[%d:%d] %s", "[%d:%d] %s"
	defer func() { tailSegFmt, tailHexFmt = oldSeg, oldHex }()

	r := &LoginRequest{Tail: []uint8{'a', 'b', 0, 'x', 0xff, 'y'}, tailOff: 7}
	got := r.TailSegments()
	if len(got) != 2 {
		t.Fatalf("segments = %v, want 2", got)
	}
	if got[0] != "[7:2] ab" {
		t.Fatalf("seg0 = %q", got[0])
	}
	if got[1] != "[10:3] 78 ff 79" {
		t.Fatalf("seg1 = %q", got[1])
	}
	if empty := (&LoginRequest{}).TailSegments(); empty != nil {
		t.Fatalf("empty tail must be nil, got %v", empty)
	}
}
