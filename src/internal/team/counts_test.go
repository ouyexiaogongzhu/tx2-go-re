package team

import "testing"

// silent-log lane #17: heartbeat fields reflect the live registry size.
func TestRegistryCounts(t *testing.T) {
	r := NewRegistry(6, 30.0, 12)
	if teams, members := r.Counts(); teams != 0 || members != 0 {
		t.Fatalf("empty registry: teams=%d members=%d", teams, members)
	}
	if _, ok := r.TeamOf("nobody"); ok {
		t.Fatalf("TeamOf on empty registry returned ok")
	}
}
