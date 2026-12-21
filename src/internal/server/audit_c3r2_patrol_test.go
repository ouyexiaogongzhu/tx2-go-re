package server

// C3-r2 (3) clampPatrolR slice test (CF key w3-c3r2-20261221): ORIG
// 0xb2cf00 semantics — r<=0 passthrough, config cap (TW2_MON_PATROL_CAP_M)
// <=0 = off, r<=cap passthrough, r>cap warn-log + cap.

import (
	"testing"

	"tx2/internal/logg"
)

func TestC3R2ClampPatrolRConfigCap(t *testing.T) {
	s := New(nil, &logg.Logger{})

	t.Setenv("TW2_MON_PATROL_CAP_M", "12.5")
	if got := s.clampPatrolR(25); got != 12.5 {
		t.Fatalf("r>cap must clamp to cap: got %v", got)
	}
	if got := s.clampPatrolR(5); got != 5 {
		t.Fatalf("r<=cap must pass through: got %v", got)
	}
	if got := s.clampPatrolR(-3); got != -3 {
		t.Fatalf("r<=0 must pass through: got %v", got)
	}

	t.Setenv("TW2_MON_PATROL_CAP_M", "0")
	if got := s.clampPatrolR(25); got != 25 {
		t.Fatalf("cap off (<=0) must pass through: got %v", got)
	}

	// unset env = default 0 = off (ORIG default: uncapped)
	t.Setenv("TW2_MON_PATROL_CAP_M", "")
	if got := s.clampPatrolR(25); got != 25 {
		t.Fatalf("unset cap must pass through: got %v", got)
	}
}
