package main

import "testing"

// TestPhaseString pins main.(*phase).String @0x52b880 (tw2cluster.exe):
// 0=down 1=starting 2=up 3=unhealthy 4=FATAL, default "?".
func TestPhaseString(t *testing.T) {
	cases := []struct {
		p    phase
		want string
	}{
		{phaseDown, "down"},
		{phaseStarting, "starting"},
		{phaseUp, "up"},
		{phaseUnhealthy, "unhealthy"},
		{phaseFatal, "FATAL"},
		{phase(99), "?"},
		{phase(-1), "?"},
	}
	for _, c := range cases {
		p := c.p
		if got := p.String(); got != c.want {
			t.Fatalf("phase(%d).String() = %q, want %q", int(c.p), got, c.want)
		}
	}
}

// TestPhaseStringPointerReceiver: the method is on *phase (nil deref panics,
// matching the binary's runtime_panicwrap on a nil receiver).
func TestPhaseStringPointerReceiver(t *testing.T) {
	p := phaseUp
	var sp *phase = &p
	if got := sp.String(); got != "up" {
		t.Fatalf("(*phase).String() = %q, want up", got)
	}
	defer func() {
		if recover() == nil {
			t.Fatal("nil *phase.String() did not panic")
		}
	}()
	var nilp *phase
	_ = nilp.String()
}