package config

import (
	"os"
	"path/filepath"
	"strings"
	"testing"
)

// Slice tests for the c5r2 config DIFF-CAND re-audit batch.
// Every assertion is pinned to ORIG pseudo / PE-blob evidence noted in
// config_impl.go comments (ledger audit-status-c5.tsv, config DIFF-CAND rows).

func TestC5R2SpeedEnv(t *testing.T) {
	os.Unsetenv("TW2_MOVE_SPEED")
	os.Unsetenv("TW2_RIDE_SPEED")
	if MoveSpeed() != 330 { t.Fatalf("MoveSpeed default want 330 got %d", MoveSpeed()) }   // 0x14a
	if RideMoveSpeed() != 495 { t.Fatalf("RideMoveSpeed default want 495 got %d", RideMoveSpeed()) } // 0x1ef
	t.Setenv("TW2_MOVE_SPEED", " 700 ")
	if MoveSpeed() != 700 { t.Fatal("trimmed env value must apply") }
	t.Setenv("TW2_MOVE_SPEED", "99999")
	if MoveSpeed() != 330 { t.Fatal(">0xffff must fall back to 330") }
	t.Setenv("TW2_MOVE_SPEED", "abc")
	if MoveSpeed() != 330 { t.Fatal("unparsable must fall back to 330") }
	t.Setenv("TW2_RIDE_SPEED", "600")
	if RideMoveSpeed() != 600 { t.Fatal("ride env must apply") }
}

func TestC5R2AttrAddText(t *testing.T) {
	// ORIG fmt g_d08f5a: all six slots, no zero-skip.
	got := AttrAddText(1, 0, 3, 0, 5, 6)
	want := "[力+1 体+0 魂+3 念+0 敏+5 疾+6]"
	if got != want { t.Fatalf("got %q want %q", got, want) }
}

func TestC5R2DakIntervalName(t *testing.T) {
	cases := map[int]string{
		1: "上午时段上架成功", 2: "下午时段下江南界", 3: "晚上时段普攻出手",
		4: "公共时段1", 5: "公共时段2", 6: "公共时段3",
		0: "未知时段0", 9: "未知时段9",
	}
	for n, want := range cases {
		if got := DakIntervalName(n); got != want {
			t.Fatalf("DakIntervalName(%d) = %q want %q", n, got, want)
		}
	}
}

func TestC5R2NormalizeAggroMode(t *testing.T) {
	cases := map[string]string{
		"": "trigger", "  ": "trigger", "HARD": "trigger", "star": "trigger",
		"MARK": "mark", "aggressive": "aggressive", "pet": "pet",
	}
	for in, want := range cases {
		if got := NormalizeAggroMode(in); got != want {
			t.Fatalf("NormalizeAggroMode(%q) = %q want %q", in, got, want)
		}
	}
}

func TestC5R2WeaponAliasGates(t *testing.T) {
	os.Unsetenv("TW2_WEAPON_ALIAS_ALL")
	os.Unsetenv("TW2_WEAPON_ALIAS")
	if WeaponAliasAll() { t.Fatal("alias-all default false") }
	t.Setenv("TW2_WEAPON_ALIAS_ALL", "1")
	if !WeaponAliasAll() { t.Fatal("alias-all env true") }
	if !WeaponAliasQuiver() { t.Fatal("quiver default true (EnvNotOff)") }
	t.Setenv("TW2_WEAPON_ALIAS", "off")
	if WeaponAliasQuiver() { t.Fatal("quiver off") }
}

func TestC5R2AnimAliasGate(t *testing.T) {
	os.Unsetenv("TW2_AOI_ANIM")
	if animAlias() { t.Fatal("anim default false") }
	for _, v := range []string{"1", "true", "yes", "on"} {
		t.Setenv("TW2_AOI_ANIM", v)
		if !animAlias() { t.Fatalf("TW2_AOI_ANIM=%s must enable", v) }
	}
	t.Setenv("TW2_AOI_ANIM", "no")
	if animAlias() { t.Fatal("no must disable") }
}

func TestC5R2BWRoundNoRound(t *testing.T) {
	os.Unsetenv("TW2_AOI_ANCHOR_NOROUND")
	if BWRoundF(2.5) != 3 { t.Fatal("half-up default") }
	t.Setenv("TW2_AOI_ANCHOR_NOROUND", "1")
	if BWRoundF(2.7) != 2 { t.Fatal("NOROUND must truncate") }
	t.Setenv("TW2_AOI_ANCHOR_NOROUND", " 1 ")
	if BWRoundF(2.7) != 2 { t.Fatal("NOROUND trimmed") }
}

func TestC5R2WalkUpForData(t *testing.T) {
	root := t.TempDir()
	dataDir := filepath.Join(root, "a", "b", "data")
	if err := os.MkdirAll(dataDir, 0o755); err != nil { t.Fatal(err) }
	if err := os.WriteFile(filepath.Join(dataDir, "schema.sql"), []byte("--"), 0o644); err != nil { t.Fatal(err) }
	dir, ok := walkUpForData(filepath.Join(root, "a", "b"))
	if !ok || dir != filepath.Join(root, "a", "b") {
		t.Fatalf("walkUp = %q %v", dir, ok)
	}
	if _, ok := walkUpForData(root); ok {
		t.Fatal("no data/schema.sql above root must miss")
	}
}

func TestC5R2ValidateIPs(t *testing.T) {
	// external: only "" and built-in 127.0.0.1 (incl. host:port form) pass
	for _, ok := range []string{"", "127.0.0.1", "127.0.0.1:8080", "  127.0.0.1  "} {
		if err := ValidateExternalIP("K", ok); err != nil {
			t.Fatalf("external %q must pass: %v", ok, err)
		}
	}
	for _, bad := range []string{"1.2.3.4", "10.0.0.1:9000", "example.com"} {
		err := ValidateExternalIP("K", bad)
		if err == nil || !strings.Contains(err.Error(), "R657") {
			t.Fatalf("external %q must fail with R657: %v", bad, err)
		}
	}
	// listen: wildcard/builtin allowlist passes, others fail
	for _, ok := range []string{"", "127.0.0.1", "0.0.0.0", "::", "[::]"} {
		if err := ValidateListenIP("K", ok); err != nil {
			t.Fatalf("listen %q must pass: %v", ok, err)
		}
	}
	if err := ValidateListenIP("K", "10.0.0.5"); err == nil || !strings.Contains(err.Error(), "R657") {
		t.Fatal("listen 10.0.0.5 must fail with R657")
	}
}
