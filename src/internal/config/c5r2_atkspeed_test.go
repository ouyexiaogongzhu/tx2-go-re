package config

import "os"
import "testing"

// C5-r2 slice: AttackSpeed mirrors ORIG 0x5213e0 — env TW2_ATK_SPEED
// (TrimSpace/Atoi/cap 0xffff), default 48, no agi formula.
func TestAttackSpeedC5R2(t *testing.T) {
	os.Clearenv()
	defer os.Clearenv()
	if got := AttackSpeed(); got != 48 {
		t.Fatalf("default=%d want 48", got)
	}
	os.Setenv("TW2_ATK_SPEED", " 77 ")
	if got := AttackSpeed(); got != 77 {
		t.Fatalf("trim env=%d want 77", got)
	}
	os.Setenv("TW2_ATK_SPEED", "99999")
	if got := AttackSpeed(); got != 48 {
		t.Fatalf("over cap=%d want 48", got)
	}
	os.Setenv("TW2_ATK_SPEED", "abc")
	if got := AttackSpeed(); got != 48 {
		t.Fatalf("bad int=%d want 48", got)
	}
	os.Setenv("TW2_ATK_SPEED", "0")
	if got := AttackSpeed(); got != 0 {
		t.Fatalf("explicit 0=%d want 0 (ORIG returns parsed value)", got)
	}
}
