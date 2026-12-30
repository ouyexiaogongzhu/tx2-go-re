package svclib

import "testing"

// StdoutTail returns the last n recorded lines and never grows past the ring
// cap (lane crash-capture-stat 20261230).
func TestStdoutTailRingBounded(t *testing.T) {
	name := "ringtest-svc"
	for i := 0; i < outCap+50; i++ {
		NoteStdout(name, "line\n")
	}
	got := StdoutTail(name, 200)
	if len(got) != 200 {
		t.Fatalf("StdoutTail len = %d, want 200", len(got))
	}
	all := StdoutTail(name, 1<<20)
	if len(all) != outCap {
		t.Fatalf("ring retained %d lines, want cap %d", len(all), outCap)
	}
	if got[0] != "line\n" {
		t.Fatalf("unexpected tail head %q", got[0])
	}
}
