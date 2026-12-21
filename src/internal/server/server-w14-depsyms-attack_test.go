package server

import "testing"

func TestAttackRollMissPermille(t *testing.T) {
	r := attackRoll{forced: false, dodge: 0}
	if got := r.missPermille(); got != 1000 {
		t.Fatalf("no-dodge miss = %d, want 1000", got)
	}
	r = attackRoll{forced: true, dodge: 0}
	if got := r.missPermille(); got < 0 || got > 800 {
		t.Fatalf("forced miss %d out of [0,800]", got)
	}
}
